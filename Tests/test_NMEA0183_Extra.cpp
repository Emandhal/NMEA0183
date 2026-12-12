// Tests of the sentences ABM, BBM, DCN, DSC, DSE, DSI, DSR, GLC, GMP, LCD, MLA, RMA, RLM and of the sentences of the obsolete navigation systems (formats of Docs/):
// generated from the specification of the sentences, the expected values are computed from the formats and not by the library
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
static const char* MakeFrame(const char* body, char start = '$')
{
  static char Frames[8][256];
  static unsigned Index = 0;
  char* Out = Frames[Index++ & 7u];
  uint8_t Crc = 0;
  for (const char* p = body; *p != '\0'; ++p) Crc ^= (uint8_t)*p;
  snprintf(Out, 256, "%c%s*%02X", start, body, Crc);
  return Out;
}

// Decode a frame in the data D (set to 0xAA before to find the fields that are not set) and keep the error in E
#define DECODE(body)    do { memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine(MakeFrame(body), &D); } while (0)
#define DECODEe(body)   do { memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine(MakeFrame(body, '!'), &D); } while (0) // Encapsulation sentence

static bool IsStr(const char* a, const char* b) { return strcmp(a, b) == 0; }

//-----------------------------------------------------------------------------
// ABM: UAIS Addressed Binary and Safety Related Message
static void Extra_ABM(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODEe("IIABM,3,4,5,70039,7,8,Q6,10");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ABM && D.ParseIsValid, "ABM decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ABM.TotalSentences == 3u, "ABM: D.ABM.TotalSentences == 3u");
  CHECK(D.ABM.SentenceNumber == 4u, "ABM: D.ABM.SentenceNumber == 4u");
  CHECK(D.ABM.SequentialID == 5u, "ABM: D.ABM.SequentialID == 5u");
  CHECK(D.ABM.MMSI == 70039u, "ABM: D.ABM.MMSI == 70039u");
  CHECK(D.ABM.Channel == 7u, "ABM: D.ABM.Channel == 7u");
  CHECK(D.ABM.MessageID == 8u, "ABM: D.ABM.MessageID == 8u");
  CHECK(IsStr(D.ABM.Data, "Q6"), "ABM: IsStr(D.ABM.Data, \"Q6\")");
  CHECK(D.ABM.FillBits == 10u, "ABM: D.ABM.FillBits == 10u");
  DECODEe("IIABM,,,,,,,,");
  CHECK(E == ERR_OK, "ABM with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ABM.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "ABM empty fields: no value");
  CHECK(D.ABM.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "ABM empty fields: no value");
  CHECK(D.ABM.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "ABM empty fields: no value");
  CHECK(D.ABM.MMSI == (uint32_t)NMEA0183_NO_VALUE, "ABM empty fields: no value");
  CHECK(D.ABM.Channel == (uint8_t)NMEA0183_NO_VALUE, "ABM empty fields: no value");
  CHECK(D.ABM.MessageID == (uint8_t)NMEA0183_NO_VALUE, "ABM empty fields: no value");
  CHECK(D.ABM.Data[0] == '\0', "ABM empty fields: no value");
  CHECK(D.ABM.FillBits == (uint8_t)NMEA0183_NO_VALUE, "ABM empty fields: no value");
  DECODEe("IIABM,3,4,5,70039,7,8,Q6,10,9");
  CHECK(E == ERR__PARSE_ERROR, "ABM with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIABM,3,4,5,70039,7,8,Q6,10"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ABM: frame cut at any position"); }
  DECODE("IIABM,3,4,5,70039,7,8,Q6,10");
  CHECK(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, "ABM is an encapsulation sentence: with '$' it is unknown");
}
static TestRegistrar _reg_Extra_ABM("Extra_ABM", Extra_ABM);

//-----------------------------------------------------------------------------
// BBM: UAIS Broadcast Binary Message
static void Extra_BBM(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODEe("IIBBM,3,4,5,6,7,Q5,9");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_BBM && D.ParseIsValid, "BBM decoded (error 0x%X)", (unsigned)E);
  CHECK(D.AISbroadcast.TotalSentences == 3u, "BBM: D.AISbroadcast.TotalSentences == 3u");
  CHECK(D.AISbroadcast.SentenceNumber == 4u, "BBM: D.AISbroadcast.SentenceNumber == 4u");
  CHECK(D.AISbroadcast.SequentialID == 5u, "BBM: D.AISbroadcast.SequentialID == 5u");
  CHECK(D.AISbroadcast.Channel == 6u, "BBM: D.AISbroadcast.Channel == 6u");
  CHECK(D.AISbroadcast.MessageID == 7u, "BBM: D.AISbroadcast.MessageID == 7u");
  CHECK(IsStr(D.AISbroadcast.Data, "Q5"), "BBM: IsStr(D.AISbroadcast.Data, \"Q5\")");
  CHECK(D.AISbroadcast.FillBits == 9u, "BBM: D.AISbroadcast.FillBits == 9u");
  DECODEe("IIBBM,,,,,,,");
  CHECK(E == ERR_OK, "BBM with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.AISbroadcast.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "BBM empty fields: no value");
  CHECK(D.AISbroadcast.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "BBM empty fields: no value");
  CHECK(D.AISbroadcast.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "BBM empty fields: no value");
  CHECK(D.AISbroadcast.Channel == (uint8_t)NMEA0183_NO_VALUE, "BBM empty fields: no value");
  CHECK(D.AISbroadcast.MessageID == (uint8_t)NMEA0183_NO_VALUE, "BBM empty fields: no value");
  CHECK(D.AISbroadcast.Data[0] == '\0', "BBM empty fields: no value");
  CHECK(D.AISbroadcast.FillBits == (uint8_t)NMEA0183_NO_VALUE, "BBM empty fields: no value");
  DECODEe("IIBBM,3,4,5,6,7,Q5,9,9");
  CHECK(E == ERR__PARSE_ERROR, "BBM with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIBBM,3,4,5,6,7,Q5,9"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "BBM: frame cut at any position"); }
  DECODE("IIBBM,3,4,5,6,7,Q5,9");
  CHECK(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, "BBM is an encapsulation sentence: with '$' it is unknown");
}
static TestRegistrar _reg_Extra_BBM("Extra_BBM", Extra_BBM);

//-----------------------------------------------------------------------------
// DCN: Decca Position
static void Extra_DCN(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDCN,Q0,Q1,700.263,D,Q4,700.653,G,Q7,701.043,A,B,C,D,701.693,N,18");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DCN && D.ParseIsValid, "DCN decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.DCN.ChainID, "Q0"), "DCN: IsStr(D.DCN.ChainID, \"Q0\")");
  CHECK(IsStr(D.DCN.RedZone, "Q1"), "DCN: IsStr(D.DCN.RedZone, \"Q1\")");
  CHECK(D.DCN.RedLOP == 700263u, "DCN: D.DCN.RedLOP == 700263u");
  CHECK(D.DCN.RedStatus == 'D', "DCN: D.DCN.RedStatus == 'D'");
  CHECK(IsStr(D.DCN.GreenZone, "Q4"), "DCN: IsStr(D.DCN.GreenZone, \"Q4\")");
  CHECK(D.DCN.GreenLOP == 700653u, "DCN: D.DCN.GreenLOP == 700653u");
  CHECK(D.DCN.GreenStatus == 'G', "DCN: D.DCN.GreenStatus == 'G'");
  CHECK(IsStr(D.DCN.PurpleZone, "Q7"), "DCN: IsStr(D.DCN.PurpleZone, \"Q7\")");
  CHECK(D.DCN.PurpleLOP == 701043u, "DCN: D.DCN.PurpleLOP == 701043u");
  CHECK(D.DCN.PurpleStatus == 'A', "DCN: D.DCN.PurpleStatus == 'A'");
  CHECK(D.DCN.RedNavigationUse == 'B', "DCN: D.DCN.RedNavigationUse == 'B'");
  CHECK(D.DCN.GreenNavigationUse == 'C', "DCN: D.DCN.GreenNavigationUse == 'C'");
  CHECK(D.DCN.PurpleNavigationUse == 'D', "DCN: D.DCN.PurpleNavigationUse == 'D'");
  CHECK(D.DCN.Uncertainty == 701693u, "DCN: D.DCN.Uncertainty == 701693u");
  CHECK(D.DCN.FixDataBasis == 18u, "DCN: D.DCN.FixDataBasis == 18u");
  DECODE("IIDCN,,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "DCN with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DCN.ChainID[0] == '\0', "DCN empty fields: no value");
  CHECK(D.DCN.RedZone[0] == '\0', "DCN empty fields: no value");
  CHECK(D.DCN.RedLOP == (uint32_t)NMEA0183_NO_VALUE, "DCN empty fields: no value");
  CHECK(D.DCN.RedStatus == ' ', "DCN empty fields: no value");
  CHECK(D.DCN.GreenZone[0] == '\0', "DCN empty fields: no value");
  CHECK(D.DCN.GreenLOP == (uint32_t)NMEA0183_NO_VALUE, "DCN empty fields: no value");
  CHECK(D.DCN.GreenStatus == ' ', "DCN empty fields: no value");
  CHECK(D.DCN.PurpleZone[0] == '\0', "DCN empty fields: no value");
  CHECK(D.DCN.PurpleLOP == (uint32_t)NMEA0183_NO_VALUE, "DCN empty fields: no value");
  CHECK(D.DCN.PurpleStatus == ' ', "DCN empty fields: no value");
  CHECK(D.DCN.RedNavigationUse == ' ', "DCN empty fields: no value");
  CHECK(D.DCN.GreenNavigationUse == ' ', "DCN empty fields: no value");
  CHECK(D.DCN.PurpleNavigationUse == ' ', "DCN empty fields: no value");
  CHECK(D.DCN.Uncertainty == (uint32_t)NMEA0183_NO_VALUE, "DCN empty fields: no value");
  CHECK(D.DCN.FixDataBasis == (uint8_t)NMEA0183_NO_VALUE, "DCN empty fields: no value");
  DECODE("IIDCN,Q0,Q1,700.263,D,Q4,700.653,G,Q7,701.043,A,B,C,D,701.693,N,18,9");
  CHECK(E == ERR__PARSE_ERROR, "DCN with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDCN,Q0,Q1,700.263,D,Q4,700.653,G,Q7,701.043,A,B,C,D,701.693,N,18"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DCN: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_DCN("Extra_DCN", Extra_DCN);

//-----------------------------------------------------------------------------
// DSC: Digital Selective Calling Information
static void Extra_DSC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDSC,3,Q1,5,6,7,Q5,Q6,Q7,11,A,B");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DSC && D.ParseIsValid, "DSC decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSC.FormatSpecifier == 3u, "DSC: D.DSC.FormatSpecifier == 3u");
  CHECK(IsStr(D.DSC.Address, "Q1"), "DSC: IsStr(D.DSC.Address, \"Q1\")");
  CHECK(D.DSC.Category == 5u, "DSC: D.DSC.Category == 5u");
  CHECK(D.DSC.Nature == 6u, "DSC: D.DSC.Nature == 6u");
  CHECK(D.DSC.CommunicationType == 7u, "DSC: D.DSC.CommunicationType == 7u");
  CHECK(IsStr(D.DSC.Position, "Q5"), "DSC: IsStr(D.DSC.Position, \"Q5\")");
  CHECK(IsStr(D.DSC.TimeOrPhone, "Q6"), "DSC: IsStr(D.DSC.TimeOrPhone, \"Q6\")");
  CHECK(IsStr(D.DSC.DistressMMSI, "Q7"), "DSC: IsStr(D.DSC.DistressMMSI, \"Q7\")");
  CHECK(D.DSC.DistressNature == 11u, "DSC: D.DSC.DistressNature == 11u");
  CHECK(D.DSC.Acknowledgement == 'A', "DSC: D.DSC.Acknowledgement == 'A'");
  CHECK(D.DSC.Expansion == 'B', "DSC: D.DSC.Expansion == 'B'");
  DECODE("IIDSC,,,,,,,,,,,");
  CHECK(E == ERR_OK, "DSC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSC.FormatSpecifier == (uint8_t)NMEA0183_NO_VALUE, "DSC empty fields: no value");
  CHECK(D.DSC.Address[0] == '\0', "DSC empty fields: no value");
  CHECK(D.DSC.Category == (uint8_t)NMEA0183_NO_VALUE, "DSC empty fields: no value");
  CHECK(D.DSC.Nature == (uint8_t)NMEA0183_NO_VALUE, "DSC empty fields: no value");
  CHECK(D.DSC.CommunicationType == (uint8_t)NMEA0183_NO_VALUE, "DSC empty fields: no value");
  CHECK(D.DSC.Position[0] == '\0', "DSC empty fields: no value");
  CHECK(D.DSC.TimeOrPhone[0] == '\0', "DSC empty fields: no value");
  CHECK(D.DSC.DistressMMSI[0] == '\0', "DSC empty fields: no value");
  CHECK(D.DSC.DistressNature == (uint8_t)NMEA0183_NO_VALUE, "DSC empty fields: no value");
  CHECK(D.DSC.Acknowledgement == ' ', "DSC empty fields: no value");
  CHECK(D.DSC.Expansion == ' ', "DSC empty fields: no value");
  DECODE("IIDSC,3,Q1,5,6,7,Q5,Q6,Q7,11,A,B,9");
  CHECK(E == ERR__PARSE_ERROR, "DSC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDSC,3,Q1,5,6,7,Q5,Q6,Q7,11,A,B"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DSC: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_DSC("Extra_DSC", Extra_DSC);

//-----------------------------------------------------------------------------
// DSE: Expanded Digital Selective Calling
static void Extra_DSE(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDSE,3,4,C,Q3,00,46500000,C01,TEXT");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DSE && D.ParseIsValid, "DSE decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSE.TotalSentences == 3u, "DSE: D.DSE.TotalSentences == 3u");
  CHECK(D.DSE.SentenceNumber == 4u, "DSE: D.DSE.SentenceNumber == 4u");
  CHECK(D.DSE.Flag == 'C', "DSE: D.DSE.Flag == 'C'");
  CHECK(IsStr(D.DSE.MMSI, "Q3"), "DSE: IsStr(D.DSE.MMSI, \"Q3\")");
  CHECK((D.DSE.DataSetsCount == 2) && IsStr(D.DSE.DataSets[0].Code, "00") && IsStr(D.DSE.DataSets[0].Data, "46500000") && IsStr(D.DSE.DataSets[1].Code, "C01") && IsStr(D.DSE.DataSets[1].Data, "TEXT"), "DSE: (D.DSE.DataSetsCount == 2) && IsStr(D.DSE.DataSets[0].Code, \"00\") && IsStr(D.DSE.DataSets[0].Data, \"46500000\") && Is");
  DECODE("IIDSE,,,,");
  CHECK(E == ERR_OK, "DSE with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSE.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "DSE empty fields: no value");
  CHECK(D.DSE.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "DSE empty fields: no value");
  CHECK(D.DSE.Flag == ' ', "DSE empty fields: no value");
  CHECK(D.DSE.MMSI[0] == '\0', "DSE empty fields: no value");
  CHECK(D.DSE.DataSetsCount == 0, "DSE empty fields: no value");
  DECODE("IIDSE,3,4,C,Q3,00,46500000,C01,TEXT,9");
  CHECK(E == ERR__PARSE_ERROR, "DSE with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDSE,3,4,C,Q3,00,46500000,C01,TEXT"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DSE: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_DSE("Extra_DSE", Extra_DSE);

//-----------------------------------------------------------------------------
// DSI: DSC Transponder Initialize
static void Extra_DSI(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDSI,3,4,Q2,1021,7,Q5,00,46500000,C01,TEXT,E");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DSI && D.ParseIsValid, "DSI decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSCinit.TotalSentences == 3u, "DSI: D.DSCinit.TotalSentences == 3u");
  CHECK(D.DSCinit.SentenceNumber == 4u, "DSI: D.DSCinit.SentenceNumber == 4u");
  CHECK(IsStr(D.DSCinit.MMSI, "Q2"), "DSI: IsStr(D.DSCinit.MMSI, \"Q2\")");
  CHECK(D.DSCinit.Course == 1021u, "DSI: D.DSCinit.Course == 1021u");
  CHECK(D.DSCinit.VesselType == 7u, "DSI: D.DSCinit.VesselType == 7u");
  CHECK(IsStr(D.DSCinit.Area, "Q5"), "DSI: IsStr(D.DSCinit.Area, \"Q5\")");
  CHECK((D.DSCinit.DataSetsCount == 2) && IsStr(D.DSCinit.DataSets[0].Code, "00") && IsStr(D.DSCinit.DataSets[0].Data, "46500000") && IsStr(D.DSCinit.DataSets[1].Code, "C01") && IsStr(D.DSCinit.DataSets[1].Data, "TEXT"), "DSI: (D.DSCinit.DataSetsCount == 2) && IsStr(D.DSCinit.DataSets[0].Code, \"00\") && IsStr(D.DSCinit.DataSets[0].Data, \"46500");
  CHECK(D.DSCinit.Expansion == 'E', "DSI: D.DSCinit.Expansion == 'E'");
  DECODE("IIDSI,,,,,,,");
  CHECK(E == ERR_OK, "DSI with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSCinit.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "DSI empty fields: no value");
  CHECK(D.DSCinit.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "DSI empty fields: no value");
  CHECK(D.DSCinit.MMSI[0] == '\0', "DSI empty fields: no value");
  CHECK(D.DSCinit.Course == (uint16_t)NMEA0183_NO_VALUE, "DSI empty fields: no value");
  CHECK(D.DSCinit.VesselType == (uint8_t)NMEA0183_NO_VALUE, "DSI empty fields: no value");
  CHECK(D.DSCinit.Area[0] == '\0', "DSI empty fields: no value");
  CHECK(D.DSCinit.Expansion == ' ', "DSI empty fields: no value");
  CHECK(D.DSCinit.DataSetsCount == 0, "DSI empty fields: no value");
  DECODE("IIDSI,3,4,Q2,1021,7,Q5,00,46500000,C01,TEXT,E,9");
  CHECK(E == ERR__PARSE_ERROR, "DSI with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDSI,3,4,Q2,1021,7,Q5,00,46500000,C01,TEXT,E"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DSI: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_DSI("Extra_DSI", Extra_DSI);

//-----------------------------------------------------------------------------
// DSR: DSC Transponder Response
static void Extra_DSR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDSR,3,4,Q2,00,46500000,C01,TEXT,E");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DSR && D.ParseIsValid, "DSR decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSR.TotalSentences == 3u, "DSR: D.DSR.TotalSentences == 3u");
  CHECK(D.DSR.SentenceNumber == 4u, "DSR: D.DSR.SentenceNumber == 4u");
  CHECK(IsStr(D.DSR.MMSI, "Q2"), "DSR: IsStr(D.DSR.MMSI, \"Q2\")");
  CHECK((D.DSR.DataSetsCount == 2) && IsStr(D.DSR.DataSets[0].Code, "00") && IsStr(D.DSR.DataSets[0].Data, "46500000") && IsStr(D.DSR.DataSets[1].Code, "C01") && IsStr(D.DSR.DataSets[1].Data, "TEXT"), "DSR: (D.DSR.DataSetsCount == 2) && IsStr(D.DSR.DataSets[0].Code, \"00\") && IsStr(D.DSR.DataSets[0].Data, \"46500000\") && Is");
  CHECK(D.DSR.Expansion == 'E', "DSR: D.DSR.Expansion == 'E'");
  DECODE("IIDSR,,,,");
  CHECK(E == ERR_OK, "DSR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DSR.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "DSR empty fields: no value");
  CHECK(D.DSR.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "DSR empty fields: no value");
  CHECK(D.DSR.MMSI[0] == '\0', "DSR empty fields: no value");
  CHECK(D.DSR.Expansion == ' ', "DSR empty fields: no value");
  CHECK(D.DSR.DataSetsCount == 0, "DSR empty fields: no value");
  DECODE("IIDSR,3,4,Q2,00,46500000,C01,TEXT,E,9");
  CHECK(E == ERR__PARSE_ERROR, "DSR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDSR,3,4,Q2,00,46500000,C01,TEXT,E"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DSR: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_DSR("Extra_DSR", Extra_DSR);

//-----------------------------------------------------------------------------
// GLC: Geographic Position, Loran-C
static void Extra_GLC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIGLC,1000,700.133,C,700.393,E,700.653,G,700.913,J,701.173,B,701.433,D");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GLC && D.ParseIsValid, "GLC decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GLC.GRI == 1000u, "GLC: D.GLC.GRI == 1000u");
  CHECK(D.GLC.MasterTOA == 700133u, "GLC: D.GLC.MasterTOA == 700133u");
  CHECK(D.GLC.MasterStatus == 'C', "GLC: D.GLC.MasterStatus == 'C'");
  CHECK(D.GLC.TD1 == 700393u, "GLC: D.GLC.TD1 == 700393u");
  CHECK(D.GLC.TD1status == 'E', "GLC: D.GLC.TD1status == 'E'");
  CHECK(D.GLC.TD2 == 700653u, "GLC: D.GLC.TD2 == 700653u");
  CHECK(D.GLC.TD2status == 'G', "GLC: D.GLC.TD2status == 'G'");
  CHECK(D.GLC.TD3 == 700913u, "GLC: D.GLC.TD3 == 700913u");
  CHECK(D.GLC.TD3status == 'J', "GLC: D.GLC.TD3status == 'J'");
  CHECK(D.GLC.TD4 == 701173u, "GLC: D.GLC.TD4 == 701173u");
  CHECK(D.GLC.TD4status == 'B', "GLC: D.GLC.TD4status == 'B'");
  CHECK(D.GLC.TD5 == 701433u, "GLC: D.GLC.TD5 == 701433u");
  CHECK(D.GLC.TD5status == 'D', "GLC: D.GLC.TD5status == 'D'");
  DECODE("IIGLC,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "GLC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GLC.GRI == (uint16_t)NMEA0183_NO_VALUE, "GLC empty fields: no value");
  CHECK(D.GLC.MasterTOA == (uint32_t)NMEA0183_NO_VALUE, "GLC empty fields: no value");
  CHECK(D.GLC.MasterStatus == ' ', "GLC empty fields: no value");
  CHECK(D.GLC.TD1 == (uint32_t)NMEA0183_NO_VALUE, "GLC empty fields: no value");
  CHECK(D.GLC.TD1status == ' ', "GLC empty fields: no value");
  CHECK(D.GLC.TD2 == (uint32_t)NMEA0183_NO_VALUE, "GLC empty fields: no value");
  CHECK(D.GLC.TD2status == ' ', "GLC empty fields: no value");
  CHECK(D.GLC.TD3 == (uint32_t)NMEA0183_NO_VALUE, "GLC empty fields: no value");
  CHECK(D.GLC.TD3status == ' ', "GLC empty fields: no value");
  CHECK(D.GLC.TD4 == (uint32_t)NMEA0183_NO_VALUE, "GLC empty fields: no value");
  CHECK(D.GLC.TD4status == ' ', "GLC empty fields: no value");
  CHECK(D.GLC.TD5 == (uint32_t)NMEA0183_NO_VALUE, "GLC empty fields: no value");
  CHECK(D.GLC.TD5status == ' ', "GLC empty fields: no value");
  DECODE("IIGLC,1000,700.133,C,700.393,E,700.653,G,700.913,J,701.173,B,701.433,D,9");
  CHECK(E == ERR__PARSE_ERROR, "GLC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIGLC,1000,700.133,C,700.393,E,700.653,G,700.913,J,701.173,B,701.433,D"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "GLC: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_GLC("Extra_GLC", Extra_GLC);

//-----------------------------------------------------------------------------
// GMP: GNSS Map Projection Fix Data
static void Extra_GMP(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIGMP,123519.25,Q1,Q2,-3.58,-3.69,Q5,9,104.93,-4.13,-4.24,7013.03,1077");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GMP && D.ParseIsValid, "GMP decoded (error 0x%X)", (unsigned)E);
  CHECK((D.GMP.Time.Hour == 12) && (D.GMP.Time.Minute == 35) && (D.GMP.Time.Second == 19) && (D.GMP.Time.MilliS == 250), "GMP: (D.GMP.Time.Hour == 12) && (D.GMP.Time.Minute == 35) && (D.GMP.Time.Second == 19) && (D.GMP.Time.MilliS == 250)");
  CHECK(IsStr(D.GMP.Projection, "Q1"), "GMP: IsStr(D.GMP.Projection, \"Q1\")");
  CHECK(IsStr(D.GMP.MapZone, "Q2"), "GMP: IsStr(D.GMP.MapZone, \"Q2\")");
  CHECK(D.GMP.X == -358, "GMP: D.GMP.X == -358");
  CHECK(D.GMP.Y == -369, "GMP: D.GMP.Y == -369");
  CHECK(IsStr(D.GMP.Mode, "Q5"), "GMP: IsStr(D.GMP.Mode, \"Q5\")");
  CHECK(D.GMP.SatellitesInUse == 9u, "GMP: D.GMP.SatellitesInUse == 9u");
  CHECK(D.GMP.HDOP == 10493u, "GMP: D.GMP.HDOP == 10493u");
  CHECK(D.GMP.Altitude == -413, "GMP: D.GMP.Altitude == -413");
  CHECK(D.GMP.GeoidalSeparation == -424, "GMP: D.GMP.GeoidalSeparation == -424");
  CHECK(D.GMP.DiffAge == 701303u, "GMP: D.GMP.DiffAge == 701303u");
  CHECK(D.GMP.DiffStation == 1077u, "GMP: D.GMP.DiffStation == 1077u");
  DECODE("IIGMP,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "GMP with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GMP.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "GMP empty fields: no value");
  CHECK(D.GMP.Projection[0] == '\0', "GMP empty fields: no value");
  CHECK(D.GMP.MapZone[0] == '\0', "GMP empty fields: no value");
  CHECK(D.GMP.X == NMEA0183_NO_VALUE_S32, "GMP empty fields: no value");
  CHECK(D.GMP.Y == NMEA0183_NO_VALUE_S32, "GMP empty fields: no value");
  CHECK(D.GMP.Mode[0] == '\0', "GMP empty fields: no value");
  CHECK(D.GMP.SatellitesInUse == (uint8_t)NMEA0183_NO_VALUE, "GMP empty fields: no value");
  CHECK(D.GMP.HDOP == (uint16_t)NMEA0183_NO_VALUE, "GMP empty fields: no value");
  CHECK(D.GMP.Altitude == NMEA0183_NO_VALUE_S32, "GMP empty fields: no value");
  CHECK(D.GMP.GeoidalSeparation == NMEA0183_NO_VALUE_S32, "GMP empty fields: no value");
  CHECK(D.GMP.DiffAge == (uint32_t)NMEA0183_NO_VALUE, "GMP empty fields: no value");
  CHECK(D.GMP.DiffStation == (uint16_t)NMEA0183_NO_VALUE, "GMP empty fields: no value");
  DECODE("IIGMP,123519.25,Q1,Q2,-3.58,-3.69,Q5,9,104.93,-4.13,-4.24,7013.03,1077,9");
  CHECK(E == ERR__PARSE_ERROR, "GMP with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIGMP,123519.25,Q1,Q2,-3.58,-3.69,Q5,9,104.93,-4.13,-4.24,7013.03,1077"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "GMP: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_GMP("Extra_GMP", Extra_GMP);

//-----------------------------------------------------------------------------
// LCD: Loran-C Signal Data
static void Extra_LCD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IILCD,1000,100,-10,101,-11,102,-12,103,-13,104,-14,105,-15");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_LCD && D.ParseIsValid, "LCD decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LoranLCD.GRI == 1000u, "LCD: D.LoranLCD.GRI == 1000u");
  CHECK((D.LoranLCD.SNR[0] == 100) && (D.LoranLCD.ECD[0] == -10) && (D.LoranLCD.SNR[5] == 105) && (D.LoranLCD.ECD[5] == -15), "LCD: (D.LoranLCD.SNR[0] == 100) && (D.LoranLCD.ECD[0] == -10) && (D.LoranLCD.SNR[5] == 105) && (D.LoranLCD.ECD[5] == -15)");
  DECODE("IILCD,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "LCD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LoranLCD.GRI == (uint16_t)NMEA0183_NO_VALUE, "LCD empty fields: no value");
  CHECK((D.LoranLCD.SNR[3] == (uint16_t)NMEA0183_NO_VALUE) && (D.LoranLCD.ECD[3] == NMEA0183_NO_VALUE_S16), "LCD empty fields: no value");
  DECODE("IILCD,1000,100,-10,101,-11,102,-12,103,-13,104,-14,105,-15,9");
  CHECK(E == ERR__PARSE_ERROR, "LCD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IILCD,1000,100,-10,101,-11,102,-12,103,-13,104,-14,105,-15"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "LCD: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_LCD("Extra_LCD", Extra_LCD);

//-----------------------------------------------------------------------------
// MLA: GLONASS Almanac Data
static void Extra_MLA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIMLA,3,4,5,1021,A1,1F29,9F,1F27,1F26,3C4D55,3C4D54,3C4D53,3C4D52,1F21,1F20");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_MLA && D.ParseIsValid, "MLA decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MLA.TotalSentences == 3u, "MLA: D.MLA.TotalSentences == 3u");
  CHECK(D.MLA.SentenceNumber == 4u, "MLA: D.MLA.SentenceNumber == 4u");
  CHECK(D.MLA.SatelliteID == 5u, "MLA: D.MLA.SatelliteID == 5u");
  CHECK(D.MLA.CalendarDay == 1021u, "MLA: D.MLA.CalendarDay == 1021u");
  CHECK(D.MLA.HealthAndFrequency == 0xA1u, "MLA: D.MLA.HealthAndFrequency == 0xA1u");
  CHECK(D.MLA.Eccentricity == 0x1F29u, "MLA: D.MLA.Eccentricity == 0x1F29u");
  CHECK(D.MLA.DeltaTdot == 0x9Fu, "MLA: D.MLA.DeltaTdot == 0x9Fu");
  CHECK(D.MLA.ArgumentOfPerigee == 0x1F27u, "MLA: D.MLA.ArgumentOfPerigee == 0x1F27u");
  CHECK(D.MLA.TimeScaleCorrectionMSB == 0x1F26u, "MLA: D.MLA.TimeScaleCorrectionMSB == 0x1F26u");
  CHECK(D.MLA.DeltaT == 0x3C4D55u, "MLA: D.MLA.DeltaT == 0x3C4D55u");
  CHECK(D.MLA.AscendingNodeTime == 0x3C4D54u, "MLA: D.MLA.AscendingNodeTime == 0x3C4D54u");
  CHECK(D.MLA.AscendingNodeLongitude == 0x3C4D53u, "MLA: D.MLA.AscendingNodeLongitude == 0x3C4D53u");
  CHECK(D.MLA.InclinationCorrection == 0x3C4D52u, "MLA: D.MLA.InclinationCorrection == 0x3C4D52u");
  CHECK(D.MLA.TimeScaleCorrectionLSB == 0x1F21u, "MLA: D.MLA.TimeScaleCorrectionLSB == 0x1F21u");
  CHECK(D.MLA.TimeScaleShift == 0x1F20u, "MLA: D.MLA.TimeScaleShift == 0x1F20u");
  DECODE("IIMLA,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "MLA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MLA.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.SatelliteID == (uint8_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.CalendarDay == (uint16_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.HealthAndFrequency == (uint8_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.Eccentricity == (uint16_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.DeltaTdot == (uint8_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.ArgumentOfPerigee == (uint16_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.TimeScaleCorrectionMSB == (uint16_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.DeltaT == (uint32_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.AscendingNodeTime == (uint32_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.AscendingNodeLongitude == (uint32_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.InclinationCorrection == (uint32_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.TimeScaleCorrectionLSB == (uint16_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  CHECK(D.MLA.TimeScaleShift == (uint16_t)NMEA0183_NO_VALUE, "MLA empty fields: no value");
  DECODE("IIMLA,3,4,5,1021,A1,1F29,9F,1F27,1F26,3C4D55,3C4D54,3C4D53,3C4D52,1F21,1F20,9");
  CHECK(E == ERR__PARSE_ERROR, "MLA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIMLA,3,4,5,1021,A1,1F29,9F,1F27,1F26,3C4D55,3C4D54,3C4D53,3C4D52,1F21,1F20"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "MLA: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_MLA("Extra_MLA", Extra_MLA);

//-----------------------------------------------------------------------------
// RMA: Recommended Minimum Specific Loran-C Data
static void Extra_RMA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIRMA,A,4807.038,N,01131.500,W,700.393,700.523,70.0653,70.0783,3.1,E,J");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RMA && D.ParseIsValid, "RMA decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RMA.Status == 'A', "RMA: D.RMA.Status == 'A'");
  CHECK((D.RMA.Latitude.Degree == 48) && (D.RMA.Latitude.Minute == 70380000u) && (D.RMA.Latitude.Direction == 'N'), "RMA: (D.RMA.Latitude.Degree == 48) && (D.RMA.Latitude.Minute == 70380000u) && (D.RMA.Latitude.Direction == 'N')");
  CHECK((D.RMA.Longitude.Degree == 11) && (D.RMA.Longitude.Minute == 315000000u) && (D.RMA.Longitude.Direction == 'W'), "RMA: (D.RMA.Longitude.Degree == 11) && (D.RMA.Longitude.Minute == 315000000u) && (D.RMA.Longitude.Direction == 'W')");
  CHECK(D.RMA.TDA == 700393u, "RMA: D.RMA.TDA == 700393u");
  CHECK(D.RMA.TDB == 700523u, "RMA: D.RMA.TDB == 700523u");
  CHECK(D.RMA.Speed == 700653u, "RMA: D.RMA.Speed == 700653u");
  CHECK(D.RMA.Track == 700783u, "RMA: D.RMA.Track == 700783u");
  CHECK((D.RMA.Variation.Value == 310) && (D.RMA.Variation.Direction == 'E'), "RMA: (D.RMA.Variation.Value == 310) && (D.RMA.Variation.Direction == 'E')");
  CHECK(D.RMA.Mode == 'J', "RMA: D.RMA.Mode == 'J'");
  DECODE("IIRMA,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "RMA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RMA.Status == ' ', "RMA empty fields: no value");
  CHECK((D.RMA.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.RMA.Latitude.Direction == ' '), "RMA empty fields: no value");
  CHECK((D.RMA.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.RMA.Longitude.Direction == ' '), "RMA empty fields: no value");
  CHECK(D.RMA.TDA == (uint32_t)NMEA0183_NO_VALUE, "RMA empty fields: no value");
  CHECK(D.RMA.TDB == (uint32_t)NMEA0183_NO_VALUE, "RMA empty fields: no value");
  CHECK(D.RMA.Speed == (uint32_t)NMEA0183_NO_VALUE, "RMA empty fields: no value");
  CHECK(D.RMA.Track == (uint32_t)NMEA0183_NO_VALUE, "RMA empty fields: no value");
  CHECK(D.RMA.Variation.Value == (uint16_t)NMEA0183_NO_VALUE, "RMA empty fields: no value");
  CHECK(D.RMA.Mode == ' ', "RMA empty fields: no value");
  DECODE("IIRMA,A,4807.038,N,01131.500,W,700.393,700.523,70.0653,70.0783,3.1,E,J,9");
  CHECK(E == ERR__PARSE_ERROR, "RMA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIRMA,A,4807.038,N,01131.500,W,700.393,700.523,70.0653,70.0783,3.1,E,J"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "RMA: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_RMA("Extra_RMA", Extra_RMA);

//-----------------------------------------------------------------------------
// RLM: Return Link Message
static void Extra_RLM(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIRLM,Q0,123519.25,C,Q3");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RLM && D.ParseIsValid, "RLM decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.RLM.Beacon, "Q0"), "RLM: IsStr(D.RLM.Beacon, \"Q0\")");
  CHECK((D.RLM.Time.Hour == 12) && (D.RLM.Time.Minute == 35) && (D.RLM.Time.Second == 19) && (D.RLM.Time.MilliS == 250), "RLM: (D.RLM.Time.Hour == 12) && (D.RLM.Time.Minute == 35) && (D.RLM.Time.Second == 19) && (D.RLM.Time.MilliS == 250)");
  CHECK(D.RLM.MessageCode == 'C', "RLM: D.RLM.MessageCode == 'C'");
  CHECK(IsStr(D.RLM.Body, "Q3"), "RLM: IsStr(D.RLM.Body, \"Q3\")");
  DECODE("IIRLM,,,,");
  CHECK(E == ERR_OK, "RLM with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RLM.Beacon[0] == '\0', "RLM empty fields: no value");
  CHECK(D.RLM.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "RLM empty fields: no value");
  CHECK(D.RLM.MessageCode == ' ', "RLM empty fields: no value");
  CHECK(D.RLM.Body[0] == '\0', "RLM empty fields: no value");
  DECODE("IIRLM,Q0,123519.25,C,Q3,9");
  CHECK(E == ERR__PARSE_ERROR, "RLM with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIRLM,Q0,123519.25,C,Q3"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "RLM: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_RLM("Extra_RLM", Extra_RLM);

//-----------------------------------------------------------------------------
// GLA: Position Fix of a Loran-C or Omega Receiver
static void Extra_GLA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIGLA,123519.25,4807.038,N,01131.500,W,Q3");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GLA && D.ParseIsValid, "GLA decoded (error 0x%X)", (unsigned)E);
  CHECK((D.GLA.Time.Hour == 12) && (D.GLA.Time.Minute == 35) && (D.GLA.Time.Second == 19) && (D.GLA.Time.MilliS == 250), "GLA: (D.GLA.Time.Hour == 12) && (D.GLA.Time.Minute == 35) && (D.GLA.Time.Second == 19) && (D.GLA.Time.MilliS == 250)");
  CHECK((D.GLA.Latitude.Degree == 48) && (D.GLA.Latitude.Minute == 70380000u) && (D.GLA.Latitude.Direction == 'N'), "GLA: (D.GLA.Latitude.Degree == 48) && (D.GLA.Latitude.Minute == 70380000u) && (D.GLA.Latitude.Direction == 'N')");
  CHECK((D.GLA.Longitude.Degree == 11) && (D.GLA.Longitude.Minute == 315000000u) && (D.GLA.Longitude.Direction == 'W'), "GLA: (D.GLA.Longitude.Degree == 11) && (D.GLA.Longitude.Minute == 315000000u) && (D.GLA.Longitude.Direction == 'W')");
  CHECK(IsStr(D.GLA.WaypointID, "Q3"), "GLA: IsStr(D.GLA.WaypointID, \"Q3\")");
  DECODE("IIGLA,,,,,,");
  CHECK(E == ERR_OK, "GLA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GLA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "GLA empty fields: no value");
  CHECK((D.GLA.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GLA.Latitude.Direction == ' '), "GLA empty fields: no value");
  CHECK((D.GLA.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GLA.Longitude.Direction == ' '), "GLA empty fields: no value");
  CHECK(D.GLA.WaypointID[0] == '\0', "GLA empty fields: no value");
  DECODE("IIGLA,123519.25,4807.038,N,01131.500,W,Q3,9");
  CHECK(E == ERR__PARSE_ERROR, "GLA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIGLA,123519.25,4807.038,N,01131.500,W,Q3"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "GLA: frame cut at any position"); }
  DECODE("IIGLF,123519.25,4807.038,N,01131.500,W,Q3");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GLF && (D.GLF.Time.Hour == 12) && (D.GLF.Time.Minute == 35) && (D.GLF.Time.Second == 19) && (D.GLF.Time.MilliS == 250), "GLF decoded (error 0x%X)", (unsigned)E);
  DECODE("IIGLP,123519.25,4807.038,N,01131.500,W,Q3");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GLP && (D.GLP.Time.Hour == 12) && (D.GLP.Time.Minute == 35) && (D.GLP.Time.Second == 19) && (D.GLP.Time.MilliS == 250), "GLP decoded (error 0x%X)", (unsigned)E);
  DECODE("IIGOA,123519.25,4807.038,N,01131.500,W,Q3");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GOA && (D.GOA.Time.Hour == 12) && (D.GOA.Time.Minute == 35) && (D.GOA.Time.Second == 19) && (D.GOA.Time.MilliS == 250), "GOA decoded (error 0x%X)", (unsigned)E);
  DECODE("IIGOF,123519.25,4807.038,N,01131.500,W,Q3");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GOF && (D.GOF.Time.Hour == 12) && (D.GOF.Time.Minute == 35) && (D.GOF.Time.Second == 19) && (D.GOF.Time.MilliS == 250), "GOF decoded (error 0x%X)", (unsigned)E);
  DECODE("IIGOP,123519.25,4807.038,N,01131.500,W,Q3");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GOP && (D.GOP.Time.Hour == 12) && (D.GOP.Time.Minute == 35) && (D.GOP.Time.Second == 19) && (D.GOP.Time.MilliS == 250), "GOP decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Extra_GLA("Extra_GLA", Extra_GLA);

//-----------------------------------------------------------------------------
// GXA: Position Fix of a Transit Receiver
static void Extra_GXA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIGXA,123519.25,4807.038,N,01131.500,W,Q3,7");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GXA && D.ParseIsValid, "GXA decoded (error 0x%X)", (unsigned)E);
  CHECK((D.GXA.Time.Hour == 12) && (D.GXA.Time.Minute == 35) && (D.GXA.Time.Second == 19) && (D.GXA.Time.MilliS == 250), "GXA: (D.GXA.Time.Hour == 12) && (D.GXA.Time.Minute == 35) && (D.GXA.Time.Second == 19) && (D.GXA.Time.MilliS == 250)");
  CHECK((D.GXA.Latitude.Degree == 48) && (D.GXA.Latitude.Minute == 70380000u) && (D.GXA.Latitude.Direction == 'N'), "GXA: (D.GXA.Latitude.Degree == 48) && (D.GXA.Latitude.Minute == 70380000u) && (D.GXA.Latitude.Direction == 'N')");
  CHECK((D.GXA.Longitude.Degree == 11) && (D.GXA.Longitude.Minute == 315000000u) && (D.GXA.Longitude.Direction == 'W'), "GXA: (D.GXA.Longitude.Degree == 11) && (D.GXA.Longitude.Minute == 315000000u) && (D.GXA.Longitude.Direction == 'W')");
  CHECK(IsStr(D.GXA.WaypointID, "Q3"), "GXA: IsStr(D.GXA.WaypointID, \"Q3\")");
  CHECK(D.GXA.SatelliteNumber == 7u, "GXA: D.GXA.SatelliteNumber == 7u");
  DECODE("IIGXA,,,,,,,");
  CHECK(E == ERR_OK, "GXA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GXA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "GXA empty fields: no value");
  CHECK((D.GXA.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GXA.Latitude.Direction == ' '), "GXA empty fields: no value");
  CHECK((D.GXA.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GXA.Longitude.Direction == ' '), "GXA empty fields: no value");
  CHECK(D.GXA.WaypointID[0] == '\0', "GXA empty fields: no value");
  CHECK(D.GXA.SatelliteNumber == (uint8_t)NMEA0183_NO_VALUE, "GXA empty fields: no value");
  DECODE("IIGXA,123519.25,4807.038,N,01131.500,W,Q3,7,9");
  CHECK(E == ERR__PARSE_ERROR, "GXA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIGXA,123519.25,4807.038,N,01131.500,W,Q3,7"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "GXA: frame cut at any position"); }
  DECODE("IIGXF,123519.25,4807.038,N,01131.500,W,Q3,7");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GXF && (D.GXF.Time.Hour == 12) && (D.GXF.Time.Minute == 35) && (D.GXF.Time.Second == 19) && (D.GXF.Time.MilliS == 250), "GXF decoded (error 0x%X)", (unsigned)E);
  DECODE("IIGXP,123519.25,4807.038,N,01131.500,W,Q3,7");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GXP && (D.GXP.Time.Hour == 12) && (D.GXP.Time.Minute == 35) && (D.GXP.Time.Second == 19) && (D.GXP.Time.MilliS == 250), "GXP decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Extra_GXA("Extra_GXA", Extra_GXA);

//-----------------------------------------------------------------------------
// GTD: Geographic Position in Loran-C Time Differences
static void Extra_GTD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIGTD,700.003,700.133,700.263,700.393,700.523");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GTD && D.ParseIsValid, "GTD decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GTD.TD1 == 700003u, "GTD: D.GTD.TD1 == 700003u");
  CHECK(D.GTD.TD2 == 700133u, "GTD: D.GTD.TD2 == 700133u");
  CHECK(D.GTD.TD3 == 700263u, "GTD: D.GTD.TD3 == 700263u");
  CHECK(D.GTD.TD4 == 700393u, "GTD: D.GTD.TD4 == 700393u");
  CHECK(D.GTD.TD5 == 700523u, "GTD: D.GTD.TD5 == 700523u");
  DECODE("IIGTD,,,,,");
  CHECK(E == ERR_OK, "GTD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GTD.TD1 == (uint32_t)NMEA0183_NO_VALUE, "GTD empty fields: no value");
  CHECK(D.GTD.TD2 == (uint32_t)NMEA0183_NO_VALUE, "GTD empty fields: no value");
  CHECK(D.GTD.TD3 == (uint32_t)NMEA0183_NO_VALUE, "GTD empty fields: no value");
  CHECK(D.GTD.TD4 == (uint32_t)NMEA0183_NO_VALUE, "GTD empty fields: no value");
  CHECK(D.GTD.TD5 == (uint32_t)NMEA0183_NO_VALUE, "GTD empty fields: no value");
  DECODE("IIGTD,700.003,700.133,700.263,700.393,700.523,9");
  CHECK(E == ERR__PARSE_ERROR, "GTD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIGTD,700.003,700.133,700.263,700.393,700.523"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "GTD: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_GTD("Extra_GTD", Extra_GTD);

//-----------------------------------------------------------------------------
// OLN: Omega Lane Numbers
static void Extra_OLN(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIOLN,SA,1007,1014,SD,1028,1035,SG,1049,1056");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_OLN && D.ParseIsValid, "OLN decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.OLN.Pair1, "SA"), "OLN: IsStr(D.OLN.Pair1, \"SA\")");
  CHECK(D.OLN.Lane1 == 1007u, "OLN: D.OLN.Lane1 == 1007u");
  CHECK(D.OLN.Centilane1 == 1014u, "OLN: D.OLN.Centilane1 == 1014u");
  CHECK(IsStr(D.OLN.Pair2, "SD"), "OLN: IsStr(D.OLN.Pair2, \"SD\")");
  CHECK(D.OLN.Lane2 == 1028u, "OLN: D.OLN.Lane2 == 1028u");
  CHECK(D.OLN.Centilane2 == 1035u, "OLN: D.OLN.Centilane2 == 1035u");
  CHECK(IsStr(D.OLN.Pair3, "SG"), "OLN: IsStr(D.OLN.Pair3, \"SG\")");
  CHECK(D.OLN.Lane3 == 1049u, "OLN: D.OLN.Lane3 == 1049u");
  CHECK(D.OLN.Centilane3 == 1056u, "OLN: D.OLN.Centilane3 == 1056u");
  DECODE("IIOLN,,,,,,,,,");
  CHECK(E == ERR_OK, "OLN with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.OLN.Pair1[0] == '\0', "OLN empty fields: no value");
  CHECK(D.OLN.Lane1 == (uint16_t)NMEA0183_NO_VALUE, "OLN empty fields: no value");
  CHECK(D.OLN.Centilane1 == (uint16_t)NMEA0183_NO_VALUE, "OLN empty fields: no value");
  CHECK(D.OLN.Pair2[0] == '\0', "OLN empty fields: no value");
  CHECK(D.OLN.Lane2 == (uint16_t)NMEA0183_NO_VALUE, "OLN empty fields: no value");
  CHECK(D.OLN.Centilane2 == (uint16_t)NMEA0183_NO_VALUE, "OLN empty fields: no value");
  CHECK(D.OLN.Pair3[0] == '\0', "OLN empty fields: no value");
  CHECK(D.OLN.Lane3 == (uint16_t)NMEA0183_NO_VALUE, "OLN empty fields: no value");
  CHECK(D.OLN.Centilane3 == (uint16_t)NMEA0183_NO_VALUE, "OLN empty fields: no value");
  DECODE("IIOLN,SA,1007,1014,SD,1028,1035,SG,1049,1056,9");
  CHECK(E == ERR__PARSE_ERROR, "OLN with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIOLN,SA,1007,1014,SD,1028,1035,SG,1049,1056"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "OLN: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_OLN("Extra_OLN", Extra_OLN);

//-----------------------------------------------------------------------------
// OLW: Omega Lane Width
static void Extra_OLW(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIOLW,700.003,N,70026,M");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_OLW && D.ParseIsValid, "OLW decoded (error 0x%X)", (unsigned)E);
  CHECK(D.OLW.WidthNM == 700003u, "OLW: D.OLW.WidthNM == 700003u");
  CHECK(D.OLW.WidthMeters == 70026u, "OLW: D.OLW.WidthMeters == 70026u");
  DECODE("IIOLW,,,,");
  CHECK(E == ERR_OK, "OLW with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.OLW.WidthNM == (uint32_t)NMEA0183_NO_VALUE, "OLW empty fields: no value");
  CHECK(D.OLW.WidthMeters == (uint32_t)NMEA0183_NO_VALUE, "OLW empty fields: no value");
  DECODE("IIOLW,700.003,N,70026,M,9");
  CHECK(E == ERR__PARSE_ERROR, "OLW with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIOLW,700.003,N,70026,M"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "OLW: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_OLW("Extra_OLW", Extra_OLW);

//-----------------------------------------------------------------------------
// OMP: Omega Station Pairs
static void Extra_OMP(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIOMP,1,SB,2,SD,3,SF");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_OMP && D.ParseIsValid, "OMP decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.OMP.Pair1, "SB"), "OMP: IsStr(D.OMP.Pair1, \"SB\")");
  CHECK(IsStr(D.OMP.Pair2, "SD"), "OMP: IsStr(D.OMP.Pair2, \"SD\")");
  CHECK(IsStr(D.OMP.Pair3, "SF"), "OMP: IsStr(D.OMP.Pair3, \"SF\")");
  DECODE("IIOMP,,,,,,");
  CHECK(E == ERR_OK, "OMP with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.OMP.Pair1[0] == '\0', "OMP empty fields: no value");
  CHECK(D.OMP.Pair2[0] == '\0', "OMP empty fields: no value");
  CHECK(D.OMP.Pair3[0] == '\0', "OMP empty fields: no value");
  DECODE("IIOMP,1,SB,2,SD,3,SF,9");
  CHECK(E == ERR__PARSE_ERROR, "OMP with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIOMP,1,SB,2,SD,3,SF"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "OMP: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_OMP("Extra_OMP", Extra_OMP);

//-----------------------------------------------------------------------------
// ONZ: Omega Zone Number
static void Extra_ONZ(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIONZ,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ONZ && D.ParseIsValid, "ONZ decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ONZ.Zone == 'A', "ONZ: D.ONZ.Zone == 'A'");
  DECODE("IIONZ,");
  CHECK(E == ERR_OK, "ONZ with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ONZ.Zone == ' ', "ONZ empty fields: no value");
  DECODE("IIONZ,A,9");
  CHECK(E == ERR__PARSE_ERROR, "ONZ with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIONZ,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ONZ: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_ONZ("Extra_ONZ", Extra_ONZ);

//-----------------------------------------------------------------------------
// SBK: Loran-C Warning Status
static void Extra_SBK(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISBK,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SBK && D.ParseIsValid, "SBK decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SBK.WarningFlag == 'A', "SBK: D.SBK.WarningFlag == 'A'");
  DECODE("IISBK,");
  CHECK(E == ERR_OK, "SBK with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SBK.WarningFlag == ' ', "SBK empty fields: no value");
  DECODE("IISBK,A,9");
  CHECK(E == ERR__PARSE_ERROR, "SBK with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISBK,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SBK: frame cut at any position"); }
  DECODE("IISCY,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SCY && D.SCY.WarningFlag == 'A', "SCY decoded (error 0x%X)", (unsigned)E);
  DECODE("IISNU,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SNU && D.SNU.WarningFlag == 'A', "SNU decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Extra_SBK("Extra_SBK", Extra_SBK);

//-----------------------------------------------------------------------------
// SCD: Loran-C ECDs
static void Extra_SCD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISCD,0,-20,1,-11,2,-2,3,7,4,16,5,25");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SCD && D.ParseIsValid, "SCD decoded (error 0x%X)", (unsigned)E);
  CHECK((D.LoranSCD.ECD[0] == -20) && (D.LoranSCD.ECD[1] == -11) && (D.LoranSCD.ECD[5] == 25), "SCD: (D.LoranSCD.ECD[0] == -20) && (D.LoranSCD.ECD[1] == -11) && (D.LoranSCD.ECD[5] == 25)");
  DECODE("IISCD,0,,1,,2,,3,,4,,5,");
  CHECK(E == ERR_OK, "SCD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.LoranSCD.ECD[5] == NMEA0183_NO_VALUE_S16, "SCD empty fields: no value");
  DECODE("IISCD,0,-20,1,-11,2,-2,3,7,4,16,5,25,9");
  CHECK(E == ERR__PARSE_ERROR, "SCD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISCD,0,-20,1,-11,2,-2,3,7,4,16,5,25"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SCD: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_SCD("Extra_SCD", Extra_SCD);

//-----------------------------------------------------------------------------
// SDB: Loran-C Signal Strength
static void Extra_SDB(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISDB,-3.25");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SDB && D.ParseIsValid, "SDB decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SDB.Strength == -325, "SDB: D.SDB.Strength == -325");
  DECODE("IISDB,");
  CHECK(E == ERR_OK, "SDB with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SDB.Strength == NMEA0183_NO_VALUE_S32, "SDB empty fields: no value");
  DECODE("IISDB,-3.25,9");
  CHECK(E == ERR__PARSE_ERROR, "SDB with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISDB,-3.25"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SDB: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_SDB("Extra_SDB", Extra_SDB);

//-----------------------------------------------------------------------------
// SGR: Loran-C Chain Identifier
static void Extra_SGR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISGR,1000");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SGR && D.ParseIsValid, "SGR decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SGR.GRI == 1000u, "SGR: D.SGR.GRI == 1000u");
  DECODE("IISGR,");
  CHECK(E == ERR_OK, "SGR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SGR.GRI == (uint16_t)NMEA0183_NO_VALUE, "SGR empty fields: no value");
  DECODE("IISGR,1000,9");
  CHECK(E == ERR__PARSE_ERROR, "SGR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISGR,1000"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SGR: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_SGR("Extra_SGR", Extra_SGR);

//-----------------------------------------------------------------------------
// SIU: Loran-C Stations in Use
static void Extra_SIU(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISIU,1,2,,4,5,6,7,8");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SIU && D.ParseIsValid, "SIU decoded (error 0x%X)", (unsigned)E);
  CHECK((D.SIU.Stations[0] == 1) && (D.SIU.Stations[2] == (uint8_t)NMEA0183_NO_VALUE) && (D.SIU.Stations[7] == 8), "SIU: (D.SIU.Stations[0] == 1) && (D.SIU.Stations[2] == (uint8_t)NMEA0183_NO_VALUE) && (D.SIU.Stations[7] == 8)");
  DECODE("IISIU,,,,,,,,");
  CHECK(E == ERR_OK, "SIU with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.SIU.Stations[0] == (uint8_t)NMEA0183_NO_VALUE, "SIU empty fields: no value");
  DECODE("IISIU,1,2,,4,5,6,7,8,9");
  CHECK(E == ERR__PARSE_ERROR, "SIU with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISIU,1,2,,4,5,6,7,8"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SIU: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_SIU("Extra_SIU", Extra_SIU);

//-----------------------------------------------------------------------------
// SLC: Loran-C Status
static void Extra_SLC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IISLC,A,V,B,100,A,V,A,V,200,A,V,A,V,201,A,V,A,V,202,A,V,A,V,203,A,V,A,V,204");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_SLC && D.ParseIsValid, "SLC decoded (error 0x%X)", (unsigned)E);
  CHECK((D.SLC.Stations[0].Used == ' ') && (D.SLC.Stations[0].Blink == 'A') && (D.SLC.Stations[0].CycleLock == 'V') && (D.SLC.Stations[0].SNRwarning == 'B') && (D.SLC.Stations[0].SNR == 100), "SLC: (D.SLC.Stations[0].Used == ' ') && (D.SLC.Stations[0].Blink == 'A') && (D.SLC.Stations[0].CycleLock == 'V') && (D.SLC.St");
  CHECK((D.SLC.Stations[5].Used == 'A') && (D.SLC.Stations[5].Blink == 'V') && (D.SLC.Stations[5].SNR == 204), "SLC: (D.SLC.Stations[5].Used == 'A') && (D.SLC.Stations[5].Blink == 'V') && (D.SLC.Stations[5].SNR == 204)");
  DECODE("IISLC,,,,,,,,,,,,,,,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "SLC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK((D.SLC.Stations[5].Used == ' ') && (D.SLC.Stations[5].SNR == (uint16_t)NMEA0183_NO_VALUE), "SLC empty fields: no value");
  DECODE("IISLC,A,V,B,100,A,V,A,V,200,A,V,A,V,201,A,V,A,V,202,A,V,A,V,203,A,V,A,V,204,9");
  CHECK(E == ERR__PARSE_ERROR, "SLC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IISLC,A,V,B,100,A,V,A,V,200,A,V,A,V,201,A,V,A,V,202,A,V,A,V,203,A,V,A,V,204"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "SLC: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_SLC("Extra_SLC", Extra_SLC);

//-----------------------------------------------------------------------------
// TEP: Transit Satellite Predicted Elevation
static void Extra_TEP(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITEP,100.03,D");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TEP && D.ParseIsValid, "TEP decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TEP.Elevation == 10003u, "TEP: D.TEP.Elevation == 10003u");
  DECODE("IITEP,,");
  CHECK(E == ERR_OK, "TEP with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TEP.Elevation == (uint16_t)NMEA0183_NO_VALUE, "TEP empty fields: no value");
  DECODE("IITEP,100.03,D,9");
  CHECK(E == ERR__PARSE_ERROR, "TEP with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITEP,100.03,D"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TEP: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_TEP("Extra_TEP", Extra_TEP);

//-----------------------------------------------------------------------------
// TGA: Transit Satellite Antenna and Geoidal Heights
static void Extra_TGA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITGA,-3.25,M,-3.47,M,-3.69,M");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TGA && D.ParseIsValid, "TGA decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TGA.AntennaHeight == -325, "TGA: D.TGA.AntennaHeight == -325");
  CHECK(D.TGA.GeoidalHeight == -347, "TGA: D.TGA.GeoidalHeight == -347");
  CHECK(D.TGA.AntennaGeoidalHeight == -369, "TGA: D.TGA.AntennaGeoidalHeight == -369");
  DECODE("IITGA,,,,,,");
  CHECK(E == ERR_OK, "TGA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TGA.AntennaHeight == NMEA0183_NO_VALUE_S32, "TGA empty fields: no value");
  CHECK(D.TGA.GeoidalHeight == NMEA0183_NO_VALUE_S32, "TGA empty fields: no value");
  CHECK(D.TGA.AntennaGeoidalHeight == NMEA0183_NO_VALUE_S32, "TGA empty fields: no value");
  DECODE("IITGA,-3.25,M,-3.47,M,-3.69,M,9");
  CHECK(E == ERR__PARSE_ERROR, "TGA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITGA,-3.25,M,-3.47,M,-3.69,M"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TGA: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_TGA("Extra_TGA", Extra_TGA);

//-----------------------------------------------------------------------------
// TIF: Transit Satellite Initial Flag
static void Extra_TIF(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITIF,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TIF && D.ParseIsValid, "TIF decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TIF.Flag == 'A', "TIF: D.TIF.Flag == 'A'");
  DECODE("IITIF,");
  CHECK(E == ERR_OK, "TIF with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TIF.Flag == ' ', "TIF empty fields: no value");
  DECODE("IITIF,A,9");
  CHECK(E == ERR__PARSE_ERROR, "TIF with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITIF,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TIF: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_TIF("Extra_TIF", Extra_TIF);

//-----------------------------------------------------------------------------
// TRF: Transit Fix Data
static void Extra_TRF(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITRF,123519.25,030298,4807.038,N,01131.500,W,102.83,1035,1042,7009.13,1056,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TRF && D.ParseIsValid, "TRF decoded (error 0x%X)", (unsigned)E);
  CHECK((D.TRF.Time.Hour == 12) && (D.TRF.Time.Minute == 35) && (D.TRF.Time.Second == 19) && (D.TRF.Time.MilliS == 250), "TRF: (D.TRF.Time.Hour == 12) && (D.TRF.Time.Minute == 35) && (D.TRF.Time.Second == 19) && (D.TRF.Time.MilliS == 250)");
  CHECK((D.TRF.Date.Day == 3) && (D.TRF.Date.Month == 2) && (D.TRF.Date.Year == 98), "TRF: (D.TRF.Date.Day == 3) && (D.TRF.Date.Month == 2) && (D.TRF.Date.Year == 98)");
  CHECK((D.TRF.Latitude.Degree == 48) && (D.TRF.Latitude.Minute == 70380000u) && (D.TRF.Latitude.Direction == 'N'), "TRF: (D.TRF.Latitude.Degree == 48) && (D.TRF.Latitude.Minute == 70380000u) && (D.TRF.Latitude.Direction == 'N')");
  CHECK((D.TRF.Longitude.Degree == 11) && (D.TRF.Longitude.Minute == 315000000u) && (D.TRF.Longitude.Direction == 'W'), "TRF: (D.TRF.Longitude.Degree == 11) && (D.TRF.Longitude.Minute == 315000000u) && (D.TRF.Longitude.Direction == 'W')");
  CHECK(D.TRF.Elevation == 10283u, "TRF: D.TRF.Elevation == 10283u");
  CHECK(D.TRF.Iterations == 1035u, "TRF: D.TRF.Iterations == 1035u");
  CHECK(D.TRF.DopplerIntervals == 1042u, "TRF: D.TRF.DopplerIntervals == 1042u");
  CHECK(D.TRF.UpdateDistance == 700913u, "TRF: D.TRF.UpdateDistance == 700913u");
  CHECK(D.TRF.SatelliteID == 1056u, "TRF: D.TRF.SatelliteID == 1056u");
  CHECK(D.TRF.Status == 'A', "TRF: D.TRF.Status == 'A'");
  DECODE("IITRF,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "TRF with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TRF.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "TRF empty fields: no value");
  CHECK(D.TRF.Date.Day == (uint8_t)NMEA0183_NO_VALUE, "TRF empty fields: no value");
  CHECK((D.TRF.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.TRF.Latitude.Direction == ' '), "TRF empty fields: no value");
  CHECK((D.TRF.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.TRF.Longitude.Direction == ' '), "TRF empty fields: no value");
  CHECK(D.TRF.Elevation == (uint16_t)NMEA0183_NO_VALUE, "TRF empty fields: no value");
  CHECK(D.TRF.Iterations == (uint16_t)NMEA0183_NO_VALUE, "TRF empty fields: no value");
  CHECK(D.TRF.DopplerIntervals == (uint16_t)NMEA0183_NO_VALUE, "TRF empty fields: no value");
  CHECK(D.TRF.UpdateDistance == (uint32_t)NMEA0183_NO_VALUE, "TRF empty fields: no value");
  CHECK(D.TRF.SatelliteID == (uint16_t)NMEA0183_NO_VALUE, "TRF empty fields: no value");
  CHECK(D.TRF.Status == ' ', "TRF empty fields: no value");
  DECODE("IITRF,123519.25,030298,4807.038,N,01131.500,W,102.83,1035,1042,7009.13,1056,A,9");
  CHECK(E == ERR__PARSE_ERROR, "TRF with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITRF,123519.25,030298,4807.038,N,01131.500,W,102.83,1035,1042,7009.13,1056,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TRF: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_TRF("Extra_TRF", Extra_TRF);

//-----------------------------------------------------------------------------
// TRP: Transit Satellite Predicted Direction of Rise
static void Extra_TRP(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITRP,SA");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TRP && D.ParseIsValid, "TRP decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.TRP.Direction, "SA"), "TRP: IsStr(D.TRP.Direction, \"SA\")");
  DECODE("IITRP,");
  CHECK(E == ERR_OK, "TRP with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TRP.Direction[0] == '\0', "TRP empty fields: no value");
  DECODE("IITRP,SA,9");
  CHECK(E == ERR__PARSE_ERROR, "TRP with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITRP,SA"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TRP: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_TRP("Extra_TRP", Extra_TRP);

//-----------------------------------------------------------------------------
// TRS: Transit Satellite Operating Status
static void Extra_TRS(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IITRS,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TRS && D.ParseIsValid, "TRS decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TRS.Status == 'A', "TRS: D.TRS.Status == 'A'");
  DECODE("IITRS,");
  CHECK(E == ERR_OK, "TRS with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TRS.Status == ' ', "TRS empty fields: no value");
  DECODE("IITRS,A,9");
  CHECK(E == ERR__PARSE_ERROR, "TRS with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITRS,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TRS: frame cut at any position"); }
}
static TestRegistrar _reg_Extra_TRS("Extra_TRS", Extra_TRS);

//-----------------------------------------------------------------------------
// Special cases
static void Extra_Cases(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  // RLM examples of the u-blox M10 interface description (UBX-21035062): the checksums printed there (*57) are wrong, the right ones are used
  memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine("$GARLM,00000078A9FBAD5,083559.00,3,C45B*09", &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RLM && IsStr(D.RLM.Beacon, "00000078A9FBAD5") && D.RLM.MessageCode == '3' && IsStr(D.RLM.Body, "C45B") && D.RLM.Time.Hour == 8, "u-blox RLM short example (error 0x%X)", (unsigned)E);
  memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine("$GARLM,F7129D41BC6A78C,034433.02,3,B63CA732AFD419D2*03", &D);
  CHECK(E == ERR_OK && IsStr(D.RLM.Body, "B63CA732AFD419D2") && D.RLM.Time.MilliS == 20, "u-blox RLM long example (error 0x%X)", (unsigned)E);
  // DSC data sets: a field alone is not a pair
  DECODE("CDDSE,1,1,A,3664325260,00,45894494,01");
  CHECK(E == ERR__PARSE_ERROR, "DSE with a data set of one field: ERR__PARSE_ERROR");
  DECODE("CDDSE,1,1,A,3664325260");
  CHECK(E == ERR_OK && D.DSE.DataSetsCount == 0, "DSE without data set");
  DECODE("CDDSR,1,1,3664325260,00,1,E");
  CHECK(E == ERR_OK && D.DSR.DataSetsCount == 1 && D.DSR.Expansion == 'E' && IsStr(D.DSR.DataSets[0].Data, "1"), "DSR with one data set and the expansion");
  // More data sets than the library keeps: they are ignored
  DECODE("CDDSE,1,1,A,3664325260,1,a,2,b,3,c,4,d,5,e,6,f,7,g,8,h,9,i,10,j");
  CHECK(E == ERR_OK && D.DSE.DataSetsCount == NMEA0183_DSC_SET_MAX_COUNT && IsStr(D.DSE.DataSets[7].Code, "8"), "DSE: %u data sets kept", (unsigned)D.DSE.DataSetsCount);
  // RMA of a version before 2.30: no mode
  DECODE("LCRMA,A,4807.038,N,01131.000,E,100.0,200.0,5.5,45.0,3.1,W");
  CHECK(E == ERR_OK && D.RMA.Mode == ' ' && D.RMA.Variation.Direction == 'W' && D.RMA.Speed == 55000u, "RMA without mode (error 0x%X)", (unsigned)E);
  // SCD: the station numbers shall be in order
  DECODE("LCSCD,0,1,2,2,3,3,4,4,5,5,6,6");
  CHECK(E == ERR__PARSE_ERROR, "SCD with a wrong station number: ERR__PARSE_ERROR");
  // OMP: the pair numbers are literal fields
  DECODE("OMOMP,1,AB,3,CD,3,EF");
  CHECK(E == ERR__PARSE_ERROR, "OMP with a wrong pair number: ERR__PARSE_ERROR");
}
static TestRegistrar _reg_Extra_Cases("Extra_Cases", Extra_Cases);

//-----------------------------------------------------------------------------
int main(void) { return RunAllTests(); }
