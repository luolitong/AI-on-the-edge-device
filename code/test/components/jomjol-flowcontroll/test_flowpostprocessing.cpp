#include "test_flow_postrocess_helper.h"
#include <cstring>




/**
 * ACHTUNG! Die Test laufen aktuell nur mit ausgeschaltetem Debug in ClassFlowCNNGeneral 
 * 
 *
 * @brief Testet die doFlow-Methode von ClassFlowPostprocessing
 * digits[] - enthält die liste der vom Model zurückgegebenen Ergebnisse (class100/cont) in der Reihenfolge von links nach rechts
 * analog[] - enthält die Liste der Zeiger vom Model, wie bei den digits
 * expected - enthält das erwartete Ergebnis, wobei der Dezimalpunkt genau zwischen digits und analog ist.
 * 
 */
void test_doFlowPP() {
        
        /*
         * 
         * digit1 = 1.2
         * digit2 = 6.7
         * analog1 = 9.5
         * analog2 = 8.4
         * 
         * Das Ergebnis sollte "16.984" sein. Bzw. 16.98 ohne Extended true
         */
        std::vector<float> digits = { 1.2, 6.7};
        std::vector<float> analogs = { 9.5, 8.4};
        const char* expected = "16.98";
        //const char* expected_extended = "16.984";
        std::string result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        /*
         * https://github.com/jomjol/AI-on-the-edge-device/issues/921#issue-1344032217
         * 
         * Das Ergebnis sollte "376529.6" sein. 
         */
        digits = { 3.0, 7.0, 6.0, 5.0, 2.5, 9.6};
        analogs = { 6.4};
        expected = "376529.6";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        /*
         * https://github.com/jomjol/AI-on-the-edge-device/issues/921#issuecomment-1220365920
         * 
         * Das Ergebnis sollte "167734.6" sein. Bzw. 16.98 ohne Extended true
         */
        digits = { 1.1, 6.0, 7.0, 7.0, 3.0, 4.6};
        analogs = { 6.2};
        expected = "167734.6";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        /*
         * https://github.com/jomjol/AI-on-the-edge-device/issues/919
         * 
         * Das Ergebnis sollte "58.96889" sein. Bzw. 16.98 ohne Extended true
         */
        digits = { 5.0, 8.6};
        analogs = { 9.8, 6.7, 8.9, 8.6, 9.8};
        expected = "58.96889";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());
  
        /*
         * https://github.com/jomjol/AI-on-the-edge-device/issues/921#issuecomment-1222672175
         * 
         * Das Ergebnis sollte "376529.6" sein. Bzw. 16.98 ohne Extended true
         */
        digits = { 2.9, 7.0, 6.8, 9.9, 8.0, 3.9};
        analogs = { 9.7};
        expected = "377083.9";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());


        digits = { 1.1, 9.0, 4.0};
        analogs = { 6.1, 2.6, 6.25, 9.7};
        expected = "194.6259";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        digits = { 1.1, 9.0, 4.0};
        analogs = { 8.1, 2.6, 6.25, 9.7};
        expected = "194.8259";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        digits = { 1.1, 9.0, 4.0};
        analogs = { 9.1, 2.6, 6.25, 9.7};
        expected = "194.9259";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // https://github.com/jomjol/AI-on-the-edge-device/discussions/950
        digits = { 1.0, 9.0, 9.0};
        analogs = { 7.1, 4.8, 8.3};
        expected = "199.748";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // https://github.com/jomjol/AI-on-the-edge-device/issues/948
        digits = { 1.0, 9.0, 9.0};
        analogs = { 7.1, 4.8, 8.3};
        expected = "199.748";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());
       
}

