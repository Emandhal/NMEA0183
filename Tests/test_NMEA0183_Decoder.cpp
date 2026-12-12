// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_Functions.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_Functions
{
    namespace WraperClassTest
    {

        static void TestMethod_AddReceivedCharacter(void); static TestRegistrar _reg_TestMethod_AddReceivedCharacter("TestMethod_AddReceivedCharacter", TestMethod_AddReceivedCharacter); static void TestMethod_AddReceivedCharacter(void)
        {
            NMEA0183decoder NMEA;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //--- Test (Device create) ---
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Device create), state should be NMEA0183_WAIT_START");

            //--- Test (Add chars in wait start state) ---
            for (size_t z = 0; z < (NMEA0183_FRAME_BUFFER_SIZE + 1); ++z)
            {
                LastError = NMEA.AddReceivedCharacter('A');
                CHECKEQ(ERR_OK, LastError, "Test (Add chars in wait start state), error should be ERR_OK");
                CurrentState = NMEA.GetDecoderState();
                CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Add chars in wait start state), state should be NMEA0183_WAIT_START");
            }
            LastError = NMEA.AddReceivedCharacter('\r');
            CHECKEQ(ERR_OK, LastError, "Test (Add chars in wait start state), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Add chars in wait start state), state should be NMEA0183_WAIT_START");
            LastError = NMEA.AddReceivedCharacter('\n');
            CHECKEQ(ERR_OK, LastError, "Test (Add chars in wait start state), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Add chars in wait start state), state should be NMEA0183_WAIT_START");

            //--- Test (Add start of frame char) ---
            LastError = NMEA.AddReceivedCharacter('$');
            CHECKEQ(ERR_OK, LastError, "Test (Add start of frame char), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_ACCUMULATE, CurrentState, "Test (Add start of frame char), state should be NMEA0183_ACCUMULATE");

            //--- Test (Add char data after start of frame) ---
            for (size_t z = 0; z < (NMEA0183_FRAME_BUFFER_SIZE - 1); ++z)
            {
                LastError = NMEA.AddReceivedCharacter('A');
                CHECKEQ(ERR_OK, LastError, "Test (Add char data after start of frame), error should be ERR_OK");
                CurrentState = NMEA.GetDecoderState();
                CHECKEQ(NMEA0183_ACCUMULATE, CurrentState, "Test (Add char data after start of frame), state should be NMEA0183_ACCUMULATE");
            }
            LastError = NMEA.AddReceivedCharacter('A');
            CHECKEQ(ERR__BUFFER_FULL, LastError, "Test (Add char data after start of frame), error should be ERR__BUFFER_FULL");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_ACCUMULATE, CurrentState, "Test (Add char data after start of frame), state should be NMEA0183_ACCUMULATE");

            //--- Test (Add full frame #1) ---
            const char* const TEST_FRAME = "$TestFrame*00";
            for (size_t z = 0; z < strlen(TEST_FRAME); ++z)
            {
                LastError = NMEA.AddReceivedCharacter(TEST_FRAME[z]);
                CHECKEQ(ERR_OK, LastError, "Test (Add full frame #1), error should be ERR_OK");
                CurrentState = NMEA.GetDecoderState();
                CHECKEQ(NMEA0183_ACCUMULATE, CurrentState, "Test (Add full frame #1), state should be NMEA0183_ACCUMULATE");
            }
            LastError = NMEA.AddReceivedCharacter('\r');
            CHECKEQ(ERR_OK, LastError, "Test (Add full frame #1), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Add full frame #1), state should be NMEA0183_TO_PROCESS");

            //--- Test (Add start before process) ---
            LastError = NMEA.AddReceivedCharacter('$');
            CHECKEQ(ERR__BUFFER_OVERRIDE, LastError, "Test (Add start before process), error should be ERR__BUFFER_OVERRIDE");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_ACCUMULATE, CurrentState, "Test (Add start before process), state should be NMEA0183_ACCUMULATE");

            //--- Test (Add full frame #2) ---
            for (size_t z = 0; z < strlen(TEST_FRAME); ++z)
            {
                LastError = NMEA.AddReceivedCharacter(TEST_FRAME[z]);
                CHECKEQ(ERR_OK, LastError, "Test (Add full frame #2), error should be ERR_OK");
                CurrentState = NMEA.GetDecoderState();
                CHECKEQ(NMEA0183_ACCUMULATE, CurrentState, "Test (Add full frame #2), state should be NMEA0183_ACCUMULATE");
            }
            LastError = NMEA.AddReceivedCharacter('\n');
            CHECKEQ(ERR_OK, LastError, "Test (Add full frame #2), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Add full frame #2), state should be NMEA0183_TO_PROCESS");
        }

        static void TestMethod_ProcessFrame(void); static TestRegistrar _reg_TestMethod_ProcessFrame("TestMethod_ProcessFrame", TestMethod_ProcessFrame); static void TestMethod_ProcessFrame(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //--- Test (CRC error) ---
            const char* const TEST_BAD_CRC_FRAME = "$TestFrame*FF\r\n";
            for (size_t z = 0; z < strlen(TEST_BAD_CRC_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_BAD_CRC_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (CRC error), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR__CRC_ERROR, LastError, "Test (CRC error), error should be ERR__CRC_ERROR");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (CRC error), state should be NMEA0183_WAIT_START");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (CRC error), ParseIsValid should be false");
            
            //--- Test (Unknown frame) ---
            const char* const TEST_UNKNOWN_FRAME = "$XXZZZ,data,00*4A\r\n";
            for (size_t z = 0; z < strlen(TEST_UNKNOWN_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_UNKNOWN_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Unknown frame), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR__UNKNOWN_ELEMENT, LastError, "Test (Unknown frame), error should be ERR__UNKNOWN_ELEMENT");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Unknown frame), state should be NMEA0183_WAIT_START");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (Unknown frame), ParseIsValid should be false");
            CHECKEQ((eNMEA0183_TalkerID)0x5858, FrameData.TalkerID, "Test (Unknown frame), TalkerID should be 0x5858");
            CHECKEQ(NMEA0183_UNKNOWN, FrameData.SentenceID, "Test (Unknown frame), SentenceID should be NMEA0183_UNKNOWN");
            CHECKEQ(0, strncmp(&TEST_UNKNOWN_FRAME[0], &FrameData.Frame[0], strlen(TEST_UNKNOWN_FRAME) - 2), "Test (Unknown frame), FrameData.Frame should be TEST_UNKNOWN_FRAME");
        }

        static void TestMethod_ProcessLine(void); static TestRegistrar _reg_TestMethod_ProcessLine("TestMethod_ProcessLine", TestMethod_ProcessLine); static void TestMethod_ProcessLine(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eERRORRESULT LastError = ERR_OK;

            //--- Test (No Start error) ---
            const char* const TEST_NO_START_FRAME = "TestFrame*FF\r\n";
            LastError = NMEA.ProcessLine(TEST_NO_START_FRAME, &FrameData);
            CHECKEQ(ERR__BAD_FRAME_TYPE, LastError, "Test (No Start error), error should be ERR__BAD_FRAME_TYPE");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (No Start error), ParseIsValid should be false");

            //--- Test (No CRC error) ---
            const char* const TEST_NO_CRC_FRAME = "$TestFrame\r\n";
            LastError = NMEA.ProcessLine(TEST_NO_CRC_FRAME, &FrameData);
            CHECKEQ(ERR__CRC_ERROR, LastError, "Test (No CRC error), error should be ERR__CRC_ERROR");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (No CRC error), ParseIsValid should be false");

            //--- Test (CRC error) ---
            const char* const TEST_BAD_CRC_FRAME = "$TestFrame*FF\r\n";
            LastError = NMEA.ProcessLine(TEST_BAD_CRC_FRAME, &FrameData);
            CHECKEQ(ERR__CRC_ERROR, LastError, "Test (CRC error), error should be ERR__CRC_ERROR");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (CRC error), ParseIsValid should be false");

            //--- Test (Unknown frame) ---
            const char* const TEST_UNKNOWN_FRAME = "$XXZZZ,data,00*4A\r\n";
            LastError = NMEA.ProcessLine(TEST_UNKNOWN_FRAME, &FrameData);
            CHECKEQ(ERR__UNKNOWN_ELEMENT, LastError, "Test (Unknown frame), error should be ERR__UNKNOWN_ELEMENT");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (Unknown frame), ParseIsValid should be false");
            CHECKEQ((eNMEA0183_TalkerID)0x5858, FrameData.TalkerID, "Test (Unknown frame), TalkerID should be 0x5858");
            CHECKEQ(NMEA0183_UNKNOWN, FrameData.SentenceID, "Test (Unknown frame), SentenceID should be NMEA0183_UNKNOWN");
            CHECKEQ(0, strncmp(&TEST_UNKNOWN_FRAME[0], &FrameData.Frame[0], strlen(TEST_UNKNOWN_FRAME) - 2), "Test (Unknown frame), FrameData.Frame should be TEST_UNKNOWN_FRAME");

            //=== Test (Full Data) ============================================
            const char* const TEST_RMC_FULL_DATA_FRAME = "$GPRMC,225446,A,4916.45,N,12311.12,W,000.5,054.7,191194,020.3,E,A,S*7A\r\n";
            LastError = NMEA.ProcessLine(TEST_RMC_FULL_DATA_FRAME, &FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_RMC, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_RMC");
            CHECKEQ((uint8_t)22, FrameData.RMC.Time.Hour, "Test (Full Data), Time.Hour should be 22");
            CHECKEQ((uint8_t)54, FrameData.RMC.Time.Minute, "Test (Full Data), Time.Minute should be 54");
            CHECKEQ((uint8_t)46, FrameData.RMC.Time.Second, "Test (Full Data), Time.Second should be 46");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Time.MilliS, "Test (Full Data), Time.MilliS should be 0xFFFF");
            CHECKEQ('A', FrameData.RMC.Status, "Test (Full Data), Status should be 'A'");
            CHECKEQ('N', FrameData.RMC.Latitude.Direction, "Test (Full Data), Latitude.Direction should be 'N'");
            CHECKEQ((uint8_t)49, FrameData.RMC.Latitude.Degree, "Test (Full Data), Latitude.Degree should be 49");
            CHECKEQ(164500000u, FrameData.RMC.Latitude.Minute, "Test (Full Data), Latitude.Minute should be 164500000");
            CHECKEQ('W', FrameData.RMC.Longitude.Direction, "Test (Full Data), Longitude.Direction should be 'W'");
            CHECKEQ((uint8_t)123, FrameData.RMC.Longitude.Degree, "Test (Full Data), Longitude.Degree should be 123");
            CHECKEQ(111200000u, FrameData.RMC.Longitude.Minute, "Test (Full Data), Longitude.Minute should be 111200000");
            CHECKEQ(5000u, FrameData.RMC.Speed, "Test (Full Data), Speed should be 5000");
            CHECKEQ(547000u, FrameData.RMC.Track, "Test (Full Data), Track should be 547000");
            CHECKEQ((uint8_t)19, FrameData.RMC.Date.Day, "Test (Full Data), Date.Day should be 19");
            CHECKEQ((uint8_t)11, FrameData.RMC.Date.Month, "Test (Full Data), Date.Month should be 11");
            CHECKEQ((uint16_t)94, FrameData.RMC.Date.Year, "Test (Full Data), Date.Year should be 94");
            CHECKEQ((uint16_t)2030, FrameData.RMC.Variation.Value, "Test (Full Data), Variation.Value should be 2030");
            CHECKEQ('E', FrameData.RMC.Variation.Direction, "Test (Full Data), Variation.Direction should be 'E'");
            CHECKEQ('A', FrameData.RMC.FAAmode, "Test (Full Data), FAAmode should be 'A'");
            CHECKEQ('S', FrameData.RMC.NavigationStatus, "Test (Full Data), NavigationStatus should be 'S'");
        }
    }


    namespace WraperlessDirectString
    {
        static void TestMethod_ProcessLine(void); static TestRegistrar _reg_TestMethod_ProcessLine("TestMethod_ProcessLine", TestMethod_ProcessLine); static void TestMethod_ProcessLine(void)
        {
            NMEA0183_DecodedData FrameData;
            eERRORRESULT LastError = ERR_OK;

            //--- Test (No Start error) ---
            const char* const TEST_NO_START_FRAME = "TestFrame*FF\r\n";
            LastError = NMEA0183_ProcessLine(TEST_NO_START_FRAME, &FrameData);
            CHECKEQ(ERR__BAD_FRAME_TYPE, LastError, "Test (No Start error), error should be ERR__BAD_FRAME_TYPE");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (No Start error), ParseIsValid should be false");

            //--- Test (No CRC error) ---
            const char* const TEST_NO_CRC_FRAME = "$TestFrame\r\n";
            LastError = NMEA0183_ProcessLine(TEST_NO_CRC_FRAME, &FrameData);
            CHECKEQ(ERR__CRC_ERROR, LastError, "Test (No CRC error), error should be ERR__CRC_ERROR");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (No CRC error), ParseIsValid should be false");

            //--- Test (CRC error) ---
            const char* const TEST_BAD_CRC_FRAME = "$TestFrame*FF\r\n";
            LastError = NMEA0183_ProcessLine(TEST_BAD_CRC_FRAME, &FrameData);
            CHECKEQ(ERR__CRC_ERROR, LastError, "Test (CRC error), error should be ERR__CRC_ERROR");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (CRC error), ParseIsValid should be false");

            //--- Test (Unknown frame) ---
            const char* const TEST_UNKNOWN_FRAME = "$XXZZZ,data,00*4A\r\n";
            LastError = NMEA0183_ProcessLine(TEST_UNKNOWN_FRAME, &FrameData);
            CHECKEQ(ERR__UNKNOWN_ELEMENT, LastError, "Test (Unknown frame), error should be ERR__UNKNOWN_ELEMENT");
            CHECKEQ(false, FrameData.ParseIsValid, "Test (Unknown frame), ParseIsValid should be false");
            CHECKEQ((eNMEA0183_TalkerID)0x5858, FrameData.TalkerID, "Test (Unknown frame), TalkerID should be 0x5858");
            CHECKEQ(NMEA0183_UNKNOWN, FrameData.SentenceID, "Test (Unknown frame), SentenceID should be NMEA0183_UNKNOWN");
            CHECKEQ(0, strncmp(&TEST_UNKNOWN_FRAME[0], &FrameData.Frame[0], strlen(TEST_UNKNOWN_FRAME) - 2), "Test (Unknown frame), FrameData.Frame should be TEST_UNKNOWN_FRAME");

            //=== Test (Full Data) ============================================
            const char* const TEST_RMC_FULL_DATA_FRAME = "$GPRMC,225446,A,4916.45,N,12311.12,W,000.5,054.7,191194,020.3,E,A,S*7A\r\n";
            LastError = NMEA0183_ProcessLine(TEST_RMC_FULL_DATA_FRAME, &FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_RMC, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_RMC");
            CHECKEQ((uint8_t)22, FrameData.RMC.Time.Hour, "Test (Full Data), Time.Hour should be 22");
            CHECKEQ((uint8_t)54, FrameData.RMC.Time.Minute, "Test (Full Data), Time.Minute should be 54");
            CHECKEQ((uint8_t)46, FrameData.RMC.Time.Second, "Test (Full Data), Time.Second should be 46");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Time.MilliS, "Test (Full Data), Time.MilliS should be 0xFFFF");
            CHECKEQ('A', FrameData.RMC.Status, "Test (Full Data), Status should be 'A'");
            CHECKEQ('N', FrameData.RMC.Latitude.Direction, "Test (Full Data), Latitude.Direction should be 'N'");
            CHECKEQ((uint8_t)49, FrameData.RMC.Latitude.Degree, "Test (Full Data), Latitude.Degree should be 49");
            CHECKEQ(164500000u, FrameData.RMC.Latitude.Minute, "Test (Full Data), Latitude.Minute should be 164500000");
            CHECKEQ('W', FrameData.RMC.Longitude.Direction, "Test (Full Data), Longitude.Direction should be 'W'");
            CHECKEQ((uint8_t)123, FrameData.RMC.Longitude.Degree, "Test (Full Data), Longitude.Degree should be 123");
            CHECKEQ(111200000u, FrameData.RMC.Longitude.Minute, "Test (Full Data), Longitude.Minute should be 111200000");
            CHECKEQ(5000u, FrameData.RMC.Speed, "Test (Full Data), Speed should be 5000");
            CHECKEQ(547000u, FrameData.RMC.Track, "Test (Full Data), Track should be 547000");
            CHECKEQ((uint8_t)19, FrameData.RMC.Date.Day, "Test (Full Data), Date.Day should be 19");
            CHECKEQ((uint8_t)11, FrameData.RMC.Date.Month, "Test (Full Data), Date.Month should be 11");
            CHECKEQ((uint16_t)94, FrameData.RMC.Date.Year, "Test (Full Data), Date.Year should be 94");
            CHECKEQ((uint16_t)2030, FrameData.RMC.Variation.Value, "Test (Full Data), Variation.Value should be 2030");
            CHECKEQ('E', FrameData.RMC.Variation.Direction, "Test (Full Data), Variation.Direction should be 'E'");
            CHECKEQ('A', FrameData.RMC.FAAmode, "Test (Full Data), FAAmode should be 'A'");
            CHECKEQ('S', FrameData.RMC.NavigationStatus, "Test (Full Data), NavigationStatus should be 'S'");
        }
    }


