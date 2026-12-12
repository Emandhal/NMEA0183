// Tests of the standard sentences added in the version 1.3.0 of the NMEA0183 library (formats of NMEA 0183 v3.01, see Docs/): generated from the specification of the sentences, one test per sentence
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: ../NMEA0183.cpp
// TEST-INCLUDES: ..
#include "NMEA0183.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "UnitTest.h"
#include "NMEA0183_TestHelpers.h"

//-----------------------------------------------------------------------------
// Build the frame "$<body>*<crc>" (the checksum is the XOR of the characters between '$' and '*')
static const char* MakeFrame(const char* body)
{
  static char Frames[8][256];
  static unsigned Index = 0;
  char* Out = Frames[Index++ & 7u];
  uint8_t Crc = 0;
  for (const char* p = body; *p != '\0'; ++p) Crc ^= (uint8_t)*p;
  snprintf(Out, 256, "$%s*%02X", body, Crc);
  return Out;
}

// Decode a frame in the data D (set to 0xAA before to find the fields that are not set) and keep the error in E
#define DECODE(body)  do { memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine(MakeFrame(body), &D); } while (0)

static bool IsStr(const char* a, const char* b) { return strcmp(a, b) == 0; }

//-----------------------------------------------------------------------------
// ABK: UAIS Addressed and Binary Broadcast Acknowledgement
static void Std_ABK(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIABK,1234568,B,15.6,24,25");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ABK && D.ParseIsValid, "ABK decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ABK.MMSI == 1234568u, "ABK: MMSI == 1234568u");
  CHECK(D.ABK.Channel == 'B', "ABK: Channel == 'B'");
  CHECK(D.ABK.MessageID == 156, "ABK: MessageID == 156");
  CHECK(D.ABK.SequenceNumber == 24, "ABK: SequenceNumber == 24");
  CHECK(D.ABK.AckType == 25, "ABK: AckType == 25");
  DECODE("IIABK,,,,,");
  CHECK(E == ERR_OK, "ABK with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ABK.MMSI == (uint32_t)NMEA0183_NO_VALUE && D.ABK.Channel == ' ' && D.ABK.MessageID == (uint16_t)NMEA0183_NO_VALUE && D.ABK.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.ABK.AckType == (uint8_t)NMEA0183_NO_VALUE, "ABK with empty fields: no value");
  DECODE("IIABK,1234568,B,15.6,24,25,9");
  CHECK(E == ERR__PARSE_ERROR, "ABK with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIABK,1234568,B,15.6,24,25"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ABK: frame cut at any position"); }
}
static TestRegistrar _reg_Std_ABK("Std_ABK", Std_ABK);

//-----------------------------------------------------------------------------
// ACA: AIS Regional Channel Assignment Message
static void Std_ACA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIACA,21,4917.24,N,12309.57,W,4917.24,N,12309.57,W,26,127,28,129,30,31,32,A,34,123456.78");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ACA && D.ParseIsValid, "ACA decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACA.SequenceNumber == 21, "ACA: SequenceNumber == 21");
  CHECK(D.ACA.NorthEastLatitude.Direction == 'N', "ACA: NorthEastLatitude.Direction == 'N'");
  CHECK(D.ACA.NorthEastLatitude.Degree == 49, "ACA: NorthEastLatitude.Degree == 49");
  CHECK(D.ACA.NorthEastLatitude.Minute == 172400000u, "ACA: NorthEastLatitude.Minute == 172400000u");
  CHECK(D.ACA.NorthEastLongitude.Direction == 'W', "ACA: NorthEastLongitude.Direction == 'W'");
  CHECK(D.ACA.NorthEastLongitude.Degree == 123, "ACA: NorthEastLongitude.Degree == 123");
  CHECK(D.ACA.NorthEastLongitude.Minute == 95700000u, "ACA: NorthEastLongitude.Minute == 95700000u");
  CHECK(D.ACA.SouthWestLatitude.Direction == 'N', "ACA: SouthWestLatitude.Direction == 'N'");
  CHECK(D.ACA.SouthWestLatitude.Degree == 49, "ACA: SouthWestLatitude.Degree == 49");
  CHECK(D.ACA.SouthWestLatitude.Minute == 172400000u, "ACA: SouthWestLatitude.Minute == 172400000u");
  CHECK(D.ACA.SouthWestLongitude.Direction == 'W', "ACA: SouthWestLongitude.Direction == 'W'");
  CHECK(D.ACA.SouthWestLongitude.Degree == 123, "ACA: SouthWestLongitude.Degree == 123");
  CHECK(D.ACA.SouthWestLongitude.Minute == 95700000u, "ACA: SouthWestLongitude.Minute == 95700000u");
  CHECK(D.ACA.TransitionZoneSize == 26, "ACA: TransitionZoneSize == 26");
  CHECK(D.ACA.ChannelA == 127, "ACA: ChannelA == 127");
  CHECK(D.ACA.ChannelABandwidth == 28, "ACA: ChannelABandwidth == 28");
  CHECK(D.ACA.ChannelB == 129, "ACA: ChannelB == 129");
  CHECK(D.ACA.ChannelBBandwidth == 30, "ACA: ChannelBBandwidth == 30");
  CHECK(D.ACA.TxRxMode == 31, "ACA: TxRxMode == 31");
  CHECK(D.ACA.PowerLevel == 32, "ACA: PowerLevel == 32");
  CHECK(D.ACA.InformationSource == 'A', "ACA: InformationSource == 'A'");
  CHECK(D.ACA.InUseFlag == 34, "ACA: InUseFlag == 34");
  CHECK(D.ACA.TimeOfInUseChange.Hour == 12, "ACA: TimeOfInUseChange.Hour == 12");
  CHECK(D.ACA.TimeOfInUseChange.Minute == 34, "ACA: TimeOfInUseChange.Minute == 34");
  CHECK(D.ACA.TimeOfInUseChange.Second == 56, "ACA: TimeOfInUseChange.Second == 56");
  CHECK(D.ACA.TimeOfInUseChange.MilliS == 780, "ACA: TimeOfInUseChange.MilliS == 780");
  DECODE("IIACA,,,,,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "ACA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACA.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.ACA.NorthEastLatitude.Minute == NMEA0183_NO_VALUE && D.ACA.NorthEastLatitude.Direction == ' ' && D.ACA.NorthEastLongitude.Minute == NMEA0183_NO_VALUE && D.ACA.NorthEastLongitude.Direction == ' ' && D.ACA.SouthWestLatitude.Minute == NMEA0183_NO_VALUE && D.ACA.SouthWestLatitude.Direction == ' ' && D.ACA.SouthWestLongitude.Minute == NMEA0183_NO_VALUE && D.ACA.SouthWestLongitude.Direction == ' ' && D.ACA.TransitionZoneSize == (uint8_t)NMEA0183_NO_VALUE && D.ACA.ChannelA == (uint16_t)NMEA0183_NO_VALUE && D.ACA.ChannelABandwidth == (uint8_t)NMEA0183_NO_VALUE && D.ACA.ChannelB == (uint16_t)NMEA0183_NO_VALUE && D.ACA.ChannelBBandwidth == (uint8_t)NMEA0183_NO_VALUE && D.ACA.TxRxMode == (uint8_t)NMEA0183_NO_VALUE && D.ACA.PowerLevel == (uint8_t)NMEA0183_NO_VALUE && D.ACA.InformationSource == ' ' && D.ACA.InUseFlag == (uint8_t)NMEA0183_NO_VALUE && D.ACA.TimeOfInUseChange.Hour == (uint8_t)NMEA0183_NO_VALUE && D.ACA.TimeOfInUseChange.MilliS == (uint16_t)NMEA0183_NO_VALUE, "ACA with empty fields: no value");
  DECODE("IIACA,21,4917.24,N,12309.57,W,4917.24,N,12309.57,W,26,127,28,129,30,31,32,A,34,123456.78,9");
  CHECK(E == ERR__PARSE_ERROR, "ACA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIACA,21,4917.24,N,12309.57,W,4917.24,N,12309.57,W,26,127,28,129,30,31,32,A,34,123456.78"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ACA: frame cut at any position"); }
}
static TestRegistrar _reg_Std_ACA("Std_ACA", Std_ACA);

