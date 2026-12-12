// Unit tests of the NMEA0183 library for Visual Studio (CppUnitTest): corrections of the version 1.1.0 (robustness, no fix frames, NMEA 4.10 fields, coordinates, GPS class)
// Same tests as the ones of the bench (Tests/test_NMEA0183_Review.cpp)
#include "pch.h"
#include "CppUnitTest.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cctype>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;





namespace NMEA0183test
{
    //-----------------------------------------------------------------------------
    // Build the frame "$<body>*<crc>\r\n" (the checksum is the XOR of the characters between '$' and '*')
    static const char* MakeFrame(const char* body, bool crlf = false)
    {
      static char Frames[8][256];
      static unsigned Index = 0;
      char* Out = Frames[Index++ & 7u];
      uint8_t Crc = 0;
      for (const char* p = body; *p != '\0'; ++p) Crc ^= (uint8_t)*p;
      snprintf(Out, 256, "$%s*%02X%s", body, Crc, crlf ? "\r\n" : "");
      return Out;
    }

    // Feed the characters of a frame in a decoder, returns the error of the last character
    static eERRORRESULT Feed(NMEA0183decoder& decoder, const char* text)
    {
      eERRORRESULT Error = ERR_OK;
      for (const char* p = text; *p != '\0'; ++p) Error = decoder.AddReceivedCharacter(*p);
      return Error;
    }

    //-----------------------------------------------------------------------------
    // Frames with no fix (they are sent by the receivers while they search the satellites)

    //-----------------------------------------------------------------------------
    // NMEA 4.10 and 4.11 fields

    //-----------------------------------------------------------------------------
    // Coordinates

    //-----------------------------------------------------------------------------
    // Frames and checksums

    //-----------------------------------------------------------------------------
    // Short and long frames, no read after the end of a string

    //-----------------------------------------------------------------------------
    // Sentences that the old versions did not decode

    //-----------------------------------------------------------------------------
    // C++ decoder class

    //-----------------------------------------------------------------------------
    // GPS decoder class
    static void Feed(GPSdecoder& gps, const char* text) { for (const char* p = text; *p != '\0'; ++p) (void)gps.ProcessCharacter(*p); }
    // Feed a frame and stop at its end: the flags of new data are only valid for the character that ends the frame
    static void FeedFrame(GPSdecoder& gps, const char* body) { Feed(gps, MakeFrame(body)); (void)gps.ProcessCharacter('\r'); }

