#pragma once

#ifndef DIGITRETRY_H
#define DIGITRETRY_H

#include <vector>
#include <cmath>
#include <cstddef>

/**
 * Pure helpers for the optional "digit low-confidence retry" feature.
 *
 * Kept free of any ESP-IDF / project dependency so the trigger decision and the
 * vote aggregation can be unit tested on the device (and on a host compiler).
 *
 * Design notes (see eval report section 4.2 / 6.1):
 *  - Only the Digit CNN type (11 classes, class 10 = 'N') uses this logic.
 *  - votes[0] is always the center inference; following entries are the
 *    neighbour offsets in a fixed order.
 *  - Tie rules are fixed and covered by test_DigitVoteAggregate:
 *      sumprob  : ties on the accumulated probability -> center class
 *      majority : ties on the vote count -> higher accumulated probability,
 *                 still tied -> center class
 *      maxprob  : ties on the single highest probability -> center (earlier vote)
 */

enum t_DigitRetryMode {
    DigitRetryOff = 0,
    DigitRetryFailfast = 1,
    DigitRetryAlways = 2
};

enum t_DigitRetryAggregate {
    DigitRetryAggSumProb = 0,
    DigitRetryAggMaxProb = 1,
    DigitRetryAggMajority = 2
};

#define DIGIT_RETRY_CLASSES 11
#define DIGIT_RETRY_MAX_RADIUS 3
#define DIGIT_RETRY_PROB_EPS 1e-6f

struct DigitRetryVote {
    int cls;                            // top-1 class of this inference (0..10, <0 = invalid)
    float prob;                         // top-1 probability of this inference
    float probs[DIGIT_RETRY_CLASSES];   // full softmax output of this inference
};

/**
 * Decide whether a digit ROI has to be retried.
 * @param mode      DigitRetryOff / DigitRetryFailfast / DigitRetryAlways
 * @param topProb   top-1 probability of the center inference
 * @param threshold retry only if topProb is strictly below this value
 */
inline bool shouldRetryDigit(int mode, float topProb, float threshold)
{
    if (mode == DigitRetryAlways) {
        return true;
    }
    if (mode == DigitRetryFailfast) {
        return topProb < threshold;
    }
    return false;
}

/**
 * Number of additional inferences for a square neighbourhood of the given radius:
 * (2*radius+1)^2 - 1 (radius 1 -> 8, radius 2 -> 24, radius 0 -> 0).
 */
inline int digitRetryOffsetCount(int radius)
{
    if (radius < 0) {
        radius = 0;
    }
    if (radius > DIGIT_RETRY_MAX_RADIUS) {
        radius = DIGIT_RETRY_MAX_RADIUS;
    }
    int side = 2 * radius + 1;
    return side * side - 1;
}

inline bool digitRetryVoteValid(const DigitRetryVote &v)
{
    return (v.cls >= 0) && (v.cls < DIGIT_RETRY_CLASSES);
}

/**
 * A low-confidence numeric center result must not be erased by neighbour crops
 * that mostly classify as the transition class N. The center crop is the
 * configured ROI and remains the safer result in this specific failure mode.
 */
inline int preserveCenterDigitFromN(int centerCls, int aggregatedCls, bool protectIntegerDigit)
{
    if (protectIntegerDigit && (centerCls >= 0) && (centerCls < 10) && (aggregatedCls == 10)) {
        return centerCls;
    }
    return aggregatedCls;
}

/**
 * Aggregate the center vote and the neighbour votes into the final digit class.
 * @param votes votes[0] must be the center inference (may be empty -> -1)
 * @param rule  DigitRetryAggSumProb / DigitRetryAggMaxProb / DigitRetryAggMajority
 * @return final class (0..10) or center class if no valid vote exists
 */
inline int aggregateDigitVotes(const std::vector<DigitRetryVote> &votes, int rule)
{
    if (votes.empty()) {
        return -1;
    }

    const int centerCls = votes[0].cls;
    const bool centerValid = digitRetryVoteValid(votes[0]);

    float sums[DIGIT_RETRY_CLASSES];
    int counts[DIGIT_RETRY_CLASSES];
    for (int k = 0; k < DIGIT_RETRY_CLASSES; ++k) {
        sums[k] = 0.0f;
        counts[k] = 0;
    }

    int validVotes = 0;
    for (size_t i = 0; i < votes.size(); ++i) {
        if (!digitRetryVoteValid(votes[i])) {
            continue;
        }
        validVotes++;
        counts[votes[i].cls]++;
        for (int k = 0; k < DIGIT_RETRY_CLASSES; ++k) {
            float p = votes[i].probs[k];
            if (p > 0.0f) {          // also drops the -1000 error marker of GetOutputValue
                sums[k] += p;
            }
        }
    }

    if (validVotes == 0) {
        return centerCls;
    }

    if (rule == DigitRetryAggMaxProb) {
        // Center is votes[0] and is evaluated first; ">" with epsilon keeps it on ties.
        int bestIdx = -1;
        float bestProb = -1.0f;
        for (size_t i = 0; i < votes.size(); ++i) {
            if (!digitRetryVoteValid(votes[i])) {
                continue;
            }
            if (votes[i].prob > bestProb + DIGIT_RETRY_PROB_EPS) {
                bestProb = votes[i].prob;
                bestIdx = (int) i;
            }
        }
        return (bestIdx < 0) ? centerCls : votes[bestIdx].cls;
    }

    if (rule == DigitRetryAggMajority) {
        int bestCount = 0;
        for (int k = 0; k < DIGIT_RETRY_CLASSES; ++k) {
            if (counts[k] > bestCount) {
                bestCount = counts[k];
            }
        }
        if (bestCount <= 0) {
            return centerCls;
        }

        // Tie on vote count: use the accumulated probability of the tied classes.
        float bestSum = -1.0f;
        for (int k = 0; k < DIGIT_RETRY_CLASSES; ++k) {
            if ((counts[k] == bestCount) && (sums[k] > bestSum + DIGIT_RETRY_PROB_EPS)) {
                bestSum = sums[k];
            }
        }

        // Still tied: prefer the center class, otherwise the lowest class index.
        if (centerValid && (counts[centerCls] == bestCount) && (fabsf(sums[centerCls] - bestSum) <= DIGIT_RETRY_PROB_EPS)) {
            return centerCls;
        }
        for (int k = 0; k < DIGIT_RETRY_CLASSES; ++k) {
            if ((counts[k] == bestCount) && (fabsf(sums[k] - bestSum) <= DIGIT_RETRY_PROB_EPS)) {
                return k;
            }
        }
        return centerCls;
    }

    // Default: sumprob. Accumulate all class probabilities and take the argmax.
    int bestCls = -1;
    float bestSum = -1.0f;
    for (int k = 0; k < DIGIT_RETRY_CLASSES; ++k) {
        if (sums[k] > bestSum + DIGIT_RETRY_PROB_EPS) {
            bestSum = sums[k];
            bestCls = k;
        }
    }
    if (bestCls < 0) {
        return centerCls;
    }
    // Tie on the accumulated probability: keep the center result.
    if (centerValid && (fabsf(sums[centerCls] - bestSum) <= DIGIT_RETRY_PROB_EPS)) {
        return centerCls;
    }
    return bestCls;
}

#endif // DIGITRETRY_H
