#pragma once

#include <cstddef>
#include <cstdint>

// Input is the resized RGB tensor (byte values stored as floats). Work in
// place so the original ROI, its JPEG and the retry scratch image stay intact.
inline bool normalizeDigitContrast(float *rgb, std::size_t pixels)
{
    if (!rgb || pixels == 0 || pixels > 65535) return false;
    uint16_t hist[256] = {};
    auto luminance = [](const float *p) {
        return (static_cast<int>(p[0] + p[1] + p[2]) + 1) / 3;
    };
    for (std::size_t i = 0; i < pixels; ++i) {
        ++hist[luminance(rgb + 3 * i)];
    }
    // Ignore the outer 5% on each side when estimating local contrast.
    const int tail = static_cast<int>(pixels / 20);
    int lo = 0, hi = 255;
    for (int n = tail; n >= hist[lo]; ++lo) n -= hist[lo];
    for (int n = tail; n >= hist[hi]; --hi) n -= hist[hi];
    const int span = hi - lo;
    if (span < 15) return false; // avoid stretching noise on blank crops

    // Map the two anchors to 70 and 185, leaving headroom for highlights.
    for (std::size_t i = 0; i < pixels; ++i) {
        float *p = rgb + 3 * i;
        int gray = (70 * span + (luminance(p) - lo) * 115 + span / 2) / span;
        gray = gray < 0 ? 0 : (gray > 255 ? 255 : gray);
        p[0] = p[1] = p[2] = static_cast<float>(gray);
    }
    return true;
}