//-----------------------------------------------------------------------------
// ACS: AIS Channel Management Information Source
static void Std_ACS(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIACS,21,1234569,123456.78,24,25,126");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ACS && D.ParseIsValid, "ACS decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACS.SequenceNumber == 21, "ACS: SequenceNumber == 21");
  CHECK(D.ACS.MMSI == 1234569u, "ACS: MMSI == 1234569u");
  CHECK(D.ACS.Time.Hour == 12, "ACS: Time.Hour == 12");
  CHECK(D.ACS.Time.Minute == 34, "ACS: Time.Minute == 34");
  CHECK(D.ACS.Time.Second == 56, "ACS: Time.Second == 56");
  CHECK(D.ACS.Time.MilliS == 780, "ACS: Time.MilliS == 780");
  CHECK(D.ACS.Day == 24, "ACS: Day == 24");
  CHECK(D.ACS.Month == 25, "ACS: Month == 25");
  CHECK(D.ACS.Year == 126, "ACS: Year == 126");
  DECODE("IIACS,,,,,,");
  CHECK(E == ERR_OK, "ACS with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACS.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.ACS.MMSI == (uint32_t)NMEA0183_NO_VALUE && D.ACS.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.ACS.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.ACS.Day == (uint8_t)NMEA0183_NO_VALUE && D.ACS.Month == (uint8_t)NMEA0183_NO_VALUE && D.ACS.Year == (uint16_t)NMEA0183_NO_VALUE, "ACS with empty fields: no value");
  DECODE("IIACS,21,1234569,123456.78,24,25,126,9");
  CHECK(E == ERR__PARSE_ERROR, "ACS with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIACS,21,1234569,123456.78,24,25,126"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ACS: frame cut at any position"); }
}
static TestRegistrar _reg_Std_ACS("Std_ACS", Std_ACS);

//-----------------------------------------------------------------------------
// AIR: AIS Interrogation Request
static void Std_AIR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIAIR,1234568,14.9,23,16.3,25,1234573,19.4,28");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_AIR && D.ParseIsValid, "AIR decoded (error 0x%X)", (unsigned)E);
  CHECK(D.AIR.MMSI1 == 1234568u, "AIR: MMSI1 == 1234568u");
  CHECK(D.AIR.Message1 == 149, "AIR: Message1 == 149");
  CHECK(D.AIR.SubSection1 == 23, "AIR: SubSection1 == 23");
  CHECK(D.AIR.Message1b == 163, "AIR: Message1b == 163");
  CHECK(D.AIR.SubSection1b == 25, "AIR: SubSection1b == 25");
  CHECK(D.AIR.MMSI2 == 1234573u, "AIR: MMSI2 == 1234573u");
  CHECK(D.AIR.Message2 == 194, "AIR: Message2 == 194");
  CHECK(D.AIR.SubSection2 == 28, "AIR: SubSection2 == 28");
  DECODE("IIAIR,,,,,,,,");
  CHECK(E == ERR_OK, "AIR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.AIR.MMSI1 == (uint32_t)NMEA0183_NO_VALUE && D.AIR.Message1 == (uint16_t)NMEA0183_NO_VALUE && D.AIR.SubSection1 == (uint8_t)NMEA0183_NO_VALUE && D.AIR.Message1b == (uint16_t)NMEA0183_NO_VALUE && D.AIR.SubSection1b == (uint8_t)NMEA0183_NO_VALUE && D.AIR.MMSI2 == (uint32_t)NMEA0183_NO_VALUE && D.AIR.Message2 == (uint16_t)NMEA0183_NO_VALUE && D.AIR.SubSection2 == (uint8_t)NMEA0183_NO_VALUE, "AIR with empty fields: no value");
  DECODE("IIAIR,1234568,14.9,23,16.3,25,1234573,19.4,28,9");
  CHECK(E == ERR__PARSE_ERROR, "AIR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIAIR,1234568,14.9,23,16.3,25,1234573,19.4,28"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "AIR: frame cut at any position"); }
}
static TestRegistrar _reg_Std_AIR("Std_AIR", Std_AIR);

//-----------------------------------------------------------------------------
// CUR: Water Current Layer - Multi-layer Water Current Data
static void Std_CUR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IICUR,A,22,23,16.53,17.60,T,19.74,20.81,21.88,M,W,");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_CUR && D.ParseIsValid, "CUR decoded (error 0x%X)", (unsigned)E);
  CHECK(D.CUR.Validity == 'A', "CUR: Validity == 'A'");
  CHECK(D.CUR.DataSetNumber == 22, "CUR: DataSetNumber == 22");
  CHECK(D.CUR.LayerNumber == 23, "CUR: LayerNumber == 23");
  CHECK(D.CUR.Depth == 1653, "CUR: Depth == 1653");
  CHECK(D.CUR.Direction == 1760, "CUR: Direction == 1760");
  CHECK(D.CUR.DirectionReference == 'T', "CUR: DirectionReference == 'T'");
  CHECK(D.CUR.Speed == 1974, "CUR: Speed == 1974");
  CHECK(D.CUR.ReferenceLayerDepth == 2081, "CUR: ReferenceLayerDepth == 2081");
  CHECK(D.CUR.Heading == 2188, "CUR: Heading == 2188");
  CHECK(D.CUR.HeadingReference == 'M', "CUR: HeadingReference == 'M'");
  CHECK(D.CUR.SpeedReference == 'W', "CUR: SpeedReference == 'W'");
  DECODE("IICUR,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "CUR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.CUR.Validity == ' ' && D.CUR.DataSetNumber == (uint8_t)NMEA0183_NO_VALUE && D.CUR.LayerNumber == (uint8_t)NMEA0183_NO_VALUE && D.CUR.Depth == (uint16_t)NMEA0183_NO_VALUE && D.CUR.Direction == (uint16_t)NMEA0183_NO_VALUE && D.CUR.DirectionReference == ' ' && D.CUR.Speed == (uint16_t)NMEA0183_NO_VALUE && D.CUR.ReferenceLayerDepth == (uint16_t)NMEA0183_NO_VALUE && D.CUR.Heading == (uint16_t)NMEA0183_NO_VALUE && D.CUR.HeadingReference == ' ' && D.CUR.SpeedReference == ' ', "CUR with empty fields: no value");
  DECODE("IICUR,A,22,23,16.53,17.60,T,19.74,20.81,21.88,M,W,,9");
  CHECK(E == ERR__PARSE_ERROR, "CUR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IICUR,A,22,23,16.53,17.60,T,19.74,20.81,21.88,M,W,"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "CUR: frame cut at any position"); }
}
static TestRegistrar _reg_Std_CUR("Std_CUR", Std_CUR);

//-----------------------------------------------------------------------------
// HMR: Heading - Monitor Receive
static void Std_HMR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIHMR,S1,S2,15.46,16.53,A,18.67,A,M,21.88,E,23.02,A,T,26.23,W,28.37,E");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_HMR && D.ParseIsValid, "HMR decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.HMR.Sensor1ID, "S1"), "HMR: IsStr(Sensor1ID, 'S1')");
  CHECK(IsStr(D.HMR.Sensor2ID, "S2"), "HMR: IsStr(Sensor2ID, 'S2')");
  CHECK(D.HMR.DifferenceLimit == 1546, "HMR: DifferenceLimit == 1546");
  CHECK(D.HMR.ActualDifference == 1653, "HMR: ActualDifference == 1653");
  CHECK(D.HMR.WarningFlag == 'A', "HMR: WarningFlag == 'A'");
  CHECK(D.HMR.Reading1 == 1867, "HMR: Reading1 == 1867");
  CHECK(D.HMR.Status1 == 'A', "HMR: Status1 == 'A'");
  CHECK(D.HMR.Type1 == 'M', "HMR: Type1 == 'M'");
  CHECK(D.HMR.Deviation1 == 2188, "HMR: Deviation1 == 2188");
  CHECK(D.HMR.DeviationDirection1 == 'E', "HMR: DeviationDirection1 == 'E'");
  CHECK(D.HMR.Reading2 == 2302, "HMR: Reading2 == 2302");
  CHECK(D.HMR.Status2 == 'A', "HMR: Status2 == 'A'");
  CHECK(D.HMR.Type2 == 'T', "HMR: Type2 == 'T'");
  CHECK(D.HMR.Deviation2 == 2623, "HMR: Deviation2 == 2623");
  CHECK(D.HMR.DeviationDirection2 == 'W', "HMR: DeviationDirection2 == 'W'");
  CHECK(D.HMR.Variation == 2837, "HMR: Variation == 2837");
  CHECK(D.HMR.VariationDirection == 'E', "HMR: VariationDirection == 'E'");
  DECODE("IIHMR,,,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "HMR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HMR.Sensor1ID[0] == '\0' && D.HMR.Sensor2ID[0] == '\0' && D.HMR.DifferenceLimit == (uint16_t)NMEA0183_NO_VALUE && D.HMR.ActualDifference == (uint16_t)NMEA0183_NO_VALUE && D.HMR.WarningFlag == ' ' && D.HMR.Reading1 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.Status1 == ' ' && D.HMR.Type1 == ' ' && D.HMR.Deviation1 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.DeviationDirection1 == ' ' && D.HMR.Reading2 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.Status2 == ' ' && D.HMR.Type2 == ' ' && D.HMR.Deviation2 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.DeviationDirection2 == ' ' && D.HMR.Variation == (uint16_t)NMEA0183_NO_VALUE && D.HMR.VariationDirection == ' ', "HMR with empty fields: no value");
  DECODE("IIHMR,S1,S2,15.46,16.53,A,18.67,A,M,21.88,E,23.02,A,T,26.23,W,28.37,E,9");
  CHECK(E == ERR__PARSE_ERROR, "HMR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIHMR,S1,S2,15.46,16.53,A,18.67,A,M,21.88,E,23.02,A,T,26.23,W,28.37,E"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "HMR: frame cut at any position"); }
}
static TestRegistrar _reg_Std_HMR("Std_HMR", Std_HMR);

