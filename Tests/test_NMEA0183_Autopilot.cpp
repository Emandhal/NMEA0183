// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_AutopilotSentences.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_AutopilotSentences
{
    namespace Autopilot_Sentences
    {

#ifdef NMEA0183_DECODE_APB
        static void TestMethod_APB(void); static TestRegistrar _reg_TestMethod_APB("TestMethod_APB", TestMethod_APB); static void TestMethod_APB(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_APB_FULL_DATA_FRAME = "$AGAPB,A,A,0.10,R,N,V,V,011,M,DEST,011,M,011,M*2D\r\n";
            for (size_t z = 0; z < strlen(TEST_APB_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_APB_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('A', 'G'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_AG");
            CHECKEQ(NMEA0183_APB, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_APB");
            CHECKEQ('A', FrameData.APB.Status1, "Test (Full Data), Status1 should be 'A'");
            CHECKEQ('A', FrameData.APB.Status2, "Test (Full Data), Status2 should be 'A'");
            CHECKEQ((int32_t)1000, FrameData.APB.MagnitudeXTE, "Test (Full Data), MagnitudeXTE should be 1000");
            CHECKEQ('R', FrameData.APB.DirectionSteer, "Test (Full Data), DirectionSteer should be 'R'");
            CHECKEQ('N', FrameData.APB.XTEunit, "Test (Full Data), XTEunit should be 'N'");
            CHECKEQ('V', FrameData.APB.ArrivalStatus, "Test (Full Data), ArrivalStatus should be 'V'");
            CHECKEQ('V', FrameData.APB.PassedWaypoint, "Test (Full Data), PassedWaypoint should be 'V'");
            CHECKEQ((uint16_t)1100u, FrameData.APB.BearingOriginToDest, "Test (Full Data), BearingOriginToDest should be 1100");
            CHECKEQ('M', FrameData.APB.BearingOtoDunit, "Test (Full Data), BearingOtoDunit should be 'M'");
            CHECKEQ(0, strncmp("DEST", &FrameData.APB.WaypointID[0], strlen(FrameData.APB.WaypointID)), "Test (Full Data), WaypointID should be 'DEST'");
            CHECKEQ((uint16_t)1100u, FrameData.APB.BearingCurPosToDest, "Test (Full Data), BearingCurPosToDest should be 1100");
            CHECKEQ('M', FrameData.APB.BearingCPtoDunit, "Test (Full Data), BearingCPtoDunit should be 'M'");
            CHECKEQ((uint16_t)1100u, FrameData.APB.HeadingToSteerToDest, "Test (Full Data), HeadingToSteerToDest should be 1100");
            CHECKEQ('M', FrameData.APB.H2StoDunit, "Test (Full Data), H2StoDunit should be 'M'");
            CHECKEQ(' ', FrameData.APB.FAAmode, "Test (Full Data), FAAmode should be ' '");
        }
#endif

#ifdef NMEA0183_DECODE_BEC
        static void TestMethod_BEC(void); static TestRegistrar _reg_TestMethod_BEC("TestMethod_BEC", TestMethod_BEC); static void TestMethod_BEC(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_BEC_FULL_DATA_FRAME = "$AGBEC,220516,5130.02,N,00046.34,W,213.8,T,218.0,M,0004.6,N,EGLM*22\r\n";
            for (size_t z = 0; z < strlen(TEST_BEC_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_BEC_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('A', 'G'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_AG");
            CHECKEQ(NMEA0183_BEC, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_BEC");
            CHECKEQ((uint8_t)22, FrameData.BEC.Time.Hour, "Test (Full Data), Time.Hour should be 22");
            CHECKEQ((uint8_t)05, FrameData.BEC.Time.Minute, "Test (Full Data), Time.Minute should be 05");
            CHECKEQ((uint8_t)16, FrameData.BEC.Time.Second, "Test (Full Data), Time.Second should be 16");
            CHECKEQ((uint16_t)0xFFFF, FrameData.BEC.Time.MilliS, "Test (Full Data), Time.MilliS should be 0xFFFF");
            CHECKEQ('N', FrameData.BEC.WaypointLat.Direction, "Test (Full Data), WaypointLat.Direction should be 'N'");
            CHECKEQ((uint8_t)51, FrameData.BEC.WaypointLat.Degree, "Test (Full Data), WaypointLat.Degree should be 49");
            CHECKEQ(300200000u, FrameData.BEC.WaypointLat.Minute, "Test (Full Data), WaypointLat.Minute should be 300200000");
            CHECKEQ('W', FrameData.BEC.WaypointLong.Direction, "Test (Full Data), WaypointLong.Direction should be 'W'");
            CHECKEQ((uint8_t)0, FrameData.BEC.WaypointLong.Degree, "Test (Full Data), WaypointLong.Degree should be 0");
            CHECKEQ(463400000u, FrameData.BEC.WaypointLong.Minute, "Test (Full Data), WaypointLong.Minute should be 463400000");
            CHECKEQ((uint16_t)21380u, FrameData.BEC.BearingTrue, "Test (Full Data), BearingTrue should be 21380");
            CHECKEQ((uint16_t)21800u, FrameData.BEC.BearingMagnetic, "Test (Full Data), BearingMagnetic should be 21800");
            CHECKEQ(46000u, FrameData.BEC.Distance, "Test (Full Data), Distance should be 46000");
            CHECKEQ(0, strncmp("EGLM", &FrameData.BEC.WaypointID[0], strlen(FrameData.BEC.WaypointID)), "Test (Full Data), WaypointID should be 'DEST'");
        }
#endif
    }
}

int main(void) { return RunAllTests(); }
