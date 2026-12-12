// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_EchoSounderSentences.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_EchoSounderSentences
{
    namespace EchoSounder_Sentences
    {

#ifdef NMEA0183_DECODE_MTW
        static void TestMethod_MTW(void); static TestRegistrar _reg_TestMethod_MTW("TestMethod_MTW", TestMethod_MTW); static void TestMethod_MTW(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_MTW_FULL_DATA_FRAME = "$SDMTW,26.8,C*08\r\n";
            for (size_t z = 0; z < strlen(TEST_MTW_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_MTW_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('S', 'D'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_SD");
            CHECKEQ(NMEA0183_MTW, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_MTW");
            CHECKEQ((int16_t)2680, FrameData.MTW.WaterTemp, "Test (Full Data), Speed should be 2680");
        }
#endif

#if defined(NMEA0183_DECODE_DBK)/* || defined(NMEA0183_DECODE_DBS)*/ || defined(NMEA0183_DECODE_DBT)
        static void TestMethod_DBx(void); static TestRegistrar _reg_TestMethod_DBx("TestMethod_DBx", TestMethod_DBx); static void TestMethod_DBx(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

#  ifdef NMEA0183_DECODE_DBK
            //=== Test (Low Data) ============================================
            const char* const TEST_DBx_LOW_DATA_FRAME = "$SDDBK,,f,22.5,M,,F*2C\r\n";
            for (size_t z = 0; z < strlen(TEST_DBx_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_DBx_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('S', 'D'), FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_SD");
            CHECKEQ(NMEA0183_DBK, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_DBK");
            CHECKEQ(0xFFFFFFFFu, FrameData.DBK.DepthFeet, "Test (Low Data), DepthFeet should be 0xFFFFFFFF");
            CHECKEQ(22500u, FrameData.DBK.DepthMeter, "Test (Low Data), DepthMeter should be 22500");
            CHECKEQ(0xFFFFFFFFu, FrameData.DBK.DepthFathom, "Test (Low Data), DepthFathom should be 0xFFFFFFFF");
#  endif
#  ifdef NMEA0183_DECODE_DBT
            //=== Test (Full Data) ============================================
            const char* const TEST_DBx_FULL_DATA_FRAME = "$SDDBT,7.8,f,2.4,M,1.3,F*0D\r\n";
            for (size_t z = 0; z < strlen(TEST_DBx_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_DBx_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('S', 'D'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_SD");
            CHECKEQ(NMEA0183_DBT, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_DBT");
            CHECKEQ(7800u, FrameData.DBT.DepthFeet, "Test (Full Data), DepthFeet should be 7800");
            CHECKEQ(2400u, FrameData.DBT.DepthMeter, "Test (Full Data), DepthMeter should be 2400");
            CHECKEQ(1300u, FrameData.DBT.DepthFathom, "Test (Full Data), DepthFathom should be 1300");
#  endif
        }

#ifdef NMEA0183_DECODE_DPT
        static void TestMethod_DPT(void); static TestRegistrar _reg_TestMethod_DPT("TestMethod_DPT", TestMethod_DPT); static void TestMethod_DPT(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Lowest Data) ============================================
            const char* const TEST_DPT_LOWEST_DATA_FRAME = "$SDDPT,4.1,*7C\r\n";
            for (size_t z = 0; z < strlen(TEST_DPT_LOWEST_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_DPT_LOWEST_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Lowest Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Lowest Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Lowest Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Lowest Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('S', 'D'), FrameData.TalkerID, "Test (Lowest Data), TalkerID should be NMEA0183_SD");
            CHECKEQ(NMEA0183_DPT, FrameData.SentenceID, "Test (Lowest Data), SentenceID should be NMEA0183_DPT");
            CHECKEQ((uint32_t)4100u, FrameData.DPT.DepthMeter, "Test (Lowest Data), DepthMeter should be 4100");
            CHECKEQ((int16_t)0, FrameData.DPT.OffsetTrans, "Test (Lowest Data), OffsetTrans should be 0");
            CHECKEQ((uint32_t)0xFFFFFFFFu, FrameData.DPT.RangeScale, "Test (Lowest Data), RangeScale should be 0xFFFFFFFF");

            //=== Test (Low Data) ============================================
            const char* const TEST_DPT_LOW_DATA_FRAME = "$SDDPT,2.4,,*53\r\n";
            for (size_t z = 0; z < strlen(TEST_DPT_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_DPT_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('S', 'D'), FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_SD");
            CHECKEQ(NMEA0183_DPT, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_DPT");
            CHECKEQ((uint32_t)2400u, FrameData.DPT.DepthMeter, "Test (Low Data), DepthMeter should be 2400");
            CHECKEQ((int16_t)0, FrameData.DPT.OffsetTrans, "Test (Low Data), OffsetTrans should be 0");
            CHECKEQ((uint32_t)0xFFFFFFFFu, FrameData.DPT.RangeScale, "Test (Low Data), RangeScale should be 0xFFFFFFFF");

            //=== Test (Full Data) ============================================
            const char* const TEST_DPT_FULL_DATA_FRAME = "$SDDPT,76.1,,100*54\r\n";
            for (size_t z = 0; z < strlen(TEST_DPT_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_DPT_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('S', 'D'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_SD");
            CHECKEQ(NMEA0183_DPT, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_DPT");
            CHECKEQ(76100u, FrameData.DPT.DepthMeter, "Test (Full Data), DepthMeter should be 76100");
            CHECKEQ((int16_t)0, FrameData.DPT.OffsetTrans, "Test (Full Data), OffsetTrans should be 0");
            CHECKEQ(100u, FrameData.DPT.RangeScale, "Test (Full Data), RangeScale should be 100");
        }
#endif
#endif
    }
}

int main(void) { return RunAllTests(); }