//-----------------------------------------------------------------------------
// HMS: Heading - Monitor Set
static void Std_HMS(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIHMS,S1,S2,15.46");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_HMS && D.ParseIsValid, "HMS decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.HMS.Sensor1ID, "S1"), "HMS: IsStr(Sensor1ID, 'S1')");
  CHECK(IsStr(D.HMS.Sensor2ID, "S2"), "HMS: IsStr(Sensor2ID, 'S2')");
  CHECK(D.HMS.MaximumDifference == 1546, "HMS: MaximumDifference == 1546");
  DECODE("IIHMS,,,");
  CHECK(E == ERR_OK, "HMS with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HMS.Sensor1ID[0] == '\0' && D.HMS.Sensor2ID[0] == '\0' && D.HMS.MaximumDifference == (uint16_t)NMEA0183_NO_VALUE, "HMS with empty fields: no value");
  DECODE("IIHMS,S1,S2,15.46,9");
  CHECK(E == ERR__PARSE_ERROR, "HMS with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIHMS,S1,S2,15.46"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "HMS: frame cut at any position"); }
}
static TestRegistrar _reg_Std_HMS("Std_HMS", Std_HMS);

//-----------------------------------------------------------------------------
// HTC: Heading/Track Control Command
static void Std_HTC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIHTC,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_HTC && D.ParseIsValid, "HTC decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HTC.Override == 'V', "HTC: Override == 'V'");
  CHECK(D.HTC.RudderAngle == -539, "HTC: RudderAngle == -539");
  CHECK(D.HTC.RudderDirection == 'L', "HTC: RudderDirection == 'L'");
  CHECK(D.HTC.SteeringMode == 'H', "HTC: SteeringMode == 'H'");
  CHECK(D.HTC.TurnMode == 'R', "HTC: TurnMode == 'R'");
  CHECK(D.HTC.RudderLimit == 1867, "HTC: RudderLimit == 1867");
  CHECK(D.HTC.OffHeadingLimit == 1974, "HTC: OffHeadingLimit == 1974");
  CHECK(D.HTC.TurnRadius == 2081, "HTC: TurnRadius == 2081");
  CHECK(D.HTC.TurnRate == -788, "HTC: TurnRate == -788");
  CHECK(D.HTC.HeadingToSteer == 2295, "HTC: HeadingToSteer == 2295");
  CHECK(D.HTC.OffTrackLimit == 2302, "HTC: OffTrackLimit == 2302");
  CHECK(D.HTC.Track == 2409, "HTC: Track == 2409");
  CHECK(D.HTC.HeadingReference == 'T', "HTC: HeadingReference == 'T'");
  DECODE("IIHTC,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "HTC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HTC.Override == ' ' && D.HTC.RudderAngle == NMEA0183_NO_VALUE_S32 && D.HTC.RudderDirection == ' ' && D.HTC.SteeringMode == ' ' && D.HTC.TurnMode == ' ' && D.HTC.RudderLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTC.OffHeadingLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTC.TurnRadius == (uint16_t)NMEA0183_NO_VALUE && D.HTC.TurnRate == NMEA0183_NO_VALUE_S32 && D.HTC.HeadingToSteer == (uint16_t)NMEA0183_NO_VALUE && D.HTC.OffTrackLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTC.Track == (uint16_t)NMEA0183_NO_VALUE && D.HTC.HeadingReference == ' ', "HTC with empty fields: no value");
  DECODE("IIHTC,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,9");
  CHECK(E == ERR__PARSE_ERROR, "HTC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIHTC,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "HTC: frame cut at any position"); }
}
static TestRegistrar _reg_Std_HTC("Std_HTC", Std_HTC);

//-----------------------------------------------------------------------------
// HTD: Heading/Track Control Data
static void Std_HTD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIHTD,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,A,A,V,29.44");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_HTD && D.ParseIsValid, "HTD decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HTD.Override == 'V', "HTD: Override == 'V'");
  CHECK(D.HTD.RudderAngle == -539, "HTD: RudderAngle == -539");
  CHECK(D.HTD.RudderDirection == 'L', "HTD: RudderDirection == 'L'");
  CHECK(D.HTD.SteeringMode == 'H', "HTD: SteeringMode == 'H'");
  CHECK(D.HTD.TurnMode == 'R', "HTD: TurnMode == 'R'");
  CHECK(D.HTD.RudderLimit == 1867, "HTD: RudderLimit == 1867");
  CHECK(D.HTD.OffHeadingLimit == 1974, "HTD: OffHeadingLimit == 1974");
  CHECK(D.HTD.TurnRadius == 2081, "HTD: TurnRadius == 2081");
  CHECK(D.HTD.TurnRate == -788, "HTD: TurnRate == -788");
  CHECK(D.HTD.HeadingToSteer == 2295, "HTD: HeadingToSteer == 2295");
  CHECK(D.HTD.OffTrackLimit == 2302, "HTD: OffTrackLimit == 2302");
  CHECK(D.HTD.Track == 2409, "HTD: Track == 2409");
  CHECK(D.HTD.HeadingReference == 'T', "HTD: HeadingReference == 'T'");
  CHECK(D.HTD.RudderStatus == 'A', "HTD: RudderStatus == 'A'");
  CHECK(D.HTD.OffHeadingStatus == 'A', "HTD: OffHeadingStatus == 'A'");
  CHECK(D.HTD.OffTrackStatus == 'V', "HTD: OffTrackStatus == 'V'");
  CHECK(D.HTD.VesselHeading == 2944, "HTD: VesselHeading == 2944");
  DECODE("IIHTD,,,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "HTD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HTD.Override == ' ' && D.HTD.RudderAngle == NMEA0183_NO_VALUE_S32 && D.HTD.RudderDirection == ' ' && D.HTD.SteeringMode == ' ' && D.HTD.TurnMode == ' ' && D.HTD.RudderLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTD.OffHeadingLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTD.TurnRadius == (uint16_t)NMEA0183_NO_VALUE && D.HTD.TurnRate == NMEA0183_NO_VALUE_S32 && D.HTD.HeadingToSteer == (uint16_t)NMEA0183_NO_VALUE && D.HTD.OffTrackLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTD.Track == (uint16_t)NMEA0183_NO_VALUE && D.HTD.HeadingReference == ' ' && D.HTD.RudderStatus == ' ' && D.HTD.OffHeadingStatus == ' ' && D.HTD.OffTrackStatus == ' ' && D.HTD.VesselHeading == (uint16_t)NMEA0183_NO_VALUE, "HTD with empty fields: no value");
  DECODE("IIHTD,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,A,A,V,29.44,9");
  CHECK(E == ERR__PARSE_ERROR, "HTD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIHTD,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,A,A,V,29.44"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "HTD: frame cut at any position"); }
}
static TestRegistrar _reg_Std_HTD("Std_HTD", Std_HTD);