void test_doFlowPP1() {
        // https://github.com/jomjol/AI-on-the-edge-device/issues/942#issuecomment-1226966346
        std::vector<float> digits = { 0.0, 2.9, 3.0, 2.9, 3.5, 9.5};
        std::vector<float>  analogs = {        };
        const char* expected = "33339";
        std::string result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // https://github.com/jomjol/AI-on-the-edge-device/issues/942#issuecomment-1226966346
        digits = { 9.9, 2.8, 2.9, 2.9, 3.7, 9.7};
        analogs = {        };
        expected = "33339";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // https://github.com/jomjol/AI-on-the-edge-device/issues/942
        digits = { 0.0, 9.9, 6.8, 9.9, 3.7, 0.8, 6.9, 8.7};
        analogs = {        };
        expected = "704178";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // https://github.com/jomjol/AI-on-the-edge-device/issues/942#issuecomment-1228343319
        digits = { 9.9, 6.8, 1.1, 4.7, 2.7, 6.0, 9.0, 2.8};  // changed 3.7 --> 2.7 (see picture in issue)
        analogs = {        };
        expected = "7153692";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());


        // Analoger Übergang Zähler Jomjolcom/jomjol/AI-on-the-edge-device/issues/942#issuecomment-1228343319
        digits = { 1.0, 9.0, 4.3};  // changed 3.7 --> 2.7 (see picture in issue)
        analogs = { 8.9, 0.7, 8.9, 9.4 };
        expected = "194.9089";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // Fehler bei V11.2.0
        // https://github.com/jomjol/AI-on-the-edge-device/issues/921#issuecomment-1229552041
        digits = { 2.9, 7.0, 7.0, 9.1, 8.1, 8.5};  // 376.9884(1) als falsches Ergebnis
        analogs = { 4.1 };
        expected = "377988.4";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // Fehler bei V11.2.0
        // https://github.com/jomjol/AI-on-the-edge-device/issues/921#issuecomment-1233149877
        digits = { 0.0, 0.0, 7.0, 8.9};  // 79.9999(6) als falsches Ergebnis
        analogs = { 0.1, 0.1, 0.1, 9.6};
        expected = "78.9999";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // Fehler bei V11.2.0 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/921#issuecomment-1236119370
        digits = { 3.1, 9.1, 5.7};  // 9.1 führt zu falscher Erkennung eines unvollständigen Übergangs
        analogs = { 8.8, 6.1, 3.0, 2.0};
        expected = "395.8632";
        result = process_doFlow(analogs, digits);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());
}

void test_doFlowPP2() {
        // Fehler bei V11.2.0 
        // https://github.com/jomjol/AI-on-the-edge-device/discussions/950#discussion-4338615
        std::vector<float> digits = { 1.0, 9.0, 9.0};  // Übergang wurde um 1 erhöht (200, statt 199)
        std::vector<float> analogs = { 7.1, 4.8, 8.3};
        const char* expected = "199.748";
        std::string result = process_doFlow(analogs, digits, Digit);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // Fehler bei Rolling (2002-09-09)
        // https://github.com/jomjol/AI-on-the-edge-device/issues/921#issuecomment-1242730397
        digits = { 3.0, 2.0, 2.0, 8.0, 9.0, 4.0, 1.7, 9.8};  // falscher Wert 32290.420
        analogs = { };
        expected = "32289.419";
        const char* expected_extended= "32289.4198";
        // FALSCH! wegen ungenügender Präzision von NUMBERS->Value
        // expected_extended= "32289.4198";

        // extendResolution=false, checkConsistency=false
        result = process_doFlow(analogs, digits, Digit100, false, false, -3);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        // checkConsistency=true und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        // Fehler Rolling (2022-09-10)
        // not documented as issue
        digits = { 0.0, 0.0, 7.9, 3.8};  // 84.99401 als falsches Ergebnis
        analogs = { 0.0, 9.4, 4.1, 0.1};
        expected = "83.9940";
        expected_extended= "83.99401";

        // checkConsistency=false
        result = process_doFlow(analogs, digits, Digit100, false);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());


        // checkConsistency=true
        result = process_doFlow(analogs, digits, Digit100, true);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        // checkConsistency=true und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        // Fehler Rolling (2022-09-10)
        // https://github.com/jomjol/AI-on-the-edge-device/issues/994#issue-1368570945
        digits = { 0.0, 0.0, 1.0, 2.0, 2.8, 1.9, 2.8, 5.6};  // 123245.6 als falsches Ergebnis
        analogs = { };
        expected = "123235";
        expected_extended= "123235.6";
        
        // checkConsistency=true
        result = process_doFlow(analogs, digits, Digit100, false, false);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());


        // checkConsistency=true
        result = process_doFlow(analogs, digits, Digit100, true, false);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

       // Fehler bei V11.2.0 
        // https://github.com/jomjol/AI-on-the-edge-device/discussions/950#discussioncomment-3661982
        digits = { 3.0, 2.0, 4.1, 9.0, 4.0, 6.3, 9.2};  // 3249.459 als falsches Ergebnis
        analogs = { };
        expected = "3249.469";
        expected_extended= "3249.4692";

        // checkConsistency=true
        result = process_doFlow(analogs, digits, Digit100, false, false, -3);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

       // Fehler bei V11.2.0 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1020#issue-1375648891
        digits = { 0.0, 2.0, 6.1, 9.2};  // 259.9227 als falsches Ergebnis
        analogs = { 9.0, 2.5, 2.9, 7.2};
        expected = "269.9227";
        expected_extended= "269.92272";
        
        // extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, false);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

       // Fehler bei V11.3.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1028#issuecomment-1250239481
        digits = { 1.1, 6.0, 9.1, 3.0, 5.3, 9.4};  // 169.3493 als falsches Ergebnis
        analogs = { 3.5};
        expected = "169.3593";
        expected_extended= "169.35935";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, -3);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

       // Fehler bei V12.0.1 
        // Lokal
        digits = { 9.8, 9.8, 1.9, 0.9, 0.9, 9.9, 2.9, 4.8};  // 211.0345 als falsches Ergebnis
        analogs = { 5.5};
        expected = "211.0355";
        expected_extended= "211.03555";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, -3);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

       // Fehler bei V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1277425333
        digits = { 2.2, 4.5, 5.9};  // 245.938 als falsches Ergebnis
        analogs = { 9.4, 3.8, 8.6};
        expected = "245.938";
        expected_extended= "245.9386";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

      // Fehler bei V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1277425333
        digits = { 2.2, 4.5, 5.9};  // 245.938 kein Fehler. Aber Grenzfall, deshalb mit als Test aufgenommen.
        analogs = { 9.4, 3.8, 8.6};
        expected = "245.938";
        expected_extended= "245.9386";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());
}

