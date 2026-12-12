// Unit tests of the NMEA0183 library, ported from the Visual Studio (CppUnitTest) project of Tests/UnitTest: UnitTest_CommunicationsSentences.cpp
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"






namespace NMEA0183test_UnitTest_CommunicationsSentences
{
    namespace Communications_Sentences
    {

#ifdef NMEA0183_DECODE_FSI
        static void TestMethod_FSI(void); static TestRegistrar _reg_TestMethod_FSI("TestMethod_FSI", TestMethod_FSI); static void TestMethod_FSI(void)
        {
            NMEA0183decoder NMEA;
            NMEA0183_DecodedData FrameData;
            eNMEA0183_State CurrentState;
            eERRORRESULT LastError = ERR_OK;

            //=== Test (Full Data) ============================================
            const char* const TEST_FSI_FULL_DATA_FRAME = "$CTFSI,020230,026140,m,5*11\r\n";
            for (size_t z = 0; z < strlen(TEST_FSI_FULL_DATA_FRAME); ++z) (void)NMEA.AddReceivedCharacter(TEST_FSI_FULL_DATA_FRAME[z]);
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_TO_PROCESS, CurrentState, "Test (Full Data), state should be NMEA0183_TO_PROCESS");
            LastError = NMEA.ProcessFrame(&FrameData);
            CHECKEQ(ERR_OK, LastError, "Test (Full Data), error should be ERR_OK");
            CurrentState = NMEA.GetDecoderState();
            CHECKEQ(NMEA0183_WAIT_START, CurrentState, "Test (Full Data), state should be NMEA0183_WAIT_START");
            //--- Test data ---
            CHECKEQ(true, FrameData.ParseIsValid, "Test (Full Data), ParseIsValid should be true");
            CHECKEQ((eNMEA0183_TalkerID)NMEA0183_TALKER_ID('C', 'T'), FrameData.TalkerID, "Test (Full Data), TalkerID should be NMEA0183_CT");
            CHECKEQ(NMEA0183_FSI, FrameData.SentenceID, "Test (Full Data), SentenceID should be NMEA0183_FSI");
            CHECKEQ(20230000u, FrameData.FSI.TxFrequency, "Test (Full Data), TxFrequency should be 20230000");
            CHECKEQ(26140000u, FrameData.FSI.RxFrequency, "Test (Full Data), RxFrequency should be 26140000");
            CHECKEQ('m', FrameData.FSI.Mode, "Test (Full Data), Mode should be 'm'");
            CHECKEQ('5', FrameData.FSI.PowerLevel, "Test (Full Data), PowerLevel should be '5'");
        }
#endif
    }
}

int main(void) { return RunAllTests(); }