//-----------------------------------------------------------------------------
// LR1: Long-Range Reply with destination for function request "A"
static void Std_LR1(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IILR1,21,1234569,1234570,S4,S5,1234573");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_LR1 && D.ParseIsValid, "LR1 decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LR1.SequenceNumber == 21, "LR1: SequenceNumber == 21");
  CHECK(D.LR1.MMSIResponder == 1234569u, "LR1: MMSIResponder == 1234569u");
  CHECK(D.LR1.MMSIRequestor == 1234570u, "LR1: MMSIRequestor == 1234570u");
  CHECK(IsStr(D.LR1.ShipName, "S4"), "LR1: IsStr(ShipName, 'S4')");
  CHECK(IsStr(D.LR1.CallSign, "S5"), "LR1: IsStr(CallSign, 'S5')");
  CHECK(D.LR1.IMOnumber == 1234573u, "LR1: IMOnumber == 1234573u");
  DECODE("IILR1,,,,,,");
  CHECK(E == ERR_OK, "LR1 with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LR1.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LR1.MMSIResponder == (uint32_t)NMEA0183_NO_VALUE && D.LR1.MMSIRequestor == (uint32_t)NMEA0183_NO_VALUE && D.LR1.ShipName[0] == '\0' && D.LR1.CallSign[0] == '\0' && D.LR1.IMOnumber == (uint32_t)NMEA0183_NO_VALUE, "LR1 with empty fields: no value");
  DECODE("IILR1,21,1234569,1234570,S4,S5,1234573,9");
  CHECK(E == ERR__PARSE_ERROR, "LR1 with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IILR1,21,1234569,1234570,S4,S5,1234573"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "LR1: frame cut at any position"); }
}
static TestRegistrar _reg_Std_LR1("Std_LR1", Std_LR1);

//-----------------------------------------------------------------------------
// LR2: Long-Range Reply for function requests "B", "C", "E" and "F"
static void Std_LR2(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IILR2,21,1234569,1234570,123456.78,4917.24,N,12309.57,W,19.74,T,21.88,N");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_LR2 && D.ParseIsValid, "LR2 decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LR2.SequenceNumber == 21, "LR2: SequenceNumber == 21");
  CHECK(D.LR2.MMSIResponder == 1234569u, "LR2: MMSIResponder == 1234569u");
  CHECK(D.LR2.Date == 1234570u, "LR2: Date == 1234570u");
  CHECK(D.LR2.Time.Hour == 12, "LR2: Time.Hour == 12");
  CHECK(D.LR2.Time.Minute == 34, "LR2: Time.Minute == 34");
  CHECK(D.LR2.Time.Second == 56, "LR2: Time.Second == 56");
  CHECK(D.LR2.Time.MilliS == 780, "LR2: Time.MilliS == 780");
  CHECK(D.LR2.Latitude.Direction == 'N', "LR2: Latitude.Direction == 'N'");
  CHECK(D.LR2.Latitude.Degree == 49, "LR2: Latitude.Degree == 49");
  CHECK(D.LR2.Latitude.Minute == 172400000u, "LR2: Latitude.Minute == 172400000u");
  CHECK(D.LR2.Longitude.Direction == 'W', "LR2: Longitude.Direction == 'W'");
  CHECK(D.LR2.Longitude.Degree == 123, "LR2: Longitude.Degree == 123");
  CHECK(D.LR2.Longitude.Minute == 95700000u, "LR2: Longitude.Minute == 95700000u");
  CHECK(D.LR2.CourseTrue == 1974, "LR2: CourseTrue == 1974");
  CHECK(D.LR2.SpeedKnots == 2188, "LR2: SpeedKnots == 2188");
  DECODE("IILR2,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "LR2 with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LR2.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LR2.MMSIResponder == (uint32_t)NMEA0183_NO_VALUE && D.LR2.Date == (uint32_t)NMEA0183_NO_VALUE && D.LR2.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.LR2.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.LR2.Latitude.Minute == NMEA0183_NO_VALUE && D.LR2.Latitude.Direction == ' ' && D.LR2.Longitude.Minute == NMEA0183_NO_VALUE && D.LR2.Longitude.Direction == ' ' && D.LR2.CourseTrue == (uint16_t)NMEA0183_NO_VALUE && D.LR2.SpeedKnots == (uint16_t)NMEA0183_NO_VALUE, "LR2 with empty fields: no value");
  DECODE("IILR2,21,1234569,1234570,123456.78,4917.24,N,12309.57,W,19.74,T,21.88,N,9");
  CHECK(E == ERR__PARSE_ERROR, "LR2 with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IILR2,21,1234569,1234570,123456.78,4917.24,N,12309.57,W,19.74,T,21.88,N"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "LR2: frame cut at any position"); }
}
static TestRegistrar _reg_Std_LR2("Std_LR2", Std_LR2);

//-----------------------------------------------------------------------------
// LR3: Long-Range Reply for function request "I", "O", "P", "U" and "W"
static void Std_LR3(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IILR3,21,1234569,S3,1234571,123456.78,18.67,19.74,20.81,21.88,22.95,23.02");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_LR3 && D.ParseIsValid, "LR3 decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LR3.SequenceNumber == 21, "LR3: SequenceNumber == 21");
  CHECK(D.LR3.MMSIResponder == 1234569u, "LR3: MMSIResponder == 1234569u");
  CHECK(IsStr(D.LR3.Destination, "S3"), "LR3: IsStr(Destination, 'S3')");
  CHECK(D.LR3.ETAdate == 1234571u, "LR3: ETAdate == 1234571u");
  CHECK(D.LR3.ETAtime.Hour == 12, "LR3: ETAtime.Hour == 12");
  CHECK(D.LR3.ETAtime.Minute == 34, "LR3: ETAtime.Minute == 34");
  CHECK(D.LR3.ETAtime.Second == 56, "LR3: ETAtime.Second == 56");
  CHECK(D.LR3.ETAtime.MilliS == 780, "LR3: ETAtime.MilliS == 780");
  CHECK(D.LR3.Draught == 1867, "LR3: Draught == 1867");
  CHECK(D.LR3.ShipCargo == 1974, "LR3: ShipCargo == 1974");
  CHECK(D.LR3.ShipLength == 2081, "LR3: ShipLength == 2081");
  CHECK(D.LR3.ShipBreadth == 2188, "LR3: ShipBreadth == 2188");
  CHECK(D.LR3.ShipType == 2295, "LR3: ShipType == 2295");
  CHECK(D.LR3.PersonsOnBoard == 2302, "LR3: PersonsOnBoard == 2302");
  DECODE("IILR3,,,,,,,,,,,");
  CHECK(E == ERR_OK, "LR3 with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LR3.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LR3.MMSIResponder == (uint32_t)NMEA0183_NO_VALUE && D.LR3.Destination[0] == '\0' && D.LR3.ETAdate == (uint32_t)NMEA0183_NO_VALUE && D.LR3.ETAtime.Hour == (uint8_t)NMEA0183_NO_VALUE && D.LR3.ETAtime.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.LR3.Draught == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipCargo == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipLength == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipBreadth == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipType == (uint16_t)NMEA0183_NO_VALUE && D.LR3.PersonsOnBoard == (uint16_t)NMEA0183_NO_VALUE, "LR3 with empty fields: no value");
  DECODE("IILR3,21,1234569,S3,1234571,123456.78,18.67,19.74,20.81,21.88,22.95,23.02,9");
  CHECK(E == ERR__PARSE_ERROR, "LR3 with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IILR3,21,1234569,S3,1234571,123456.78,18.67,19.74,20.81,21.88,22.95,23.02"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "LR3: frame cut at any position"); }
}
static TestRegistrar _reg_Std_LR3("Std_LR3", Std_LR3);

//-----------------------------------------------------------------------------
// LRF: Long-Range Function
static void Std_LRF(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IILRF,21,1234569,S3,S4,S5");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_LRF && D.ParseIsValid, "LRF decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LRF.SequenceNumber == 21, "LRF: SequenceNumber == 21");
  CHECK(D.LRF.MMSIRequestor == 1234569u, "LRF: MMSIRequestor == 1234569u");
  CHECK(IsStr(D.LRF.NameOfRequestor, "S3"), "LRF: IsStr(NameOfRequestor, 'S3')");
  CHECK(IsStr(D.LRF.FunctionRequest, "S4"), "LRF: IsStr(FunctionRequest, 'S4')");
  CHECK(IsStr(D.LRF.FunctionReplyStatus, "S5"), "LRF: IsStr(FunctionReplyStatus, 'S5')");
  DECODE("IILRF,,,,,");
  CHECK(E == ERR_OK, "LRF with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LRF.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LRF.MMSIRequestor == (uint32_t)NMEA0183_NO_VALUE && D.LRF.NameOfRequestor[0] == '\0' && D.LRF.FunctionRequest[0] == '\0' && D.LRF.FunctionReplyStatus[0] == '\0', "LRF with empty fields: no value");
  DECODE("IILRF,21,1234569,S3,S4,S5,9");
  CHECK(E == ERR__PARSE_ERROR, "LRF with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IILRF,21,1234569,S3,S4,S5"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "LRF: frame cut at any position"); }
}
static TestRegistrar _reg_Std_LRF("Std_LRF", Std_LRF);