void test_doFlowPP3() {
        // Fehler bei V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1265523710
        std::vector<float> digits = { 2.0, 4.0, 6.8};  // 246.2045 als falsches Ergebnis
        std::vector<float> analogs = { 2.2, 0.1, 4.5};
        const char* expected = "247.204";
        const char* expected_extended= "247.2045";
        
        // extendResolution=false
        std::string result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        
        // Fehler bei V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issue-1391153343
        digits = { 1.0, 4.0, 2.0};  // 141.9269 als falsches Ergebnis
        analogs = { 9.2, 2.5, 6.8, 9.0};
        expected = "142.9269";
        expected_extended= "142.92690";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());


       // Fehler bei V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1262626388
        digits = { 1.2, 6.8, 0.0, 0.0, 5.0, 2.8};  //170.05387 als falsches Ergebnis
        // letztes digit läuft mit analog zeiger mit. Hier nur lösbar mit setAnalogdigitTransistionStart=7.7
        analogs = { 8.7};
        expected = "170.0528";
        expected_extended= "170.05287";
        
        // extendResolution=false
        UnderTestPost* undertestPost = init_do_flow(analogs, digits, Digit100, false, false, -3);
        setAnalogdigitTransistionStart(undertestPost, 7.7);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());
        delete undertestPost;

        // checkConsistency=false und extendResolution=true
        undertestPost = init_do_flow(analogs, digits, Digit100, false, true, -3);
        setAnalogdigitTransistionStart(undertestPost, 7.7);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());
        delete undertestPost;

        // Fehler bei rolling post V12.0.1 
        // lokal watermeter1
        digits = { 0.0, 0.0, 9.0, 1.0};  //90.88174 als falsches Ergebnis
        analogs = {9.0,  8.0, 1.8, 7.4};
        expected = "91.8817";
        expected_extended= "91.88174";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());


        // Fehler bei rolling post V12.0.1 
        // lokal watermeter1
        digits = { 0.0, 0.0, 9.0, 1.9};  //91.38403 als falsches Ergebnis
        analogs = {3.6,  8.2, 3.2, 2.0};
        expected = "92.3832";
        expected_extended= "92.38320";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        // Fehler  V11.3.0 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1143#issue-1400807695
        digits = { 7.0, 4.0, 7.0, 2.0, 7.0, 5.4, 9.4};  // 7472.749 als falsches Ergebnis
        analogs = {};
        expected = "7472.759";
        expected_extended= "7472.7594";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, -3);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        // Fehler  V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1143#issuecomment-1274434805
        digits = { 4.9, 6.9, 6.8};  // 576.8649 als falsches Ergebnis
        analogs = {8.6, 6.2, 5.0, 9.0};
        expected = "577.8649";
        expected_extended= "577.86490";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());


        // Fehler  V12.0.1 "TODO 00211.03480 vs 00211.03580"
        // Lokal "Hängendes Digit"
        digits = { 2.0, 1.0, 1.0, 0.0, 3.0, 4.8};  // 00211.03480 als falsches Ergebnis
        analogs = {8.0};
        expected = "211.0358";
        expected_extended= "211.03580";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, -3);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

       // Fehler  V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1143#issuecomment-1281231468
        digits = {  1.0, 1.9, 6.0};  // 125.923 als falsches Ergebnis
        analogs = {9.3, 2.3, 3.1};
        expected = "126.923";
        expected_extended= "126.9231";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, 0);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

       // Fehler  V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1282168030
        digits = {  3.0, 8.1, 5.9, 0.0, 5.0, 6.7};  // 386.05672 als richtiges Ergebnis. Letztes digit schein mit dem Analogzeiger mitzulaufen
        analogs = {7.2};
        expected = "386.0567";
        expected_extended= "386.05672";
        
        // extendResolution=false
        result = process_doFlow(analogs, digits, Digit100, false, false, -3);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true, -3);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

        // Fehler  V12.0.1 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1282168030
        digits = {  1.2, 7.0, 1.2, 2.0, 4.0, 1.8};  // 171.24278 als falsches Ergebnis. 
        // Test ist nur erfolgreich mit Veränderung des AnalogdigitTransistionStart
        analogs = {7.8};
        expected = "171.2417";
        expected_extended= "171.24178";
        
        // extendResolution=false
        undertestPost = init_do_flow(analogs, digits, Digit100, false, false, -3);
        setAnalogdigitTransistionStart(undertestPost, 7.7);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());
        delete undertestPost;

        // checkConsistency=false und extendResolution=true
        undertestPost = init_do_flow(analogs, digits, Digit100, false, true, -3);
        setAnalogdigitTransistionStart(undertestPost, 7.7);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());
        delete undertestPost;
}

