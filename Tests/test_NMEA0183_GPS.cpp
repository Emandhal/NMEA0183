// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_GPSsentences.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_GPSsentences
{
    namespace GPS_Sentences
    {

#ifdef NMEA0183_DECODE_AAM
        static void TestMethod_AAM(void); static TestRegistrar _reg_TestMethod_AAM("TestMethod_AAM", TestMethod_AAM); static void TestMethod_AAM(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Low Data) ============================================
            const char* const TEST_AAM_LOW_DATA_FRAME = "$GPAAM,V,V,0.2,N,*14\r\n";
            for (size_t z = 0; z < strlen(TEST_AAM_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_AAM_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_AAM, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_AAM");
            CHECKEQ('V', FrameData.AAM.ArrivalStatus, "Test (Low Data), ArrivalStatus should be 'V'");
            CHECKEQ('V', FrameData.AAM.PassedWaypoint, "Test (Low Data), PassedWaypoint should be 'V'");
            CHECKEQ(2000u, FrameData.AAM.CircleRadius, "Test (Low Data), CircleRadius should be 2000");
            CHECKEQ(0, strncmp("", &FrameData.AAM.WaypointID[0], strlen(FrameData.AAM.WaypointID)), "Test (Full Data), WaypointID should be '\0'");

            //=== Test (Full Data) ===========================================
            const char* const TEST_AAM_FULL_DATA_FRAME = "$GPAAM,A,A,0.10,N,WPTNME*32\r\n";
            for (size_t z = 0; z < strlen(TEST_AAM_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_AAM_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_AAM, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_AAM");
            CHECKEQ('A', FrameData.AAM.ArrivalStatus, "Test (Full Data), ArrivalStatus should be 'A'");
            CHECKEQ('A', FrameData.AAM.PassedWaypoint, "Test (Full Data), PassedWaypoint should be 'A'");
            CHECKEQ(1000u, FrameData.AAM.CircleRadius, "Test (Full Data), CircleRadius should be 1000");
            CHECKEQ(0, strncmp("WPTNME", &FrameData.AAM.WaypointID[0], strlen(FrameData.AAM.WaypointID)), "Test (Full Data), WaypointID should be 'WPTNME'");
        }
#endif

#ifdef NMEA0183_DECODE_ALM
        static void TestMethod_ALM(void); static TestRegistrar _reg_TestMethod_ALM("TestMethod_ALM", TestMethod_ALM); static void TestMethod_ALM(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ===========================================
            const char* const TEST_ALM_FULL_DATA_FRAME = "$GPALM,1,1,15,1159,74,441d,4e,16be,fd5e,a10c9f,4a2da4,686e81,a8cbe1,0a4,401*24\r\n";
            for (size_t z = 0; z < strlen(TEST_ALM_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_ALM_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_ALM, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_ALM");
            CHECKEQ((uint8_t)1u, FrameData.ALM.TotalSentence, "Test (Full Data), TotalSentence should be 1");
            CHECKEQ((uint8_t)1u, FrameData.ALM.SentenceNumber, "Test (Full Data), SentenceNumber should be 1");
            CHECKEQ((uint8_t)15u, FrameData.ALM.SatellitePRNnumber, "Test (Full Data), SatellitePRNnumber should be 15");
            CHECKEQ((uint16_t)1159u, FrameData.ALM.GPSweekNumber, "Test (Full Data), GPSweekNumber should be 1159");
            eNMEA0183_SVhealth SVhealth = NMEA0183_ALM_SV_HEALTH_GET(FrameData.ALM.SV_NAVhealth);
            CHECKEQ(NMEA0183_L1L2_C_SIGNALS_DEAD, SVhealth, "Test (Full Data), SVhealth should be NMEA0183_L1L2_C_SIGNALS_DEAD");
            eNMEA0183_NAVhealth NAVhealth = NMEA0183_ALM_NAV_HEALTH_GET(FrameData.ALM.SV_NAVhealth);
            CHECKEQ(NMEA0183_ALL_UPLOADED_DATA_BAD, NAVhealth, "Test (Full Data), NAVhealth should be NMEA0183_ALL_UPLOADED_DATA_BAD");
            CHECKEQ((uint16_t)0x441D, FrameData.ALM.e, "Test (Full Data), e should be 0x441D");
            CHECKEQ((uint8_t)0x4E, FrameData.ALM.toa, "Test (Full Data), toa should be 0x4E");
            CHECKEQ((int16_t)0x16BE, FrameData.ALM.Sigma_i, "Test (Full Data), Sigma_i should be 0x16BE");
            CHECKEQ((int16_t)0xFD5E, FrameData.ALM.OMEGADOT, "Test (Full Data), OMEGADOT should be 0xFD5E");
            CHECKEQ((uint32_t)0xA10C9F, FrameData.ALM.Root_A, "Test (Full Data), Root_A should be 0xA10C9F");
            CHECKEQ((int32_t)0x4A2DA4, FrameData.ALM.OMEGA, "Test (Full Data), OMEGA should be 0x4A2DA4");
            CHECKEQ((int32_t)0x686E81, FrameData.ALM.OMEGA_0, "Test (Full Data), OMEGA_0 should be 0x686E81");
            CHECKEQ((int32_t)0xFFA8CBE1, FrameData.ALM.Mo, "Test (Full Data), Mo should be 0xFFA8CBE1"); // A8CBE1 is 24-bits signed so in 32-bit signed it is 0xFFA8CBE1
            CHECKEQ((int16_t)0x0A4, FrameData.ALM.af0, "Test (Full Data), af0 should be 0x0A4");
            CHECKEQ((int16_t)0xFC01, FrameData.ALM.af1, "Test (Full Data), af1 should be 0xC01"); // 401 is 11-bits signed so in 16-bit signed it is 0xFC01
        }
#endif

#ifdef NMEA0183_DECODE_BOD
        static void TestMethod_BOD(void); static TestRegistrar _reg_TestMethod_BOD("TestMethod_BOD", TestMethod_BOD); static void TestMethod_BOD(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (GOTO mode Data) ============================================
            const char* const TEST_BOD_GOTO_MODE_DATA_FRAME = "$GPBOD,099.3,T,105.6,M,POINTB*64\r\n";
            for (size_t z = 0; z < strlen(TEST_BOD_GOTO_MODE_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_BOD_GOTO_MODE_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (GOTO mode Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (GOTO mode Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (GOTO mode Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (GOTO mode Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (GOTO mode Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_BOD, FrameData.SentenceID, "Test (GOTO mode Data), SentenceID should be NMEA0183_BOD");
            CHECKEQ((uint16_t)9930u, FrameData.BOD.BearingTrue, "Test (GOTO mode Data), BearingTrue should be 9930");
            CHECKEQ((uint16_t)10560u, FrameData.BOD.BearingMagnetic, "Test (GOTO mode Data), BearingMagnetic should be 10560");
            CHECKEQ(0, strncmp("POINTB", &FrameData.BOD.DestWaypointID[0], strlen(FrameData.BOD.DestWaypointID)), "Test (GOTO mode Data), DestWaypointID should be 'POINTB'");
            CHECKEQ(0, strncmp("", &FrameData.BOD.OriginWaypointID[0], strlen(FrameData.BOD.OriginWaypointID)), "Test (GOTO mode Data), OriginWaypointID should be ''");

            //=== Test (Route active Data) ============================================
            const char* const TEST_BOD_ROUTE_MODE_DATA_FRAME = "$GPBOD,097.0,T,103.2,M,POINTB,POINTA*4A\r\n";
            for (size_t z = 0; z < strlen(TEST_BOD_ROUTE_MODE_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_BOD_ROUTE_MODE_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Route active Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Route active Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Route active Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Route active Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Route active Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_BOD, FrameData.SentenceID, "Test (Route active Data), SentenceID should be NMEA0183_BOD");
            CHECKEQ((uint16_t)9700u, FrameData.BOD.BearingTrue, "Test (Route active Data), BearingTrue should be 9700");
            CHECKEQ((uint16_t)10320u, FrameData.BOD.BearingMagnetic, "Test (Route active Data), BearingMagnetic should be 10320");
            CHECKEQ(0, strncmp("POINTB", &FrameData.BOD.DestWaypointID[0], strlen(FrameData.BOD.DestWaypointID)), "Test (Route active Data), DestWaypointID should be 'POINTB'");
            CHECKEQ(0, strncmp("POINTA", &FrameData.BOD.OriginWaypointID[0], strlen(FrameData.BOD.OriginWaypointID)), "Test (Route active Data), OriginWaypointID should be 'POINTA'");
        }
#endif

#ifdef NMEA0183_DECODE_BWW
        static void TestMethod_BWW(void); static TestRegistrar _reg_TestMethod_BWW("TestMethod_BWW", TestMethod_BWW); static void TestMethod_BWW(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_BWW_FULL_DATA_FRAME = "$GPBWW,164.3,T,164.5,M,POINTB,POINTA*49\r\n";
            for (size_t z = 0; z < strlen(TEST_BWW_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_BWW_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_BWW, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_BWW");
            CHECKEQ((uint16_t)16430u, FrameData.BWW.BearingTrue, "Test (Full Data), BearingTrue should be 16430");
            CHECKEQ((uint16_t)16450u, FrameData.BWW.BearingMagnetic, "Test (Full Data), BearingMagnetic should be 16450");
            CHECKEQ(0, strcmp("POINTA", &FrameData.BWW.FromWaypointID[0]), "Test (Full Data), FromWaypointID should be 'POINTA'");
            CHECKEQ(0, strcmp("POINTB", &FrameData.BWW.ToWaypointID[0]), "Test (Full Data), ToWaypointID should be 'POINTB'");
        }
#endif

#ifdef NMEA0183_DECODE_GGA
        static void TestMethod_GGA(void); static TestRegistrar _reg_TestMethod_GGA("TestMethod_GGA", TestMethod_GGA); static void TestMethod_GGA(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Low Data) ============================================
            const char* const TEST_GGA_LOW_DATA_FRAME = "$GNGGA,001043.00,4404.14036,N,12118.85961,W,1,12,0.98,1113.0,M,-21.3,M*47\r\n";
            for (size_t z = 0; z < strlen(TEST_GGA_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GGA_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GN, FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_GN");
            CHECKEQ(NMEA0183_GGA, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_GGA");
            CHECKEQ((uint8_t)00u, FrameData.GGA.Time.Hour, "Test (Low Data), Time.Hour should be 00");
            CHECKEQ((uint8_t)10u, FrameData.GGA.Time.Minute, "Test (Low Data), Time.Minute should be 10");
            CHECKEQ((uint8_t)43u, FrameData.GGA.Time.Second, "Test (Low Data), Time.Second should be 43");
            CHECKEQ((uint16_t)000u, FrameData.GGA.Time.MilliS, "Test (Low Data), Time.MilliS should be 000");
            CHECKEQ('N', FrameData.GGA.Latitude.Direction, "Test (Low Data), Latitude.Direction should be 'N'");
            CHECKEQ((uint8_t)44u, FrameData.GGA.Latitude.Degree, "Test (Low Data), Latitude.Degree should be 44");
            CHECKEQ(41403600u, FrameData.GGA.Latitude.Minute, "Test (Low Data), Latitude.Minute should be 41403600");
            CHECKEQ('W', FrameData.GGA.Longitude.Direction, "Test (Low Data), Longitude.Direction should be 'W'");
            CHECKEQ((uint8_t)121u, FrameData.GGA.Longitude.Degree, "Test (Low Data), Longitude.Degree should be 121");
            CHECKEQ(188596100u, FrameData.GGA.Longitude.Minute, "Test (Low Data), Longitude.Minute should be 188596100");
            CHECKEQ('1', FrameData.GGA.GPSquality, "Test (Low Data), GPSquality should be '1'");
            CHECKEQ((uint8_t)12u, FrameData.GGA.SatellitesUsed, "Test (Low Data), SatellitesUsed should be 12");
            CHECKEQ((uint16_t)98u, FrameData.GGA.HDOP, "Test (Low Data), HDOP should be 98");
            CHECKEQ((int32_t)111300u, FrameData.GGA.Altitude, "Test (Low Data), Altitude should be 111300");
            CHECKEQ((int32_t)-2130, FrameData.GGA.GeoidSeparation, "Test (Low Data), GeoidSeparation should be -2130");

            //=== Test (Full Data) ===========================================
            const char* const TEST_GGA_FULL_DATA_FRAME = "$GPGGA,002153.000,3342.6618,N,01115.73858,W,1,10,1.2,27.0,M,-34.2,M,,0000*6E\r\n";
            for (size_t z = 0; z < strlen(TEST_GGA_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GGA_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_GGA, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_GGA");
            CHECKEQ((uint8_t)00u, FrameData.GGA.Time.Hour, "Test (Full Data), Time.Hour should be 00");
            CHECKEQ((uint8_t)21u, FrameData.GGA.Time.Minute, "Test (Full Data), Time.Minute should be 21");
            CHECKEQ((uint8_t)53u, FrameData.GGA.Time.Second, "Test (Full Data), Time.Second should be 53");
            CHECKEQ((uint16_t)000u, FrameData.GGA.Time.MilliS, "Test (Full Data), Time.MilliS should be 000");
            CHECKEQ('N', FrameData.GGA.Latitude.Direction, "Test (Full Data), Latitude.Direction should be 'N'");
            CHECKEQ((uint8_t)33u, FrameData.GGA.Latitude.Degree, "Test (Full Data), Latitude.Degree should be 33");
            CHECKEQ(426618000u, FrameData.GGA.Latitude.Minute, "Test (Full Data), Latitude.Minute should be 426618000");
            CHECKEQ('W', FrameData.GGA.Longitude.Direction, "Test (Full Data), Longitude.Direction should be 'W'");
            CHECKEQ((uint8_t)11u, FrameData.GGA.Longitude.Degree, "Test (Full Data), Longitude.Degree should be 11");
            CHECKEQ(157385800u, FrameData.GGA.Longitude.Minute, "Test (Full Data), Longitude.Minute should be 157385800");
            CHECKEQ('1', FrameData.GGA.GPSquality, "Test (Full Data), GPSquality should be '1'");
            CHECKEQ((uint8_t)10u, FrameData.GGA.SatellitesUsed, "Test (Full Data), SatellitesUsed should be 10");
            CHECKEQ((uint16_t)120u, FrameData.GGA.HDOP, "Test (Full Data), HDOP should be 120");
            CHECKEQ((int32_t)2700u, FrameData.GGA.Altitude, "Test (Full Data), Altitude should be 2700");
            CHECKEQ((int32_t)-3420, FrameData.GGA.GeoidSeparation, "Test (Full Data), GeoidSeparation should be -3420");
            CHECKEQ((uint16_t)0xFFFF, FrameData.GGA.AgeOfDiffCorr, "Test (Full Data), AgeOfDiffCorr should be 0xFFFF");
            CHECKEQ((uint16_t)0u, FrameData.GGA.DiffRefStationID, "Test (Full Data), DiffRefStationID should be 0");
        }
#endif

#ifdef NMEA0183_DECODE_GLL
        static void TestMethod_GLL(void); static TestRegistrar _reg_TestMethod_GLL("TestMethod_GLL", TestMethod_GLL); static void TestMethod_GLL(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Low Data) ============================================
            const char* const TEST_GLL_LOW_DATA_FRAME = "$GPGLL,,,,,064512.498,V,N*7B\r\n";
            for (size_t z = 0; z < strlen(TEST_GLL_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GLL_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_GLL, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_GLL");
            CHECKEQ(' ', FrameData.GLL.Latitude.Direction, "Test (Low Data), Latitude.Direction should be ' '");
            CHECKEQ((uint8_t)0xFF, FrameData.GLL.Latitude.Degree, "Test (Low Data), Latitude.Degree should be 0xFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.GLL.Latitude.Minute, "Test (Low Data), Latitude.Minute should be 0xFFFFFFFF");
            CHECKEQ(' ', FrameData.GLL.Longitude.Direction, "Test (Low Data), Longitude.Direction should be ' '");
            CHECKEQ((uint8_t)0xFF, FrameData.GLL.Longitude.Degree, "Test (Low Data), Longitude.Degree should be 0xFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.GLL.Longitude.Minute, "Test (Low Data), Longitude.Minute should be 0xFFFFFFFF");
            CHECKEQ((uint8_t)6u, FrameData.GLL.Time.Hour, "Test (Low Data), Time.Hour should be 06");
            CHECKEQ((uint8_t)45u, FrameData.GLL.Time.Minute, "Test (Low Data), Time.Minute should be 45");
            CHECKEQ((uint8_t)12u, FrameData.GLL.Time.Second, "Test (Low Data), Time.Second should be 12");
            CHECKEQ((uint16_t)498u, FrameData.GLL.Time.MilliS, "Test (Low Data), Time.MilliS should be 498");
            CHECKEQ('V', FrameData.GLL.Status, "Test (Low Data), Status should be 'V'");
            CHECKEQ('N', FrameData.GLL.FAAmode, "Test (Low Data), FAAmode should be 'N'");

            //=== Test (Full Data) ===========================================
            const char* const TEST_GLL_FULL_DATA_FRAME = "$GNGLL,4404.14012,N,12118.85993,W,001037.10,A,A*66\r\n";
            for (size_t z = 0; z < strlen(TEST_GLL_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GLL_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GN, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GN");
            CHECKEQ(NMEA0183_GLL, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_GLL");
            CHECKEQ('N', FrameData.GLL.Latitude.Direction, "Test (Full Data), Latitude.Direction should be 'N'");
            CHECKEQ((uint8_t)44u, FrameData.GLL.Latitude.Degree, "Test (Full Data), Latitude.Degree should be 44");
            CHECKEQ(41401200u, FrameData.GLL.Latitude.Minute, "Test (Full Data), Latitude.Minute should be 41401200");
            CHECKEQ('W', FrameData.GLL.Longitude.Direction, "Test (Full Data), Longitude.Direction should be 'W'");
            CHECKEQ((uint8_t)121u, FrameData.GLL.Longitude.Degree, "Test (Full Data), Longitude.Degree should be 121");
            CHECKEQ(188599300u, FrameData.GLL.Longitude.Minute, "Test (Full Data), Longitude.Minute should be 188599300");
            CHECKEQ((uint8_t)00u, FrameData.GLL.Time.Hour, "Test (Full Data), Time.Hour should be 00");
            CHECKEQ((uint8_t)10u, FrameData.GLL.Time.Minute, "Test (Full Data), Time.Minute should be 10");
            CHECKEQ((uint8_t)37u, FrameData.GLL.Time.Second, "Test (Full Data), Time.Second should be 37");
            CHECKEQ((uint16_t)100u, FrameData.GLL.Time.MilliS, "Test (Full Data), Time.MilliS should be 100");
            CHECKEQ('A', FrameData.GLL.Status, "Test (Full Data), Status should be 'A'");
            CHECKEQ('A', FrameData.GLL.FAAmode, "Test (Full Data), FAAmode should be 'A'");
        }
#endif

#ifdef NMEA0183_DECODE_GSA
        static void TestMethod_GSA(void); static TestRegistrar _reg_TestMethod_GSA("TestMethod_GSA", TestMethod_GSA); static void TestMethod_GSA(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Low Data) ============================================
            const char* const TEST_GSA_LOW_DATA_FRAME = "$GPGSA,A,1,,,,,,,,,,,,,,,*1E\r\n";
            for (size_t z = 0; z < strlen(TEST_GSA_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GSA_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_GSA, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_GSA");
            CHECKEQ('A', FrameData.GSA.Mode1, "Test (Low Data), Mode1 should be 'A'");
            CHECKEQ('1', FrameData.GSA.Mode2, "Test (Low Data), Mode2 should be '1'");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[0], "Test (Low Data), SatelliteIDs[0] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[1], "Test (Low Data), SatelliteIDs[1] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[2], "Test (Low Data), SatelliteIDs[2] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[3], "Test (Low Data), SatelliteIDs[3] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[4], "Test (Low Data), SatelliteIDs[4] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[5], "Test (Low Data), SatelliteIDs[5] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[6], "Test (Low Data), SatelliteIDs[6] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[7], "Test (Low Data), SatelliteIDs[7] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[8], "Test (Low Data), SatelliteIDs[8] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[9], "Test (Low Data), SatelliteIDs[9] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[10], "Test (Low Data), SatelliteIDs[10] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[11], "Test (Low Data), SatelliteIDs[11] should be 0xFF");
            CHECKEQ((uint16_t)0xFFFF, FrameData.GSA.PDOP, "Test (Low Data), PDOP should be 0xFFFF");
            CHECKEQ((uint16_t)0xFFFF, FrameData.GSA.HDOP, "Test (Low Data), HDOP should be 0xFFFF");
            CHECKEQ((uint16_t)0xFFFF, FrameData.GSA.VDOP, "Test (Low Data), VDOP should be 0xFFFF");

            //=== Test (Full Data) ===========================================
            const char* const TEST_GSA_FULL_DATA_FRAME = "$GNGSA,A,3,80,71,73,79,69,,,,,,,,1.83,1.09,1.47*17\r\n";
            for (size_t z = 0; z < strlen(TEST_GSA_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GSA_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GN, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GN");
            CHECKEQ(NMEA0183_GSA, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_GSA");
            CHECKEQ('A', FrameData.GSA.Mode1, "Test (Full Data), Mode1 should be 'A'");
            CHECKEQ('3', FrameData.GSA.Mode2, "Test (Full Data), Mode2 should be '3'");
            CHECKEQ((uint8_t)80u, FrameData.GSA.SatelliteIDs[0], "Test (Full Data), SatelliteIDs[0] should be 80u");
            CHECKEQ((uint8_t)71u, FrameData.GSA.SatelliteIDs[1], "Test (Full Data), SatelliteIDs[1] should be 71u");
            CHECKEQ((uint8_t)73u, FrameData.GSA.SatelliteIDs[2], "Test (Full Data), SatelliteIDs[2] should be 73u");
            CHECKEQ((uint8_t)79u, FrameData.GSA.SatelliteIDs[3], "Test (Full Data), SatelliteIDs[3] should be 79u");
            CHECKEQ((uint8_t)69u, FrameData.GSA.SatelliteIDs[4], "Test (Full Data), SatelliteIDs[4] should be 69u");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[5], "Test (Full Data), SatelliteIDs[5] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[6], "Test (Full Data), SatelliteIDs[6] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[7], "Test (Full Data), SatelliteIDs[7] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[8], "Test (Full Data), SatelliteIDs[8] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[9], "Test (Full Data), SatelliteIDs[9] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[10], "Test (Full Data), SatelliteIDs[10] should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.GSA.SatelliteIDs[11], "Test (Full Data), SatelliteIDs[11] should be 0xFF");
            CHECKEQ((uint16_t)183u, FrameData.GSA.PDOP, "Test (Full Data), PDOP should be 183u");
            CHECKEQ((uint16_t)109u, FrameData.GSA.HDOP, "Test (Full Data), HDOP should be 109u");
            CHECKEQ((uint16_t)147u, FrameData.GSA.VDOP, "Test (Full Data), VDOP should be 147u");
        }
#endif

#ifdef NMEA0183_DECODE_GSV
        static void TestMethod_GSV(void); static TestRegistrar _reg_TestMethod_GSV("TestMethod_GSV", TestMethod_GSV); static void TestMethod_GSV(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Low Data) ============================================
            const char* const TEST_GSV_LOW_DATA_FRAME = "$GPGSV,3,1,12,01,00,000,,02,00,000,,03,00,000,,04,00,000,*7C\r\n";
            for (size_t z = 0; z < strlen(TEST_GSV_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GSV_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_GSV, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_GSV");
            CHECKEQ((uint8_t)3u, FrameData.GSV.TotalSentence, "Test (Low Data), TotalSentence should be 3");
            CHECKEQ((uint8_t)1u, FrameData.GSV.SentenceNumber, "Test (Low Data), SentenceNumber should be 1");
            CHECKEQ((uint8_t)12u, FrameData.GSV.TotalSatellite, "Test (Low Data), TotalSatellite should be 12");
            CHECKEQ((uint8_t)1u, FrameData.GSV.SatView[0].SatelliteID, "Test (Low Data), SatView[0].SatelliteID should be 1");
            CHECKEQ((uint8_t)0u, FrameData.GSV.SatView[0].Elevation, "Test (Low Data), SatView[0].Elevation should be 0");
            CHECKEQ((uint16_t)0u, FrameData.GSV.SatView[0].Azimuth, "Test (Low Data), SatView[0].Azimuth should be 0");
            CHECKEQ((uint8_t)0xFF, FrameData.GSV.SatView[0].SNR, "Test (Low Data), SatView[0].SNR should be 0xFF");
            CHECKEQ((uint8_t)2u, FrameData.GSV.SatView[1].SatelliteID, "Test (Low Data), SatView[1].SatelliteID should be 2");
            CHECKEQ((uint8_t)0u, FrameData.GSV.SatView[1].Elevation, "Test (Low Data), SatView[1].Elevation should be 0");
            CHECKEQ((uint16_t)0u, FrameData.GSV.SatView[1].Azimuth, "Test (Low Data), SatView[1].Azimuth should be 0");
            CHECKEQ((uint8_t)0xFF, FrameData.GSV.SatView[1].SNR, "Test (Low Data), SatView[1].SNR should be 0xFF");
            CHECKEQ((uint8_t)3u, FrameData.GSV.SatView[2].SatelliteID, "Test (Low Data), SatView[2].SatelliteID should be 3");
            CHECKEQ((uint8_t)0u, FrameData.GSV.SatView[2].Elevation, "Test (Low Data), SatView[2].Elevation should be 0");
            CHECKEQ((uint16_t)0u, FrameData.GSV.SatView[2].Azimuth, "Test (Low Data), SatView[2].Azimuth should be 0");
            CHECKEQ((uint8_t)0xFF, FrameData.GSV.SatView[2].SNR, "Test (Low Data), SatView[2].SNR should be 0xFF");
            CHECKEQ((uint8_t)4u, FrameData.GSV.SatView[3].SatelliteID, "Test (Low Data), SatView[3].SatelliteID should be 4");
            CHECKEQ((uint8_t)0u, FrameData.GSV.SatView[3].Elevation, "Test (Low Data), SatView[3].Elevation should be 0");
            CHECKEQ((uint16_t)0u, FrameData.GSV.SatView[3].Azimuth, "Test (Low Data), SatView[3].Azimuth should be 0");
            CHECKEQ((uint8_t)0xFF, FrameData.GSV.SatView[3].SNR, "Test (Low Data), SatView[3].SNR should be 0xFF");

            //=== Test (Full Data) ===========================================
            const char* const TEST_GSV_FULL_DATA_FRAME = "$GPGSV,3,1,10,05,53,303,30,02,30,239,24,13,21,272,23,30,78,155,19*77\r\n";
            for (size_t z = 0; z < strlen(TEST_GSV_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_GSV_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_GSV, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_GSV");
            CHECKEQ((uint8_t)3u, FrameData.GSV.TotalSentence, "Test (Full Data), TotalSentence should be 3");
            CHECKEQ((uint8_t)1u, FrameData.GSV.SentenceNumber, "Test (Full Data), SentenceNumber should be 1");
            CHECKEQ((uint8_t)10u, FrameData.GSV.TotalSatellite, "Test (Full Data), TotalSatellite should be 10");
            CHECKEQ((uint8_t)5u, FrameData.GSV.SatView[0].SatelliteID, "Test (Full Data), SatView[0].SatelliteID should be 5");
            CHECKEQ((uint8_t)53u, FrameData.GSV.SatView[0].Elevation, "Test (Full Data), SatView[0].Elevation should be 53");
            CHECKEQ((uint16_t)303u, FrameData.GSV.SatView[0].Azimuth, "Test (Full Data), SatView[0].Azimuth should be 303");
            CHECKEQ((uint8_t)30u, FrameData.GSV.SatView[0].SNR, "Test (Full Data), SatView[0].SNR should be 30");
            CHECKEQ((uint8_t)2u, FrameData.GSV.SatView[1].SatelliteID, "Test (Full Data), SatView[1].SatelliteID should be 2");
            CHECKEQ((uint8_t)30u, FrameData.GSV.SatView[1].Elevation, "Test (Full Data), SatView[1].Elevation should be 30");
            CHECKEQ((uint16_t)239u, FrameData.GSV.SatView[1].Azimuth, "Test (Full Data), SatView[1].Azimuth should be 239");
            CHECKEQ((uint8_t)24u, FrameData.GSV.SatView[1].SNR, "Test (Full Data), SatView[1].SNR should be 24");
            CHECKEQ((uint8_t)13u, FrameData.GSV.SatView[2].SatelliteID, "Test (Full Data), SatView[2].SatelliteID should be 13");
            CHECKEQ((uint8_t)21u, FrameData.GSV.SatView[2].Elevation, "Test (Full Data), SatView[2].Elevation should be 21");
            CHECKEQ((uint16_t)272u, FrameData.GSV.SatView[2].Azimuth, "Test (Full Data), SatView[2].Azimuth should be 272");
            CHECKEQ((uint8_t)23u, FrameData.GSV.SatView[2].SNR, "Test (Full Data), SatView[2].SNR should be 23");
            CHECKEQ((uint8_t)30u, FrameData.GSV.SatView[3].SatelliteID, "Test (Full Data), SatView[3].SatelliteID should be 30");
            CHECKEQ((uint8_t)78u, FrameData.GSV.SatView[3].Elevation, "Test (Full Data), SatView[3].Elevation should be 78");
            CHECKEQ((uint16_t)155u, FrameData.GSV.SatView[3].Azimuth, "Test (Full Data), SatView[3].Azimuth should be 155");
            CHECKEQ((uint8_t)19u, FrameData.GSV.SatView[3].SNR, "Test (Full Data), SatView[3].SNR should be 19");
        }
#endif

#ifdef NMEA0183_DECODE_RMC
        static void TestMethod_RMC(void); static TestRegistrar _reg_TestMethod_RMC("TestMethod_RMC", TestMethod_RMC); static void TestMethod_RMC(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Low Data) ============================================
            const char* const TEST_RMC_LOW_DATA_FRAME = "$GPRMC,,V,,,,,,,,,,N*53\r\n";
            for (size_t z = 0; z < strlen(TEST_RMC_LOW_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_RMC_LOW_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Low Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Low Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Low Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Low Data), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Low Data), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_RMC, FrameData.SentenceID, "Test (Low Data), SentenceID should be NMEA0183_RMC");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Time.Hour, "Test (Low Data), Time.Hour should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Time.Minute, "Test (Low Data), Time.Minute should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Time.Second, "Test (Low Data), Time.Second should be 0xFF");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Time.MilliS, "Test (Low Data), Time.MilliS should be 0xFFFF");
            CHECKEQ('V', FrameData.RMC.Status, "Test (Low Data), Status should be 'V'");
            CHECKEQ(' ', FrameData.RMC.Latitude.Direction, "Test (Low Data), Latitude.Direction should be ' '");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Latitude.Degree, "Test (Low Data), Latitude.Degree should be 0xFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Latitude.Minute, "Test (Low Data), Latitude.Minute should be 0xFFFFFFFF");
            CHECKEQ(' ', FrameData.RMC.Longitude.Direction, "Test (Low Data), Longitude.Direction should be ' '");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Longitude.Degree, "Test (Low Data), Longitude.Degree should be 0xFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Longitude.Minute, "Test (Low Data), Longitude.Minute should be 0xFFFFFFFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Speed, "Test (Low Data), Speed should be 0xFFFFFFFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Track, "Test (Low Data), Track should be 0xFFFFFFFF");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Date.Day, "Test (Low Data), Date.Day should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Date.Month, "Test (Low Data), Date.Month should be 0xFF");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Date.Year, "Test (Low Data), Date.Year should be 0xFFFF");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Variation.Value, "Test (Low Data), Variation.Value should be 0xFFFF");
            CHECKEQ(' ', FrameData.RMC.Variation.Direction, "Test (Low Data), Variation.Direction should be ' '");
            CHECKEQ('N', FrameData.RMC.FAAmode, "Test (Low Data), FAAmode should be 'N'");
            CHECKEQ(' ', FrameData.RMC.NavigationStatus, "Test (Low Data), NavigationStatus should be ' '");

            //=== Test (Full Data) ============================================
            const char* const TEST_RMC_FULL_DATA_FRAME = "$GPRMC,225446,A,4916.45,N,12311.12,W,000.5,054.7,191194,020.3,E,A,S*7A\r\n";
            for (size_t z = 0; z < strlen(TEST_RMC_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_RMC_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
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

            //=== Test (Old Frame 1) ==========================================
            const char* const TEST_RMC_OLD_FRAME1_FRAME = "$GPRMC,125504.049,A,5542.2389,N,03741.6063,E,0.06,25.82,200906,,,*17\r\n";
            for (size_t z = 0; z < strlen(TEST_RMC_OLD_FRAME1_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_RMC_OLD_FRAME1_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Old Frame 1), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Old Frame 1), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Old Frame 1), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Old Frame 1), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Old Frame 1), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_RMC, FrameData.SentenceID, "Test (Old Frame 1), SentenceID should be NMEA0183_RMC");
            CHECKEQ((uint8_t)12, FrameData.RMC.Time.Hour, "Test (Old Frame 1), Time.Hour should be 12");
            CHECKEQ((uint8_t)55, FrameData.RMC.Time.Minute, "Test (Old Frame 1), Time.Minute should be 55");
            CHECKEQ((uint8_t)04, FrameData.RMC.Time.Second, "Test (Old Frame 1), Time.Second should be 04");
            CHECKEQ((uint16_t)49, FrameData.RMC.Time.MilliS, "Test (Old Frame 1), Time.MilliS should be 49");
            CHECKEQ('A', FrameData.RMC.Status, "Test (Old Frame 1), Status should be 'A'");
            CHECKEQ('N', FrameData.RMC.Latitude.Direction, "Test (Old Frame 1), Latitude.Direction should be 'N'");
            CHECKEQ((uint8_t)55, FrameData.RMC.Latitude.Degree, "Test (Old Frame 1), Latitude.Degree should be 55");
            CHECKEQ(422389000u, FrameData.RMC.Latitude.Minute, "Test (Old Frame 1), Latitude.Minute should be 422389000");
            CHECKEQ('E', FrameData.RMC.Longitude.Direction, "Test (Old Frame 1), Longitude.Direction should be 'E'");
            CHECKEQ((uint8_t)37, FrameData.RMC.Longitude.Degree, "Test (Old Frame 1), Longitude.Degree should be 37");
            CHECKEQ(416063000u, FrameData.RMC.Longitude.Minute, "Test (Old Frame 1), Longitude.Minute should be 416063000");
            CHECKEQ(600u, FrameData.RMC.Speed, "Test (Old Frame 1), Speed should be 600");
            CHECKEQ(258200u, FrameData.RMC.Track, "Test (Old Frame 1), Track should be 258200");
            CHECKEQ((uint8_t)20, FrameData.RMC.Date.Day, "Test (Old Frame 1), Date.Day should be 20");
            CHECKEQ((uint8_t)9, FrameData.RMC.Date.Month, "Test (Old Frame 1), Date.Month should be 09");
            CHECKEQ((uint16_t)6, FrameData.RMC.Date.Year, "Test (Old Frame 1), Date.Year should be 06");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Variation.Value, "Test (Old Frame 1), Variation.Value should be 0xFFFF");
            CHECKEQ(' ', FrameData.RMC.Variation.Direction, "Test (Old Frame 1), Variation.Direction should be ' '");
            CHECKEQ(' ', FrameData.RMC.FAAmode, "Test (Old Frame 1), FAAmode should be ' '");
            CHECKEQ(' ', FrameData.RMC.NavigationStatus, "Test (Old Frame 1), NavigationStatus should be ' '");

            //=== Test (Old Frame 2) ============================================
            const char* const TEST_RMC_OLD_FRAME2_FRAME = "$GPRMC,,V,,,,,,,080907,9.6,E,N*31\r\n";
            for (size_t z = 0; z < strlen(TEST_RMC_OLD_FRAME2_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_RMC_OLD_FRAME2_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Old Frame 2), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Old Frame 2), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Old Frame 2), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Old Frame 2), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GP, FrameData.TalkerID, "Test (Old Frame 2), TalkerID should be NMEA0183_GP");
            CHECKEQ(NMEA0183_RMC, FrameData.SentenceID, "Test (Old Frame 2), SentenceID should be NMEA0183_RMC");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Time.Hour, "Test (Old Frame 2), Time.Hour should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Time.Minute, "Test (Old Frame 2), Time.Minute should be 0xFF");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Time.Second, "Test (Old Frame 2), Time.Second should be 0xFF");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Time.MilliS, "Test (Old Frame 2), Time.MilliS should be 0xFFFF");
            CHECKEQ('V', FrameData.RMC.Status, "Test (Old Frame 2), Status should be 'V'");
            CHECKEQ(' ', FrameData.RMC.Latitude.Direction, "Test (Old Frame 2), Latitude.Direction should be ' '");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Latitude.Degree, "Test (Old Frame 2), Latitude.Degree should be 0xFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Latitude.Minute, "Test (Old Frame 2), Latitude.Minute should be 0xFFFFFFFF");
            CHECKEQ(' ', FrameData.RMC.Longitude.Direction, "Test (Old Frame 2), Longitude.Direction should be ' '");
            CHECKEQ((uint8_t)0xFF, FrameData.RMC.Longitude.Degree, "Test (Old Frame 2), Longitude.Degree should be 0xFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Longitude.Minute, "Test (Old Frame 2), Longitude.Minute should be 0xFFFFFFFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Speed, "Test (Old Frame 2), Speed should be 0xFFFFFFFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Track, "Test (Old Frame 2), Track should be 0xFFFFFFFF");
            CHECKEQ((uint8_t)8, FrameData.RMC.Date.Day, "Test (Old Frame 2), Date.Day should be 8");
            CHECKEQ((uint8_t)9, FrameData.RMC.Date.Month, "Test (Old Frame 2), Date.Month should be 9");
            CHECKEQ((uint16_t)7, FrameData.RMC.Date.Year, "Test (Old Frame 2), Date.Year should be 7");
            CHECKEQ((uint16_t)960, FrameData.RMC.Variation.Value, "Test (Old Frame 2), Variation.Value should be 960");
            CHECKEQ('E', FrameData.RMC.Variation.Direction, "Test (Old Frame 2), Variation.Direction should be 'E'");
            CHECKEQ('N', FrameData.RMC.FAAmode, "Test (Old Frame 2), FAAmode should be 'N'");
            CHECKEQ(' ', FrameData.RMC.NavigationStatus, "Test (Old Frame 2), NavigationStatus should be ' '");

            //=== Test (Old Frame 3) ============================================
            const char* const TEST_RMC_OLD_FRAME3_FRAME = "$GNRMC,131807.00,A,5356.52249,N,02734.00205,E,,,180424,,,A,V*35\r\n";
            for (size_t z = 0; z < strlen(TEST_RMC_OLD_FRAME3_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_RMC_OLD_FRAME3_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Old Frame 3), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Old Frame 3), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Old Frame 3), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Old Frame 3), ParseIsValid should be true");
            CHECKEQ(NMEA0183_GN, FrameData.TalkerID, "Test (Old Frame 3), TalkerID should be NMEA0183_GN");
            CHECKEQ(NMEA0183_RMC, FrameData.SentenceID, "Test (Old Frame 3), SentenceID should be NMEA0183_RMC");
            CHECKEQ((uint8_t)13, FrameData.RMC.Time.Hour, "Test (Old Frame 3), Time.Hour should be 22");
            CHECKEQ((uint8_t)18, FrameData.RMC.Time.Minute, "Test (Old Frame 3), Time.Minute should be 54");
            CHECKEQ((uint8_t)07, FrameData.RMC.Time.Second, "Test (Old Frame 3), Time.Second should be 46");
            CHECKEQ((uint16_t)0, FrameData.RMC.Time.MilliS, "Test (Old Frame 3), Time.MilliS should be 0");
            CHECKEQ('A', FrameData.RMC.Status, "Test (Old Frame 3), Status should be 'A'");
            CHECKEQ('N', FrameData.RMC.Latitude.Direction, "Test (Old Frame 3), Latitude.Direction should be 'N'");
            CHECKEQ((uint8_t)53, FrameData.RMC.Latitude.Degree, "Test (Old Frame 3), Latitude.Degree should be 53");
            CHECKEQ(565224900u, FrameData.RMC.Latitude.Minute, "Test (Old Frame 3), Latitude.Minute should be 565224900");
            CHECKEQ('E', FrameData.RMC.Longitude.Direction, "Test (Old Frame 3), Longitude.Direction should be 'W'");
            CHECKEQ((uint8_t)27, FrameData.RMC.Longitude.Degree, "Test (Old Frame 3), Longitude.Degree should be 27");
            CHECKEQ(340020500u, FrameData.RMC.Longitude.Minute, "Test (Old Frame 3), Longitude.Minute should be 340020500");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Speed, "Test (Old Frame 3), Speed should be 0xFFFFFFFF");
            CHECKEQ(0xFFFFFFFFu, FrameData.RMC.Track, "Test (Old Frame 3), Track should be 0xFFFFFFFF");
            CHECKEQ((uint8_t)18, FrameData.RMC.Date.Day, "Test (Old Frame 3), Date.Day should be 18");
            CHECKEQ((uint8_t)04, FrameData.RMC.Date.Month, "Test (Old Frame 3), Date.Month should be 04");
            CHECKEQ((uint16_t)24, FrameData.RMC.Date.Year, "Test (Old Frame 3), Date.Year should be 24");
            CHECKEQ((uint16_t)0xFFFF, FrameData.RMC.Variation.Value, "Test (Old Frame 3), Variation.Value should be 0xFFFF");
            CHECKEQ(' ', FrameData.RMC.Variation.Direction, "Test (Old Frame 3), Variation.Direction should be ' '");
            CHECKEQ('A', FrameData.RMC.FAAmode, "Test (Old Frame 3), FAAmode should be 'A'");
            CHECKEQ('V', FrameData.RMC.NavigationStatus, "Test (Old Frame 3), NavigationStatus should be 'V'");
        }
#endif
    }
}

int main(void) { return RunAllTests(); }
