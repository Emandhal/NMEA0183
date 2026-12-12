// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_HeadingSentences.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_HeadingSentences
{
    namespace Heading_Sentences
    {

#ifdef NMEA0183_DECODE_HDG
        static void TestMethod_HDG(void); static TestRegistrar _reg_TestMethod_HDG("TestMethod_HDG", TestMethod_HDG); static void TestMethod_HDG(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_HDG_FULL_DATA_FRAME = "$HCHDG,98.3,0.0,E,12.6,W*57\r\n";
            for (size_t z = 0; z < strlen(TEST_HDG_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_HDG_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('H', 'C'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_HC");
            CHECKEQ(NMEA0183_HDG, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_HDG");
            CHECKEQ((uint16_t)9830u, FrameData.HDG.Heading, "Test (Full Data), Speed should be 9830");
            CHECKEQ((uint16_t)0, FrameData.HDG.Deviation.Value, "Test (Full Data), Deviation.Value should be 0");
            CHECKEQ('E', FrameData.HDG.Deviation.Direction, "Test (Full Data), Deviation.Direction should be 'E'");
            CHECKEQ((uint16_t)1260, FrameData.HDG.Variation.Value, "Test (Full Data), Variation.Value should be 1260");
            CHECKEQ('W', FrameData.HDG.Variation.Direction, "Test (Full Data), Variation.Direction should be 'W'");
        }
#endif

#ifdef NMEA0183_DECODE_HDM
        static void TestMethod_HDM(void); static TestRegistrar _reg_TestMethod_HDM("TestMethod_HDM", TestMethod_HDM); static void TestMethod_HDM(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_HDM_FULL_DATA_FRAME = "$HCHDM,093.8,M*2B\r\n";
            for (size_t z = 0; z < strlen(TEST_HDM_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_HDM_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('H', 'C'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_HC");
            CHECKEQ(NMEA0183_HDM, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_HDM");
            CHECKEQ((uint16_t)9380u, FrameData.HDG.Heading, "Test (Full Data), Speed should be 9830");
        }
#endif

#ifdef NMEA0183_DECODE_HDT
        static void TestMethod_HDT(void); static TestRegistrar _reg_TestMethod_HDT("TestMethod_HDT", TestMethod_HDT); static void TestMethod_HDT(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_HDT_FULL_DATA_FRAME = "$HCHDT,245.1,T*2B\r\n";
            for (size_t z = 0; z < strlen(TEST_HDT_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_HDT_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('H', 'C'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_HC");
            CHECKEQ(NMEA0183_HDT, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_HDT");
            CHECKEQ((uint16_t)24510u, FrameData.HDG.Heading, "Test (Full Data), Speed should be 24510");
        }
#endif
    }
}

int main(void) { return RunAllTests(); }