/**
 * @brief Whole readout with ContinuousLastDigit = true
 */
void test_doFlowPP_ContinuousLastDigit() {
        // Last drum geared continuously to ana1 (water meter, dig-cont / ana-cont).
        // Default result 998.9683 (Rate too high), true value 997.9683
        std::vector<float> digits = { 0.0, 0.1, 9.1, 9.0, 8.0};
        std::vector<float> analogs = { 9.88, 6.6, 8.3, 3.6};

        std::string result = process_doFlow(analogs, digits, Digit100, false, false, 0);
        TEST_ASSERT_EQUAL_STRING("998.9683", result.c_str());

        UnderTestPost* undertestPost = init_do_flow(analogs, digits, Digit100, false, false, 0);
        setContinuousLastDigit(undertestPost, true);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING("997.9683", result.c_str());
        delete undertestPost;

        // ana1 reads 9.8 just after passing 0; ana2 shows it has passed (true value 999.0000)
        digits = { 0.0, 9.0, 9.0, 9.0};
        analogs = { 9.8, 0.1, 0.1, 0.2};
        undertestPost = init_do_flow(analogs, digits, Digit100, false, false, 0);
        setContinuousLastDigit(undertestPost, true);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING("999.0000", result.c_str());
        delete undertestPost;

        // ana1 reads 0.0 just before passing 0; ana2 shows it has not (true value 998.9801)
        digits = { 0.0, 0.1, 9.1, 9.0, 8.98};
        analogs = { 0.0, 8.01, 0.1, 1.0};
        undertestPost = init_do_flow(analogs, digits, Digit100, false, false, 0);
        setContinuousLastDigit(undertestPost, true);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING("998.9801", result.c_str());
        delete undertestPost;

        // The two "last digit runs with the analog pointer" cases of test_doFlowPP3,
        // solved there with AnalogToDigitTransitionStart = 7.7, give the same
        // results with the default transition start and ContinuousLastDigit.
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1262626388
        digits = { 1.2, 6.8, 0.0, 0.0, 5.0, 2.8};
        analogs = { 8.7};
        undertestPost = init_do_flow(analogs, digits, Digit100, false, false, -3);
        setContinuousLastDigit(undertestPost, true);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING("170.0528", result.c_str());
        delete undertestPost;

        // https://github.com/jomjol/AI-on-the-edge-device/issues/1110#issuecomment-1282168030
        digits = { 1.2, 7.0, 1.2, 2.0, 4.0, 1.8};
        analogs = { 7.8};
        undertestPost = init_do_flow(analogs, digits, Digit100, false, false, -3);
        setContinuousLastDigit(undertestPost, true);
        result = process_doFlow(undertestPost);
        TEST_ASSERT_EQUAL_STRING("171.2417", result.c_str());
        delete undertestPost;
}

