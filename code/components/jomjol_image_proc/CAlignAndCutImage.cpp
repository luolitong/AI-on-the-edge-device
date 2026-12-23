#include "CAlignAndCutImage.h"
#include "CRotateImage.h"
#include "ClassLogFile.h"

#include <math.h>
#include <algorithm>
#include <cstdio>
#include <esp_log.h>
#include "psram.h"

#include "../../include/defines.h"
#include "Helper.h"

static const char* TAG = "c_align_and_cut_image";

namespace
{
// Sanity limits for a template match result. With a fixed camera mount the residual shift stays within
// the (small) search field, the residual rotation is tiny and the matched patch looks like the
// reference marker; anything outside these limits is treated as a mis-match.
constexpr float ALIGN_MAX_ROTATION_DEG = 5.0f;   // residual rotation after InitialRotate
constexpr float ALIGN_MIN_NCC = 0.6f;            // illumination independent match quality (see CalculateNCC)

// True if the found position sits on the border of the search window (the SAD minimum wanted to leave
// the window or the SAD surface was flat). Such a match is not trustworthy.
bool isFoundOnSearchEdge(const RefInfo &_ref, int imgWidth, int imgHeight, int tplWidth, int tplHeight)
{
    if ((_ref.search_x <= 0) || (_ref.search_y <= 0))
        return false;

    int ow_start = std::max(_ref.target_x - _ref.search_x, 0);
    int ow_stop = _ref.target_x + _ref.search_x;
    if ((ow_stop + tplWidth) > imgWidth)
        ow_stop = imgWidth - tplWidth;

    int oh_start = std::max(_ref.target_y - _ref.search_y, 0);
    int oh_stop = _ref.target_y + _ref.search_y;
    if ((oh_stop + tplHeight) > imgHeight)
        oh_stop = imgHeight - tplHeight;

    bool onXEdge = (ow_stop > ow_start) && ((_ref.found_x <= ow_start) || (_ref.found_x >= ow_stop));
    bool onYEdge = (oh_stop > oh_start) && ((_ref.found_y <= oh_start) || (_ref.found_y >= oh_stop));
    return (onXEdge || onYEdge);
}
}

CAlignAndCutImage::CAlignAndCutImage(std::string _name, CImageBasis *_org, CImageBasis *_temp) : CImageBasis(_name)
{
    name = _name;
    rgb_image = _org->rgb_image;
    channels = _org->channels;
    width = _org->width;
    height = _org->height;
    bpp = _org->bpp;
    externalImage = true;   

    islocked = false; 

    ImageTMP = _temp;
}

void CAlignAndCutImage::GetRefSize(int *ref_dx, int *ref_dy)
{
    ref_dx[0] = t0_dx;
    ref_dy[0] = t0_dy;
    ref_dx[1] = t1_dx;
    ref_dy[1] = t1_dy;
}