//-----------------------------------------------------------------------------
// LRI: Long-Range Interrogation
static void Std_LRI(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IILRI,21,B,1234570,1234571,4917.24,N,12309.57,W,4917.24,N,12309.57,W");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_LRI && D.ParseIsValid, "LRI decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LRI.SequenceNumber == 21, "LRI: SequenceNumber == 21");
  CHECK(D.LRI.ControlFlag == 'B', "LRI: ControlFlag == 'B'");
  CHECK(D.LRI.MMSIRequestor == 1234570u, "LRI: MMSIRequestor == 1234570u");
  CHECK(D.LRI.MMSIDestination == 1234571u, "LRI: MMSIDestination == 1234571u");
  CHECK(D.LRI.NorthEastLatitude.Direction == 'N', "LRI: NorthEastLatitude.Direction == 'N'");
  CHECK(D.LRI.NorthEastLatitude.Degree == 49, "LRI: NorthEastLatitude.Degree == 49");
  CHECK(D.LRI.NorthEastLatitude.Minute == 172400000u, "LRI: NorthEastLatitude.Minute == 172400000u");
  CHECK(D.LRI.NorthEastLongitude.Direction == 'W', "LRI: NorthEastLongitude.Direction == 'W'");
  CHECK(D.LRI.NorthEastLongitude.Degree == 123, "LRI: NorthEastLongitude.Degree == 123");
  CHECK(D.LRI.NorthEastLongitude.Minute == 95700000u, "LRI: NorthEastLongitude.Minute == 95700000u");
  CHECK(D.LRI.SouthWestLatitude.Direction == 'N', "LRI: SouthWestLatitude.Direction == 'N'");
  CHECK(D.LRI.SouthWestLatitude.Degree == 49, "LRI: SouthWestLatitude.Degree == 49");
  CHECK(D.LRI.SouthWestLatitude.Minute == 172400000u, "LRI: SouthWestLatitude.Minute == 172400000u");
  CHECK(D.LRI.SouthWestLongitude.Direction == 'W', "LRI: SouthWestLongitude.Direction == 'W'");
  CHECK(D.LRI.SouthWestLongitude.Degree == 123, "LRI: SouthWestLongitude.Degree == 123");
  CHECK(D.LRI.SouthWestLongitude.Minute == 95700000u, "LRI: SouthWestLongitude.Minute == 95700000u");
  DECODE("IILRI,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "LRI with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LRI.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LRI.ControlFlag == ' ' && D.LRI.MMSIRequestor == (uint32_t)NMEA0183_NO_VALUE && D.LRI.MMSIDestination == (uint32_t)NMEA0183_NO_VALUE && D.LRI.NorthEastLatitude.Minute == NMEA0183_NO_VALUE && D.LRI.NorthEastLatitude.Direction == ' ' && D.LRI.NorthEastLongitude.Minute == NMEA0183_NO_VALUE && D.LRI.NorthEastLongitude.Direction == ' ' && D.LRI.SouthWestLatitude.Minute == NMEA0183_NO_VALUE && D.LRI.SouthWestLatitude.Direction == ' ' && D.LRI.SouthWestLongitude.Minute == NMEA0183_NO_VALUE && D.LRI.SouthWestLongitude.Direction == ' ', "LRI with empty fields: no value");
  DECODE("IILRI,21,B,1234570,1234571,4917.24,N,12309.57,W,4917.24,N,12309.57,W,9");
  CHECK(E == ERR__PARSE_ERROR, "LRI with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IILRI,21,B,1234570,1234571,4917.24,N,12309.57,W,4917.24,N,12309.57,W"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "LRI: frame cut at any position"); }
}
static TestRegistrar _reg_Std_LRI("Std_LRI", Std_LRI);

//-----------------------------------------------------------------------------
// MSK: Control for a Beacon Receiver
static void Std_MSK(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIMSK,13.2,A,123,M,25,26");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_MSK && D.ParseIsValid, "MSK decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MSK.Frequency == 132, "MSK: Frequency == 132");
  CHECK(D.MSK.FrequencyMode == 'A', "MSK: FrequencyMode == 'A'");
  CHECK(D.MSK.BitRate == 123, "MSK: BitRate == 123");
  CHECK(D.MSK.BitRateMode == 'M', "MSK: BitRateMode == 'M'");
  CHECK(D.MSK.StatusInterval == 25, "MSK: StatusInterval == 25");
  CHECK(D.MSK.Channel == 26, "MSK: Channel == 26");
  DECODE("IIMSK,,,,,,");
  CHECK(E == ERR_OK, "MSK with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MSK.Frequency == (uint16_t)NMEA0183_NO_VALUE && D.MSK.FrequencyMode == ' ' && D.MSK.BitRate == (uint16_t)NMEA0183_NO_VALUE && D.MSK.BitRateMode == ' ' && D.MSK.StatusInterval == (uint8_t)NMEA0183_NO_VALUE && D.MSK.Channel == (uint8_t)NMEA0183_NO_VALUE, "MSK with empty fields: no value");
  DECODE("IIMSK,13.2,A,123,M,25,26,9");
  CHECK(E == ERR__PARSE_ERROR, "MSK with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIMSK,13.2,A,123,M,25,26"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "MSK: frame cut at any position"); }
}
static TestRegistrar _reg_Std_MSK("Std_MSK", Std_MSK);

//-----------------------------------------------------------------------------
// MSS: MSK Receiver Signal Status
static void Std_MSS(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIMSS,121,122,15.6,124,25");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_MSS && D.ParseIsValid, "MSS decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MSS.SignalStrength == 121, "MSS: SignalStrength == 121");
  CHECK(D.MSS.SNR == 122, "MSS: SNR == 122");
  CHECK(D.MSS.Frequency == 156, "MSS: Frequency == 156");
  CHECK(D.MSS.BitRate == 124, "MSS: BitRate == 124");
  CHECK(D.MSS.Channel == 25, "MSS: Channel == 25");
  DECODE("IIMSS,,,,,");
  CHECK(E == ERR_OK, "MSS with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MSS.SignalStrength == (uint16_t)NMEA0183_NO_VALUE && D.MSS.SNR == (uint16_t)NMEA0183_NO_VALUE && D.MSS.Frequency == (uint16_t)NMEA0183_NO_VALUE && D.MSS.BitRate == (uint16_t)NMEA0183_NO_VALUE && D.MSS.Channel == (uint8_t)NMEA0183_NO_VALUE, "MSS with empty fields: no value");
  DECODE("IIMSS,121,122,15.6,124,25,9");
  CHECK(E == ERR__PARSE_ERROR, "MSS with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIMSS,121,122,15.6,124,25"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "MSS: frame cut at any position"); }
}
static TestRegistrar _reg_Std_MSS("Std_MSS", Std_MSS);