void test_doFlowPP4() {

        // Fehler  V13.0.4 
        // https://github.com/jomjol/AI-on-the-edge-device/issues/1503#issuecomment-1343335855
         std::vector<float> digits = {  0.0, 0.0, 6.9, 1.0, 6.6};  // 716.0199 als falsches Ergebnis. 
        // Test ist nur erfolgreich mit Veränderung des AnalogdigitTransistionStart
         std::vector<float> analogs = {9.9, 1.8, 6.6, 5.8};
        const char* expected = "717.0165";
        const char* expected_extended= "717.01658";
        
        // extendResolution=false
        std::string result = process_doFlow(analogs, digits, Digit100, false, false);
        TEST_ASSERT_EQUAL_STRING(expected, result.c_str());

        // checkConsistency=false und extendResolution=true
        result = process_doFlow(analogs, digits, Digit100, false, true);
        TEST_ASSERT_EQUAL_STRING(expected_extended, result.c_str());

}



/**
 * @brief Auto resync: recover from a stale PreValue ("Rate too high" deadlock)
 *
 * Scenario (2026-12-21): PreValue is stuck at 4065.946, the meter really moved on and
 * every new reading (~4068.x) is rejected as "Rate too high". If several consecutive
 * rejected readings agree with each other, the stable higher reading is adopted.
 */
void test_doFlowPP_AutoResync() {
        auto setDigits = [](UnderTestPost* p, std::vector<int> d) {
            general* gen_digit = p->flowDigit->GetGENERAL("default", true);
            for (size_t i = 0; i < d.size(); i++) {
                gen_digit->ROI[i]->result_klasse = d[i];
                gen_digit->ROI[i]->result_float = (float) d[i];
            }
        };
        auto setup = [](double preValue) {
            UnderTestPost* p = init_do_flow({}, {4, 0, 6, 5, 9, 4, 6}, Digit, false, false, -3);
            setAllowNegatives(p, false);
            setPreValue(p, preValue);
            p->PreValueUse = true;
            NumberPost* number = (*p->GetNumbers())[0];
            number->PreValueOkay = true;
            number->useMaxRateValue = true;
            number->MaxRateValue = 1.0;
            number->MaxRateType = AbsoluteChange;
            return p;
        };

        // --- consistent rejected readings are adopted after AutoResyncCount rounds ---
        UnderTestPost* post = setup(4065.946);
        std::string result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_EQUAL_STRING("Rate too high - Read: 4068.006 - Pre: 4065.946 - Rate: 2.060", post->getReadoutError().c_str());

        setDigits(post, {4, 0, 6, 8, 1, 0, 6});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Rate too high"));

        setDigits(post, {4, 0, 6, 8, 1, 4, 6});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("no error", post->getReadoutError().c_str());
        TEST_ASSERT_EQUAL_STRING("4068.146", result.c_str());
        TEST_ASSERT_EQUAL_STRING("4068.146", post->GetPreValue("").c_str());

        // next normal reading within MaxRateValue is accepted as usual
        setDigits(post, {4, 0, 6, 8, 1, 6, 0});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("no error", post->getReadoutError().c_str());
        TEST_ASSERT_EQUAL_STRING("4068.160", result.c_str());
        delete post;

        // --- a rejecting low reading breaks the streak ---
        post = setup(4065.946);
        setDigits(post, {4, 0, 6, 8, 0, 0, 0});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 8, 1, 0, 0});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 4, 1, 0, 0});   // misread low -> Neg. Rate -> streak reset
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Neg. Rate"));
        setDigits(post, {4, 0, 6, 8, 1, 5, 0});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Rate too high"));
        TEST_ASSERT_EQUAL_STRING("4065.946", post->GetPreValue("").c_str());
        delete post;

        // --- spread larger than AutoResyncTolerance must not be adopted ---
        post = setup(4065.946);
        setDigits(post, {4, 0, 6, 8, 0, 0, 0});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 8, 1, 5, 0});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 8, 3, 1, 0});   // 4068.310 -> range 0.310 > 0.2 -> streak restarts
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Rate too high"));
        TEST_ASSERT_EQUAL_STRING("4065.946", post->GetPreValue("").c_str());
        delete post;

        // --- disabled AutoResync never adopts ---
        post = setup(4065.946);
        (*post->GetNumbers())[0]->AutoResyncEnabled = false;
        setDigits(post, {4, 0, 6, 8, 0, 0, 0});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 8, 1, 0, 6});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 8, 1, 4, 6});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_EQUAL_STRING("4065.946", post->GetPreValue("").c_str());
        delete post;

        // --- jump beyond AutoResyncMaxAhead must not be adopted ---
        post = setup(4050.946);
        setDigits(post, {4, 0, 6, 0, 0, 0, 0});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 0, 0, 1, 0});
        process_doFlow(post);
        setDigits(post, {4, 0, 6, 0, 0, 2, 0});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_EQUAL_STRING("4050.946", post->GetPreValue("").c_str());
        delete post;
}