bool CAlignAndCutImage::Align(RefInfo *_temp1, RefInfo *_temp2)
{
    int dx, dy;
    int r0_x, r0_y, r1_x, r1_y;
    bool isSimilar1, isSimilar2;

    alignRejected = false;
    alignRejectReason.clear();

    // Last known-good reference positions (loaded from align.txt) in case the new match is rejected
    const RefInfo last1 = *_temp1;
    const RefInfo last2 = *_temp2;

    CFindTemplate* ft = new CFindTemplate("align", rgb_image, channels, width, height, bpp);

    r0_x = _temp1->target_x;
    r0_y = _temp1->target_y;
    ESP_LOGD(TAG, "Before ft->FindTemplate(_temp1); %s", _temp1->image_file.c_str());
    isSimilar1 = ft->FindTemplate(_temp1);
    _temp1->width = ft->tpl_width;
    _temp1->height = ft->tpl_height; 
    const int tpl1_w = _temp1->width, tpl1_h = _temp1->height;

    r1_x = _temp2->target_x;
    r1_y = _temp2->target_y;
    ESP_LOGD(TAG, "Before ft->FindTemplate(_temp2); %s", _temp2->image_file.c_str());
    isSimilar2 = ft->FindTemplate(_temp2);
    _temp2->width = ft->tpl_width;
    _temp2->height = ft->tpl_height; 
    const int tpl2_w = _temp2->width, tpl2_h = _temp2->height;

    delete ft;

    dx = _temp1->target_x - _temp1->found_x;
    dy = _temp1->target_y - _temp1->found_y;

    r0_x += dx;
    r0_y += dy;

    r1_x += dx;
    r1_y += dy;

    float w_org, w_ist, d_winkel;

	w_org = atan2((float)(_temp2->found_y - _temp1->found_y), (float)(_temp2->found_x - _temp1->found_x));
    w_ist = atan2((float)(r1_y - r0_y), (float)(r1_x - r0_x));

    d_winkel = (w_ist - w_org) * 180 / M_PI;

/*#ifdef DEBUG_DETAIL_ON
    std::string zw = "\tdx:\t" + std::to_string(dx) + "\tdy:\t" + std::to_string(dy) + "\td_winkel:\t" + std::to_string(d_winkel);
    zw = zw + "\tt1_x_y:\t" + std::to_string(_temp1->found_x) + "\t" + std::to_string(_temp1->found_y);
    zw = zw + "\tpara1_found_min_avg_max_SAD:\t" + std::to_string(_temp1->fastalg_min) + "\t" + std::to_string(_temp1->fastalg_avg) + "\t" + std::to_string(_temp1->fastalg_max) + "\t"+ std::to_string(_temp1->fastalg_SAD);
    zw = zw + "\tt2_x_y:\t" + std::to_string(_temp2->found_x) + "\t" + std::to_string(_temp2->found_y);
    zw = zw + "\tpara2_found_min_avg_max:\t" + std::to_string(_temp2->fastalg_min) + "\t" + std::to_string(_temp2->fastalg_avg) + "\t" + std::to_string(_temp2->fastalg_max) + "\t"+ std::to_string(_temp2->fastalg_SAD);
    LogFile.WriteToDedicatedFile("/sdcard/alignment.txt", zw);
#endif*/

    // --- Alignment guard: reject implausible matches and fall back to the last known-good alignment ---
    const bool edge1 = isFoundOnSearchEdge(*_temp1, width, height, tpl1_w, tpl1_h);
    const bool edge2 = isFoundOnSearchEdge(*_temp2, width, height, tpl2_w, tpl2_h);
    const bool nccBad1 = (_temp1->found_ncc < ALIGN_MIN_NCC);
    const bool nccBad2 = (_temp2->found_ncc < ALIGN_MIN_NCC);
    const bool rotBad = (fabs(d_winkel) > ALIGN_MAX_ROTATION_DEG);

    if (edge1 || edge2 || nccBad1 || nccBad2 || rotBad)
    {
        char info[320];
        snprintf(info, sizeof(info),
                 "ref0 (%d,%d) ncc=%.2f edge=%d; ref1 (%d,%d) ncc=%.2f edge=%d; cand dx=%d dy=%d rot=%.2f",
                 _temp1->found_x, _temp1->found_y, _temp1->found_ncc, (int)edge1,
                 _temp2->found_x, _temp2->found_y, _temp2->found_ncc, (int)edge2,
                 dx, dy, d_winkel);

        std::string why;
        if (edge1) why += "ref0-at-search-edge ";
        if (edge2) why += "ref1-at-search-edge ";
        if (nccBad1) why += "ref0-low-ncc ";
        if (nccBad2) why += "ref1-low-ncc ";
        if (rotBad) why += "rotation-out-of-range ";

        // Ignore the suspect result completely: restore the reference state of the last accepted match
        const bool haveLast = (last1.fastalg_x >= 0) && (last1.fastalg_y >= 0) &&
                              (last2.fastalg_x >= 0) && (last2.fastalg_y >= 0);
        *_temp1 = last1;
        *_temp2 = last2;
        _temp1->width = tpl1_w;
        _temp1->height = tpl1_h;
        _temp2->width = tpl2_w;
        _temp2->height = tpl2_h;

        if (haveLast)
        {
            dx = _temp1->target_x - last1.fastalg_x;
            dy = _temp1->target_y - last1.fastalg_y;
            r0_x = _temp1->target_x + dx;
            r0_y = _temp1->target_y + dy;
            r1_x = _temp2->target_x + dx;
            r1_y = _temp2->target_y + dy;
            const float f_w_org = atan2((float)(last2.fastalg_y - last1.fastalg_y), (float)(last2.fastalg_x - last1.fastalg_x));
            const float f_w_ist = atan2((float)(r1_y - r0_y), (float)(r1_x - r0_x));
            d_winkel = (f_w_ist - f_w_org) * 180 / M_PI;
        }
        else
        {
            dx = 0;
            dy = 0;
            d_winkel = 0.0f;
        }

        alignRejected = true;
        alignRejectReason = why;

        char msg[560];
        snprintf(msg, sizeof(msg), "Align rejected (%s): %s | fallback=%s dx=%d dy=%d rot=%.2f",
                 why.c_str(), info, haveLast ? "last-good" : "identity(no-last-good)", dx, dy, d_winkel);
        LogFile.WriteToFile(ESP_LOG_WARN, TAG, msg);
    }

    CRotateImage rt("Align", this, ImageTMP);
    rt.Translate(dx, dy);
    rt.Rotate(d_winkel, _temp1->target_x, _temp1->target_y);
    ESP_LOGD(TAG, "Alignment: dx %d - dy %d - rot %f%s", dx, dy, d_winkel, alignRejected ? " (fallback)" : "");

    return (isSimilar1 && isSimilar2);
}

