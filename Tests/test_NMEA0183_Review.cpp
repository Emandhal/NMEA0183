// Tests of the corrections of the version 1.1.0 of the NMEA0183 library (audit of 15/11/2026): robustness of the decoder, no fix frames, NMEA 4.10 fields, conversions of coordinates and GPS class.
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"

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
static void NoFixFrames(void)
{
  NMEA0183_DecodedData D;
  eERRORRESULT E;

  E = NMEA0183_ProcessLine(MakeFrame("GPGGA,,,,,,0,00,99.99,,,,,,"), &D);
  CHECK(E == ERR_OK, "GGA with no fix is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SentenceID == NMEA0183_GGA, "GGA with no fix: sentence ID");
  CHECK(D.GGA.GPSquality == '0', "GGA with no fix: quality '0'");
  CHECK(D.GGA.SatellitesUsed == 0, "GGA with no fix: 0 satellite");
  CHECK(D.GGA.HDOP == 9999, "GGA with no fix: HDOP 99.99");
  CHECK(D.GGA.Latitude.Minute == NMEA0183_NO_VALUE, "GGA with no fix: no latitude");
  CHECK(D.GGA.Altitude == NMEA0183_NO_VALUE_S32, "GGA with no fix: no altitude");
  CHECK(D.GGA.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE, "GGA with no fix: no age of the correction");
  CHECK(D.GGA.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE, "GGA with no fix: no reference station");

  E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,"), &D);
  CHECK(E == ERR_OK, "GGA with empty age and reference is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GGA.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE && D.GGA.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE, "GGA with empty age and reference: no value");

  memset(&D, 0xAA, sizeof(D));
  E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M"), &D);
  CHECK(E == ERR_OK, "GGA without the differential fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GGA.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE, "GGA without the differential fields: no age");
  CHECK(D.GGA.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE, "GGA without the differential fields: no reference station (was left unset)");

  E = NMEA0183_ProcessLine(MakeFrame("GPRMC,,V,,,,,,,,,,N"), &D);
  CHECK(E == ERR_OK, "RMC with no fix is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RMC.Status == 'V' && D.RMC.FAAmode == 'N', "RMC with no fix: status V, mode N");
  E = NMEA0183_ProcessLine(MakeFrame("GPGLL,,,,,,V,N"), &D);
  CHECK(E == ERR_OK && D.GLL.Status == 'V', "GLL with no fix is decoded (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GPVTG,,T,,M,,N,,K,N"), &D);
  CHECK(E == ERR_OK && D.VTG.FAAmode == 'N', "VTG with no fix is decoded (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GPGSA,A,1,,,,,,,,,,,,,,,"), &D);
  CHECK(E == ERR_OK && D.GSA.Mode2 == '1', "GSA with no fix is decoded (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,1,1,00"), &D);
  CHECK(E == ERR_OK, "GSV with no satellite is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GSV.TotalSatellite == 0, "GSV with no satellite: total 0");
  CHECK(D.GSV.SatView[0].SatelliteID == 0xFF && D.GSV.SatView[3].SatelliteID == 0xFF, "GSV with no satellite: the 4 satellites are cleared");
}
static TestRegistrar _reg_NoFixFrames("NoFixFrames", NoFixFrames);

//-----------------------------------------------------------------------------
// NMEA 4.10 and 4.11 fields
static void Nmea410Fields(void)
{
  NMEA0183_DecodedData D;
  eERRORRESULT E;

  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,3,1,11,03,03,111,00,04,15,270,00,06,01,010,00,13,06,292,00,1"), &D);
  CHECK(E == ERR_OK, "GSV 4 satellites with signal ID is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GSV.SatView[3].SatelliteID == 13 && D.GSV.SatView[3].SNR == 0, "GSV 4 satellites with signal ID: 4th satellite");
  CHECK(D.GSV.SignalID == 1, "GSV 4 satellites with signal ID: signal ID 1");

  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,3,3,11,22,34,150,41,24,48,314,37,3"), &D);
  CHECK(E == ERR_OK, "GSV 2 satellites with signal ID is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GSV.SatView[1].SatelliteID == 24 && D.GSV.SatView[1].SNR == 37, "GSV 2 satellites with signal ID: 2nd satellite");
  CHECK(D.GSV.SatView[2].SatelliteID == 0xFF, "GSV 2 satellites with signal ID: 3rd satellite is cleared");
  CHECK(D.GSV.SignalID == 3, "GSV 2 satellites with signal ID: signal ID 3");

  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,3,3,11,22,34,150,41,24,48,314,37"), &D);
  CHECK(E == ERR_OK, "GSV 2 satellites without signal ID is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GSV.SignalID == 0xFF, "GSV without signal ID: no signal ID");

  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,1,1,00,1"), &D);
  CHECK(E == ERR_OK && D.GSV.TotalSatellite == 0 && D.GSV.SignalID == 1, "GSV with no satellite and signal ID 1 (error 0x%X)", (unsigned)E);
  for (size_t z = 0; z < NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES; ++z)
    CHECK(D.GSV.SatView[z].SatelliteID == 0xFF, "GSV with no satellite: slot %u is cleared", (unsigned)z);

  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,1,1,00,0"), &D);
  CHECK(E == ERR_OK && D.GSV.SignalID == 0, "GSV with no satellite: signal ID 0 is not a missing ID");

  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,1,1,01,1"), &D);
  CHECK(E == ERR__PARSE_ERROR, "GSV with a truncated first satellite: its ID is not a signal ID");

  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,1,1,05,01,,,,02,,,,03,,,,04,,,,05,,,"), &D);
  CHECK(E == ERR__PARSE_ERROR, "GSV with a fifth satellite in one sentence is refused");

  E = NMEA0183_ProcessLine(MakeFrame("GNGSA,A,3,04,05,,09,12,,,24,,,,,2.5,1.3,2.1,1"), &D);
  CHECK(E == ERR_OK, "GSA with system ID is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GSA.SystemID == 1 && D.GSA.VDOP == 210, "GSA with system ID: system 1, VDOP 2.10");
  E = NMEA0183_ProcessLine(MakeFrame("GNGSA,A,3,04,05,,09,12,,,24,,,,,2.5,1.3,2.1"), &D);
  CHECK(E == ERR_OK && D.GSA.SystemID == 0xFF, "GSA without system ID is decoded (error 0x%X)", (unsigned)E);

  // Fields left unset by the old versions
  memset(&D, 0xAA, sizeof(D));
  E = NMEA0183_ProcessLine(MakeFrame("GPVTG,054.7,T,034.4,M,005.5,N,010.2,K"), &D);
  CHECK(E == ERR_OK && D.VTG.FAAmode == ' ', "VTG without FAA mode: ' ' (error 0x%X)", (unsigned)E);
  memset(&D, 0xAA, sizeof(D));
  E = NMEA0183_ProcessLine(MakeFrame("GPRMC,225446,A,4916.45,N,12311.12,W,000.5,054.7,191194,020.3,E"), &D);
  CHECK(E == ERR_OK && D.RMC.FAAmode == ' ' && D.RMC.NavigationStatus == ' ', "RMC without FAA mode nor navigation status: ' ' and ' ' (error 0x%X)", (unsigned)E);
  memset(&D, 0xAA, sizeof(D));
  E = NMEA0183_ProcessLine(MakeFrame("GNRMC,225446.00,A,4916.45,N,12311.12,W,000.5,054.7,191194,020.3,E,A"), &D);
  CHECK(E == ERR_OK && D.RMC.FAAmode == 'A' && D.RMC.NavigationStatus == ' ', "RMC with FAA mode only: 'A' and ' ' (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Nmea410Fields("Nmea410Fields", Nmea410Fields);

//-----------------------------------------------------------------------------
// Coordinates
static void Coordinates(void)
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
    CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && fabs(Dd - Expected[i]) < 1e-7, "'%c': degrees %.4f", Directions[i], Dd);
    CHECK(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && Dm.Degree == (Expected[i] < 0 ? -61 : 61) && fabs(Dm.Minute - 7.788) < 1e-7, "'%c': degrees minutes %d %.3f", Directions[i], Dm.Degree, Dm.Minute);
    CHECK(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == (Expected[i] < 0 ? -61 : 61) && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-4, "'%c': degrees minutes seconds %d %d %.2f", Directions[i], Dms.Degree, Dms.Minute, Dms.Seconds);
  }
  C.Direction = ' '; C.Degree = 61; C.Minute = 77880000;
  CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && Dd > 0, "no direction: positive");
  C.Minute = NMEA0183_NO_VALUE;
  CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR__NO_DATA_AVAILABLE, "no value: ERR__NO_DATA_AVAILABLE");

  // A minute without decimal part
  eERRORRESULT E = NMEA0183_ProcessLine(MakeFrame("GPGLL,4807,N,01131,E,123519,A,A"), &D);
  CHECK(E == ERR_OK, "GLL with minutes without decimals is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GLL.Latitude.Degree == 48 && D.GLL.Latitude.Minute == 70000000u, "latitude 4807 = 48 deg 7.0000000' (%u)", (unsigned)D.GLL.Latitude.Minute);
  CHECK(D.GLL.Longitude.Degree == 11 && D.GLL.Longitude.Minute == 310000000u, "longitude 01131 = 11 deg 31.0000000' (%u)", (unsigned)D.GLL.Longitude.Minute);
}
static TestRegistrar _reg_Coordinates("Coordinates", Coordinates);

//-----------------------------------------------------------------------------
// Frames and checksums
static void Checksum(void)
{
  NMEA0183_DecodedData D;
  CHECK(NMEA0183_ProcessLine("$AA*00", &D) == ERR__UNKNOWN_ELEMENT || NMEA0183_ProcessLine("$AA*00", &D) == ERR__PARSE_ERROR, "valid checksum 00 accepted");
  CHECK(NMEA0183_ProcessLine("$AA*ZZ", &D) == ERR__CRC_ERROR, "checksum 'ZZ' is not hexadecimal: ERR__CRC_ERROR");
  CHECK(NMEA0183_ProcessLine("$AA*0", &D) == ERR__CRC_ERROR, "checksum with one digit: ERR__CRC_ERROR");
  CHECK(NMEA0183_ProcessLine("$AA*", &D) == ERR__CRC_ERROR, "empty checksum: ERR__CRC_ERROR");
  CHECK(NMEA0183_ProcessLine("$AA*0G", &D) == ERR__CRC_ERROR, "checksum '0G': ERR__CRC_ERROR");
  CHECK(NMEA0183_ProcessLine("$GPGLL,,,,,,V,N*64", &D) == ERR_OK, "lower/upper case: uppercase checksum accepted");
  CHECK(NMEA0183_ProcessLine("$GPGLL,,,,,,V,N*64\r\n", &D) == ERR_OK, "line with CR LF accepted");

  // Lower case hexadecimal digits are accepted (find a frame whose checksum has a letter)
  bool Found = false;
  for (int i = 0; (i < 100) && !Found; ++i)
  {
    char Body[64];
    snprintf(Body, sizeof(Body), "GPGLL,,,,,,V,N,%d", i);
    char Lower[80];
    strcpy(Lower, MakeFrame(Body));
    size_t Len = strlen(Lower);
    if (((Lower[Len - 2] >= 'A') && (Lower[Len - 2] <= 'F')) || ((Lower[Len - 1] >= 'A') && (Lower[Len - 1] <= 'F')))
    {
      Found = true;
      CHECK(NMEA0183_ProcessLine(Lower, &D) != ERR__CRC_ERROR, "upper case checksum '%s'", Lower + Len - 2);
      Lower[Len - 2] = (char)tolower((unsigned char)Lower[Len - 2]); Lower[Len - 1] = (char)tolower((unsigned char)Lower[Len - 1]);
      CHECK(NMEA0183_ProcessLine(Lower, &D) != ERR__CRC_ERROR, "lower case checksum '%s'", Lower + Len - 2);
    }
  }
  CHECK(Found, "a frame with a letter in its checksum was found");

  NMEA0183decoder N;
  // A checksum of one digit followed by the end of the frame must not use the digit of the previous frame
  (void)Feed(N, MakeFrame("AA", true));          // Checksum 00 (A xor A)
  CHECK(N.GetDecoderState() == NMEA0183_TO_PROCESS, "first frame ready");
  CHECK(N.ProcessFrame(&D) != ERR__CRC_ERROR, "first frame: checksum 00");
  (void)Feed(N, "$AA*0\r\n");
  CHECK(N.GetDecoderState() == NMEA0183_TO_PROCESS, "second frame ready");
  CHECK(N.ProcessFrame(&D) == ERR__CRC_ERROR, "second frame: one digit of checksum only (the previous digit is not reused)");
}
static TestRegistrar _reg_Checksum("Checksum", Checksum);

//-----------------------------------------------------------------------------
// Short and long frames, no read after the end of a string
static void Boundaries(void)
{
  NMEA0183_DecodedData D;
  const char* Shorts[] = { "$", "$A", "$A*41", "$GP*00", "$GPGG*0E", "$GPGGA*5F", "$,*2C" };
  for (size_t i = 0; i < sizeof(Shorts) / sizeof(Shorts[0]); ++i)
  {
    char* Heap = (char*)malloc(strlen(Shorts[i]) + 1); // Exact size
    strcpy(Heap, Shorts[i]);
    eERRORRESULT E = NMEA0183_ProcessLine(Heap, &D);
    CHECK(E != ERR_OK, "short frame '%s' is refused (error 0x%X)", Shorts[i], (unsigned)E);
    free(Heap);
  }

  // The copy of an unknown frame stops at the end of the string
  char Buffer[200];
  memset(Buffer, 0xAA, sizeof(Buffer));
  const char* Frame = MakeFrame("XXZZZ,data,00");
  strcpy(Buffer, Frame);
  memset(&D, 0x55, sizeof(D));
  eERRORRESULT E = NMEA0183_ProcessLine(Buffer, &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN, "unknown frame: ERR__UNKNOWN_ELEMENT");
  CHECK(strcmp(D.Frame, Frame) == 0, "unknown frame: copied");
  bool Leak = false;
  for (size_t i = strlen(Frame) + 1; i < NMEA0183_FRAME_BUFFER_SIZE; ++i) if ((uint8_t)D.Frame[i] == 0xAA) Leak = true;
  CHECK(!Leak, "unknown frame: nothing after the end of the string is copied");

  // A frame longer than the buffer is refused, and the next frame is decoded
  NMEA0183decoder N;
  char Long[200];
  Long[0] = '$'; memset(&Long[1], 'A', 120); strcpy(&Long[121], "*00\r\n");
  eERRORRESULT Last = ERR_OK; bool Full = false;
  for (const char* p = Long; *p != '\0'; ++p) { Last = N.AddReceivedCharacter(*p); if (Last == ERR__BUFFER_FULL) Full = true; }
  CHECK(Full, "long frame: ERR__BUFFER_FULL is reported");
  CHECK(N.GetDecoderState() == NMEA0183_TO_PROCESS, "long frame: terminated");
  E = N.ProcessFrame(&D);
  CHECK(E == ERR__BUFFER_FULL, "long frame is not decoded: ERR__BUFFER_FULL (error 0x%X)", (unsigned)E);
  CHECK(N.GetDecoderState() == NMEA0183_WAIT_START, "long frame: the decoder waits for the next frame");
  (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N", true));
  E = N.ProcessFrame(&D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GLL, "frame after a long one is decoded (error 0x%X)", (unsigned)E);

  // The old content of the buffer does not stay after a shorter frame
  (void)Feed(N, MakeFrame("XXLONG,0123456789012345678901234567890123456789012345678901234567,00", true));
  E = N.ProcessFrame(&D);
  CHECK(E == ERR__UNKNOWN_ELEMENT, "long unknown frame");
  (void)Feed(N, MakeFrame("XXSH,1", true));
  E = N.ProcessFrame(&D);
  CHECK(E == ERR__UNKNOWN_ELEMENT, "short unknown frame");
  CHECK(strcmp(D.Frame, MakeFrame("XXSH,1")) == 0, "the short unknown frame does not contain the end of the previous one ('%s')", D.Frame);

  // Characters that come while a frame waits to be processed do not change its checksum
  (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N", true));
  CHECK(N.GetDecoderState() == NMEA0183_TO_PROCESS, "frame ready");
  (void)Feed(N, "xyz");
  E = N.ProcessFrame(&D);
  CHECK(E == ERR_OK, "frame ready and characters before the processing: still valid (error 0x%X)", (unsigned)E);
  (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N", true));
  (void)Feed(N, "*12");                      // A new checksum field does not replace the one of the frame that waits
  E = N.ProcessFrame(&D);
  CHECK(E == ERR_OK, "frame ready and a '*' before the processing: still valid (error 0x%X)", (unsigned)E);

  // A frame that fills the buffer exactly has no room for its end: it is refused
  char Exact[NMEA0183_FRAME_BUFFER_SIZE + 3];
  Exact[0] = '$'; memset(&Exact[1], 'A', NMEA0183_FRAME_BUFFER_SIZE - 1); strcpy(&Exact[NMEA0183_FRAME_BUFFER_SIZE], "\r");
  Last = ERR_OK;
  for (const char* p = Exact; *p != '\0'; ++p) Last = N.AddReceivedCharacter(*p);
  CHECK(Last == ERR_OK && N.GetDecoderState() == NMEA0183_TO_PROCESS, "frame with the size of the buffer: ready (error 0x%X)", (unsigned)Last);
  E = N.ProcessFrame(&D);
  CHECK(E == ERR__BUFFER_FULL, "frame with the size of the buffer is refused: ERR__BUFFER_FULL (error 0x%X)", (unsigned)E);
  Exact[NMEA0183_FRAME_BUFFER_SIZE - 1] = '\r'; Exact[NMEA0183_FRAME_BUFFER_SIZE] = '\0';  // One character less: room for the end
  for (const char* p = Exact; *p != '\0'; ++p) Last = N.AddReceivedCharacter(*p);
  E = N.ProcessFrame(&D);
  CHECK(E != ERR__BUFFER_FULL, "frame one character shorter than the buffer is not refused for its size (error 0x%X)", (unsigned)E);

  // A talker is two characters
  E = NMEA0183_ProcessLine(MakeFrame("A,1,2"), &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT && D.TalkerID == 0 && D.SentenceID == NMEA0183_UNKNOWN, "address of 1 character: no talker, unknown sentence (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Boundaries("Boundaries", Boundaries);

//-----------------------------------------------------------------------------
// Sentences that the old versions did not decode
static void Sentences(void)
{
  NMEA0183_DecodedData D;
  eERRORRESULT E = NMEA0183_ProcessLine(MakeFrame("SDDBS,12.3,f,3.75,M,2.05,F"), &D);
  CHECK(E == ERR_OK, "DBS is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SentenceID == NMEA0183_DBS && D.TalkerID == NMEA0183_TALKER_ID('S', 'D'), "DBS: ID");
  CHECK(D.DBS.DepthFeet == 12300 && D.DBS.DepthMeter == 3750 && D.DBS.DepthFathom == 2050, "DBS: depths");
  CHECK(NMEA0183_DBS == NMEA0183_SENTENCE_ID('D', 'B', 'S'), "DBS has the ID 'DBS'");

  // An address field of 6 characters is not a known sentence
  E = NMEA0183_ProcessLine(MakeFrame("GPGGAX,123519"), &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN && D.TalkerID == NMEA0183_GP, "address of 6 characters: unknown sentence (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GPGG,123519"), &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN, "address of 4 characters: unknown sentence (error 0x%X)", (unsigned)E);

  // The units that are not the expected ones are refused (an empty unit is accepted)
  E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,X,46.9,M"), &D);
  CHECK(E == ERR__PARSE_ERROR, "GGA with altitude unit 'X': ERR__PARSE_ERROR (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,X"), &D);
  CHECK(E == ERR__PARSE_ERROR, "GGA with geoid separation unit 'X': ERR__PARSE_ERROR (error 0x%X)", (unsigned)E);

  // Negative numbers and numbers that overflow do not break the decoder
  E = NMEA0183_ProcessLine(MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,-12.34,M,-5.67,M"), &D);
  CHECK(E == ERR_OK && D.GGA.Altitude == -1234 && D.GGA.GeoidSeparation == -567, "GGA with negative altitude and geoid separation: %d, %d", (int)D.GGA.Altitude, (int)D.GGA.GeoidSeparation);
  E = NMEA0183_ProcessLine(MakeFrame("GPVTG,99999999999999999999.99999,T,,M,,N,,K"), &D);
  CHECK(E == ERR_OK, "VTG with a huge number is decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Sentences("Sentences", Sentences);

//-----------------------------------------------------------------------------
// C++ decoder class
static void DecoderClass(void)
{
  NMEA0183decoder N;
  NMEA0183_DecodedData D;
  CHECK(N.IsFrameReadyToProcess() == false, "no frame ready at start");
  (void)Feed(N, MakeFrame("GPGLL,,,,,,V,N"));
  CHECK(N.IsFrameReadyToProcess() == false, "frame without end: not ready");
  (void)N.AddReceivedCharacter('\r');
  CHECK(N.IsFrameReadyToProcess() == true, "frame with end: ready");
  CHECK(N.ProcessFrame(&D) == ERR_OK, "frame processed");
  CHECK(N.IsFrameReadyToProcess() == false, "frame processed: not ready");

  // Whole line: with and without terminator, the character decoder is not used
  CHECK(N.ProcessLine(MakeFrame("GPGLL,,,,,,V,N"), &D) == ERR_OK && D.SentenceID == NMEA0183_GLL, "ProcessLine without terminator");
  CHECK(N.ProcessLine(MakeFrame("GPGLL,,,,,,V,N", true), &D) == ERR_OK && D.SentenceID == NMEA0183_GLL, "ProcessLine with terminator");
  (void)Feed(N, "$GPGLL,,,,");
  CHECK(N.ProcessLine(MakeFrame("GPGLL,,,,,,V,N"), &D) == ERR_OK, "ProcessLine does not use the frame in progress");
  (void)Feed(N, ",,V,N*64\r");
  CHECK(N.ProcessFrame(&D) == ERR_OK, "the frame in progress is still decoded after ProcessLine");

  // Coordinates of the class
  NMEA0183_Coordinate C; C.Direction = 'N'; C.Degree = 48; C.Minute = 70380000; double Dd = 0;
  CHECK(N.CoordinateToDegree(C, &Dd) == ERR_OK && fabs(Dd - 48.1173) < 1e-6, "class CoordinateToDegree: %.6f", Dd);
}
static TestRegistrar _reg_DecoderClass("DecoderClass", DecoderClass);

//-----------------------------------------------------------------------------
// GPS decoder class
static void Feed(GPSdecoder& gps, const char* text) { for (const char* p = text; *p != '\0'; ++p) (void)gps.ProcessCharacter(*p); }
// Feed a frame and stop at its end: the flags of new data are only valid for the character that ends the frame
static void FeedFrame(GPSdecoder& gps, const char* body) { Feed(gps, MakeFrame(body)); (void)gps.ProcessCharacter('\r'); }

static void GpsDecoder(void)
{
  GPSdecoder G;
  CHECK(!G.IsNewTimeAvailable() && !G.IsNewDateAvailable() && !G.IsNewLatitudeAvailable() && !G.IsNewLongitudeAvailable(), "nothing new at start");
  CHECK(isnan(G.GetLatitudeInDegree()) && isnan(G.GetSpeedInKnots()) && isnan(G.GetTrackInDegree()) && isnan(G.GetHDOP()) && isnan(G.GetAltitudeInMeter()), "no value at start: NaN");

  // A frame with a bad checksum changes nothing
  Feed(G, "$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W*00\r\n");
  CHECK(!G.IsNewLatitudeAvailable() && !G.IsNewTimeAvailable(), "bad checksum: nothing new");

  // RMC
  FeedFrame(G, "GPRMC,123519.250,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W");
  CHECK(G.IsNewLatitudeAvailable() && fabs(G.GetLatitudeInDegree() - 48.1173) < 1e-6, "RMC: latitude N is positive (%.6f)", G.GetLatitudeInDegree());
  CHECK(G.IsNewLongitudeAvailable() && fabs(G.GetLongitudeInDegree() - 11.516667) < 1e-6, "RMC: longitude E is positive (%.6f)", G.GetLongitudeInDegree());
  CHECK(G.IsNewSpeedAvailable() && fabs(G.GetSpeedInKnots() - 22.4) < 1e-6, "RMC: speed %.4f", G.GetSpeedInKnots());
  CHECK(G.IsNewTrackAvailable() && fabs(G.GetTrackInDegree() - 84.4) < 1e-6, "RMC: track %.4f", G.GetTrackInDegree());
  CHECK(G.IsNewTimeAvailable() && G.GetTime().Hour == 12 && G.GetTime().Minute == 35 && G.GetTime().Second == 19 && G.GetTime().MilliS == 250, "RMC: time 12:35:19.250");
  CHECK(G.IsNewDateAvailable() && G.GetDate().Day == 23 && G.GetDate().Month == 3 && G.GetDate().Year == 1994, "RMC: date 23/03/1994 (the year of the RMC sentence has 2 digits)");
  NMEA0183_DegreeMinute Lon = G.GetLongitudeInDegreeMinute();
  CHECK(Lon.Degree == 11 && fabs(Lon.Minute - 31.0) < 1e-6, "longitude in degrees minutes uses the longitude (%d %.4f)", Lon.Degree, Lon.Minute);
  NMEA0183_DegreeMinuteSeconds LonS = G.GetLongitudeInDegreeMinuteSeconds();
  CHECK(LonS.Degree == 11 && LonS.Minute == 31, "longitude in degrees minutes seconds uses the longitude (%d %d)", LonS.Degree, LonS.Minute);

  // The new data flags are for the last character: a frame of another kind does not keep them
  FeedFrame(G, "GPGLL,3723.2475,S,12158.3416,W,161229.487,A,A");
  CHECK(G.IsNewLatitudeAvailable() && G.GetLatitudeInDegree() < 0 && fabs(G.GetLatitudeInDegree() + 37.387458) < 1e-5, "GLL: latitude S is negative (%.6f)", G.GetLatitudeInDegree());
  CHECK(G.GetLongitudeInDegree() < 0, "GLL: longitude W is negative (%.6f)", G.GetLongitudeInDegree());
  CHECK(!G.IsNewSpeedAvailable() && !G.IsNewTrackAvailable() && !G.IsNewDateAvailable(), "GLL: speed, track and date are not new");
  CHECK(G.IsNewTimeAvailable() && G.GetTime().Hour == 16, "GLL: time 16:12:29");

  // GGA
  FeedFrame(G, "GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
  CHECK(G.IsNewAltitudeAvailable() && fabs(G.GetAltitudeInMeter() - 545.4) < 1e-6, "GGA: altitude %.2f", G.GetAltitudeInMeter());
  CHECK(G.IsNewHDOPAvailable() && fabs(G.GetHDOP() - 0.9) < 1e-6, "GGA: HDOP %.2f", G.GetHDOP());

  // GGA gives its own time
  FeedFrame(G, "GPGGA,093000,4807.038,N,01131.000,E,1,08,,545.4,M,46.9,M,,");
  CHECK(G.IsNewTimeAvailable() && G.GetTime().Hour == 9 && G.GetTime().Minute == 30 && G.GetTime().Second == 0, "GGA: time 09:30:00");
  CHECK(!G.IsNewHDOPAvailable() && isnan(G.GetHDOP()), "GGA with an empty HDOP: no HDOP");

  // A frame in error is not used, even if its first fields are valid
  FeedFrame(G, "GPGGA,101010,3000.000,N,00500.000,E,1,08,0.9,100.0,X,46.9,M,,");
  CHECK(!G.IsNewTimeAvailable() && !G.IsNewLatitudeAvailable() && !G.IsNewLongitudeAvailable() && !G.IsNewAltitudeAvailable(), "frame in error: nothing new");
  CHECK(G.GetTime().Hour == 9 && fabs(G.GetLatitudeInDegree() - 48.1173) < 1e-6, "frame in error: the previous time and latitude are kept");

  // ZDA
  FeedFrame(G, "GPZDA,201530.00,04,07,2002,00,00");
  CHECK(G.IsNewTimeAvailable() && G.GetTime().Hour == 20 && G.GetTime().Minute == 15 && G.GetTime().Second == 30, "ZDA: time 20:15:30");
  CHECK(G.IsNewDateAvailable() && G.GetDate().Day == 4 && G.GetDate().Month == 7 && G.GetDate().Year == 2002, "ZDA: date 04/07/2002");

  // RMC with no fix: nothing new
  FeedFrame(G, "GPRMC,,V,,,,,,,,,,N");
  CHECK(!G.IsNewTimeAvailable() && !G.IsNewDateAvailable() && !G.IsNewSpeedAvailable() && !G.IsNewTrackAvailable() && !G.IsNewLatitudeAvailable(), "RMC with no fix: nothing new");
  CHECK(isnan(G.GetSpeedInKnots()) && isnan(G.GetTrackInDegree()) && isnan(G.GetLatitudeInDegree()) && isnan(G.GetLongitudeInDegree()), "RMC with no fix: no value");

  // No fix: no new data, and the values are no more available
  FeedFrame(G, "GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
  FeedFrame(G, "GPGGA,,,,,,0,00,99.99,,,,,,");
  CHECK(isnan(G.GetLatitudeInDegree()) && isnan(G.GetLongitudeInDegree()) && isnan(G.GetAltitudeInMeter()), "GGA with no fix: the position and the altitude are not available");
  CHECK(!G.IsNewLatitudeAvailable() && !G.IsNewLongitudeAvailable() && !G.IsNewAltitudeAvailable() && !G.IsNewTimeAvailable(), "GGA with no fix: no new position, altitude nor time");
  CHECK(G.IsNewHDOPAvailable() && fabs(G.GetHDOP() - 99.99) < 1e-6, "GGA with no fix: HDOP 99.99");
  FeedFrame(G, "GPGSA,A,1,,,,,,,,,,,,,,,");
  CHECK(!G.IsNewHDOPAvailable() && isnan(G.GetHDOP()), "GSA with no HDOP: not available");

  // Flags are cleared at each character
  FeedFrame(G, "GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
  CHECK(G.IsNewLatitudeAvailable() && G.IsNewHDOPAvailable(), "new data after the end of a frame");
  Feed(G, "\n");
  CHECK(!G.IsNewLatitudeAvailable() && !G.IsNewHDOPAvailable(), "the flags are cleared by the next character");

  // Cardinal directions
  CHECK(strcmp(G.TrackToCardinal(0.0), "N") == 0, "0 = N");
  CHECK(strcmp(G.TrackToCardinal(11.0), "N") == 0, "11 = N");
  CHECK(strcmp(G.TrackToCardinal(12.0), "NNE") == 0, "12 = NNE");
  CHECK(strcmp(G.TrackToCardinal(90.0), "E") == 0, "90 = E");
  CHECK(strcmp(G.TrackToCardinal(180.0), "S") == 0, "180 = S");
  CHECK(strcmp(G.TrackToCardinal(270.0), "W") == 0, "270 = W");
  CHECK(strcmp(G.TrackToCardinal(348.0), "NNW") == 0, "348 = NNW");
  CHECK(strcmp(G.TrackToCardinal(359.9), "N") == 0, "359.9 = N");
  CHECK(strcmp(G.TrackToCardinal(-90.0), "W") == 0, "-90 = W");
  CHECK(strcmp(G.TrackToCardinal(450.0), "E") == 0, "450 = E");
  CHECK(G.TrackToCardinal(NAN) != NULL && G.TrackToCardinal(NAN)[0] == '\0', "NaN = empty string");
  CHECK(G.TrackToCardinal(INFINITY) != NULL && G.TrackToCardinal(INFINITY)[0] == '\0', "infinity = empty string");
}
static TestRegistrar _reg_GpsDecoder("GpsDecoder", GpsDecoder);

int main(void) { return RunAllTests(); }