void test_doFlowPP_AutoResyncDown() {
        auto setDigits = [](UnderTestPost* p, std::vector<int> d) {
            general* gen_digit = p->flowDigit->GetGENERAL("default", true);
            for (size_t i = 0; i < d.size(); i++) {
                gen_digit->ROI[i]->result_klasse = d[i];
                gen_digit->ROI[i]->result_float = (float) d[i];
            }
        };
        auto setup = [](double preValue) {
            UnderTestPost* p = init_do_flow({}, {4, 0, 7, 8, 4, 5, 4}, Digit, false, false, -3);
            setAllowNegatives(p, false);
            setPreValue(p, preValue);
            p->PreValueUse = true;
            NumberPost* number = (*p->GetNumbers())[0];
            number->PreValueOkay = true;
            number->useMaxRateValue = true;
            number->MaxRateValue = 1.0;
            number->MaxRateType = AbsoluteChange;
            return p;
        };

        // --- stable reading a few 0.001 below PreValue is adopted after AutoResyncCount rounds ---
        // raw 4078.44N: the last red wheel sits between two digits and yields 'N'; it is filled from
        // PreValue (last digit 4) -> candidate 4078.444, 0.010 below PreValue 4078.454.
        UnderTestPost* post = setup(4078.454);
        setDigits(post, {4, 0, 7, 8, 4, 4, 10});
        std::string result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Neg. Rate"));
        TEST_ASSERT_EQUAL_STRING("4078.454", post->GetPreValue("").c_str());

        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Neg. Rate"));

        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("no error", post->getReadoutError().c_str());
        TEST_ASSERT_EQUAL_STRING("4078.444", result.c_str());
        TEST_ASSERT_EQUAL_STRING("4078.444", post->GetPreValue("").c_str());

        // next normal reading is accepted as usual
        setDigits(post, {4, 0, 7, 8, 4, 6, 1});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("no error", post->getReadoutError().c_str());
        TEST_ASSERT_EQUAL_STRING("4078.461", result.c_str());
        delete post;

        // --- drop larger than AutoResyncMaxDrop must not be adopted ---
        post = setup(4078.454);
        setDigits(post, {4, 0, 4, 8, 0, 0, 4});   // 4048.004 -> 30.45 below PreValue
        for (int i = 0; i < 4; i++) {
            result = process_doFlow(post);
            TEST_ASSERT_EQUAL_STRING("", result.c_str());
            TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Neg. Rate"));
        }
        TEST_ASSERT_EQUAL_STRING("4078.454", post->GetPreValue("").c_str());
        delete post;

        // --- more than one 'N' must not be adopted ---
        post = setup(4078.454);
        setDigits(post, {4, 0, 7, 8, 10, 1, 10});   // raw 4078.N1N -> 4078.414
        for (int i = 0; i < 4; i++) {
            result = process_doFlow(post);
            TEST_ASSERT_EQUAL_STRING("", result.c_str());
            TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Neg. Rate"));
        }
        TEST_ASSERT_EQUAL_STRING("4078.454", post->GetPreValue("").c_str());
        delete post;

        // --- digits before the last two characters differing from PreValue must not be adopted ---
        post = setup(4078.454);
        setDigits(post, {4, 0, 7, 8, 3, 4, 10});   // raw 4078.34N -> 4078.344
        for (int i = 0; i < 4; i++) {
            result = process_doFlow(post);
            TEST_ASSERT_EQUAL_STRING("", result.c_str());
            TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Neg. Rate"));
        }
        TEST_ASSERT_EQUAL_STRING("4078.454", post->GetPreValue("").c_str());
        delete post;

        // --- spread larger than AutoResyncDownTolerance breaks the streak ---
        post = setup(4078.454);
        setDigits(post, {4, 0, 7, 8, 4, 4, 10});   // 4078.444
        process_doFlow(post);
        setDigits(post, {4, 0, 7, 8, 4, 3, 10});   // 4078.434
        process_doFlow(post);
        setDigits(post, {4, 0, 7, 8, 3, 8, 10});   // 4078.384 -> spread 0.060 > 0.05 -> restart
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Neg. Rate"));
        TEST_ASSERT_EQUAL_STRING("4078.454", post->GetPreValue("").c_str());
        delete post;

        // --- disabled AutoResync never adopts downward ---
        post = setup(4078.454);
        (*post->GetNumbers())[0]->AutoResyncEnabled = false;
        setDigits(post, {4, 0, 7, 8, 4, 4, 10});
        for (int i = 0; i < 4; i++) {
            result = process_doFlow(post);
            TEST_ASSERT_EQUAL_STRING("", result.c_str());
        }
        TEST_ASSERT_EQUAL_STRING("4078.454", post->GetPreValue("").c_str());
        delete post;
}