#ifdef NMEA0183_FLOAT_BASED_TOOLS
    namespace ToolsClassTest
    {
        static void TestMethod_CoordinateToDegree(void); static TestRegistrar _reg_TestMethod_CoordinateToDegree("TestMethod_CoordinateToDegree", TestMethod_CoordinateToDegree); static void TestMethod_CoordinateToDegree(void)
        {
            double Dd;
            NMEA0183_Coordinate Coord;
            eERRORRESULT LastError;

            Coord.Direction = 'S';
            Coord.Degree    = 61;
            Coord.Minute    = 77880000;
            LastError = NMEA0183_CoordinateToDegree(&Coord, &Dd);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKNEAR(-61.1298, Dd, 0.0000001, "Test, Dd should be -61.1298");
        }

        static void TestMethod_CoordinateToDegreeMinute(void); static TestRegistrar _reg_TestMethod_CoordinateToDegreeMinute("TestMethod_CoordinateToDegreeMinute", TestMethod_CoordinateToDegreeMinute); static void TestMethod_CoordinateToDegreeMinute(void)
        {
            NMEA0183_Coordinate Coord;
            NMEA0183_DegreeMinute DMm;
            eERRORRESULT LastError;

            Coord.Direction = 'S';
            Coord.Degree = 61;
            Coord.Minute = 77880000;
            LastError = NMEA0183_CoordinateToDegreeMinute(&Coord, &DMm);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKEQ((int16_t)-61, DMm.Degree, "Test, DMm.Degree should be -61");
            CHECKNEAR(7.788, DMm.Minute, 0.0000001, "Test, DMm.Minute should be 7.788");
        }

        static void TestMethod_CoordinateToDegreeMinuteSeconds(void); static TestRegistrar _reg_TestMethod_CoordinateToDegreeMinuteSeconds("TestMethod_CoordinateToDegreeMinuteSeconds", TestMethod_CoordinateToDegreeMinuteSeconds); static void TestMethod_CoordinateToDegreeMinuteSeconds(void)
        {
            NMEA0183_Coordinate Coord;
            NMEA0183_DegreeMinuteSeconds DMS;
            eERRORRESULT LastError;

            Coord.Direction = 'S';
            Coord.Degree = 61;
            Coord.Minute = 77880000;
            LastError = NMEA0183_CoordinateToDegreeMinuteSeconds(&Coord, &DMS);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKEQ((int16_t)-61, DMS.Degree, "Test, DMS.Degree should be -61");
            CHECKEQ((uint8_t)7, DMS.Minute, "Test, DMS.Minute should be 7");
            CHECKNEAR(47.28, DMS.Seconds, 0.0000001, "Test, DMS.Seconds should be 47.28");
        }

        //-----------------------------------------------------------------------------

        static void TestMethod_DegreeToDegreeMinute(void); static TestRegistrar _reg_TestMethod_DegreeToDegreeMinute("TestMethod_DegreeToDegreeMinute", TestMethod_DegreeToDegreeMinute); static void TestMethod_DegreeToDegreeMinute(void) // Dd = 61.1298 => DM.m = 61deg7.788'
        {
            double Dd;
            NMEA0183_DegreeMinute DMm;
            eERRORRESULT LastError;

            Dd = 61.1298;
            LastError = NMEA0183_DegreeToDegreeMinute(Dd, &DMm);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKEQ((int16_t)61, DMm.Degree, "Test, DMm.Degree should be 61");
            CHECKNEAR(7.788, DMm.Minute, 0.0000001, "Test, DMm.Minute should be 7.788");
        }

        static void TestMethod_DegreeToDegreeMinuteSeconds(void); static TestRegistrar _reg_TestMethod_DegreeToDegreeMinuteSeconds("TestMethod_DegreeToDegreeMinuteSeconds", TestMethod_DegreeToDegreeMinuteSeconds); static void TestMethod_DegreeToDegreeMinuteSeconds(void) // Dd = 61.1298 => DMS.s = 61deg7'47.28"
        {
            NMEA0183_DegreeMinuteSeconds DMS;
            double Dd;
            eERRORRESULT LastError;

            Dd = 61.1298;
            LastError = NMEA0183_DegreeToDegreeMinuteSeconds(Dd, &DMS);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKEQ((int16_t)61, DMS.Degree, "Test, DMS.Degree should be 61");
            CHECKEQ((uint8_t)7, DMS.Minute, "Test, DMS.Minute should be 7");
            CHECKNEAR(47.28, DMS.Seconds, 0.0000001, "Test, DMS.Seconds should be 47.28");
        }

        static void TestMethod_DegreeMinuteToDegree(void); static TestRegistrar _reg_TestMethod_DegreeMinuteToDegree("TestMethod_DegreeMinuteToDegree", TestMethod_DegreeMinuteToDegree); static void TestMethod_DegreeMinuteToDegree(void) // DM.m = 61deg7.788' => Dd = 61.1298
        {
            double Dd;
            NMEA0183_DegreeMinute DMm;
            eERRORRESULT LastError;

            DMm.Degree = 61;
            DMm.Minute = 7.788;
            LastError = NMEA0183_DegreeMinuteToDegree(&DMm, &Dd);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKNEAR(61.1298, Dd, 0.0000001, "Test, Dd should be 61.1298");
        }

        static void TestMethod_DegreeMinuteToDegreeMinuteSeconds(void); static TestRegistrar _reg_TestMethod_DegreeMinuteToDegreeMinuteSeconds("TestMethod_DegreeMinuteToDegreeMinuteSeconds", TestMethod_DegreeMinuteToDegreeMinuteSeconds); static void TestMethod_DegreeMinuteToDegreeMinuteSeconds(void) // DM.m = 61deg7.788' => DMS.s = 61deg7'47.28"
        {
            NMEA0183_DegreeMinuteSeconds DMS;
            NMEA0183_DegreeMinute DMm;
            eERRORRESULT LastError;

            DMm.Degree = 61;
            DMm.Minute = 7.788;
            LastError = NMEA0183_DegreeMinuteToDegreeMinuteSeconds(&DMm, &DMS);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKEQ((int16_t)61, DMS.Degree, "Test, DMS.Degree should be 61");
            CHECKEQ((uint8_t)7, DMS.Minute, "Test, DMS.Minute should be 7");
            CHECKNEAR(47.28, DMS.Seconds, 0.0000001, "Test, DMS.Seconds should be 47.28");
        }

        static void TestMethod_DegreeMinuteSecondsToDegree(void); static TestRegistrar _reg_TestMethod_DegreeMinuteSecondsToDegree("TestMethod_DegreeMinuteSecondsToDegree", TestMethod_DegreeMinuteSecondsToDegree); static void TestMethod_DegreeMinuteSecondsToDegree(void) // DMS.s = 61deg7'47.28" => Dd = 61.1298
        {
            NMEA0183_DegreeMinuteSeconds DMS;
            double Dd;
            eERRORRESULT LastError;

            DMS.Degree = 61;
            DMS.Minute = 07;
            DMS.Seconds = 47.28;
            LastError = NMEA0183_DegreeMinuteSecondsToDegree(&DMS, &Dd);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKNEAR(61.1298, Dd, 0.0000001, "Test, Dd should be 61.1298");
        }

        static void TestMethod_DegreeMinuteSecondsToDegreeMinute(void); static TestRegistrar _reg_TestMethod_DegreeMinuteSecondsToDegreeMinute("TestMethod_DegreeMinuteSecondsToDegreeMinute", TestMethod_DegreeMinuteSecondsToDegreeMinute); static void TestMethod_DegreeMinuteSecondsToDegreeMinute(void) // DMS.s = 61deg7'47.28" => DM.m = 61deg7.788'
        {
            NMEA0183_DegreeMinuteSeconds DMS;
            NMEA0183_DegreeMinute DMm;
            eERRORRESULT LastError;

            DMS.Degree  = 61;
            DMS.Minute  = 07;
            DMS.Seconds = 47.28;
            LastError = NMEA0183_DegreeMinuteSecondsToDegreeMinute(&DMS, &DMm);
            CHECKEQ(ERR_OK, LastError, "Test, error should be ERR_OK");
            //--- Test data ---
            CHECKEQ((int16_t)61, DMm.Degree, "Test, DMm.Degree should be 61");
            CHECKNEAR(7.788, DMm.Minute, 0.0000001, "Test, DMm.Minute should be 7.788");
        }
    }
#endif
}

int main(void) { return RunAllTests(); }