//-----------------------------------------------------------------------------
// OSD: Own Ship Data
static void Std_OSD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIOSD,13.32,A,15.46,B,17.60,W,19.74,20.81,N");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_OSD && D.ParseIsValid, "OSD decoded (error 0x%X)", (unsigned)E);
  CHECK(D.OSD.Heading == 1332, "OSD: Heading == 1332");
  CHECK(D.OSD.HeadingStatus == 'A', "OSD: HeadingStatus == 'A'");
  CHECK(D.OSD.Course == 1546, "OSD: Course == 1546");
  CHECK(D.OSD.CourseReference == 'B', "OSD: CourseReference == 'B'");
  CHECK(D.OSD.Speed == 1760, "OSD: Speed == 1760");
  CHECK(D.OSD.SpeedReference == 'W', "OSD: SpeedReference == 'W'");
  CHECK(D.OSD.Set == 1974, "OSD: Set == 1974");
  CHECK(D.OSD.Drift == 2081, "OSD: Drift == 2081");
  CHECK(D.OSD.SpeedUnits == 'N', "OSD: SpeedUnits == 'N'");
  DECODE("IIOSD,,,,,,,,,");
  CHECK(E == ERR_OK, "OSD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.OSD.Heading == (uint16_t)NMEA0183_NO_VALUE && D.OSD.HeadingStatus == ' ' && D.OSD.Course == (uint16_t)NMEA0183_NO_VALUE && D.OSD.CourseReference == ' ' && D.OSD.Speed == (uint16_t)NMEA0183_NO_VALUE && D.OSD.SpeedReference == ' ' && D.OSD.Set == (uint16_t)NMEA0183_NO_VALUE && D.OSD.Drift == (uint16_t)NMEA0183_NO_VALUE && D.OSD.SpeedUnits == ' ', "OSD with empty fields: no value");
  DECODE("IIOSD,13.32,A,15.46,B,17.60,W,19.74,20.81,N,9");
  CHECK(E == ERR__PARSE_ERROR, "OSD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIOSD,13.32,A,15.46,B,17.60,W,19.74,20.81,N"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "OSD: frame cut at any position"); }
}
static TestRegistrar _reg_Std_OSD("Std_OSD", Std_OSD);

//-----------------------------------------------------------------------------
// RSD: RADAR System Data
static void Std_RSD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIRSD,13.32,14.39,15.46,16.53,17.60,18.67,19.74,20.81,21.88,22.95,23.02,N,N");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RSD && D.ParseIsValid, "RSD decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RSD.Origin1Range == 1332, "RSD: Origin1Range == 1332");
  CHECK(D.RSD.Origin1Bearing == 1439, "RSD: Origin1Bearing == 1439");
  CHECK(D.RSD.VRM1 == 1546, "RSD: VRM1 == 1546");
  CHECK(D.RSD.EBL1 == 1653, "RSD: EBL1 == 1653");
  CHECK(D.RSD.Origin2Range == 1760, "RSD: Origin2Range == 1760");
  CHECK(D.RSD.Origin2Bearing == 1867, "RSD: Origin2Bearing == 1867");
  CHECK(D.RSD.VRM2 == 1974, "RSD: VRM2 == 1974");
  CHECK(D.RSD.EBL2 == 2081, "RSD: EBL2 == 2081");
  CHECK(D.RSD.CursorRange == 2188, "RSD: CursorRange == 2188");
  CHECK(D.RSD.CursorBearing == 2295, "RSD: CursorBearing == 2295");
  CHECK(D.RSD.RangeScale == 2302, "RSD: RangeScale == 2302");
  CHECK(D.RSD.RangeUnits == 'N', "RSD: RangeUnits == 'N'");
  CHECK(D.RSD.DisplayRotation == 'N', "RSD: DisplayRotation == 'N'");
  DECODE("IIRSD,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "RSD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RSD.Origin1Range == (uint16_t)NMEA0183_NO_VALUE && D.RSD.Origin1Bearing == (uint16_t)NMEA0183_NO_VALUE && D.RSD.VRM1 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.EBL1 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.Origin2Range == (uint16_t)NMEA0183_NO_VALUE && D.RSD.Origin2Bearing == (uint16_t)NMEA0183_NO_VALUE && D.RSD.VRM2 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.EBL2 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.CursorRange == (uint16_t)NMEA0183_NO_VALUE && D.RSD.CursorBearing == (uint16_t)NMEA0183_NO_VALUE && D.RSD.RangeScale == (uint16_t)NMEA0183_NO_VALUE && D.RSD.RangeUnits == ' ' && D.RSD.DisplayRotation == ' ', "RSD with empty fields: no value");
  DECODE("IIRSD,13.32,14.39,15.46,16.53,17.60,18.67,19.74,20.81,21.88,22.95,23.02,N,N,9");
  CHECK(E == ERR__PARSE_ERROR, "RSD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIRSD,13.32,14.39,15.46,16.53,17.60,18.67,19.74,20.81,21.88,22.95,23.02,N,N"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "RSD: frame cut at any position"); }
}
static TestRegistrar _reg_Std_RSD("Std_RSD", Std_RSD);

//-----------------------------------------------------------------------------
// RTE: Routes
static void Std_RTE(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIRTE,21,22,c,S4,S16,S17");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RTE && D.ParseIsValid, "RTE decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RTE.TotalSentences == 21, "RTE: TotalSentences == 21");
  CHECK(D.RTE.SentenceNumber == 22, "RTE: SentenceNumber == 22");
  CHECK(D.RTE.Mode == 'c', "RTE: Mode == 'c'");
  CHECK(IsStr(D.RTE.RouteID, "S4"), "RTE: IsStr(RouteID, 'S4')");
  CHECK(IsStr(D.RTE.Waypoints[0], "S16"), "RTE: IsStr(Waypoints[0], 'S16')");
  CHECK(IsStr(D.RTE.Waypoints[1], "S17"), "RTE: IsStr(Waypoints[1], 'S17')");
  CHECK(D.RTE.WaypointsCount == 2, "RTE: WaypointsCount == 2");
  DECODE("IIRTE,,,,");
  CHECK(E == ERR_OK, "RTE with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RTE.TotalSentences == (uint8_t)NMEA0183_NO_VALUE && D.RTE.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.RTE.Mode == ' ' && D.RTE.RouteID[0] == '\0' && D.RTE.WaypointsCount == 0, "RTE with empty fields: no value");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIRTE,21,22,c,S4,S16,S17"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "RTE: frame cut at any position"); }
}
static TestRegistrar _reg_Std_RTE("Std_RTE", Std_RTE);

//-----------------------------------------------------------------------------
// SFI: Scanning Frequency Information
static void Std_SFI(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISFI,21,22,1234577,d,1234578,d");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SFI && D.ParseIsValid, "SFI decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SFI.TotalSentences == 21, "SFI: TotalSentences == 21");
  CHECK(D.SFI.SentenceNumber == 22, "SFI: SentenceNumber == 22");
  CHECK(D.SFI.Frequencies[0].Frequency == 1234577u, "SFI: Frequencies[0].Frequency == 1234577u");
  CHECK(D.SFI.Frequencies[0].Mode == 'd', "SFI: Frequencies[0].Mode == 'd'");
  CHECK(D.SFI.Frequencies[1].Frequency == 1234578u, "SFI: Frequencies[1].Frequency == 1234578u");
  CHECK(D.SFI.Frequencies[1].Mode == 'd', "SFI: Frequencies[1].Mode == 'd'");
  CHECK(D.SFI.FrequenciesCount == 2, "SFI: FrequenciesCount == 2");
  DECODE("IISFI,,");
  CHECK(E == ERR_OK, "SFI with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SFI.TotalSentences == (uint8_t)NMEA0183_NO_VALUE && D.SFI.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.SFI.FrequenciesCount == 0, "SFI with empty fields: no value");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISFI,21,22,1234577,d,1234578,d"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SFI: frame cut at any position"); }
}
static TestRegistrar _reg_Std_SFI("Std_SFI", Std_SFI);

