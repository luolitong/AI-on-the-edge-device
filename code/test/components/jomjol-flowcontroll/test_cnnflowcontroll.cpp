#include <unity.h>
#include <ClassFlowCNNGeneral.h>
#include <DigitRetry.h>
#include <vector>

class UnderTestCNN : public ClassFlowCNNGeneral {
    public:
    using ClassFlowCNNGeneral::PointerEvalAnalogNew;
    using ClassFlowCNNGeneral::PointerEvalHybridNew;
    using ClassFlowCNNGeneral::ClassFlowCNNGeneral;
    
};


/**
 * @brief test if all combinations of digit 
 * evaluation are running correctly
 */
void test_ZeigerEval() 
{
    UnderTestCNN undertest = UnderTestCNN(nullptr, Digit100);

    // the 5.2 is already above 5.0 and the previous digit too (3)
    printf("Test 5.2, 3\n");
    int result = undertest.PointerEvalAnalogNew(5.2, 3);
    TEST_ASSERT_EQUAL(5, result);

    // the 5.2 is already above 5.0 and the previous digit not (9)
    // so the current digit shoult be reduced (4.9)
    printf("Test 5.2, 9\n");
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalAnalogNew(5.2, 9));

    printf("Test 4.4, 9\n");
    // the 4.4 (Digit100) is not above 5  and the previous digit (analog) too (9.3)
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalAnalogNew(4.4, 9));

    printf("Test 4.5, 0\n");
    // the 4.5 (Digit100) is not above 5  and the previous digit (analog) too (9.6)
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalAnalogNew(4.5, 0));    

}

/**
 * @brief test if all combinations of digit 
 * evaluation are running correctly
 * 
 * Desciption on call undertest.PointerEvalHybridNew(float number, float number_of_predecessors, int eval_predecessors, bool Analog_Predecessors, float digitAnalogTransitionStart)
 * @param number: is the current ROI as float value from recognition
 * @param number_of_predecessors: is the last (lower) ROI as float from recognition
 * @param eval_predecessors: is the evaluated number. Sometimes a much lower value can change higer values
 *                          example: 9.8, 9.9, 0.1
 *                          0.1 => 0 (eval_predecessors)
 *                          The 0 makes a 9.9 to 0 (eval_predecessors)
 *                          The 0 makes a 9.8 to 0 
 * @param Analog_Predecessors false/true if the last ROI is an analog or digit ROI (default=false)
 *                              runs in special handling because analog is much less precise
 * @param digitAnalogTransitionStart start of the transitionlogic begins on number_of_predecessor (default=9.2)
 *
 * 
 * 
 * 
 */