    TEST_CLASS(Review_Sentences)
    {
    public:

        TEST_METHOD(Test_NoFixFrames)
        {
          NMEA0183_DecodedData D;
          eERRORRESULT E;

          E = NMEA0183_ProcessLine(MakeFrame("GPGGA,,,,,,0,00,99.99,,,,,,"), &D);
          Assert::IsTrue(E == ERR_OK, L"GGA with no fix is decoded (error 0x?)");
          Assert::IsTrue(D.SentenceID == NMEA0183_GGA, L"GGA with no fix: sentence ID");
          Assert::IsTrue(D.GGA.GPSquality == '0', L"GGA with no fix: quality '0'");
          Assert::IsTrue(D.GGA.SatellitesUsed == 0, L"GGA with no fix: 0 satellite");
          Assert::IsTrue(D.GGA.HDOP == 9999, L"GGA with no fix: HDOP 99.99");
          Assert::IsTrue(D.GGA.Latitude.Minute == NMEA0183_NO_VALUE, L"GGA with no fix: no latitude");
          Assert::IsTrue(D.GGA.Altitude == NMEA0183_NO_VALUE_S32, L"GGA with no fix: no altitude");
          Assert::IsTrue(D.GGA.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE, L"GGA with no fix: no age of the correction");
          Assert::IsTrue(D.GGA.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE, L"GGA with no fix: no reference station");

          E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,"), &D);
          Assert::IsTrue(E == ERR_OK, L"GGA with empty age and reference is decoded (error 0x?)");
          Assert::IsTrue(D.GGA.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE && D.GGA.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE, L"GGA with empty age and reference: no value");

          memset(&D, 0xAA, sizeof(D));
          E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M"), &D);
          Assert::IsTrue(E == ERR_OK, L"GGA without the differential fields is decoded (error 0x?)");
          Assert::IsTrue(D.GGA.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE, L"GGA without the differential fields: no age");
          Assert::IsTrue(D.GGA.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE, L"GGA without the differential fields: no reference station (was left unset)");

          E = NMEA0183_ProcessLine(MakeFrame("GPRMC,,V,,,,,,,,,,N"), &D);
          Assert::IsTrue(E == ERR_OK, L"RMC with no fix is decoded (error 0x?)");
          Assert::IsTrue(D.RMC.Status == 'V' && D.RMC.FAAmode == 'N', L"RMC with no fix: status V, mode N");
          E = NMEA0183_ProcessLine(MakeFrame("GPGLL,,,,,,V,N"), &D);
          Assert::IsTrue(E == ERR_OK && D.GLL.Status == 'V', L"GLL with no fix is decoded (error 0x?)");
          E = NMEA0183_ProcessLine(MakeFrame("GPVTG,,T,,M,,N,,K,N"), &D);
          Assert::IsTrue(E == ERR_OK && D.VTG.FAAmode == 'N', L"VTG with no fix is decoded (error 0x?)");
          E = NMEA0183_ProcessLine(MakeFrame("GPGSA,A,1,,,,,,,,,,,,,,,"), &D);
          Assert::IsTrue(E == ERR_OK && D.GSA.Mode2 == '1', L"GSA with no fix is decoded (error 0x?)");
          E = NMEA0183_ProcessLine(MakeFrame("GPGSV,1,1,00"), &D);
          Assert::IsTrue(E == ERR_OK, L"GSV with no satellite is decoded (error 0x?)");
          Assert::IsTrue(D.GSV.TotalSatellite == 0, L"GSV with no satellite: total 0");
          Assert::IsTrue(D.GSV.SatView[0].SatelliteID == 0xFF && D.GSV.SatView[3].SatelliteID == 0xFF, L"GSV with no satellite: the 4 satellites are cleared");
        }

        TEST_METHOD(Test_Nmea410Fields)
        {
          NMEA0183_DecodedData D;
          eERRORRESULT E;

          E = NMEA0183_ProcessLine(MakeFrame("GPGSV,3,1,11,03,03,111,00,04,15,270,00,06,01,010,00,13,06,292,00,1"), &D);
          Assert::IsTrue(E == ERR_OK, L"GSV 4 satellites with signal ID is decoded (error 0x?)");
          Assert::IsTrue(D.GSV.SatView[3].SatelliteID == 13 && D.GSV.SatView[3].SNR == 0, L"GSV 4 satellites with signal ID: 4th satellite");
          Assert::IsTrue(D.GSV.SignalID == 1, L"GSV 4 satellites with signal ID: signal ID 1");

          E = NMEA0183_ProcessLine(MakeFrame("GPGSV,3,3,11,22,34,150,41,24,48,314,37,3"), &D);
          Assert::IsTrue(E == ERR_OK, L"GSV 2 satellites with signal ID is decoded (error 0x?)");
          Assert::IsTrue(D.GSV.SatView[1].SatelliteID == 24 && D.GSV.SatView[1].SNR == 37, L"GSV 2 satellites with signal ID: 2nd satellite");
          Assert::IsTrue(D.GSV.SatView[2].SatelliteID == 0xFF, L"GSV 2 satellites with signal ID: 3rd satellite is cleared");
          Assert::IsTrue(D.GSV.SignalID == 3, L"GSV 2 satellites with signal ID: signal ID 3");

          E = NMEA0183_ProcessLine(MakeFrame("GPGSV,3,3,11,22,34,150,41,24,48,314,37"), &D);
          Assert::IsTrue(E == ERR_OK, L"GSV 2 satellites without signal ID is decoded (error 0x?)");
          Assert::IsTrue(D.GSV.SignalID == 0xFF, L"GSV without signal ID: no signal ID");

          E = NMEA0183_ProcessLine(MakeFrame("GNGSA,A,3,04,05,,09,12,,,24,,,,,2.5,1.3,2.1,1"), &D);
          Assert::IsTrue(E == ERR_OK, L"GSA with system ID is decoded (error 0x?)");
          Assert::IsTrue(D.GSA.SystemID == 1 && D.GSA.VDOP == 210, L"GSA with system ID: system 1, VDOP 2.10");
          E = NMEA0183_ProcessLine(MakeFrame("GNGSA,A,3,04,05,,09,12,,,24,,,,,2.5,1.3,2.1"), &D);
          Assert::IsTrue(E == ERR_OK && D.GSA.SystemID == 0xFF, L"GSA without system ID is decoded (error 0x?)");

          // Fields left unset by the old versions
          memset(&D, 0xAA, sizeof(D));
          E = NMEA0183_ProcessLine(MakeFrame("GPVTG,054.7,T,034.4,M,005.5,N,010.2,K"), &D);
          Assert::IsTrue(E == ERR_OK && D.VTG.FAAmode == ' ', L"VTG without FAA mode: ' ' (error 0x?)");
          memset(&D, 0xAA, sizeof(D));
          E = NMEA0183_ProcessLine(MakeFrame("GPRMC,225446,A,4916.45,N,12311.12,W,000.5,054.7,191194,020.3,E"), &D);
          Assert::IsTrue(E == ERR_OK && D.RMC.FAAmode == ' ' && D.RMC.NavigationStatus == ' ', L"RMC without FAA mode nor navigation status: ' ' and ' ' (error 0x?)");
          memset(&D, 0xAA, sizeof(D));
          E = NMEA0183_ProcessLine(MakeFrame("GNRMC,225446.00,A,4916.45,N,12311.12,W,000.5,054.7,191194,020.3,E,A"), &D);
          Assert::IsTrue(E == ERR_OK && D.RMC.FAAmode == 'A' && D.RMC.NavigationStatus == ' ', L"RMC with FAA mode only: 'A' and ' ' (error 0x?)");
        }

        TEST_METHOD(Test_Coordinates)
        {
          NMEA0183_DecodedData D;
          double Dd; NMEA0183_DegreeMinute Dm; NMEA0183_DegreeMinuteSeconds Dms;
          NMEA0183_Coordinate C;

          // Only the south and the west are negative
          const char Directions[4] = { 'N', 'E', 'S', 'W' };
          const double Expected[4] = { +61.1298, +61.1298, -61.1298, -61.1298 };
          for (int i = 0; i < 4; ++i)
          {
            C.Direction = Directions[i]; C.Degree = 61; C.Minute = 77880000;
            Assert::IsTrue(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && fabs(Dd - Expected[i]) < 1e-7, L"'?': degrees ?");
            Assert::IsTrue(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && Dm.Degree == (Expected[i] < 0 ? -61 : 61) && fabs(Dm.Minute - 7.788) < 1e-7, L"'?': degrees minutes ? ?");
            Assert::IsTrue(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == (Expected[i] < 0 ? -61 : 61) && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-4, L"'?': degrees minutes seconds ? ? ?");
          }
          C.Direction = ' '; C.Degree = 61; C.Minute = 77880000;
          Assert::IsTrue(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && Dd > 0, L"no direction: positive");
          C.Minute = NMEA0183_NO_VALUE;
          Assert::IsTrue(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR__NO_DATA_AVAILABLE, L"no value: ERR__NO_DATA_AVAILABLE");

          // A minute without decimal part
          eERRORRESULT E = NMEA0183_ProcessLine(MakeFrame("GPGLL,4807,N,01131,E,123519,A,A"), &D);
          Assert::IsTrue(E == ERR_OK, L"GLL with minutes without decimals is decoded (error 0x?)");
          Assert::IsTrue(D.GLL.Latitude.Degree == 48 && D.GLL.Latitude.Minute == 70000000u, L"latitude 4807 = 48 deg 7.0000000' (?)");
          Assert::IsTrue(D.GLL.Longitude.Degree == 11 && D.GLL.Longitude.Minute == 310000000u, L"longitude 01131 = 11 deg 31.0000000' (?)");
        }

        TEST_METHOD(Test_Checksum)
        {
          NMEA0183_DecodedData D;
          Assert::IsTrue(NMEA0183_ProcessLine("$AA*00", &D) == ERR__UNKNOWN_ELEMENT || NMEA0183_ProcessLine("$AA*00", &D) == ERR__PARSE_ERROR, L"valid checksum 00 accepted");
          Assert::IsTrue(NMEA0183_ProcessLine("$AA*ZZ", &D) == ERR__CRC_ERROR, L"checksum 'ZZ' is not hexadecimal: ERR__CRC_ERROR");
          Assert::IsTrue(NMEA0183_ProcessLine("$AA*0", &D) == ERR__CRC_ERROR, L"checksum with one digit: ERR__CRC_ERROR");
          Assert::IsTrue(NMEA0183_ProcessLine("$AA*", &D) == ERR__CRC_ERROR, L"empty checksum: ERR__CRC_ERROR");
          Assert::IsTrue(NMEA0183_ProcessLine("$AA*0G", &D) == ERR__CRC_ERROR, L"checksum '0G': ERR__CRC_ERROR");
          Assert::IsTrue(NMEA0183_ProcessLine("$GPGLL,,,,,,V,N*64", &D) == ERR_OK, L"lower/upper case: uppercase checksum accepted");
          Assert::IsTrue(NMEA0183_ProcessLine("$GPGLL,,,,,,V,N*64\r\n", &D) == ERR_OK, L"line with CR LF accepted");

          // Lower case hexadecimal digits are accepted (find a frame whose checksum has a letter)
          bool Found = false;
          for (int i = 0; (i < 100) && !Found; ++i)
          {
            char Body[64];
            snprintf(Body, sizeof(Body), "GPGLL,,,,,,V,N,%d", i);
            char Lower[80];
            snprintf(Lower, sizeof(Lower), "%s", MakeFrame(Body));
            size_t Len = strlen(Lower);
            if (((Lower[Len - 2] >= 'A') && (Lower[Len - 2] <= 'F')) || ((Lower[Len - 1] >= 'A') && (Lower[Len - 1] <= 'F')))
            {
              Found = true;
              Assert::IsTrue(NMEA0183_ProcessLine(Lower, &D) != ERR__CRC_ERROR, L"upper case checksum '?'");
              Lower[Len - 2] = (char)tolower((unsigned char)Lower[Len - 2]); Lower[Len - 1] = (char)tolower((unsigned char)Lower[Len - 1]);
              Assert::IsTrue(NMEA0183_ProcessLine(Lower, &D) != ERR__CRC_ERROR, L"lower case checksum '?'");
            }
          }
          Assert::IsTrue(Found, L"a frame with a letter in its checksum was found");

          NMEA0183decoder N;
          // A checksum of one digit followed by the end of the frame must not use the digit of the previous frame
          (void)Feed(N, MakeFrame("AA", true));          // Checksum 00 (A xor A)
          Assert::IsTrue(N.GetDecoderState() == NMEA0183_TO_PROCESS, L"first frame ready");
          Assert::IsTrue(N.ProcessFrame(&D) != ERR__CRC_ERROR, L"first frame: checksum 00");
          (void)Feed(N, "$AA*0\r\n");
          Assert::IsTrue(N.GetDecoderState() == NMEA0183_TO_PROCESS, L"second frame ready");
          Assert::IsTrue(N.ProcessFrame(&D) == ERR__CRC_ERROR, L"second frame: one digit of checksum only (the previous digit is not reused)");
        }

        TEST_METHOD(Test_Boundaries)
        {
          NMEA0183_DecodedData D;
          const char* Shorts[] = { "$", "$A", "$A*41", "$GP*00", "$GPGG*0E", "$GPGGA*5F", "$,*2C" };
          for (size_t i = 0; i < sizeof(Shorts) / sizeof(Shorts[0]); ++i)
          {
            char* Heap = (char*)malloc(strlen(Shorts[i]) + 1); // Exact size
            memcpy(Heap, Shorts[i], strlen(Shorts[i]) + 1);
            eERRORRESULT E = NMEA0183_ProcessLine(Heap, &D);
            Assert::IsTrue(E != ERR_OK, L"short frame '?' is refused (error 0x?)");
            free(Heap);
          }

          // The copy of an unknown frame stops at the end of the string
          char Buffer[200];
          memset(Buffer, 0xAA, sizeof(Buffer));
          const char* Frame = MakeFrame("XXZZZ,data,00");
          snprintf(Buffer, sizeof(Buffer), "%s", Frame);
          memset(&D, 0x55, sizeof(D));
          eERRORRESULT E = NMEA0183_ProcessLine(Buffer, &D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN, L"unknown frame: ERR__UNKNOWN_ELEMENT");
          Assert::IsTrue(strcmp(D.Frame, Frame) == 0, L"unknown frame: copied");
          bool Leak = false;
          for (size_t i = strlen(Frame) + 1; i < NMEA0183_FRAME_BUFFER_SIZE; ++i) if ((uint8_t)D.Frame[i] == 0xAA) Leak = true;
          Assert::IsTrue(!Leak, L"unknown frame: nothing after the end of the string is copied");

          // A frame longer than the buffer is refused, and the next frame is decoded
          NMEA0183decoder N;
          char Long[200];
          Long[0] = '$'; memset(&Long[1], 'A', 120); memcpy(&Long[121], "*00\r\n", sizeof("*00\r\n"));
          eERRORRESULT Last = ERR_OK; bool Full = false;
          for (const char* p = Long; *p != '\0'; ++p) { Last = N.AddReceivedCharacter(*p); if (Last == ERR__BUFFER_FULL) Full = true; }
          Assert::IsTrue(Full, L"long frame: ERR__BUFFER_FULL is reported");
          Assert::IsTrue(N.GetDecoderState() == NMEA0183_TO_PROCESS, L"long frame: terminated");
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E == ERR__BUFFER_FULL, L"long frame is not decoded: ERR__BUFFER_FULL (error 0x?)");
          Assert::IsTrue(N.GetDecoderState() == NMEA0183_WAIT_START, L"long frame: the decoder waits for the next frame");
          (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N", true));
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GLL, L"frame after a long one is decoded (error 0x?)");

          // The old content of the buffer does not stay after a shorter frame
          (void)Feed(N, MakeFrame("XXLONG,0123456789012345678901234567890123456789012345678901234567,00", true));
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT, L"long unknown frame");
          (void)Feed(N, MakeFrame("XXSH,1", true));
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT, L"short unknown frame");
          Assert::IsTrue(strcmp(D.Frame, MakeFrame("XXSH,1")) == 0, L"the short unknown frame does not contain the end of the previous one ('?')");

          // Characters that come while a frame waits to be processed do not change its checksum
          (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N", true));
          Assert::IsTrue(N.GetDecoderState() == NMEA0183_TO_PROCESS, L"frame ready");
          (void)Feed(N, "xyz");
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E == ERR_OK, L"frame ready and characters before the processing: still valid (error 0x?)");
          (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N", true));
          (void)Feed(N, "*12");                      // A new checksum field does not replace the one of the frame that waits
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E == ERR_OK, L"frame ready and a '*' before the processing: still valid (error 0x?)");

          // A frame that fills the buffer exactly has no room for its end: it is refused
          char Exact[NMEA0183_FRAME_BUFFER_SIZE + 3];
          Exact[0] = '$'; memset(&Exact[1], 'A', NMEA0183_FRAME_BUFFER_SIZE - 1); memcpy(&Exact[NMEA0183_FRAME_BUFFER_SIZE], "\r", sizeof("\r"));
          Last = ERR_OK;
          for (const char* p = Exact; *p != '\0'; ++p) Last = N.AddReceivedCharacter(*p);
          Assert::IsTrue(Last == ERR_OK && N.GetDecoderState() == NMEA0183_TO_PROCESS, L"frame with the size of the buffer: ready (error 0x?)");
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E == ERR__BUFFER_FULL, L"frame with the size of the buffer is refused: ERR__BUFFER_FULL (error 0x?)");
          Exact[NMEA0183_FRAME_BUFFER_SIZE - 1] = '\r'; Exact[NMEA0183_FRAME_BUFFER_SIZE] = '\0';  // One character less: room for the end
          for (const char* p = Exact; *p != '\0'; ++p) Last = N.AddReceivedCharacter(*p);
          E = N.ProcessFrame(&D);
          Assert::IsTrue(E != ERR__BUFFER_FULL, L"frame one character shorter than the buffer is not refused for its size (error 0x?)");

          // A talker is two characters
          E = NMEA0183_ProcessLine(MakeFrame("A,1,2"), &D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT && D.TalkerID == 0 && D.SentenceID == NMEA0183_UNKNOWN, L"address of 1 character: no talker, unknown sentence (error 0x?)");
        }

        TEST_METHOD(Test_Sentences)
        {
          NMEA0183_DecodedData D;
          eERRORRESULT E = NMEA0183_ProcessLine(MakeFrame("SDDBS,12.3,f,3.75,M,2.05,F"), &D);
          Assert::IsTrue(E == ERR_OK, L"DBS is decoded (error 0x?)");
          Assert::IsTrue(D.SentenceID == NMEA0183_DBS && D.TalkerID == NMEA0183_TALKER_ID('S', 'D'), L"DBS: ID");
          Assert::IsTrue(D.DBS.DepthFeet == 12300 && D.DBS.DepthMeter == 3750 && D.DBS.DepthFathom == 2050, L"DBS: depths");
          Assert::IsTrue(NMEA0183_DBS == NMEA0183_SENTENCE_ID('D', 'B', 'S'), L"DBS has the ID 'DBS'");

          // An address field of 6 characters is not a known sentence
          E = NMEA0183_ProcessLine(MakeFrame("GPGGAX,123519"), &D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN && D.TalkerID == NMEA0183_GP, L"address of 6 characters: unknown sentence (error 0x?)");
          E = NMEA0183_ProcessLine(MakeFrame("GPGG,123519"), &D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN, L"address of 4 characters: unknown sentence (error 0x?)");

          // The units that are not the expected ones are refused (an empty unit is accepted)
          E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,X,46.9,M"), &D);
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GGA with altitude unit 'X': ERR__PARSE_ERROR (error 0x?)");
          E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,X"), &D);
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GGA with geoid separation unit 'X': ERR__PARSE_ERROR (error 0x?)");

          // Negative numbers and numbers that overflow do not break the decoder
          E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,-12.34,M,-5.67,M"), &D);
          Assert::IsTrue(E == ERR_OK && D.GGA.Altitude == -1234 && D.GGA.GeoidSeparation == -567, L"GGA with negative altitude and geoid separation: ?, ?");
          E = NMEA0183_ProcessLine(MakeFrame("GPVTG,99999999999999999999.99999,T,,M,,N,,K"), &D);
          Assert::IsTrue(E == ERR_OK, L"VTG with a huge number is decoded (error 0x?)");
        }

        TEST_METHOD(Test_DecoderClass)
        {
          NMEA0183decoder N;
          NMEA0183_DecodedData D;
          Assert::IsTrue(N.IsFrameReadyToProcess() == false, L"no frame ready at start");
          (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N"));
          Assert::IsTrue(N.IsFrameReadyToProcess() == false, L"frame without end: not ready");
          (void)N.AddReceivedCharacter('\r');
          Assert::IsTrue(N.IsFrameReadyToProcess() == true, L"frame with end: ready");
          Assert::IsTrue(N.ProcessFrame(&D) == ERR_OK, L"frame processed");
          Assert::IsTrue(N.IsFrameReadyToProcess() == false, L"frame processed: not ready");

          // Whole line: with and without terminator, the character decoder is not used
          Assert::IsTrue(N.ProcessLine(MakeFrame("GPGLL,,,,,,V,N"), &D) == ERR_OK && D.SentenceID == NMEA0183_GLL, L"ProcessLine without terminator");
          Assert::IsTrue(N.ProcessLine(MakeFrame("GPGLL,,,,,,V,N", true), &D) == ERR_OK && D.SentenceID == NMEA0183_GLL, L"ProcessLine with terminator");
          (void)Feed(N, "$GPGLL,,,,");
          Assert::IsTrue(N.ProcessLine(MakeFrame("GPGLL,,,,,,V,N"), &D) == ERR_OK, L"ProcessLine does not use the frame in progress");
          (void)Feed(N, ",,V,N*64\r");
          Assert::IsTrue(N.ProcessFrame(&D) == ERR_OK, L"the frame in progress is still decoded after ProcessLine");

          // Coordinates of the class
          NMEA0183_Coordinate C; C.Direction = 'N'; C.Degree = 48; C.Minute = 70380000; double Dd = 0;
          Assert::IsTrue(N.CoordinateToDegree(C, &Dd) == ERR_OK && fabs(Dd - 48.1173) < 1e-6, L"class CoordinateToDegree: ?");
        }

        TEST_METHOD(Test_GpsDecoder)
        {
          GPSdecoder G;
          Assert::IsTrue(!G.IsNewTimeAvailable() && !G.IsNewDateAvailable() && !G.IsNewLatitudeAvailable() && !G.IsNewLongitudeAvailable(), L"nothing new at start");
          Assert::IsTrue(isnan(G.GetLatitudeInDegree()) && isnan(G.GetSpeedInKnots()) && isnan(G.GetTrackInDegree()) && isnan(G.GetHDOP()) && isnan(G.GetAltitudeInMeter()), L"no value at start: NaN");

          // A frame with a bad checksum changes nothing
          Feed(G, "$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*00\r\n");
          Assert::IsTrue(!G.IsNewLatitudeAvailable() && !G.IsNewTimeAvailable(), L"bad checksum: nothing new");

          // RMC
          FeedFrame(G, "GPRMC,123519.250,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W");
          Assert::IsTrue(G.IsNewLatitudeAvailable() && fabs(G.GetLatitudeInDegree() - 48.1173) < 1e-6, L"RMC: latitude N is positive (?)");
          Assert::IsTrue(G.IsNewLongitudeAvailable() && fabs(G.GetLongitudeInDegree() - 11.516667) < 1e-6, L"RMC: longitude E is positive (?)");
          Assert::IsTrue(G.IsNewSpeedAvailable() && fabs(G.GetSpeedInKnots() - 22.4) < 1e-6, L"RMC: speed ?");
          Assert::IsTrue(G.IsNewTrackAvailable() && fabs(G.GetTrackInDegree() - 84.4) < 1e-6, L"RMC: track ?");
          Assert::IsTrue(G.IsNewTimeAvailable() && G.GetTime().Hour == 12 && G.GetTime().Minute == 35 && G.GetTime().Second == 19 && G.GetTime().MilliS == 250, L"RMC: time 12:35:19.250");
          Assert::IsTrue(G.IsNewDateAvailable() && G.GetDate().Day == 23 && G.GetDate().Month == 3 && G.GetDate().Year == 1994, L"RMC: date 23/03/1994 (the year of the RMC sentence has 2 digits)");
          NMEA0183_DegreeMinute Lon = G.GetLongitudeInDegreeMinute();
          Assert::IsTrue(Lon.Degree == 11 && fabs(Lon.Minute - 31.0) < 1e-6, L"longitude in degrees minutes uses the longitude (? ?)");
          NMEA0183_DegreeMinuteSeconds LonS = G.GetLongitudeInDegreeMinuteSeconds();
          Assert::IsTrue(LonS.Degree == 11 && LonS.Minute == 31, L"longitude in degrees minutes seconds uses the longitude (? ?)");

          // The new data flags are for the last character: a frame of another kind does not keep them
          FeedFrame(G, "GPGLL,3723.2475,S,12158.3416,W,161229.487,A,A");
          Assert::IsTrue(G.IsNewLatitudeAvailable() && G.GetLatitudeInDegree() < 0 && fabs(G.GetLatitudeInDegree() + 37.387458) < 1e-5, L"GLL: latitude S is negative (?)");
          Assert::IsTrue(G.GetLongitudeInDegree() < 0, L"GLL: longitude W is negative (?)");
          Assert::IsTrue(!G.IsNewSpeedAvailable() && !G.IsNewTrackAvailable() && !G.IsNewDateAvailable(), L"GLL: speed, track and date are not new");
          Assert::IsTrue(G.IsNewTimeAvailable() && G.GetTime().Hour == 16, L"GLL: time 16:12:29");

          // GGA
          FeedFrame(G, "GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
          Assert::IsTrue(G.IsNewAltitudeAvailable() && fabs(G.GetAltitudeInMeter() - 545.4) < 1e-6, L"GGA: altitude ?");
          Assert::IsTrue(G.IsNewHDOPAvailable() && fabs(G.GetHDOP() - 0.9) < 1e-6, L"GGA: HDOP ?");

          // GGA gives its own time
          FeedFrame(G, "GPGGA,093000,4807.038,N,01131.000,E,1,08,,545.4,M,46.9,M,,");
          Assert::IsTrue(G.IsNewTimeAvailable() && G.GetTime().Hour == 9 && G.GetTime().Minute == 30 && G.GetTime().Second == 0, L"GGA: time 09:30:00");
          Assert::IsTrue(!G.IsNewHDOPAvailable() && isnan(G.GetHDOP()), L"GGA with an empty HDOP: no HDOP");

          // A frame in error is not used, even if its first fields are valid
          FeedFrame(G, "GPGGA,101010,3000.000,N,00500.000,E,1,08,0.9,100.0,X,46.9,M,,");
          Assert::IsTrue(!G.IsNewTimeAvailable() && !G.IsNewLatitudeAvailable() && !G.IsNewLongitudeAvailable() && !G.IsNewAltitudeAvailable(), L"frame in error: nothing new");
          Assert::IsTrue(G.GetTime().Hour == 9 && fabs(G.GetLatitudeInDegree() - 48.1173) < 1e-6, L"frame in error: the previous time and latitude are kept");

          // ZDA
          FeedFrame(G, "GPZDA,201530.00,04,07,2002,00,00");
          Assert::IsTrue(G.IsNewTimeAvailable() && G.GetTime().Hour == 20 && G.GetTime().Minute == 15 && G.GetTime().Second == 30, L"ZDA: time 20:15:30");
          Assert::IsTrue(G.IsNewDateAvailable() && G.GetDate().Day == 4 && G.GetDate().Month == 7 && G.GetDate().Year == 2002, L"ZDA: date 04/07/2002");

          // RMC with no fix: nothing new
          FeedFrame(G, "GPRMC,,V,,,,,,,,,,N");
          Assert::IsTrue(!G.IsNewTimeAvailable() && !G.IsNewDateAvailable() && !G.IsNewSpeedAvailable() && !G.IsNewTrackAvailable() && !G.IsNewLatitudeAvailable(), L"RMC with no fix: nothing new");
          Assert::IsTrue(isnan(G.GetSpeedInKnots()) && isnan(G.GetTrackInDegree()) && isnan(G.GetLatitudeInDegree()) && isnan(G.GetLongitudeInDegree()), L"RMC with no fix: no value");

          // No fix: no new data, and the values are no more available
          FeedFrame(G, "GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
          FeedFrame(G, "GPGGA,,,,,,0,00,99.99,,,,,,");
          Assert::IsTrue(isnan(G.GetLatitudeInDegree()) && isnan(G.GetLongitudeInDegree()) && isnan(G.GetAltitudeInMeter()), L"GGA with no fix: the position and the altitude are not available");
          Assert::IsTrue(!G.IsNewLatitudeAvailable() && !G.IsNewLongitudeAvailable() && !G.IsNewAltitudeAvailable() && !G.IsNewTimeAvailable(), L"GGA with no fix: no new position, altitude nor time");
          Assert::IsTrue(G.IsNewHDOPAvailable() && fabs(G.GetHDOP() - 99.99) < 1e-6, L"GGA with no fix: HDOP 99.99");
          FeedFrame(G, "GPGSA,A,1,,,,,,,,,,,,,,,");
          Assert::IsTrue(!G.IsNewHDOPAvailable() && isnan(G.GetHDOP()), L"GSA with no HDOP: not available");

          // Flags are cleared at each character
          FeedFrame(G, "GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
          Assert::IsTrue(G.IsNewLatitudeAvailable() && G.IsNewHDOPAvailable(), L"new data after the end of a frame");
          Feed(G, "\n");
          Assert::IsTrue(!G.IsNewLatitudeAvailable() && !G.IsNewHDOPAvailable(), L"the flags are cleared by the next character");

          // Cardinal directions
          Assert::IsTrue(strcmp(G.TrackToCardinal(0.0), "N") == 0, L"0 = N");
          Assert::IsTrue(strcmp(G.TrackToCardinal(11.0), "N") == 0, L"11 = N");
          Assert::IsTrue(strcmp(G.TrackToCardinal(12.0), "NNE") == 0, L"12 = NNE");
          Assert::IsTrue(strcmp(G.TrackToCardinal(90.0), "E") == 0, L"90 = E");
          Assert::IsTrue(strcmp(G.TrackToCardinal(180.0), "S") == 0, L"180 = S");
          Assert::IsTrue(strcmp(G.TrackToCardinal(270.0), "W") == 0, L"270 = W");
          Assert::IsTrue(strcmp(G.TrackToCardinal(348.0), "NNW") == 0, L"348 = NNW");
          Assert::IsTrue(strcmp(G.TrackToCardinal(359.9), "N") == 0, L"359.9 = N");
          Assert::IsTrue(strcmp(G.TrackToCardinal(-90.0), "W") == 0, L"-90 = W");
          Assert::IsTrue(strcmp(G.TrackToCardinal(450.0), "E") == 0, L"450 = E");
          Assert::IsTrue(G.TrackToCardinal(NAN) != NULL && G.TrackToCardinal(NAN)[0] == '\0', L"NaN = empty string");
          Assert::IsTrue(G.TrackToCardinal(INFINITY) != NULL && G.TrackToCardinal(INFINITY)[0] == '\0', L"infinity = empty string");
        }
    };
}
