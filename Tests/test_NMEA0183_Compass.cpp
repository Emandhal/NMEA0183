// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_CompassSentences.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_CompassSentences
{
    namespace Compass_Sentences
    {

#ifdef NMEA0183_DECODE_VTG
        static void TestMethod_VTG(void); static TestRegistrar _reg_TestMethod_VTG("TestMethod_VTG", TestMethod_VTG); static void TestMethod_VTG(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_VTG_FULL_DATA_FRAME = "$HCVTG,220.86,T,,M,2.550,N,4.724,K,A*28\r\n";
            for (size_t z = 0; z < strlen(TEST_VTG_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_VTG_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('H', 'C'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_HC");
            CHECKEQ(NMEA0183_VTG, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_VTG");
            CHECKEQ((uint32_t)2208600u, FrameData.VTG.CourseTrue, "Test (Full Data), CourseTrue should be 2208600");
            CHECKEQ((uint32_t)0xFFFFFFFF, FrameData.VTG.CourseMagnetic, "Test (Full Data), CourseMagnetic should be 0xFFFFFFFF");
            CHECKEQ((uint32_t)25500u, FrameData.VTG.SpeedKnots, "Test (Full Data), SpeedKnots should be 25500");
            CHECKEQ((uint32_t)47240u, FrameData.VTG.SpeedKmHr, "Test (Full Data), SpeedKmHr should be 47240");
            CHECKEQ('A', FrameData.VTG.FAAmode, "Test (Full Data), FAAmode should be 'A'");
        }
#endif
    }
}

int main(void) { return RunAllTests(); }