void test_ZeigerEvalHybrid() {
    UnderTestCNN undertest = UnderTestCNN(nullptr, Digit100);

    // the 5.2 and no previous should round down
    printf("PointerEvalHybridNew(5.2, 0, -1)\n");
    TEST_ASSERT_EQUAL(5, undertest.PointerEvalHybridNew(5.2, 0, -1));

    // the 5.3 and no previous should trunc to 5
    printf("PointerEvalHybridNew(5.3, 0, -1)\n");
    TEST_ASSERT_EQUAL(5, undertest.PointerEvalHybridNew(5.3, 0, -1));

    printf("PointerEvalHybridNew(5.7, 0, -1)\n");
    // the 5.7 and no previous should trunc to 5
    TEST_ASSERT_EQUAL(5, undertest.PointerEvalHybridNew(5.7, 0, -1, false, 9.2));

    // the 5.8 and no previous should round up to 6
    printf("PointerEvalHybridNew(5.8, 0, -1)\n");
    TEST_ASSERT_EQUAL(6, undertest.PointerEvalHybridNew(5.8, 8.0, 8, false, 8.0));

    // the 5.7 with previous and the previous between 0.3-0.5 should round up to 6
    TEST_ASSERT_EQUAL(6, undertest.PointerEvalHybridNew(5.7, 0.4, 1));

    // the 5.3 with previous and the previous between 0.3-0.7 should round down to 5
    TEST_ASSERT_EQUAL(5, undertest.PointerEvalHybridNew(5.3, 0.7, 1));

    // the 5.3 with previous and the previous <=0.5 should trunc to 5
    TEST_ASSERT_EQUAL(5, undertest.PointerEvalHybridNew(5.3, 0.1, 1));

    // the 5.2 with previous and the previous >=9.8 should reduce to 4
    // the digit is already over transistion, but a analog pointer runs behind
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalHybridNew(5.2, 9.8, 9, false, 9.0));

    // the 5.7 with previous and the previous >=9.5 should trunc to 5
    TEST_ASSERT_EQUAL(5, undertest.PointerEvalHybridNew(5.7, 9.6, 9));

    // the 4.5 (Digit100) is not above 5  and the previous digit (analog) not over Zero (9.6)
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalHybridNew(4.5, 9.6, 0));    

    // the 4.5 (Digit100) is not above 5  and the previous digit (analog) not over Zero (9.6)
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalHybridNew(4.5, 9.6, 9));    
    // the 4.5 (Digit100) is not above 5  and the previous digit (analog) not over Zero (9.5)
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalHybridNew(4.5, 9.5, 9));    

    // 59.96889 - Pre: 58.94888
    // 8.6 : 9.8 : 6.7
    // the 4.4 (Digit100) is not above 5  and the previous digit (analog) not over Zero (9.5)
    TEST_ASSERT_EQUAL(8, undertest.PointerEvalHybridNew(8.6, 9.8, 9));    

    // pre = 9.9 (0.0 raw)
    // zahl = 1.8
    TEST_ASSERT_EQUAL(2, undertest.PointerEvalHybridNew(1.8, 9.0, 9));    
 
    // if a digit have an early transition and the pointer is < 9.0 
    // prev (pointer) = 6.2, but on digit readout = 6.0 (prev is int parameter)
    // zahl = 4.6
    TEST_ASSERT_EQUAL(4, undertest.PointerEvalHybridNew(4.6, 6.0, 6));    
 
    
    // issue #879 vorgaenger is -1, zahl = 6.7
    //TEST_ASSERT_EQUAL(7, undertest.ZeigerEvalHybrid(6.7, -1.0, -1));    


}

/**
 * @brief helpers for the digit retry vote aggregation tests
 */
static DigitRetryVote makeDigitRetryVote(int cls, float prob)
{
    DigitRetryVote v;
    v.cls = cls;
    v.prob = prob;
    for (int i = 0; i < DIGIT_RETRY_CLASSES; ++i) {
        v.probs[i] = 0.0f;
    }
    if ((cls >= 0) && (cls < DIGIT_RETRY_CLASSES)) {
        v.probs[cls] = prob;
    }
    return v;
}

/**
 * @brief trigger decision of the digit low-confidence retry (shouldRetryDigit)
 */