//-----------------------------------------------------------------------------
// SSD: Ship Static Data
static void Std_SSD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISSD,S1,S2,123,124,25,26,0,S8");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SSD && D.ParseIsValid, "SSD decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.SSD.CallSign, "S1"), "SSD: IsStr(CallSign, 'S1')");
  CHECK(IsStr(D.SSD.Name, "S2"), "SSD: IsStr(Name, 'S2')");
  CHECK(D.SSD.RefPointFromBow == 123, "SSD: RefPointFromBow == 123");
  CHECK(D.SSD.RefPointFromStern == 124, "SSD: RefPointFromStern == 124");
  CHECK(D.SSD.RefPointFromPort == 25, "SSD: RefPointFromPort == 25");
  CHECK(D.SSD.RefPointFromStarboard == 26, "SSD: RefPointFromStarboard == 26");
  CHECK(D.SSD.DTEflag == '0', "SSD: DTEflag == '0'");
  CHECK(IsStr(D.SSD.SourceID, "S8"), "SSD: IsStr(SourceID, 'S8')");
  DECODE("IISSD,,,,,,,,");
  CHECK(E == ERR_OK, "SSD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SSD.CallSign[0] == '\0' && D.SSD.Name[0] == '\0' && D.SSD.RefPointFromBow == (uint16_t)NMEA0183_NO_VALUE && D.SSD.RefPointFromStern == (uint16_t)NMEA0183_NO_VALUE && D.SSD.RefPointFromPort == (uint8_t)NMEA0183_NO_VALUE && D.SSD.RefPointFromStarboard == (uint8_t)NMEA0183_NO_VALUE && D.SSD.DTEflag == ' ' && D.SSD.SourceID[0] == '\0', "SSD with empty fields: no value");
  DECODE("IISSD,S1,S2,123,124,25,26,0,S8,9");
  CHECK(E == ERR__PARSE_ERROR, "SSD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISSD,S1,S2,123,124,25,26,0,S8"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SSD: frame cut at any position"); }
}
static TestRegistrar _reg_Std_SSD("Std_SSD", Std_SSD);

//-----------------------------------------------------------------------------
// STN: Multiple Data ID
static void Std_STN(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISTN,21");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_STN && D.ParseIsValid, "STN decoded (error 0x%X)", (unsigned)E);
  CHECK(D.STN.TalkerNumber == 21, "STN: TalkerNumber == 21");
  DECODE("IISTN,");
  CHECK(E == ERR_OK, "STN with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.STN.TalkerNumber == (uint8_t)NMEA0183_NO_VALUE, "STN with empty fields: no value");
  DECODE("IISTN,21,9");
  CHECK(E == ERR__PARSE_ERROR, "STN with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISTN,21"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "STN: frame cut at any position"); }
}
static TestRegistrar _reg_Std_STN("Std_STN", Std_STN);

//-----------------------------------------------------------------------------
// TLB: Target Label
static void Std_TLB(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITLB,124,S4,125,S5");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TLB && D.ParseIsValid, "TLB decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TLB.Labels[0].TargetNumber == 124, "TLB: Labels[0].TargetNumber == 124");
  CHECK(IsStr(D.TLB.Labels[0].Label, "S4"), "TLB: IsStr(Labels[0].Label, 'S4')");
  CHECK(D.TLB.Labels[1].TargetNumber == 125, "TLB: Labels[1].TargetNumber == 125");
  CHECK(IsStr(D.TLB.Labels[1].Label, "S5"), "TLB: IsStr(Labels[1].Label, 'S5')");
  CHECK(D.TLB.LabelsCount == 2, "TLB: LabelsCount == 2");
  DECODE("IITLB,");
  CHECK(E == ERR_OK, "TLB with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TLB.LabelsCount == 0, "TLB with empty fields: no value");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITLB,124,S4,125,S5"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TLB: frame cut at any position"); }
}
static TestRegistrar _reg_Std_TLB("Std_TLB", Std_TLB);

//-----------------------------------------------------------------------------
// TLL: Target Latitude and Longitude
static void Std_TLL(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITLL,21,4917.24,N,12309.57,W,S4,123456.78,T,R");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TLL && D.ParseIsValid, "TLL decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TLL.TargetNumber == 21, "TLL: TargetNumber == 21");
  CHECK(D.TLL.Latitude.Direction == 'N', "TLL: Latitude.Direction == 'N'");
  CHECK(D.TLL.Latitude.Degree == 49, "TLL: Latitude.Degree == 49");
  CHECK(D.TLL.Latitude.Minute == 172400000u, "TLL: Latitude.Minute == 172400000u");
  CHECK(D.TLL.Longitude.Direction == 'W', "TLL: Longitude.Direction == 'W'");
  CHECK(D.TLL.Longitude.Degree == 123, "TLL: Longitude.Degree == 123");
  CHECK(D.TLL.Longitude.Minute == 95700000u, "TLL: Longitude.Minute == 95700000u");
  CHECK(IsStr(D.TLL.Name, "S4"), "TLL: IsStr(Name, 'S4')");
  CHECK(D.TLL.Time.Hour == 12, "TLL: Time.Hour == 12");
  CHECK(D.TLL.Time.Minute == 34, "TLL: Time.Minute == 34");
  CHECK(D.TLL.Time.Second == 56, "TLL: Time.Second == 56");
  CHECK(D.TLL.Time.MilliS == 780, "TLL: Time.MilliS == 780");
  CHECK(D.TLL.Status == 'T', "TLL: Status == 'T'");
  CHECK(D.TLL.Reference == 'R', "TLL: Reference == 'R'");
  DECODE("IITLL,,,,,,,,,");
  CHECK(E == ERR_OK, "TLL with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TLL.TargetNumber == (uint8_t)NMEA0183_NO_VALUE && D.TLL.Latitude.Minute == NMEA0183_NO_VALUE && D.TLL.Latitude.Direction == ' ' && D.TLL.Longitude.Minute == NMEA0183_NO_VALUE && D.TLL.Longitude.Direction == ' ' && D.TLL.Name[0] == '\0' && D.TLL.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.TLL.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.TLL.Status == ' ' && D.TLL.Reference == ' ', "TLL with empty fields: no value");
  DECODE("IITLL,21,4917.24,N,12309.57,W,S4,123456.78,T,R,9");
  CHECK(E == ERR__PARSE_ERROR, "TLL with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITLL,21,4917.24,N,12309.57,W,S4,123456.78,T,R"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TLL: frame cut at any position"); }
}
static TestRegistrar _reg_Std_TLL("Std_TLL", Std_TLL);

//-----------------------------------------------------------------------------
// TTM: Tracked Target Message
static void Std_TTM(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITTM,21,14.39,15.46,T,17.60,18.67,R,20.81,-7.88,N,S11,T,R,123456.78,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TTM && D.ParseIsValid, "TTM decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TTM.TargetNumber == 21, "TTM: TargetNumber == 21");
  CHECK(D.TTM.Distance == 1439, "TTM: Distance == 1439");
  CHECK(D.TTM.Bearing == 1546, "TTM: Bearing == 1546");
  CHECK(D.TTM.BearingReference == 'T', "TTM: BearingReference == 'T'");
  CHECK(D.TTM.Speed == 1760, "TTM: Speed == 1760");
  CHECK(D.TTM.Course == 1867, "TTM: Course == 1867");
  CHECK(D.TTM.CourseReference == 'R', "TTM: CourseReference == 'R'");
  CHECK(D.TTM.CPAdistance == 2081, "TTM: CPAdistance == 2081");
  CHECK(D.TTM.TimeToCPA == -788, "TTM: TimeToCPA == -788");
  CHECK(D.TTM.Units == 'N', "TTM: Units == 'N'");
  CHECK(IsStr(D.TTM.Name, "S11"), "TTM: IsStr(Name, 'S11')");
  CHECK(D.TTM.Status == 'T', "TTM: Status == 'T'");
  CHECK(D.TTM.Reference == 'R', "TTM: Reference == 'R'");
  CHECK(D.TTM.Time.Hour == 12, "TTM: Time.Hour == 12");
  CHECK(D.TTM.Time.Minute == 34, "TTM: Time.Minute == 34");
  CHECK(D.TTM.Time.Second == 56, "TTM: Time.Second == 56");
  CHECK(D.TTM.Time.MilliS == 780, "TTM: Time.MilliS == 780");
  CHECK(D.TTM.Acquisition == 'A', "TTM: Acquisition == 'A'");
  DECODE("IITTM,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "TTM with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TTM.TargetNumber == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Distance == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Bearing == (uint16_t)NMEA0183_NO_VALUE && D.TTM.BearingReference == ' ' && D.TTM.Speed == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Course == (uint16_t)NMEA0183_NO_VALUE && D.TTM.CourseReference == ' ' && D.TTM.CPAdistance == (uint16_t)NMEA0183_NO_VALUE && D.TTM.TimeToCPA == NMEA0183_NO_VALUE_S32 && D.TTM.Units == ' ' && D.TTM.Name[0] == '\0' && D.TTM.Status == ' ' && D.TTM.Reference == ' ' && D.TTM.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Acquisition == ' ', "TTM with empty fields: no value");
  DECODE("IITTM,21,14.39,15.46,T,17.60,18.67,R,20.81,-7.88,N,S11,T,R,123456.78,A,9");
  CHECK(E == ERR__PARSE_ERROR, "TTM with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITTM,21,14.39,15.46,T,17.60,18.67,R,20.81,-7.88,N,S11,T,R,123456.78,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TTM: frame cut at any position"); }
}
static TestRegistrar _reg_Std_TTM("Std_TTM", Std_TTM);

//-----------------------------------------------------------------------------
// TUT: Transmission of Multi-language Text
static void Std_TUT(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITUT,S1,1F,1F,24,S5,S6");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TUT && D.ParseIsValid, "TUT decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.TUT.SourceID, "S1"), "TUT: IsStr(SourceID, 'S1')");
  CHECK(D.TUT.TotalSentences == 0x1F, "TUT: TotalSentences == 0x1F");
  CHECK(D.TUT.SentenceNumber == 0x1F, "TUT: SentenceNumber == 0x1F");
  CHECK(D.TUT.SequentialID == 24, "TUT: SequentialID == 24");
  CHECK(IsStr(D.TUT.TranslationCode, "S5"), "TUT: IsStr(TranslationCode, 'S5')");
  CHECK(IsStr(D.TUT.TextBody, "S6"), "TUT: IsStr(TextBody, 'S6')");
  DECODE("IITUT,,,,,,");
  CHECK(E == ERR_OK, "TUT with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TUT.SourceID[0] == '\0' && D.TUT.TotalSentences == (uint8_t)NMEA0183_NO_VALUE && D.TUT.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.TUT.SequentialID == (uint8_t)NMEA0183_NO_VALUE && D.TUT.TranslationCode[0] == '\0' && D.TUT.TextBody[0] == '\0', "TUT with empty fields: no value");
  DECODE("IITUT,S1,1F,1F,24,S5,S6,9");
  CHECK(E == ERR__PARSE_ERROR, "TUT with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITUT,S1,1F,1F,24,S5,S6"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TUT: frame cut at any position"); }
}
static TestRegistrar _reg_Std_TUT("Std_TUT", Std_TUT);

//-----------------------------------------------------------------------------
// VSD: UAIS Voyage Static Data
static void Std_VSD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIVSD,21,2.9,123,S4,123456.78,26,27,28,29");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VSD && D.ParseIsValid, "VSD decoded (error 0x%X)", (unsigned)E);
  CHECK(D.VSD.ShipType == 21, "VSD: ShipType == 21");
  CHECK(D.VSD.Draught == 29, "VSD: Draught == 29");
  CHECK(D.VSD.PersonsOnBoard == 123, "VSD: PersonsOnBoard == 123");
  CHECK(IsStr(D.VSD.Destination, "S4"), "VSD: IsStr(Destination, 'S4')");
  CHECK(D.VSD.ETA.Hour == 12, "VSD: ETA.Hour == 12");
  CHECK(D.VSD.ETA.Minute == 34, "VSD: ETA.Minute == 34");
  CHECK(D.VSD.ETA.Second == 56, "VSD: ETA.Second == 56");
  CHECK(D.VSD.ETA.MilliS == 780, "VSD: ETA.MilliS == 780");
  CHECK(D.VSD.ETAday == 26, "VSD: ETAday == 26");
  CHECK(D.VSD.ETAmonth == 27, "VSD: ETAmonth == 27");
  CHECK(D.VSD.NavigationalStatus == 28, "VSD: NavigationalStatus == 28");
  CHECK(D.VSD.RegionalFlags == 29, "VSD: RegionalFlags == 29");
  DECODE("IIVSD,,,,,,,,,");
  CHECK(E == ERR_OK, "VSD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.VSD.ShipType == (uint8_t)NMEA0183_NO_VALUE && D.VSD.Draught == (uint8_t)NMEA0183_NO_VALUE && D.VSD.PersonsOnBoard == (uint16_t)NMEA0183_NO_VALUE && D.VSD.Destination[0] == '\0' && D.VSD.ETA.Hour == (uint8_t)NMEA0183_NO_VALUE && D.VSD.ETA.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.VSD.ETAday == (uint8_t)NMEA0183_NO_VALUE && D.VSD.ETAmonth == (uint8_t)NMEA0183_NO_VALUE && D.VSD.NavigationalStatus == (uint8_t)NMEA0183_NO_VALUE && D.VSD.RegionalFlags == (uint8_t)NMEA0183_NO_VALUE, "VSD with empty fields: no value");
  DECODE("IIVSD,21,2.9,123,S4,123456.78,26,27,28,29,9");
  CHECK(E == ERR__PARSE_ERROR, "VSD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIVSD,21,2.9,123,S4,123456.78,26,27,28,29"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "VSD: frame cut at any position"); }
}
static TestRegistrar _reg_Std_VSD("Std_VSD", Std_VSD);