void CAlignAndCutImage::CutAndSave(std::string _template1, int x1, int y1, int dx, int dy)
{
    int x2, y2;

    x2 = x1 + dx;
    y2 = y1 + dy;
    x2 = std::min(x2, width - 1);
    y2 = std::min(y2, height - 1);

    dx = x2 - x1;
    dy = y2 - y1;

    int memsize = dx * dy * channels;
    uint8_t* odata = (unsigned char*) malloc_psram_heap(std::string(TAG) + "->odata", memsize, MALLOC_CAP_SPIRAM);

    stbi_uc* p_target;
    stbi_uc* p_source;

    RGBImageLock();

    for (int x = x1; x < x2; ++x)
        for (int y = y1; y < y2; ++y)
        {
            p_target = odata + (channels * ((y - y1) * dx + (x - x1)));
            p_source = rgb_image + (channels * (y * width + x));
            for (int _channels = 0; _channels < channels; ++_channels)
                p_target[_channels] = p_source[_channels];
        }

#ifdef STBI_ONLY_JPEG
    stbi_write_jpg(_template1.c_str(), dx, dy, channels, odata, 100);
#else
    stbi_write_bmp(_template1.c_str(), dx, dy, channels, odata);
#endif
    
    RGBImageRelease();

    free_psram_heap(std::string(TAG) + "->odata", odata);
}

void CAlignAndCutImage::CutAndSave(int x1, int y1, int dx, int dy, CImageBasis *_target)
{
    int x2, y2;

    x2 = x1 + dx;
    y2 = y1 + dy;
    x2 = std::min(x2, width - 1);
    y2 = std::min(y2, height - 1);

    dx = x2 - x1;
    dy = y2 - y1;

    if ((_target->height != dy) || (_target->width != dx) || (_target->channels != channels))
    {
        ESP_LOGD(TAG, "CAlignAndCutImage::CutAndSave - Image size does not match!");
        return;
    }

    uint8_t* odata = _target->RGBImageLock();
    RGBImageLock();

    stbi_uc* p_target;
    stbi_uc* p_source;

    for (int x = x1; x < x2; ++x)
        for (int y = y1; y < y2; ++y)
        {
            p_target = odata + (channels * ((y - y1) * dx + (x - x1)));
            p_source = rgb_image + (channels * (y * width + x));
            for (int _channels = 0; _channels < channels; ++_channels)
                p_target[_channels] = p_source[_channels];
        }

    RGBImageRelease();
    _target->RGBImageRelease();
}

CImageBasis* CAlignAndCutImage::CutAndSave(int x1, int y1, int dx, int dy)
{
    int x2, y2;

    x2 = x1 + dx;
    y2 = y1 + dy;
    x2 = std::min(x2, width - 1);
    y2 = std::min(y2, height - 1);

    dx = x2 - x1;
    dy = y2 - y1;

    int memsize = dx * dy * channels;
    uint8_t* odata = (unsigned char*)malloc_psram_heap(std::string(TAG) + "->odata", memsize, MALLOC_CAP_SPIRAM);

    stbi_uc* p_target;
    stbi_uc* p_source;

    RGBImageLock();

    for (int x = x1; x < x2; ++x)
        for (int y = y1; y < y2; ++y)
        {
            p_target = odata + (channels * ((y - y1) * dx + (x - x1)));
            p_source = rgb_image + (channels * (y * width + x));
            for (int _channels = 0; _channels < channels; ++_channels)
                p_target[_channels] = p_source[_channels];
        }

    CImageBasis* rs = new CImageBasis("CutAndSave", odata, channels, dx, dy, bpp);
    RGBImageRelease();
    rs->SetIndepended();
    return rs;
}