void test_DigitRetryTrigger()
{
    // mode off never retries, not even with zero confidence
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryOff, 0.0f, 0.8f));
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryOff, 1.0f, 0.8f));
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryOff, 0.2f, 0.0f));

    // failfast: strictly below the threshold triggers
    TEST_ASSERT_TRUE(shouldRetryDigit(DigitRetryFailfast, 0.79f, 0.8f));
    TEST_ASSERT_TRUE(shouldRetryDigit(DigitRetryFailfast, 0.41f, 0.8f));
    TEST_ASSERT_TRUE(shouldRetryDigit(DigitRetryFailfast, 0.0f, 0.8f));
    // boundary: p == threshold does not trigger
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryFailfast, 0.8f, 0.8f));
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryFailfast, 0.0f, 0.0f));
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryFailfast, 1.0f, 1.0f));
    // high confidence never triggers
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryFailfast, 0.81f, 0.8f));
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryFailfast, 0.99f, 0.8f));

    // confident 'N' (class 10) is not retried either, only the probability matters
    TEST_ASSERT_FALSE(shouldRetryDigit(DigitRetryFailfast, 1.0f, 0.8f));
    TEST_ASSERT_TRUE(shouldRetryDigit(DigitRetryFailfast, 0.30f, 0.8f));

    // always retries every digit ROI (experimental mode)
    TEST_ASSERT_TRUE(shouldRetryDigit(DigitRetryAlways, 0.0f, 0.8f));
    TEST_ASSERT_TRUE(shouldRetryDigit(DigitRetryAlways, 0.8f, 0.8f));
    TEST_ASSERT_TRUE(shouldRetryDigit(DigitRetryAlways, 1.0f, 0.8f));

    // offset count: radius 1 -> 8, radius 2 -> 24, radius 0 -> 0
    TEST_ASSERT_EQUAL(0, digitRetryOffsetCount(0));
    TEST_ASSERT_EQUAL(8, digitRetryOffsetCount(1));
    TEST_ASSERT_EQUAL(24, digitRetryOffsetCount(2));
}

/**
 * @brief aggregation of the digit retry votes (aggregateDigitVotes)
 */
