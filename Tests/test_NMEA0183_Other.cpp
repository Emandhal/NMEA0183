// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_OtherSentences.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_OtherSentences
{
    namespace Other_Sentences
    {

#ifdef NMEA0183_DECODE_TXT
        static void TestMethod_TXT(void); static TestRegistrar _reg_TestMethod_TXT("TestMethod_TXT", TestMethod_TXT); static void TestMethod_TXT(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_TXT_FULL_DATA_FRAME = "$GPTXT,01,01,25,DR MODE - ANTENNA FAULT^21*38\r\n";
            for (size_t z = 0; z < strlen(TEST_TXT_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_TXT_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_TXT, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_TXT");
            CHECKEQ((uint8_t)1u, FrameData.TXT.TotalSentence, "Test (Full Data), TotalSentence should be 1");
            CHECKEQ((uint8_t)1u, FrameData.TXT.SentenceNumber, "Test (Full Data), SentenceNumber should be 1");
            CHECKEQ((uint8_t)25u, FrameData.TXT.TextIdentifier, "Test (Full Data), TextIdentifier should be 25");
            CHECKEQ(0, strncmp("DR MODE - ANTENNA FAULT!", &FrameData.TXT.TextMessage[0], strlen(FrameData.TXT.TextMessage)), "Test (Full Data), TextMessage should be 'DR MODE - ANTENNA FAULT!'");
        }
#endif

#ifdef NMEA0183_DECODE_VHW
        static void TestMethod_VHW(void); static TestRegistrar _reg_TestMethod_VHW("TestMethod_VHW", TestMethod_VHW); static void TestMethod_VHW(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_VHW_FULL_DATA_FRAME = "$IIVHW,245.1,T,243.8,M,047.01,N,087.04,K*53\r\n";
            for (size_t z = 0; z < strlen(TEST_VHW_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_VHW_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('I', 'I'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_II");
            CHECKEQ(NMEA0183_VHW, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_VHW");
            CHECKEQ((uint32_t)2451000u, FrameData.VHW.HeadingTrue, "Test (Full Data), CourseTrue should be 2451000");
            CHECKEQ((uint32_t)2438000u, FrameData.VHW.HeadingMagnetic, "Test (Full Data), CourseMagnetic should be 2438000");
            CHECKEQ((uint32_t)470100u, FrameData.VHW.SpeedKnots, "Test (Full Data), SpeedKnots should be 470100");
            CHECKEQ((uint32_t)870400u, FrameData.VHW.SpeedKmHr, "Test (Full Data), SpeedKmHr should be 870400");
        }
#endif

#ifdef NMEA0183_DECODE_ZDA
        static void TestMethod_ZDA(void); static TestRegistrar _reg_TestMethod_ZDA("TestMethod_ZDA", TestMethod_ZDA); static void TestMethod_ZDA(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_ZDA_FULL_DATA_FRAME = "$GPZDA,160012.71,11,03,2004,3,00*52\r\n";
            for (size_t z = 0; z < strlen(TEST_ZDA_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_ZDA_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_ZDA, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_ZDA");
            CHECKEQ((uint8_t)16u, FrameData.ZDA.Time.Hour, "Test (Full Data), Time.Hour should be 16");
            CHECKEQ((uint8_t)00u, FrameData.ZDA.Time.Minute, "Test (Full Data), Time.Minute should be 0");
            CHECKEQ((uint8_t)12u, FrameData.ZDA.Time.Second, "Test (Full Data), Time.Second should be 12");
            CHECKEQ((uint16_t)710u, FrameData.ZDA.Time.MilliS, "Test (Full Data), Time.MilliS should be 710");
            CHECKEQ((uint8_t)11u, FrameData.ZDA.Date.Day, "Test (Full Data), Date.Day should be 11");
            CHECKEQ((uint8_t)03u, FrameData.ZDA.Date.Month, "Test (Full Data), Date.Month should be 3");
            CHECKEQ((uint16_t)2004u, FrameData.ZDA.Date.Year, "Test (Full Data), Date.Year should be 2004");
            CHECKEQ((int8_t)3, FrameData.ZDA.LocalZoneHour, "Test (Full Data), LocalZoneHour should be 3");
            CHECKEQ((int8_t)00, FrameData.ZDA.LocalZoneMinute, "Test (Full Data), LocalZoneMinute should be 0");

            //=== Test -10:00 ============================================
            const char* const TEST_ZDA_MINUS10_DATA_FRAME = "$GPZDA,160012.71,11,03,2004,-10,00*4D\r\n";
            for (size_t z = 0; z < strlen(TEST_ZDA_MINUS10_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_ZDA_MINUS10_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test -10:00, state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test -10:00, error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test -10:00, state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test -10:00, ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test -10:00, TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_ZDA, FrameData.SentenceID, "Test -10:00, SentenceID should be NMEA0183_ZDA");
            CHECKEQ((uint8_t)16u, FrameData.ZDA.Time.Hour, "Test -10:00, Time.Hour should be 16");
            CHECKEQ((uint8_t)00u, FrameData.ZDA.Time.Minute, "Test -10:00, Time.Minute should be 0");
            CHECKEQ((uint8_t)12u, FrameData.ZDA.Time.Second, "Test -10:00, Time.Second should be 12");
            CHECKEQ((uint16_t)710u, FrameData.ZDA.Time.MilliS, "Test -10:00, Time.MilliS should be 710");
            CHECKEQ((uint8_t)11u, FrameData.ZDA.Date.Day, "Test -10:00, Date.Day should be 11");
            CHECKEQ((uint8_t)03u, FrameData.ZDA.Date.Month, "Test -10:00, Date.Month should be 3");
            CHECKEQ((uint16_t)2004u, FrameData.ZDA.Date.Year, "Test -10:00, Date.Year should be 2004");
            CHECKEQ((int8_t)-10, FrameData.ZDA.LocalZoneHour, "Test -10:00, LocalZoneHour should be -10");
            CHECKEQ((int8_t)00, FrameData.ZDA.LocalZoneMinute, "Test -10:00, LocalZoneMinute should be 0");

            //=== Test -00:30 =====================================
            const char* const TEST_ZDA_MINUS00_DATA_FRAME = "$GPZDA,160012.71,11,03,2004,-00,30*4F\r\n";
            for (size_t z = 0; z < strlen(TEST_ZDA_MINUS00_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_ZDA_MINUS00_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test -00:30, state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test -00:30, error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test -00:30, state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test -00:30, ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test -00:30, TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_ZDA, FrameData.SentenceID, "Test -00:30, SentenceID should be NMEA0183_ZDA");
            CHECKEQ((uint8_t)16u, FrameData.ZDA.Time.Hour, "Test -00:30, Time.Hour should be 16");
            CHECKEQ((uint8_t)00u, FrameData.ZDA.Time.Minute, "Test -00:30, Time.Minute should be 0");
            CHECKEQ((uint8_t)12u, FrameData.ZDA.Time.Second, "Test -00:30, Time.Second should be 12");
            CHECKEQ((uint16_t)710u, FrameData.ZDA.Time.MilliS, "Test -00:30, Time.MilliS should be 710");
            CHECKEQ((uint8_t)11u, FrameData.ZDA.Date.Day, "Test -00:30, Date.Day should be 11");
            CHECKEQ((uint8_t)03u, FrameData.ZDA.Date.Month, "Test -00:30, Date.Month should be 3");
            CHECKEQ((uint16_t)2004u, FrameData.ZDA.Date.Year, "Test -00:30, Date.Year should be 2004");
            CHECKEQ((int8_t)0, FrameData.ZDA.LocalZoneHour, "Test -00:30, LocalZoneHour should be 0");
            CHECKEQ((int8_t)-30, FrameData.ZDA.LocalZoneMinute, "Test -00:30, LocalZoneMinute should be -30");
        }
#endif
    }
}

int main(void) { return RunAllTests(); }