//-----------------------------------------------------------------------------
// WCV: Waypoint Closure Velocity
static void Std_WCV(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIWCV,-4.32,N,S3,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_WCV && D.ParseIsValid, "WCV decoded (error 0x%X)", (unsigned)E);
  CHECK(D.WCV.Velocity == -432, "WCV: Velocity == -432");
  CHECK(IsStr(D.WCV.WaypointID, "S3"), "WCV: IsStr(WaypointID, 'S3')");
  CHECK(D.WCV.ModeIndicator == 'A', "WCV: ModeIndicator == 'A'");
  DECODE("IIWCV,,,,");
  CHECK(E == ERR_OK, "WCV with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.WCV.Velocity == NMEA0183_NO_VALUE_S32 && D.WCV.WaypointID[0] == '\0' && D.WCV.ModeIndicator == ' ', "WCV with empty fields: no value");
  DECODE("IIWCV,-4.32,N,S3,A,9");
  CHECK(E == ERR__PARSE_ERROR, "WCV with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIWCV,-4.32,N,S3,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "WCV: frame cut at any position"); }
}
static TestRegistrar _reg_Std_WCV("Std_WCV", Std_WCV);

//-----------------------------------------------------------------------------
// WNC: Distance - Waypoint to Waypoint
static void Std_WNC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIWNC,1235.32,N,1237.46,K,S5,S6");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_WNC && D.ParseIsValid, "WNC decoded (error 0x%X)", (unsigned)E);
  CHECK(D.WNC.DistanceNM == 123532u, "WNC: DistanceNM == 123532u");
  CHECK(D.WNC.DistanceKm == 123746u, "WNC: DistanceKm == 123746u");
  CHECK(IsStr(D.WNC.ToWaypointID, "S5"), "WNC: IsStr(ToWaypointID, 'S5')");
  CHECK(IsStr(D.WNC.FromWaypointID, "S6"), "WNC: IsStr(FromWaypointID, 'S6')");
  DECODE("IIWNC,,,,,,");
  CHECK(E == ERR_OK, "WNC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.WNC.DistanceNM == (uint32_t)NMEA0183_NO_VALUE && D.WNC.DistanceKm == (uint32_t)NMEA0183_NO_VALUE && D.WNC.ToWaypointID[0] == '\0' && D.WNC.FromWaypointID[0] == '\0', "WNC with empty fields: no value");
  DECODE("IIWNC,1235.32,N,1237.46,K,S5,S6,9");
  CHECK(E == ERR__PARSE_ERROR, "WNC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIWNC,1235.32,N,1237.46,K,S5,S6"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "WNC: frame cut at any position"); }
}
static TestRegistrar _reg_Std_WNC("Std_WNC", Std_WNC);

//-----------------------------------------------------------------------------
// ZDL: Time and Distance to Variable Point
static void Std_ZDL(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIZDL,123456.78,1236.39,T");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ZDL && D.ParseIsValid, "ZDL decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ZDL.TimeToPoint.Hour == 12, "ZDL: TimeToPoint.Hour == 12");
  CHECK(D.ZDL.TimeToPoint.Minute == 34, "ZDL: TimeToPoint.Minute == 34");
  CHECK(D.ZDL.TimeToPoint.Second == 56, "ZDL: TimeToPoint.Second == 56");
  CHECK(D.ZDL.TimeToPoint.MilliS == 780, "ZDL: TimeToPoint.MilliS == 780");
  CHECK(D.ZDL.DistanceNM == 123639u, "ZDL: DistanceNM == 123639u");
  CHECK(D.ZDL.PointType == 'T', "ZDL: PointType == 'T'");
  DECODE("IIZDL,,,");
  CHECK(E == ERR_OK, "ZDL with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ZDL.TimeToPoint.Hour == (uint8_t)NMEA0183_NO_VALUE && D.ZDL.TimeToPoint.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.ZDL.DistanceNM == (uint32_t)NMEA0183_NO_VALUE && D.ZDL.PointType == ' ', "ZDL with empty fields: no value");
  DECODE("IIZDL,123456.78,1236.39,T,9");
  CHECK(E == ERR__PARSE_ERROR, "ZDL with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIZDL,123456.78,1236.39,T"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ZDL: frame cut at any position"); }
}
static TestRegistrar _reg_Std_ZDL("Std_ZDL", Std_ZDL);

int main(void) { return RunAllTests(); }