void test_DigitVoteAggregate()
{
    // --- sumprob: real frame dig6 sample (center 0/8 tie 0.41, 3x3 favours 8) ---
    {
        std::vector<DigitRetryVote> votes;
        DigitRetryVote c = makeDigitRetryVote(0, 0.41f);
        c.probs[8] = 0.41f;
        c.probs[1] = 0.18f;
        votes.push_back(c);                             // center: 0(0.41)
        votes.push_back(makeDigitRetryVote(8, 0.96f));
        votes.push_back(makeDigitRetryVote(8, 0.91f));
        votes.push_back(makeDigitRetryVote(4, 0.45f));
        votes.push_back(makeDigitRetryVote(8, 0.80f));
        votes.push_back(makeDigitRetryVote(1, 0.51f));
        votes.push_back(makeDigitRetryVote(8, 0.80f));
        votes.push_back(makeDigitRetryVote(1, 0.58f));
        TEST_ASSERT_EQUAL(8, aggregateDigitVotes(votes, DigitRetryAggSumProb));
        TEST_ASSERT_EQUAL(8, aggregateDigitVotes(votes, DigitRetryAggMajority));
        TEST_ASSERT_EQUAL(8, aggregateDigitVotes(votes, DigitRetryAggMaxProb));
    }

    // --- sumprob: majority votes A, but B has the higher accumulated probability ---
    {
        std::vector<DigitRetryVote> votes;
        for (int i = 0; i < 3; ++i) {
            DigitRetryVote v = makeDigitRetryVote(0, 0.5f);
            v.probs[1] = 0.5f;
            votes.push_back(v);
        }
        DigitRetryVote b = makeDigitRetryVote(1, 0.99f);
        b.probs[0] = 0.01f;
        votes.push_back(b);
        // sums: cls0 = 1.5, cls1 = 1.5 + 0.99 = 2.49 -> sumprob picks 1, majority keeps 0
        TEST_ASSERT_EQUAL(1, aggregateDigitVotes(votes, DigitRetryAggSumProb));
        TEST_ASSERT_EQUAL(0, aggregateDigitVotes(votes, DigitRetryAggMajority));
        TEST_ASSERT_EQUAL(1, aggregateDigitVotes(votes, DigitRetryAggMaxProb));
    }

    // --- sumprob tie: center class wins ---
    {
        std::vector<DigitRetryVote> votes;
        DigitRetryVote c = makeDigitRetryVote(3, 0.5f);
        c.probs[5] = 0.5f;
        votes.push_back(c);                             // center 3 (0.5), 5 (0.5)
        DigitRetryVote o = makeDigitRetryVote(5, 0.5f);
        o.probs[3] = 0.5f;
        votes.push_back(o);                             // offset 5 (0.5), 3 (0.5)
        // sums: 3 = 1.0, 5 = 1.0 -> tie -> center result 3
        TEST_ASSERT_EQUAL(3, aggregateDigitVotes(votes, DigitRetryAggSumProb));
    }

    // --- sumprob tie between two non-center classes: lowest class index wins (deterministic) ---
    {
        std::vector<DigitRetryVote> votes;
        DigitRetryVote c = makeDigitRetryVote(3, 0.2f);
        c.probs[5] = 0.4f;
        c.probs[6] = 0.4f;
        votes.push_back(c);
        DigitRetryVote o = makeDigitRetryVote(6, 0.4f);
        o.probs[5] = 0.4f;
        o.probs[3] = 0.2f;
        votes.push_back(o);
        // sums: 5 = 0.8, 6 = 0.8, 3 = 0.4 -> tie 5/6 -> 5
        TEST_ASSERT_EQUAL(5, aggregateDigitVotes(votes, DigitRetryAggSumProb));
    }

    // --- majority tie on count: higher accumulated probability wins (center is not part of the tie) ---
    {
        std::vector<DigitRetryVote> votes;
        votes.push_back(makeDigitRetryVote(1, 0.55f));   // center
        for (int i = 0; i < 3; ++i) {
            DigitRetryVote v = makeDigitRetryVote(8, 0.80f);
            v.probs[0] = 0.20f;
            votes.push_back(v);
        }
        for (int i = 0; i < 3; ++i) {
            DigitRetryVote v = makeDigitRetryVote(0, 0.70f);
            v.probs[8] = 0.30f;
            votes.push_back(v);
        }
        // counts: 8 = 3, 0 = 3, 1 = 1; sums: 8 = 2.4 + 0.9 = 3.3, 0 = 0.6 + 2.1 = 2.7 -> 8
        TEST_ASSERT_EQUAL(8, aggregateDigitVotes(votes, DigitRetryAggMajority));
    }

    // --- majority tie on count and probability: center class wins ---
    {
        std::vector<DigitRetryVote> votes;
        votes.push_back(makeDigitRetryVote(0, 0.6f));
        votes.push_back(makeDigitRetryVote(0, 0.6f));
        votes.push_back(makeDigitRetryVote(8, 0.6f));
        votes.push_back(makeDigitRetryVote(8, 0.6f));
        // counts 0 = 2, 8 = 2; sums 0 = 1.2, 8 = 1.2 -> tie -> center 0
        TEST_ASSERT_EQUAL(0, aggregateDigitVotes(votes, DigitRetryAggMajority));
    }

    // --- majority tie on count and probability without center in the tie: lowest class index ---
    {
        std::vector<DigitRetryVote> votes;
        votes.push_back(makeDigitRetryVote(1, 0.6f));   // center, only 1 vote
        votes.push_back(makeDigitRetryVote(8, 0.6f));
        votes.push_back(makeDigitRetryVote(8, 0.6f));
        votes.push_back(makeDigitRetryVote(5, 0.6f));
        votes.push_back(makeDigitRetryVote(5, 0.6f));
        // counts 8 = 2, 5 = 2, 1 = 1; sums 8 = 1.2, 5 = 1.2 -> tie -> lowest index 5
        TEST_ASSERT_EQUAL(5, aggregateDigitVotes(votes, DigitRetryAggMajority));
    }

    // --- all 'N' (class 10) stays 'N' for every rule ---
    {
        std::vector<DigitRetryVote> votes;
        for (int i = 0; i < 9; ++i) {
            votes.push_back(makeDigitRetryVote(10, 1.0f));
        }
        TEST_ASSERT_EQUAL(10, aggregateDigitVotes(votes, DigitRetryAggSumProb));
        TEST_ASSERT_EQUAL(10, aggregateDigitVotes(votes, DigitRetryAggMajority));
        TEST_ASSERT_EQUAL(10, aggregateDigitVotes(votes, DigitRetryAggMaxProb));
    }

    // --- a numeric center must not be erased by neighbour crops voting N ---
    {
        std::vector<DigitRetryVote> votes;
        votes.push_back(makeDigitRetryVote(4, 0.50f));
        for (int i = 0; i < 6; ++i) {
            votes.push_back(makeDigitRetryVote(10, 0.95f));
        }
        votes.push_back(makeDigitRetryVote(4, 0.92f));
        votes.push_back(makeDigitRetryVote(4, 0.98f));
        int finalCls = aggregateDigitVotes(votes, DigitRetryAggSumProb);
        TEST_ASSERT_EQUAL(10, finalCls);
        TEST_ASSERT_EQUAL(4, preserveCenterDigitFromN(4, finalCls, true));
        TEST_ASSERT_EQUAL(10, preserveCenterDigitFromN(4, finalCls, false));
    }

    // --- maxprob: highest single probability wins, even if it is a confident wrong class ---
    {
        std::vector<DigitRetryVote> votes;
        votes.push_back(makeDigitRetryVote(9, 0.96f));
        votes.push_back(makeDigitRetryVote(9, 0.90f));
        votes.push_back(makeDigitRetryVote(4, 0.98f));  // documented risk: maxprob picks the 4(0.98)
        TEST_ASSERT_EQUAL(4, aggregateDigitVotes(votes, DigitRetryAggMaxProb));
        TEST_ASSERT_EQUAL(9, aggregateDigitVotes(votes, DigitRetryAggSumProb));
        TEST_ASSERT_EQUAL(9, aggregateDigitVotes(votes, DigitRetryAggMajority));
    }

    // --- maxprob tie: center wins ---
    {
        std::vector<DigitRetryVote> votes;
        votes.push_back(makeDigitRetryVote(8, 0.80f));
        votes.push_back(makeDigitRetryVote(0, 0.80f));
        votes.push_back(makeDigitRetryVote(8, 0.80f));
        TEST_ASSERT_EQUAL(8, aggregateDigitVotes(votes, DigitRetryAggMaxProb));
    }

    // --- maxprob: offset with higher confidence overrides a low-confidence center ---
    {
        std::vector<DigitRetryVote> votes;
        DigitRetryVote c = makeDigitRetryVote(0, 0.41f);
        c.probs[8] = 0.41f;
        votes.push_back(c);
        votes.push_back(makeDigitRetryVote(8, 0.90f));
        TEST_ASSERT_EQUAL(8, aggregateDigitVotes(votes, DigitRetryAggMaxProb));
    }

    // --- invalid votes are ignored, center-only returns the center class ---
    {
        std::vector<DigitRetryVote> votes;
        votes.push_back(makeDigitRetryVote(7, 0.40f));
        TEST_ASSERT_EQUAL(7, aggregateDigitVotes(votes, DigitRetryAggSumProb));
        TEST_ASSERT_EQUAL(7, aggregateDigitVotes(votes, DigitRetryAggMajority));
        TEST_ASSERT_EQUAL(7, aggregateDigitVotes(votes, DigitRetryAggMaxProb));

        votes.push_back(makeDigitRetryVote(-1000, 0.0f));  // failed inference marker
        TEST_ASSERT_EQUAL(7, aggregateDigitVotes(votes, DigitRetryAggSumProb));
        TEST_ASSERT_EQUAL(7, aggregateDigitVotes(votes, DigitRetryAggMajority));
        TEST_ASSERT_EQUAL(7, aggregateDigitVotes(votes, DigitRetryAggMaxProb));

        std::vector<DigitRetryVote> empty;
        TEST_ASSERT_EQUAL(-1, aggregateDigitVotes(empty, DigitRetryAggSumProb));
    }
}