void test_doFlowPP_NBackfillRollover() {
        auto setDigits = [](UnderTestPost* p, std::vector<int> d) {
            general* gen_digit = p->flowDigit->GetGENERAL("default", true);
            for (size_t i = 0; i < d.size(); i++) {
                gen_digit->ROI[i]->result_klasse = d[i];
                gen_digit->ROI[i]->result_float = (float) d[i];
            }
        };
        auto setup = [](double preValue) {
            UnderTestPost* p = init_do_flow({}, {4, 0, 9, 5, 0, 0, 0}, Digit, false, false, -3);
            setAllowNegatives(p, false);
            setPreValue(p, preValue);
            p->PreValueUse = true;
            NumberPost* number = (*p->GetNumbers())[0];
            number->PreValueOkay = true;
            number->useMaxRateValue = true;
            number->MaxRateValue = 1.0;   // guard has to hold even with the old wide limit
            number->MaxRateType = AbsoluteChange;
            return p;
        };

        // 2026-12-24 16:03:46: PreValue 4094.999, raw 4095.N0N would backfill to 4095.909 (+0.910)
        UnderTestPost* post = setup(4094.999);
        setDigits(post, {4, 0, 9, 5, 10, 0, 10});
        std::string result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("", result.c_str());
        TEST_ASSERT_NOT_NULL(strstr(post->getReadoutError().c_str(), "Rollover N"));
        TEST_ASSERT_EQUAL_STRING("4094.999", post->GetPreValue("").c_str());

        // next round: raw 4095.00N -> only the last digit is unknown -> 4095.009 accepted
        setDigits(post, {4, 0, 9, 5, 0, 0, 10});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("no error", post->getReadoutError().c_str());
        TEST_ASSERT_EQUAL_STRING("4095.009", result.c_str());
        TEST_ASSERT_EQUAL_STRING("4095.009", post->GetPreValue("").c_str());
        delete post;

        // N in a higher digit borrowing a non-9 digit (2026-12-23 06:03 raw 408N.12N -> 4085.129) stays allowed
        post = setup(4085.120);
        setDigits(post, {4, 0, 8, 10, 1, 2, 10});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("no error", post->getReadoutError().c_str());
        TEST_ASSERT_EQUAL_STRING("4085.129", result.c_str());
        delete post;

        // N borrowing a 9 without increasing the reading (2026-12-24 15:53 raw 409N.NNN -> 4094.999) stays allowed
        post = setup(4094.999);
        setDigits(post, {4, 0, 9, 10, 10, 10, 10});
        result = process_doFlow(post);
        TEST_ASSERT_EQUAL_STRING("no error", post->getReadoutError().c_str());
        TEST_ASSERT_EQUAL_STRING("4094.999", result.c_str());
        delete post;
}
