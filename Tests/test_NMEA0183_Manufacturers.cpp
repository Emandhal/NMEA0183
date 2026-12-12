// Tests of the sentences added from the manuals of the manufacturers: ACF, ACG, ACM, ACN, AID, ALA, ALC, ALF, ARC, ASN, CBR, DDC, DLM, DOR, EVE, FIR, GFA, HBT,
// MEB, NRM, NRX, POS and TTD. The frames of the first tests are generated from the formats and the expected values computed from them, not by the library. The last
// test decodes the example sentences of the manuals (Autronica BSL-336, SAILOR 6390 / Samyung SNX-300 / Polaris Sirius-3 for NAVTEX, NavCom Sapphire, Furuno NX-700)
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
#define LINE(frame)     do { memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine(frame, &D); } while (0)

static bool IsStr(const char* a, const char* b) { return strcmp(a, b) == 0; }

//-----------------------------------------------------------------------------
// ACF: General AtoN Station Configuration Command
static void Maker_ACF(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIACF,70000,4,4807.038,N,01131.500,W,7,1035,1042,1049,1056,12,13,14,D");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ACF && D.ParseIsValid, "ACF decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACF.MMSI == 70000u, "ACF: D.ACF.MMSI == 70000u");
  CHECK(D.ACF.EPFS == 4u, "ACF: D.ACF.EPFS == 4u");
  CHECK((D.ACF.Latitude.Degree == 48) && (D.ACF.Latitude.Minute == 70380000u) && (D.ACF.Latitude.Direction == 'N'), "ACF: (D.ACF.Latitude.Degree == 48) && (D.ACF.Latitude.Minute == 70380000u) && (D.ACF.Latitude.Direction == 'N')");
  CHECK((D.ACF.Longitude.Degree == 11) && (D.ACF.Longitude.Minute == 315000000u) && (D.ACF.Longitude.Direction == 'W'), "ACF: (D.ACF.Longitude.Degree == 11) && (D.ACF.Longitude.Minute == 315000000u) && (D.ACF.Longitude.Direction == 'W')");
  CHECK(D.ACF.PositionAccuracy == 7u, "ACF: D.ACF.PositionAccuracy == 7u");
  CHECK(D.ACF.RxChannel1 == 1035u, "ACF: D.ACF.RxChannel1 == 1035u");
  CHECK(D.ACF.RxChannel2 == 1042u, "ACF: D.ACF.RxChannel2 == 1042u");
  CHECK(D.ACF.TxChannel1 == 1049u, "ACF: D.ACF.TxChannel1 == 1049u");
  CHECK(D.ACF.TxChannel2 == 1056u, "ACF: D.ACF.TxChannel2 == 1056u");
  CHECK(D.ACF.PowerLevel == 12u, "ACF: D.ACF.PowerLevel == 12u");
  CHECK(D.ACF.AtoNtype == 13u, "ACF: D.ACF.AtoNtype == 13u");
  CHECK(D.ACF.Virtual == 14u, "ACF: D.ACF.Virtual == 14u");
  CHECK(D.ACF.StatusFlag == 'D', "ACF: D.ACF.StatusFlag == 'D'");
  DECODE("IIACF,,,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "ACF with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACF.MMSI == (uint32_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.EPFS == (uint8_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK((D.ACF.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.ACF.Latitude.Direction == ' '), "ACF empty fields: no value");
  CHECK((D.ACF.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.ACF.Longitude.Direction == ' '), "ACF empty fields: no value");
  CHECK(D.ACF.PositionAccuracy == (uint8_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.RxChannel1 == (uint16_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.RxChannel2 == (uint16_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.TxChannel1 == (uint16_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.TxChannel2 == (uint16_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.PowerLevel == (uint8_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.AtoNtype == (uint8_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.Virtual == (uint8_t)NMEA0183_NO_VALUE, "ACF empty fields: no value");
  CHECK(D.ACF.StatusFlag == ' ', "ACF empty fields: no value");
  DECODE("IIACF,70000,4,4807.038,N,01131.500,W,7,1035,1042,1049,1056,12,13,14,D,9");
  CHECK(E == ERR__PARSE_ERROR, "ACF with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIACF,70000,4,4807.038,N,01131.500,W,7,1035,1042,1049,1056,12,13,14,D"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ACF: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ACF("Maker_ACF", Maker_ACF);

//-----------------------------------------------------------------------------
// ACG: Extended General AtoN Station Configuration Command
static void Maker_ACG(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIACG,70000,A4,1014,6,7,8,Q6,1230450607,J");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ACG && D.ParseIsValid, "ACG decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACG.MMSI == 70000u, "ACG: D.ACG.MMSI == 70000u");
  CHECK(D.ACG.StatusBits == 0xA4u, "ACG: D.ACG.StatusBits == 0xA4u");
  CHECK(D.ACG.OffPositionThreshold == 1014u, "ACG: D.ACG.OffPositionThreshold == 1014u");
  CHECK(D.ACG.AckProcedure == 6u, "ACG: D.ACG.AckProcedure == 6u");
  CHECK(D.ACG.OffPositionBehaviour == 7u, "ACG: D.ACG.OffPositionBehaviour == 7u");
  CHECK(D.ACG.SyncLostBehaviour == 8u, "ACG: D.ACG.SyncLostBehaviour == 8u");
  CHECK(IsStr(D.ACG.Name, "Q6"), "ACG: IsStr(D.ACG.Name, \"Q6\")");
  CHECK((D.ACG.ToBow == 123) && (D.ACG.ToStern == 45) && (D.ACG.ToPort == 6) && (D.ACG.ToStarboard == 7), "ACG: (D.ACG.ToBow == 123) && (D.ACG.ToStern == 45) && (D.ACG.ToPort == 6) && (D.ACG.ToStarboard == 7)");
  CHECK(D.ACG.StatusFlag == 'J', "ACG: D.ACG.StatusFlag == 'J'");
  DECODE("IIACG,,,,,,,,,");
  CHECK(E == ERR_OK, "ACG with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACG.MMSI == (uint32_t)NMEA0183_NO_VALUE, "ACG empty fields: no value");
  CHECK(D.ACG.StatusBits == (uint8_t)NMEA0183_NO_VALUE, "ACG empty fields: no value");
  CHECK(D.ACG.OffPositionThreshold == (uint16_t)NMEA0183_NO_VALUE, "ACG empty fields: no value");
  CHECK(D.ACG.AckProcedure == (uint8_t)NMEA0183_NO_VALUE, "ACG empty fields: no value");
  CHECK(D.ACG.OffPositionBehaviour == (uint8_t)NMEA0183_NO_VALUE, "ACG empty fields: no value");
  CHECK(D.ACG.SyncLostBehaviour == (uint8_t)NMEA0183_NO_VALUE, "ACG empty fields: no value");
  CHECK(D.ACG.Name[0] == '\0', "ACG empty fields: no value");
  CHECK(D.ACG.ToBow == (uint16_t)NMEA0183_NO_VALUE, "ACG empty fields: no value");
  CHECK(D.ACG.StatusFlag == ' ', "ACG empty fields: no value");
  DECODE("IIACG,70000,A4,1014,6,7,8,Q6,1230450607,J,9");
  CHECK(E == ERR__PARSE_ERROR, "ACG with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIACG,70000,A4,1014,6,7,8,Q6,1230450607,J"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ACG: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ACG("Maker_ACG", Maker_ACG);

//-----------------------------------------------------------------------------
// ACM: AIS Base Station Addressed Channel Management Command
static void Maker_ACM(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIACM,70000,70013,1014,6,1028,8,9,10,11");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ACM && D.ParseIsValid, "ACM decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACM.MMSI1 == 70000u, "ACM: D.ACM.MMSI1 == 70000u");
  CHECK(D.ACM.MMSI2 == 70013u, "ACM: D.ACM.MMSI2 == 70013u");
  CHECK(D.ACM.ChannelA == 1014u, "ACM: D.ACM.ChannelA == 1014u");
  CHECK(D.ACM.BandwidthA == 6u, "ACM: D.ACM.BandwidthA == 6u");
  CHECK(D.ACM.ChannelB == 1028u, "ACM: D.ACM.ChannelB == 1028u");
  CHECK(D.ACM.BandwidthB == 8u, "ACM: D.ACM.BandwidthB == 8u");
  CHECK(D.ACM.TxRxMode == 9u, "ACM: D.ACM.TxRxMode == 9u");
  CHECK(D.ACM.PowerLevel == 10u, "ACM: D.ACM.PowerLevel == 10u");
  CHECK(D.ACM.BroadcastChannel == 11u, "ACM: D.ACM.BroadcastChannel == 11u");
  DECODE("IIACM,,,,,,,,,");
  CHECK(E == ERR_OK, "ACM with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACM.MMSI1 == (uint32_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.MMSI2 == (uint32_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.ChannelA == (uint16_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.BandwidthA == (uint8_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.ChannelB == (uint16_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.BandwidthB == (uint8_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.TxRxMode == (uint8_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.PowerLevel == (uint8_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  CHECK(D.ACM.BroadcastChannel == (uint8_t)NMEA0183_NO_VALUE, "ACM empty fields: no value");
  DECODE("IIACM,70000,70013,1014,6,1028,8,9,10,11,9");
  CHECK(E == ERR__PARSE_ERROR, "ACM with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIACM,70000,70013,1014,6,1028,8,9,10,11"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ACM: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ACM("Maker_ACM", Maker_ACM);

//-----------------------------------------------------------------------------
// AID: AtoN Identification Configuration Command
static void Maker_AID(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIAID,70000,4,70026,D,E");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_AID && D.ParseIsValid, "AID decoded (error 0x%X)", (unsigned)E);
  CHECK(D.AID.CurrentMMSI == 70000u, "AID: D.AID.CurrentMMSI == 70000u");
  CHECK(D.AID.Create == 4u, "AID: D.AID.Create == 4u");
  CHECK(D.AID.MMSI == 70026u, "AID: D.AID.MMSI == 70026u");
  CHECK(D.AID.AtoNkind == 'D', "AID: D.AID.AtoNkind == 'D'");
  CHECK(D.AID.StatusFlag == 'E', "AID: D.AID.StatusFlag == 'E'");
  DECODE("IIAID,,,,,");
  CHECK(E == ERR_OK, "AID with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.AID.CurrentMMSI == (uint32_t)NMEA0183_NO_VALUE, "AID empty fields: no value");
  CHECK(D.AID.Create == (uint8_t)NMEA0183_NO_VALUE, "AID empty fields: no value");
  CHECK(D.AID.MMSI == (uint32_t)NMEA0183_NO_VALUE, "AID empty fields: no value");
  CHECK(D.AID.AtoNkind == ' ', "AID empty fields: no value");
  CHECK(D.AID.StatusFlag == ' ', "AID empty fields: no value");
  DECODE("IIAID,70000,4,70026,D,E,9");
  CHECK(E == ERR__PARSE_ERROR, "AID with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIAID,70000,4,70026,D,E"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "AID: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_AID("Maker_AID", Maker_AID);

//-----------------------------------------------------------------------------
// ASN: AIS Base Station Broadcast of Assignment Command
static void Maker_ASN(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIASN,70000,1007,1014,6,70052,1035,1042,10,11");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ASN && D.ParseIsValid, "ASN decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ASN.MMSI1 == 70000u, "ASN: D.ASN.MMSI1 == 70000u");
  CHECK(D.ASN.ReportRate1 == 1007u, "ASN: D.ASN.ReportRate1 == 1007u");
  CHECK(D.ASN.SlotOffset1 == 1014u, "ASN: D.ASN.SlotOffset1 == 1014u");
  CHECK(D.ASN.Increment1 == 6u, "ASN: D.ASN.Increment1 == 6u");
  CHECK(D.ASN.MMSI2 == 70052u, "ASN: D.ASN.MMSI2 == 70052u");
  CHECK(D.ASN.ReportRate2 == 1035u, "ASN: D.ASN.ReportRate2 == 1035u");
  CHECK(D.ASN.SlotOffset2 == 1042u, "ASN: D.ASN.SlotOffset2 == 1042u");
  CHECK(D.ASN.Increment2 == 10u, "ASN: D.ASN.Increment2 == 10u");
  CHECK(D.ASN.BroadcastChannel == 11u, "ASN: D.ASN.BroadcastChannel == 11u");
  DECODE("IIASN,,,,,,,,,");
  CHECK(E == ERR_OK, "ASN with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ASN.MMSI1 == (uint32_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.ReportRate1 == (uint16_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.SlotOffset1 == (uint16_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.Increment1 == (uint8_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.MMSI2 == (uint32_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.ReportRate2 == (uint16_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.SlotOffset2 == (uint16_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.Increment2 == (uint8_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  CHECK(D.ASN.BroadcastChannel == (uint8_t)NMEA0183_NO_VALUE, "ASN empty fields: no value");
  DECODE("IIASN,70000,1007,1014,6,70052,1035,1042,10,11,9");
  CHECK(E == ERR__PARSE_ERROR, "ASN with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIASN,70000,1007,1014,6,70052,1035,1042,10,11"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ASN: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ASN("Maker_ASN", Maker_ASN);

//-----------------------------------------------------------------------------
// CBR: Configure Broadcast Rates for AIS AtoN Station Message Command
static void Maker_CBR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IICBR,70000,4,5,6,7,-25,-391,10,11,12,-30,-446,D");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_CBR && D.ParseIsValid, "CBR decoded (error 0x%X)", (unsigned)E);
  CHECK(D.CBR.MMSI == 70000u, "CBR: D.CBR.MMSI == 70000u");
  CHECK(D.CBR.MessageID == 4u, "CBR: D.CBR.MessageID == 4u");
  CHECK(D.CBR.MessageIDindex == 5u, "CBR: D.CBR.MessageIDindex == 5u");
  CHECK(D.CBR.StartHourA == 6u, "CBR: D.CBR.StartHourA == 6u");
  CHECK(D.CBR.StartMinuteA == 7u, "CBR: D.CBR.StartMinuteA == 7u");
  CHECK(D.CBR.StartSlotA == -25, "CBR: D.CBR.StartSlotA == -25");
  CHECK(D.CBR.SlotIntervalA == -391, "CBR: D.CBR.SlotIntervalA == -391");
  CHECK(D.CBR.Setup == 10u, "CBR: D.CBR.Setup == 10u");
  CHECK(D.CBR.StartHourB == 11u, "CBR: D.CBR.StartHourB == 11u");
  CHECK(D.CBR.StartMinuteB == 12u, "CBR: D.CBR.StartMinuteB == 12u");
  CHECK(D.CBR.StartSlotB == -30, "CBR: D.CBR.StartSlotB == -30");
  CHECK(D.CBR.SlotIntervalB == -446, "CBR: D.CBR.SlotIntervalB == -446");
  CHECK(D.CBR.StatusFlag == 'D', "CBR: D.CBR.StatusFlag == 'D'");
  DECODE("IICBR,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "CBR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.CBR.MMSI == (uint32_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.MessageID == (uint8_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.MessageIDindex == (uint8_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.StartHourA == (uint8_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.StartMinuteA == (uint8_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.StartSlotA == NMEA0183_NO_VALUE_S16, "CBR empty fields: no value");
  CHECK(D.CBR.SlotIntervalA == NMEA0183_NO_VALUE_S32, "CBR empty fields: no value");
  CHECK(D.CBR.Setup == (uint8_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.StartHourB == (uint8_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.StartMinuteB == (uint8_t)NMEA0183_NO_VALUE, "CBR empty fields: no value");
  CHECK(D.CBR.StartSlotB == NMEA0183_NO_VALUE_S16, "CBR empty fields: no value");
  CHECK(D.CBR.SlotIntervalB == NMEA0183_NO_VALUE_S32, "CBR empty fields: no value");
  CHECK(D.CBR.StatusFlag == ' ', "CBR empty fields: no value");
  DECODE("IICBR,70000,4,5,6,7,-25,-391,10,11,12,-30,-446,D,9");
  CHECK(E == ERR__PARSE_ERROR, "CBR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IICBR,70000,4,5,6,7,-25,-391,10,11,12,-30,-446,D"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "CBR: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_CBR("Maker_CBR", Maker_CBR);

//-----------------------------------------------------------------------------
// DLM: Data Link Management Slot Allocations for Base Station Command
static void Maker_DLM(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDLM,3,B,L,100,3,4,500,R,2200,2,1,0");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DLM && D.ParseIsValid, "DLM decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DLM.RecordNumber == 3u, "DLM: D.DLM.RecordNumber == 3u");
  CHECK(D.DLM.Channel == 'B', "DLM: D.DLM.Channel == 'B'");
  CHECK((D.DLM.ReservationCount == 2) && (D.DLM.Reservations[0].Ownership == 'L') && (D.DLM.Reservations[0].StartSlot == 100) && (D.DLM.Reservations[0].SlotCount == 3) && (D.DLM.Reservations[0].Timeout == 4) && (D.DLM.Reservations[0].Increment == 500), "DLM: (D.DLM.ReservationCount == 2) && (D.DLM.Reservations[0].Ownership == 'L') && (D.DLM.Reservations[0].StartSlot == 100) &&");
  CHECK((D.DLM.Reservations[1].Ownership == 'R') && (D.DLM.Reservations[1].StartSlot == 2200) && (D.DLM.Reservations[1].Increment == 0), "DLM: (D.DLM.Reservations[1].Ownership == 'R') && (D.DLM.Reservations[1].StartSlot == 2200) && (D.DLM.Reservations[1].Incremen");
  DECODE("IIDLM,,");
  CHECK(E == ERR_OK, "DLM with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DLM.RecordNumber == (uint8_t)NMEA0183_NO_VALUE, "DLM empty fields: no value");
  CHECK(D.DLM.Channel == ' ', "DLM empty fields: no value");
  CHECK(D.DLM.ReservationCount == 0, "DLM empty fields: no value");
  DECODE("IIDLM,3,B,L,100,3,4,500,R,2200,2,1,0,9");
  CHECK(E == ERR__PARSE_ERROR, "DLM with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDLM,3,B,L,100,3,4,500,R,2200,2,1,0"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DLM: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_DLM("Maker_DLM", Maker_DLM);

//-----------------------------------------------------------------------------
// MEB: Message Input for Broadcast, Command
static void Maker_MEB(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODEe("IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_MEB && D.ParseIsValid, "MEB decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MEB.TotalSentences == 3u, "MEB: D.MEB.TotalSentences == 3u");
  CHECK(D.MEB.SentenceNumber == 4u, "MEB: D.MEB.SentenceNumber == 4u");
  CHECK(D.MEB.SequentialID == 5u, "MEB: D.MEB.SequentialID == 5u");
  CHECK(D.MEB.Channel == 6u, "MEB: D.MEB.Channel == 6u");
  CHECK(D.MEB.MMSI == 70052u, "MEB: D.MEB.MMSI == 70052u");
  CHECK(D.MEB.MessageID == 8u, "MEB: D.MEB.MessageID == 8u");
  CHECK(D.MEB.MessageIDindex == 9u, "MEB: D.MEB.MessageIDindex == 9u");
  CHECK(D.MEB.Behaviour == 10u, "MEB: D.MEB.Behaviour == 10u");
  CHECK(D.MEB.DestinationMMSI == 70104u, "MEB: D.MEB.DestinationMMSI == 70104u");
  CHECK(D.MEB.BinaryDataFlag == 12u, "MEB: D.MEB.BinaryDataFlag == 12u");
  CHECK(D.MEB.StatusFlag == 'B', "MEB: D.MEB.StatusFlag == 'B'");
  CHECK(IsStr(D.MEB.Data, "Q11"), "MEB: IsStr(D.MEB.Data, \"Q11\")");
  CHECK(D.MEB.FillBits == 15u, "MEB: D.MEB.FillBits == 15u");
  DECODEe("IIMEB,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "MEB with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.MEB.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.Channel == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.MMSI == (uint32_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.MessageID == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.MessageIDindex == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.Behaviour == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.DestinationMMSI == (uint32_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.BinaryDataFlag == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  CHECK(D.MEB.StatusFlag == ' ', "MEB empty fields: no value");
  CHECK(D.MEB.Data[0] == '\0', "MEB empty fields: no value");
  CHECK(D.MEB.FillBits == (uint8_t)NMEA0183_NO_VALUE, "MEB empty fields: no value");
  DECODEe("IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15,9");
  CHECK(E == ERR__PARSE_ERROR, "MEB with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "MEB: frame cut at any position"); }
  DECODE("IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15");
  CHECK(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, "MEB is an encapsulation sentence: with '$' it is unknown");
}
static TestRegistrar _reg_Maker_MEB("Maker_MEB", Maker_MEB);

//-----------------------------------------------------------------------------
// ACN: Alert Command
static void Maker_ACN(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIACN,123519.25,Q1,70026,70039,E,F");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ACN && D.ParseIsValid, "ACN decoded (error 0x%X)", (unsigned)E);
  CHECK((D.ACN.Time.Hour == 12) && (D.ACN.Time.Minute == 35) && (D.ACN.Time.Second == 19) && (D.ACN.Time.MilliS == 250), "ACN: (D.ACN.Time.Hour == 12) && (D.ACN.Time.Minute == 35) && (D.ACN.Time.Second == 19) && (D.ACN.Time.MilliS == 250)");
  CHECK(IsStr(D.ACN.Manufacturer, "Q1"), "ACN: IsStr(D.ACN.Manufacturer, \"Q1\")");
  CHECK(D.ACN.AlertID == 70026u, "ACN: D.ACN.AlertID == 70026u");
  CHECK(D.ACN.AlertInstance == 70039u, "ACN: D.ACN.AlertInstance == 70039u");
  CHECK(D.ACN.Command == 'E', "ACN: D.ACN.Command == 'E'");
  CHECK(D.ACN.StatusFlag == 'F', "ACN: D.ACN.StatusFlag == 'F'");
  DECODE("IIACN,,,,,,");
  CHECK(E == ERR_OK, "ACN with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ACN.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "ACN empty fields: no value");
  CHECK(D.ACN.Manufacturer[0] == '\0', "ACN empty fields: no value");
  CHECK(D.ACN.AlertID == (uint32_t)NMEA0183_NO_VALUE, "ACN empty fields: no value");
  CHECK(D.ACN.AlertInstance == (uint32_t)NMEA0183_NO_VALUE, "ACN empty fields: no value");
  CHECK(D.ACN.Command == ' ', "ACN empty fields: no value");
  CHECK(D.ACN.StatusFlag == ' ', "ACN empty fields: no value");
  DECODE("IIACN,123519.25,Q1,70026,70039,E,F,9");
  CHECK(E == ERR__PARSE_ERROR, "ACN with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIACN,123519.25,Q1,70026,70039,E,F"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ACN: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ACN("Maker_ACN", Maker_ACN);

//-----------------------------------------------------------------------------
// ALA: Set Detail Alarm Condition
static void Maker_ALA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIALA,123519.25,SB,SC,1021,1028,F,G,Q7");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ALA && D.ParseIsValid, "ALA decoded (error 0x%X)", (unsigned)E);
  CHECK((D.ALA.Time.Hour == 12) && (D.ALA.Time.Minute == 35) && (D.ALA.Time.Second == 19) && (D.ALA.Time.MilliS == 250), "ALA: (D.ALA.Time.Hour == 12) && (D.ALA.Time.Minute == 35) && (D.ALA.Time.Second == 19) && (D.ALA.Time.MilliS == 250)");
  CHECK(IsStr(D.ALA.System, "SB"), "ALA: IsStr(D.ALA.System, \"SB\")");
  CHECK(IsStr(D.ALA.SubSystem, "SC"), "ALA: IsStr(D.ALA.SubSystem, \"SC\")");
  CHECK(D.ALA.Instance == 1021u, "ALA: D.ALA.Instance == 1021u");
  CHECK(D.ALA.AlarmNumber == 1028u, "ALA: D.ALA.AlarmNumber == 1028u");
  CHECK(D.ALA.Condition == 'F', "ALA: D.ALA.Condition == 'F'");
  CHECK(D.ALA.AckState == 'G', "ALA: D.ALA.AckState == 'G'");
  CHECK(IsStr(D.ALA.Text, "Q7"), "ALA: IsStr(D.ALA.Text, \"Q7\")");
  DECODE("IIALA,,,,,,,,");
  CHECK(E == ERR_OK, "ALA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ALA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "ALA empty fields: no value");
  CHECK(D.ALA.System[0] == '\0', "ALA empty fields: no value");
  CHECK(D.ALA.SubSystem[0] == '\0', "ALA empty fields: no value");
  CHECK(D.ALA.Instance == (uint16_t)NMEA0183_NO_VALUE, "ALA empty fields: no value");
  CHECK(D.ALA.AlarmNumber == (uint16_t)NMEA0183_NO_VALUE, "ALA empty fields: no value");
  CHECK(D.ALA.Condition == ' ', "ALA empty fields: no value");
  CHECK(D.ALA.AckState == ' ', "ALA empty fields: no value");
  CHECK(D.ALA.Text[0] == '\0', "ALA empty fields: no value");
  DECODE("IIALA,123519.25,SB,SC,1021,1028,F,G,Q7,9");
  CHECK(E == ERR__PARSE_ERROR, "ALA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIALA,123519.25,SB,SC,1021,1028,F,G,Q7"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ALA: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ALA("Maker_ALA", Maker_ALA);

//-----------------------------------------------------------------------------
// ALC: Cyclic Alert List
static void Maker_ALC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIALC,3,4,5,6,FEC,10001,2,3,,245,1,4");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ALC && D.ParseIsValid, "ALC decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ALC.TotalSentences == 3u, "ALC: D.ALC.TotalSentences == 3u");
  CHECK(D.ALC.SentenceNumber == 4u, "ALC: D.ALC.SentenceNumber == 4u");
  CHECK(D.ALC.SequentialID == 5u, "ALC: D.ALC.SequentialID == 5u");
  CHECK(D.ALC.AnnouncedEntries == 6u, "ALC: D.ALC.AnnouncedEntries == 6u");
  CHECK((D.ALC.EntryCount == 2) && IsStr(D.ALC.Entries[0].Manufacturer, "FEC") && (D.ALC.Entries[0].AlertID == 10001u) && (D.ALC.Entries[0].AlertInstance == 2u) && (D.ALC.Entries[0].RevisionCounter == 3), "ALC: (D.ALC.EntryCount == 2) && IsStr(D.ALC.Entries[0].Manufacturer, \"FEC\") && (D.ALC.Entries[0].AlertID == 10001u) && (D.A");
  CHECK(IsStr(D.ALC.Entries[1].Manufacturer, "") && (D.ALC.Entries[1].AlertID == 245u) && (D.ALC.Entries[1].AlertInstance == 1u) && (D.ALC.Entries[1].RevisionCounter == 4), "ALC: IsStr(D.ALC.Entries[1].Manufacturer, \"\") && (D.ALC.Entries[1].AlertID == 245u) && (D.ALC.Entries[1].AlertInstance == 1");
  DECODE("IIALC,,,,");
  CHECK(E == ERR_OK, "ALC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ALC.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "ALC empty fields: no value");
  CHECK(D.ALC.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "ALC empty fields: no value");
  CHECK(D.ALC.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "ALC empty fields: no value");
  CHECK(D.ALC.AnnouncedEntries == (uint8_t)NMEA0183_NO_VALUE, "ALC empty fields: no value");
  CHECK(D.ALC.EntryCount == 0, "ALC empty fields: no value");
  DECODE("IIALC,3,4,5,6,FEC,10001,2,3,,245,1,4,9");
  CHECK(E == ERR__PARSE_ERROR, "ALC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIALC,3,4,5,6,FEC,10001,2,3,,245,1,4"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ALC: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ALC("Maker_ALC", Maker_ALC);

//-----------------------------------------------------------------------------
// ALF: Alert Sentence
static void Maker_ALF(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIALF,3,4,5,123519.25,E,F,G,Q7,70104,70117,13,14,Q12");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ALF && D.ParseIsValid, "ALF decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ALF.TotalSentences == 3u, "ALF: D.ALF.TotalSentences == 3u");
  CHECK(D.ALF.SentenceNumber == 4u, "ALF: D.ALF.SentenceNumber == 4u");
  CHECK(D.ALF.SequentialID == 5u, "ALF: D.ALF.SequentialID == 5u");
  CHECK((D.ALF.Time.Hour == 12) && (D.ALF.Time.Minute == 35) && (D.ALF.Time.Second == 19) && (D.ALF.Time.MilliS == 250), "ALF: (D.ALF.Time.Hour == 12) && (D.ALF.Time.Minute == 35) && (D.ALF.Time.Second == 19) && (D.ALF.Time.MilliS == 250)");
  CHECK(D.ALF.Category == 'E', "ALF: D.ALF.Category == 'E'");
  CHECK(D.ALF.Priority == 'F', "ALF: D.ALF.Priority == 'F'");
  CHECK(D.ALF.State == 'G', "ALF: D.ALF.State == 'G'");
  CHECK(IsStr(D.ALF.Manufacturer, "Q7"), "ALF: IsStr(D.ALF.Manufacturer, \"Q7\")");
  CHECK(D.ALF.AlertID == 70104u, "ALF: D.ALF.AlertID == 70104u");
  CHECK(D.ALF.AlertInstance == 70117u, "ALF: D.ALF.AlertInstance == 70117u");
  CHECK(D.ALF.RevisionCounter == 13u, "ALF: D.ALF.RevisionCounter == 13u");
  CHECK(D.ALF.EscalationCounter == 14u, "ALF: D.ALF.EscalationCounter == 14u");
  CHECK(IsStr(D.ALF.Text, "Q12"), "ALF: IsStr(D.ALF.Text, \"Q12\")");
  DECODE("IIALF,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "ALF with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ALF.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.Category == ' ', "ALF empty fields: no value");
  CHECK(D.ALF.Priority == ' ', "ALF empty fields: no value");
  CHECK(D.ALF.State == ' ', "ALF empty fields: no value");
  CHECK(D.ALF.Manufacturer[0] == '\0', "ALF empty fields: no value");
  CHECK(D.ALF.AlertID == (uint32_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.AlertInstance == (uint32_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.RevisionCounter == (uint8_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.EscalationCounter == (uint8_t)NMEA0183_NO_VALUE, "ALF empty fields: no value");
  CHECK(D.ALF.Text[0] == '\0', "ALF empty fields: no value");
  DECODE("IIALF,3,4,5,123519.25,E,F,G,Q7,70104,70117,13,14,Q12,9");
  CHECK(E == ERR__PARSE_ERROR, "ALF with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIALF,3,4,5,123519.25,E,F,G,Q7,70104,70117,13,14,Q12"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ALF: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ALF("Maker_ALF", Maker_ALF);

//-----------------------------------------------------------------------------
// ARC: Alert Command Refused
static void Maker_ARC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIARC,123519.25,Q1,70026,70039,E");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ARC && D.ParseIsValid, "ARC decoded (error 0x%X)", (unsigned)E);
  CHECK((D.ARC.Time.Hour == 12) && (D.ARC.Time.Minute == 35) && (D.ARC.Time.Second == 19) && (D.ARC.Time.MilliS == 250), "ARC: (D.ARC.Time.Hour == 12) && (D.ARC.Time.Minute == 35) && (D.ARC.Time.Second == 19) && (D.ARC.Time.MilliS == 250)");
  CHECK(IsStr(D.ARC.Manufacturer, "Q1"), "ARC: IsStr(D.ARC.Manufacturer, \"Q1\")");
  CHECK(D.ARC.AlertID == 70026u, "ARC: D.ARC.AlertID == 70026u");
  CHECK(D.ARC.AlertInstance == 70039u, "ARC: D.ARC.AlertInstance == 70039u");
  CHECK(D.ARC.Command == 'E', "ARC: D.ARC.Command == 'E'");
  DECODE("IIARC,,,,,");
  CHECK(E == ERR_OK, "ARC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.ARC.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "ARC empty fields: no value");
  CHECK(D.ARC.Manufacturer[0] == '\0', "ARC empty fields: no value");
  CHECK(D.ARC.AlertID == (uint32_t)NMEA0183_NO_VALUE, "ARC empty fields: no value");
  CHECK(D.ARC.AlertInstance == (uint32_t)NMEA0183_NO_VALUE, "ARC empty fields: no value");
  CHECK(D.ARC.Command == ' ', "ARC empty fields: no value");
  DECODE("IIARC,123519.25,Q1,70026,70039,E,9");
  CHECK(E == ERR__PARSE_ERROR, "ARC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIARC,123519.25,Q1,70026,70039,E"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "ARC: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_ARC("Maker_ARC", Maker_ARC);

//-----------------------------------------------------------------------------
// DOR: Door Status Detection
static void Maker_DOR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDOR,A,123519.25,SC,SD,1028,1035,G,H,Q8");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DOR && D.ParseIsValid, "DOR decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DOR.MessageType == 'A', "DOR: D.DOR.MessageType == 'A'");
  CHECK((D.DOR.Time.Hour == 12) && (D.DOR.Time.Minute == 35) && (D.DOR.Time.Second == 19) && (D.DOR.Time.MilliS == 250), "DOR: (D.DOR.Time.Hour == 12) && (D.DOR.Time.Minute == 35) && (D.DOR.Time.Second == 19) && (D.DOR.Time.MilliS == 250)");
  CHECK(IsStr(D.DOR.System, "SC"), "DOR: IsStr(D.DOR.System, \"SC\")");
  CHECK(IsStr(D.DOR.Division1, "SD"), "DOR: IsStr(D.DOR.Division1, \"SD\")");
  CHECK(D.DOR.Division2 == 1028u, "DOR: D.DOR.Division2 == 1028u");
  CHECK(D.DOR.DoorNumber == 1035u, "DOR: D.DOR.DoorNumber == 1035u");
  CHECK(D.DOR.Status == 'G', "DOR: D.DOR.Status == 'G'");
  CHECK(D.DOR.SwitchSetting == 'H', "DOR: D.DOR.SwitchSetting == 'H'");
  CHECK(IsStr(D.DOR.Text, "Q8"), "DOR: IsStr(D.DOR.Text, \"Q8\")");
  DECODE("IIDOR,,,,,,,,,");
  CHECK(E == ERR_OK, "DOR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DOR.MessageType == ' ', "DOR empty fields: no value");
  CHECK(D.DOR.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "DOR empty fields: no value");
  CHECK(D.DOR.System[0] == '\0', "DOR empty fields: no value");
  CHECK(D.DOR.Division1[0] == '\0', "DOR empty fields: no value");
  CHECK(D.DOR.Division2 == (uint16_t)NMEA0183_NO_VALUE, "DOR empty fields: no value");
  CHECK(D.DOR.DoorNumber == (uint16_t)NMEA0183_NO_VALUE, "DOR empty fields: no value");
  CHECK(D.DOR.Status == ' ', "DOR empty fields: no value");
  CHECK(D.DOR.SwitchSetting == ' ', "DOR empty fields: no value");
  CHECK(D.DOR.Text[0] == '\0', "DOR empty fields: no value");
  DECODE("IIDOR,A,123519.25,SC,SD,1028,1035,G,H,Q8,9");
  CHECK(E == ERR__PARSE_ERROR, "DOR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDOR,A,123519.25,SC,SD,1028,1035,G,H,Q8"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DOR: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_DOR("Maker_DOR", Maker_DOR);

//-----------------------------------------------------------------------------
// EVE: General Event Message
static void Maker_EVE(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIEVE,123519.25,Q1,Q2");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_EVE && D.ParseIsValid, "EVE decoded (error 0x%X)", (unsigned)E);
  CHECK((D.EVE.Time.Hour == 12) && (D.EVE.Time.Minute == 35) && (D.EVE.Time.Second == 19) && (D.EVE.Time.MilliS == 250), "EVE: (D.EVE.Time.Hour == 12) && (D.EVE.Time.Minute == 35) && (D.EVE.Time.Second == 19) && (D.EVE.Time.MilliS == 250)");
  CHECK(IsStr(D.EVE.TagCode, "Q1"), "EVE: IsStr(D.EVE.TagCode, \"Q1\")");
  CHECK(IsStr(D.EVE.Text, "Q2"), "EVE: IsStr(D.EVE.Text, \"Q2\")");
  DECODE("IIEVE,,,");
  CHECK(E == ERR_OK, "EVE with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.EVE.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "EVE empty fields: no value");
  CHECK(D.EVE.TagCode[0] == '\0', "EVE empty fields: no value");
  CHECK(D.EVE.Text[0] == '\0', "EVE empty fields: no value");
  DECODE("IIEVE,123519.25,Q1,Q2,9");
  CHECK(E == ERR__PARSE_ERROR, "EVE with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIEVE,123519.25,Q1,Q2"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "EVE: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_EVE("Maker_EVE", Maker_EVE);

//-----------------------------------------------------------------------------
// FIR: Fire Detection
static void Maker_FIR(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIFIR,A,123519.25,SC,SD,1028,1035,G,H,Q8");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_FIR && D.ParseIsValid, "FIR decoded (error 0x%X)", (unsigned)E);
  CHECK(D.FIR.MessageType == 'A', "FIR: D.FIR.MessageType == 'A'");
  CHECK((D.FIR.Time.Hour == 12) && (D.FIR.Time.Minute == 35) && (D.FIR.Time.Second == 19) && (D.FIR.Time.MilliS == 250), "FIR: (D.FIR.Time.Hour == 12) && (D.FIR.Time.Minute == 35) && (D.FIR.Time.Second == 19) && (D.FIR.Time.MilliS == 250)");
  CHECK(IsStr(D.FIR.System, "SC"), "FIR: IsStr(D.FIR.System, \"SC\")");
  CHECK(IsStr(D.FIR.Division1, "SD"), "FIR: IsStr(D.FIR.Division1, \"SD\")");
  CHECK(D.FIR.Division2 == 1028u, "FIR: D.FIR.Division2 == 1028u");
  CHECK(D.FIR.DetectorNumber == 1035u, "FIR: D.FIR.DetectorNumber == 1035u");
  CHECK(D.FIR.Condition == 'G', "FIR: D.FIR.Condition == 'G'");
  CHECK(D.FIR.AckState == 'H', "FIR: D.FIR.AckState == 'H'");
  CHECK(IsStr(D.FIR.Text, "Q8"), "FIR: IsStr(D.FIR.Text, \"Q8\")");
  DECODE("IIFIR,,,,,,,,,");
  CHECK(E == ERR_OK, "FIR with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.FIR.MessageType == ' ', "FIR empty fields: no value");
  CHECK(D.FIR.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "FIR empty fields: no value");
  CHECK(D.FIR.System[0] == '\0', "FIR empty fields: no value");
  CHECK(D.FIR.Division1[0] == '\0', "FIR empty fields: no value");
  CHECK(D.FIR.Division2 == (uint16_t)NMEA0183_NO_VALUE, "FIR empty fields: no value");
  CHECK(D.FIR.DetectorNumber == (uint16_t)NMEA0183_NO_VALUE, "FIR empty fields: no value");
  CHECK(D.FIR.Condition == ' ', "FIR empty fields: no value");
  CHECK(D.FIR.AckState == ' ', "FIR empty fields: no value");
  CHECK(D.FIR.Text[0] == '\0', "FIR empty fields: no value");
  DECODE("IIFIR,A,123519.25,SC,SD,1028,1035,G,H,Q8,9");
  CHECK(E == ERR__PARSE_ERROR, "FIR with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIFIR,A,123519.25,SC,SD,1028,1035,G,H,Q8"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "FIR: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_FIR("Maker_FIR", Maker_FIR);

//-----------------------------------------------------------------------------
// NRM: NAVTEX Receiver Mask Command
static void Maker_NRM(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IINRM,3,4,3C4D5C,3C4D5B,E");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_NRM && D.ParseIsValid, "NRM decoded (error 0x%X)", (unsigned)E);
  CHECK(D.NRM.FunctionCode == 3u, "NRM: D.NRM.FunctionCode == 3u");
  CHECK(D.NRM.FrequencyIndex == 4u, "NRM: D.NRM.FrequencyIndex == 4u");
  CHECK(D.NRM.AreaMask == 0x3C4D5Cu, "NRM: D.NRM.AreaMask == 0x3C4D5Cu");
  CHECK(D.NRM.MessageTypeMask == 0x3C4D5Bu, "NRM: D.NRM.MessageTypeMask == 0x3C4D5Bu");
  CHECK(D.NRM.StatusFlag == 'E', "NRM: D.NRM.StatusFlag == 'E'");
  DECODE("IINRM,,,,,");
  CHECK(E == ERR_OK, "NRM with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.NRM.FunctionCode == (uint8_t)NMEA0183_NO_VALUE, "NRM empty fields: no value");
  CHECK(D.NRM.FrequencyIndex == (uint8_t)NMEA0183_NO_VALUE, "NRM empty fields: no value");
  CHECK(D.NRM.AreaMask == (uint32_t)NMEA0183_NO_VALUE, "NRM empty fields: no value");
  CHECK(D.NRM.MessageTypeMask == (uint32_t)NMEA0183_NO_VALUE, "NRM empty fields: no value");
  CHECK(D.NRM.StatusFlag == ' ', "NRM empty fields: no value");
  DECODE("IINRM,3,4,3C4D5C,3C4D5B,E,9");
  CHECK(E == ERR__PARSE_ERROR, "NRM with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IINRM,3,4,3C4D5C,3C4D5B,E"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "NRM: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_NRM("Maker_NRM", Maker_NRM);

//-----------------------------------------------------------------------------
// NRX: NAVTEX Received Message
static void Maker_NRX(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IINRX,1000,1007,5,Q3,7,123519.25,27,06,2001,70091,70104,A,Q10");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_NRX && D.ParseIsValid, "NRX decoded (error 0x%X)", (unsigned)E);
  CHECK(D.NRX.TotalSentences == 1000u, "NRX: D.NRX.TotalSentences == 1000u");
  CHECK(D.NRX.SentenceNumber == 1007u, "NRX: D.NRX.SentenceNumber == 1007u");
  CHECK(D.NRX.SequentialID == 5u, "NRX: D.NRX.SequentialID == 5u");
  CHECK(IsStr(D.NRX.MessageCode, "Q3"), "NRX: IsStr(D.NRX.MessageCode, \"Q3\")");
  CHECK(D.NRX.FrequencyIndex == 7u, "NRX: D.NRX.FrequencyIndex == 7u");
  CHECK((D.NRX.Time.Hour == 12) && (D.NRX.Time.Minute == 35) && (D.NRX.Time.Second == 19) && (D.NRX.Time.MilliS == 250), "NRX: (D.NRX.Time.Hour == 12) && (D.NRX.Time.Minute == 35) && (D.NRX.Time.Second == 19) && (D.NRX.Time.MilliS == 250)");
  CHECK((D.NRX.Date.Day == 27) && (D.NRX.Date.Month == 6) && (D.NRX.Date.Year == 2001), "NRX: (D.NRX.Date.Day == 27) && (D.NRX.Date.Month == 6) && (D.NRX.Date.Year == 2001)");
  CHECK(D.NRX.CharacterCount == 70091u, "NRX: D.NRX.CharacterCount == 70091u");
  CHECK(D.NRX.BadCharacterCount == 70104u, "NRX: D.NRX.BadCharacterCount == 70104u");
  CHECK(D.NRX.Status == 'A', "NRX: D.NRX.Status == 'A'");
  CHECK(IsStr(D.NRX.Body, "Q10"), "NRX: IsStr(D.NRX.Body, \"Q10\")");
  DECODE("IINRX,,,,,,,,,,,,,");
  CHECK(E == ERR_OK, "NRX with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.NRX.TotalSentences == (uint16_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.SentenceNumber == (uint16_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.MessageCode[0] == '\0', "NRX empty fields: no value");
  CHECK(D.NRX.FrequencyIndex == (uint8_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.Date.Day == (uint8_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.CharacterCount == (uint32_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.BadCharacterCount == (uint32_t)NMEA0183_NO_VALUE, "NRX empty fields: no value");
  CHECK(D.NRX.Status == ' ', "NRX empty fields: no value");
  CHECK(D.NRX.Body[0] == '\0', "NRX empty fields: no value");
  DECODE("IINRX,1000,1007,5,Q3,7,123519.25,27,06,2001,70091,70104,A,Q10,9");
  CHECK(E == ERR__PARSE_ERROR, "NRX with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IINRX,1000,1007,5,Q3,7,123519.25,27,06,2001,70091,70104,A,Q10"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "NRX: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_NRX("Maker_NRX", Maker_NRX);

//-----------------------------------------------------------------------------
// DDC: Display Dimming Control
static void Maker_DDC(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIDDC,A,4,C,D");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DDC && D.ParseIsValid, "DDC decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DDC.Preset == 'A', "DDC: D.DDC.Preset == 'A'");
  CHECK(D.DDC.Brightness == 4u, "DDC: D.DDC.Brightness == 4u");
  CHECK(D.DDC.Palette == 'C', "DDC: D.DDC.Palette == 'C'");
  CHECK(D.DDC.StatusFlag == 'D', "DDC: D.DDC.StatusFlag == 'D'");
  DECODE("IIDDC,,,,");
  CHECK(E == ERR_OK, "DDC with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.DDC.Preset == ' ', "DDC empty fields: no value");
  CHECK(D.DDC.Brightness == (uint8_t)NMEA0183_NO_VALUE, "DDC empty fields: no value");
  CHECK(D.DDC.Palette == ' ', "DDC empty fields: no value");
  CHECK(D.DDC.StatusFlag == ' ', "DDC empty fields: no value");
  DECODE("IIDDC,A,4,C,D,9");
  CHECK(E == ERR__PARSE_ERROR, "DDC with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIDDC,A,4,C,D"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "DDC: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_DDC("Maker_DDC", Maker_DDC);

//-----------------------------------------------------------------------------
// GFA: GNSS Fix Accuracy and Integrity
static void Maker_GFA(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIGFA,123519.25,7001.33,7002.63,7003.93,7005.23,70.0653,7007.83,7009.13,Q8");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GFA && D.ParseIsValid, "GFA decoded (error 0x%X)", (unsigned)E);
  CHECK((D.GFA.Time.Hour == 12) && (D.GFA.Time.Minute == 35) && (D.GFA.Time.Second == 19) && (D.GFA.Time.MilliS == 250), "GFA: (D.GFA.Time.Hour == 12) && (D.GFA.Time.Minute == 35) && (D.GFA.Time.Second == 19) && (D.GFA.Time.MilliS == 250)");
  CHECK(D.GFA.HorizontalProtectionLevel == 700133u, "GFA: D.GFA.HorizontalProtectionLevel == 700133u");
  CHECK(D.GFA.VerticalProtectionLevel == 700263u, "GFA: D.GFA.VerticalProtectionLevel == 700263u");
  CHECK(D.GFA.StdDevSemiMajor == 700393u, "GFA: D.GFA.StdDevSemiMajor == 700393u");
  CHECK(D.GFA.StdDevSemiMinor == 700523u, "GFA: D.GFA.StdDevSemiMinor == 700523u");
  CHECK(D.GFA.Orientation == 700653u, "GFA: D.GFA.Orientation == 700653u");
  CHECK(D.GFA.StdDevAltitude == 700783u, "GFA: D.GFA.StdDevAltitude == 700783u");
  CHECK(D.GFA.SelectedAccuracy == 700913u, "GFA: D.GFA.SelectedAccuracy == 700913u");
  CHECK(IsStr(D.GFA.Integrity, "Q8"), "GFA: IsStr(D.GFA.Integrity, \"Q8\")");
  DECODE("IIGFA,,,,,,,,,");
  CHECK(E == ERR_OK, "GFA with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.GFA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.HorizontalProtectionLevel == (uint32_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.VerticalProtectionLevel == (uint32_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.StdDevSemiMajor == (uint32_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.StdDevSemiMinor == (uint32_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.Orientation == (uint32_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.StdDevAltitude == (uint32_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.SelectedAccuracy == (uint32_t)NMEA0183_NO_VALUE, "GFA empty fields: no value");
  CHECK(D.GFA.Integrity[0] == '\0', "GFA empty fields: no value");
  DECODE("IIGFA,123519.25,7001.33,7002.63,7003.93,7005.23,70.0653,7007.83,7009.13,Q8,9");
  CHECK(E == ERR__PARSE_ERROR, "GFA with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIGFA,123519.25,7001.33,7002.63,7003.93,7005.23,70.0653,7007.83,7009.13,Q8"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "GFA: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_GFA("Maker_GFA", Maker_GFA);

//-----------------------------------------------------------------------------
// HBT: Heartbeat Supervision
static void Maker_HBT(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIHBT,1000.3,B,5");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_HBT && D.ParseIsValid, "HBT decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HBT.Interval == 10003u, "HBT: D.HBT.Interval == 10003u");
  CHECK(D.HBT.Status == 'B', "HBT: D.HBT.Status == 'B'");
  CHECK(D.HBT.SequentialID == 5u, "HBT: D.HBT.SequentialID == 5u");
  DECODE("IIHBT,,,");
  CHECK(E == ERR_OK, "HBT with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.HBT.Interval == (uint16_t)NMEA0183_NO_VALUE, "HBT empty fields: no value");
  CHECK(D.HBT.Status == ' ', "HBT empty fields: no value");
  CHECK(D.HBT.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "HBT empty fields: no value");
  DECODE("IIHBT,1000.3,B,5,9");
  CHECK(E == ERR__PARSE_ERROR, "HBT with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIHBT,1000.3,B,5"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "HBT: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_HBT("Maker_HBT", Maker_HBT);

//-----------------------------------------------------------------------------
// POS: Device Position and Ship Dimensions
static void Maker_POS(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("IIPOS,SA,4,C,-3.58,-3.69,-3.80,G,7009.13,7010.43,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_POS && D.ParseIsValid, "POS decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.POS.EquipmentID, "SA"), "POS: IsStr(D.POS.EquipmentID, \"SA\")");
  CHECK(D.POS.EquipmentNumber == 4u, "POS: D.POS.EquipmentNumber == 4u");
  CHECK(D.POS.PositionValidity == 'C', "POS: D.POS.PositionValidity == 'C'");
  CHECK(D.POS.X == -358, "POS: D.POS.X == -358");
  CHECK(D.POS.Y == -369, "POS: D.POS.Y == -369");
  CHECK(D.POS.Z == -380, "POS: D.POS.Z == -380");
  CHECK(D.POS.SizeValidity == 'G', "POS: D.POS.SizeValidity == 'G'");
  CHECK(D.POS.Width == 700913u, "POS: D.POS.Width == 700913u");
  CHECK(D.POS.Length == 701043u, "POS: D.POS.Length == 701043u");
  CHECK(D.POS.StatusFlag == 'A', "POS: D.POS.StatusFlag == 'A'");
  DECODE("IIPOS,,,,,,,,,,");
  CHECK(E == ERR_OK, "POS with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.POS.EquipmentID[0] == '\0', "POS empty fields: no value");
  CHECK(D.POS.EquipmentNumber == (uint8_t)NMEA0183_NO_VALUE, "POS empty fields: no value");
  CHECK(D.POS.PositionValidity == ' ', "POS empty fields: no value");
  CHECK(D.POS.X == NMEA0183_NO_VALUE_S32, "POS empty fields: no value");
  CHECK(D.POS.Y == NMEA0183_NO_VALUE_S32, "POS empty fields: no value");
  CHECK(D.POS.Z == NMEA0183_NO_VALUE_S32, "POS empty fields: no value");
  CHECK(D.POS.SizeValidity == ' ', "POS empty fields: no value");
  CHECK(D.POS.Width == (uint32_t)NMEA0183_NO_VALUE, "POS empty fields: no value");
  CHECK(D.POS.Length == (uint32_t)NMEA0183_NO_VALUE, "POS empty fields: no value");
  CHECK(D.POS.StatusFlag == ' ', "POS empty fields: no value");
  DECODE("IIPOS,SA,4,C,-3.58,-3.69,-3.80,G,7009.13,7010.43,A,9");
  CHECK(E == ERR__PARSE_ERROR, "POS with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IIPOS,SA,4,C,-3.58,-3.69,-3.80,G,7009.13,7010.43,A"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "POS: frame cut at any position"); }
}
static TestRegistrar _reg_Maker_POS("Maker_POS", Maker_POS);

//-----------------------------------------------------------------------------
// TTD: Tracked Target Data
static void Maker_TTD(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODEe("IITTD,A5,A4,5,Q3,7");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TTD && D.ParseIsValid, "TTD decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TTD.TotalSentences == 0xA5u, "TTD: D.TTD.TotalSentences == 0xA5u");
  CHECK(D.TTD.SentenceNumber == 0xA4u, "TTD: D.TTD.SentenceNumber == 0xA4u");
  CHECK(D.TTD.SequentialID == 5u, "TTD: D.TTD.SequentialID == 5u");
  CHECK(IsStr(D.TTD.Data, "Q3"), "TTD: IsStr(D.TTD.Data, \"Q3\")");
  CHECK(D.TTD.FillBits == 7u, "TTD: D.TTD.FillBits == 7u");
  DECODEe("IITTD,,,,,");
  CHECK(E == ERR_OK, "TTD with empty fields is decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TTD.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, "TTD empty fields: no value");
  CHECK(D.TTD.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, "TTD empty fields: no value");
  CHECK(D.TTD.SequentialID == (uint8_t)NMEA0183_NO_VALUE, "TTD empty fields: no value");
  CHECK(D.TTD.Data[0] == '\0', "TTD empty fields: no value");
  CHECK(D.TTD.FillBits == (uint8_t)NMEA0183_NO_VALUE, "TTD empty fields: no value");
  DECODEe("IITTD,A5,A4,5,Q3,7,9");
  CHECK(E == ERR__PARSE_ERROR, "TTD with a field too many: ERR__PARSE_ERROR");
  // The frame is cut at any position: no crash, and the result of the parse is the error returned
  { const char* Full = "IITTD,A5,A4,5,Q3,7"; char Cut[200]; bool Ok = true;
    for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
    CHECK(Ok, "TTD: frame cut at any position"); }
  DECODE("IITTD,A5,A4,5,Q3,7");
  CHECK(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, "TTD is an encapsulation sentence: with '$' it is unknown");
}
static TestRegistrar _reg_Maker_TTD("Maker_TTD", Maker_TTD);

//-----------------------------------------------------------------------------
// Special cases
static void Maker_Cases(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  // ALC: no entry, and more entries than the library keeps
  DECODE("BNALC,01,01,00,0");
  CHECK(E == ERR_OK && D.ALC.EntryCount == 0 && D.ALC.AnnouncedEntries == 0, "ALC without entry");
  DECODE("BNALC,01,01,00,12,,1,1,1,,2,1,1,,3,1,1,,4,1,1,,5,1,1,,6,1,1,,7,1,1,,8,1,1,,9,1,1,,10,1,1,,11,1,1,,12,1,1");
  CHECK(E == ERR_OK && D.ALC.EntryCount == NMEA0183_ALC_ENTRY_MAX_COUNT && D.ALC.Entries[NMEA0183_ALC_ENTRY_MAX_COUNT - 1].AlertID == 10u, "ALC: %u entries kept", (unsigned)D.ALC.EntryCount);
  // DLM: 4 reservations at most
  DECODE("ABDLM,1,A,L,1,1,1,1,R,2,2,2,2,C,3,3,3,3,L,4,4,4,4");
  CHECK(E == ERR_OK && D.DLM.ReservationCount == 4 && D.DLM.Reservations[3].StartSlot == 4, "DLM with 4 reservations");
  DECODE("ABDLM,1,A,L,1,1,1,1,R,2,2,2,2,C,3,3,3,3,L,4,4,4,4,L,5,5,5,5");
  CHECK(E == ERR__PARSE_ERROR, "DLM with 5 reservations: ERR__PARSE_ERROR");
  // CBR: -1 is a value, not an empty field
  DECODE("AICBR,993672000,21,0,0,0,-1,-1,0,,,,,C");
  CHECK(E == ERR_OK && D.CBR.StartSlotA == -1 && D.CBR.SlotIntervalA == -1 && D.CBR.StartSlotB == NMEA0183_NO_VALUE_S16 && D.CBR.SlotIntervalB == NMEA0183_NO_VALUE_S32, "CBR: -1 and empty fields");
  // NRM without and with the status flag
  LINE("$INNRM,2,1,00001E1F,00000023*57");
  CHECK(E == ERR_OK && D.NRM.FunctionCode == 2 && D.NRM.FrequencyIndex == 1 && D.NRM.AreaMask == 0x1E1Fu && D.NRM.MessageTypeMask == 0x23u && D.NRM.StatusFlag == ' ', "NRM of the Furuno NX-700 manual (error 0x%X)", (unsigned)E);
  DECODE("CRNRM,1,2,03FFFFFF,00000001,C");
  CHECK(E == ERR_OK && D.NRM.AreaMask == 0x03FFFFFFu && D.NRM.StatusFlag == 'C', "NRM with the status flag");
}
static TestRegistrar _reg_Maker_Cases("Maker_Cases", Maker_Cases);

//-----------------------------------------------------------------------------
// Example sentences of the manuals (the ones whose checksum is right once copied from the document)
struct ManualExample { const char* Frame; eNMEA0183_SentencesID ID; };
static const ManualExample ManualExamples[] =
{
  { "$FRFIR,E,103000,FD,PT,000,007,A,V,Fire PreAlarm: TEST PT7 Name TEST DZ2 Name*1D", NMEA0183_FIR },
  { "$FRFIR,E,103002,FD,PT,000,007,A,V,Fire Alarm : TEST PT7 Name TEST DZ2 Name*78", NMEA0183_FIR },
  { "$FREVE,103002,DZ00002,Fire Alarm On: TEST DZ2 Name*0F", NMEA0183_EVE },
  { "$FREVE,103002,AZ00003,Zone Evacuate: TEST AZ3 Name*6F", NMEA0183_EVE },
  { "$FREVE,103020,OZ00001,Oper Silence : TEST OZ1 Name*36", NMEA0183_EVE },
  { "$FREVE,103020,DZ00002,Fire AlACK On: TEST DZ2 Name*38", NMEA0183_EVE },
  { "$FREVE,103020,AZ00003,Zone Silenced: TEST AZ3 Name*64", NMEA0183_EVE },
  { "$FREVE,103025,OZ00001,Oper Reset Sy: TEST OZ1 Name*17", NMEA0183_EVE },
  { "$FREVE,103035,OZ00001,Oper Reset Sy: TEST OZ1 Name*16", NMEA0183_EVE },
  { "$FRALA,143935,FR,OT,00,901,H,V,Syst Fault   : AutroSafe comm. OK*4F", NMEA0183_ALA },
  { "$FRDOR,E,233042,FD,FP,000,010,O,O,Door Trans(NA: TEST FPA Name*22", NMEA0183_DOR },
  { "$FRDOR,E,233042,FD,FP,000,010,C,O,Door Closd(NA: TEST FPA Name*23", NMEA0183_DOR },
  { "$FRDOR,E,233042,FD,FP,000,010,O,C,Door Open (Ac: TEST FPA Name*4D", NMEA0183_DOR },
  { "$FRDOR,E,233042,FD,FP,000,010,O,C,Door Trans(Ac: TEST FPA Name*03", NMEA0183_DOR },
  { "$FREVE,000001,DZ00513,Fire Alarm On: TEST DZ201 Name*0A", NMEA0183_EVE },
  { "$FREVE,000001,DZ00514,Fire Alarm T2: TEST DZ202 Name*49", NMEA0183_EVE },
  { "$FREVE,000001,DZ00515,Fire Alarm T1: TEST DZ203 Name*4A", NMEA0183_EVE },
  { "$FREVE,000001,DZ00516,Fire Alarm Bl: TEST DZ204 Name*05", NMEA0183_EVE },
  { "$FREVE,000001,DZ00517,Fire Alarm T1: TEST DZ205 Name*4E", NMEA0183_EVE },
  { "$FREVE,000001,DZ00518,Fire Alarm S2: TEST DZ206 Name*46", NMEA0183_EVE },
  { "$FREVE,000001,DZ00519,Fire Alarm S1: TEST DZ207 Name*45", NMEA0183_EVE },
  { "$FREVE,000001,DZ00520,Fire Alarm Wc: TEST DZ208 Name*16", NMEA0183_EVE },
  { "$FREVE,000001,DZ00521,Fire Alarm Of: TEST DZ209 Name*0B", NMEA0183_EVE },
  { "$FREVE,000001,DZ00527,Fire ElyWrACK: TEST DZ20F Name*14", NMEA0183_EVE },
  { "$FREVE,000001,DZ00529,Fire PreAlACK: TEST DZ211 Name*73", NMEA0183_EVE },
  { "$FREVE,000001,DZ00522,Fire AlACK On: TEST DZ20A Name*4F", NMEA0183_EVE },
  { "$FREVE,000001,DZ00523,Fire AlACK T1: TEST DZ20B Name*09", NMEA0183_EVE },
  { "$FREVE,000001,DZ00524,Fire AlACK S2: TEST DZ20C Name*0B", NMEA0183_EVE },
  { "$FREVE,112600,DZ00002,Zone Fault : TEST DZ2 Name 9;F; TEST Reason Details*3A", NMEA0183_EVE },
  { "$FREVE,112600,DZ00002,Zone FaultACK: TEST DZ2 Name 9;F; TEST Reason Details*53", NMEA0183_EVE },
  { "$FREVE,112600,DZ00002,Zone FaultOK : TEST DZ2 Name 9;F; TEST Reason Details*3E", NMEA0183_EVE },
  { "$FREVE,112600,DZ00002,Zone FaultOKn: TEST DZ2 Name 9;F; TEST Reason Details*70", NMEA0183_EVE },
  { "$FREVE,233006,FP00010,Unit Fault : TEST FPA Name C;0; TEST Reason Details*5E", NMEA0183_EVE },
  { "$FREVE,233006,FP00010,Unit FaultACK: TEST FPA Name C;0; TEST Reason Details*37", NMEA0183_EVE },
  { "$FREVE,233006,FP00010,Unit FaultOK : TEST FPA Name C;0; TEST Reason Details*5A", NMEA0183_EVE },
  { "$FREVE,233006,FP00010,Unit FaultOKn: TEST FPA Name C;0; TEST Reason Details*14", NMEA0183_EVE },
  { "$FREVE,103002,AZ00003,Zone Alert : TEST AZ3 Name*35", NMEA0183_EVE },
  { "$FREVE,103002,AZ00003,Zone Silenced: TEST AZ3 Name*64", NMEA0183_EVE },
  { "$FREVE,000001,OZ00001,Oper Silence : TEST OZ1 Name*37", NMEA0183_EVE },
  { "$FREVE,000001,OZ00001,Oper SilenceD: TEST OZ1 Name*53", NMEA0183_EVE },
  { "$FREVE,000001,OZ00001,Oper Reset Sy: TEST OZ1 Name*13", NMEA0183_EVE },
  { "$FREVE,000001,OZ00001,Oper Reset Al: TEST OZ1 Name*14", NMEA0183_EVE },
  { "$FREVE,143939,DZ00004,Test SelfVeri: TEST DZ4 Name*42", NMEA0183_EVE },
  { "$FREVE,143939,DZ00004,Test SelfTest: TEST DZ4 Name*5C", NMEA0183_EVE },
  { "$FREVE,143939,DZ00004,Test Service : TEST DZ4 Name*2B", NMEA0183_EVE },
  { "$FREVE,143939,DZ00004,Test Point : TEST DZ4 Name*3A", NMEA0183_EVE },
  { "$FREVE,143939,DZ00004,Test Finished: TEST DZ4 Name*64", NMEA0183_EVE },
  { "$FREVE,000001,DL00259,Unit Disabled: TEST DL103 Name*7E", NMEA0183_EVE },
  { "$FREVE,000001,DL00260,Unit Enabled : TEST DL104 Name*26", NMEA0183_EVE },
  { "$FREVE,000001,DZ00261,Zone Disabled: TEST DZ105 Name*6B", NMEA0183_EVE },
  { "$FREVE,000001,DZ00262,Zone Enabled : TEST DZ106 Name*3E", NMEA0183_EVE },
  { "$FREVE,000001,PT00001,Ctrl Inhibitd: TEST PT1 Name*70", NMEA0183_EVE },
  { "$FREVE,000001,PT00001,Ctrl Allowed : TEST PT1 Name*35", NMEA0183_EVE },
  { "$FRFIR,E,103000,FD,PT,000,007,A,V,Fire EarlyWrn: TEST PT7 Name TEST DZ2 Name*01", NMEA0183_FIR },
  { "$FRFIR,E,103000,FD,PT,000,007,A,V,Fire Alarm : TEST PT7 Name TEST DZ2 Name*7A", NMEA0183_FIR },
  { "$FRFIR,F,112600,FD,PT,000,007,X,,Fire Fault : TEST PT7 Name 9;1; TEST Reaso*60", NMEA0183_FIR },
  { "$FRFIR,F,112600,FD,PT,000,007,X,,Fire FaultACK: TEST PT7 Name 9;1; TEST Reaso*09", NMEA0183_FIR },
  { "$FRFIR,F,112600,FD,PT,000,007,X,,Fire FaultOK : TEST PT7 Name 9;1; TEST Reaso*64", NMEA0183_FIR },
  { "$FRFIR,F,112600,FD,PT,000,007,X,,Fire FaultOKn: TEST PT7 Name 9;1; TEST Reaso*2A", NMEA0183_FIR },
  { "$FRFIR,D,000001,FS,PT,000,257,X,,Fire Disabled: TEST PT101 Name TEST DZ1 Name*60", NMEA0183_FIR },
  { "$FRFIR,D,000001,FS,PT,000,258,X,,Fire Enabled : TEST PT102 Name TEST DZ1 Name*39", NMEA0183_FIR },
  { "$FREVE,143539,Sm00002,======Alive: Communication OK=====*7F", NMEA0183_EVE },
  { "$FREVE,143542,Sm00002,======Alive: Communication OK=====*73", NMEA0183_EVE },
  { "$FREVE,143543,Sm00002,======Alive: Communication OK=====*72", NMEA0183_EVE },
  { "$FREVE,143633,Sm00002,======Alive: Communication OK=====*76", NMEA0183_EVE },
  { "$FREVE,143639,Sm00003,======System status: START========*22", NMEA0183_EVE },
  { "$FRFIR,E,143456,FD,PT,000,001,A,V,Fire Alarm : TEST PT1 Name TEST DZ1 Name*7A", NMEA0183_FIR },
  { "$FRFIR,F,143522,FS,PT,000,001,X,,Fire Fault : TEST PT1 Name 6;30; TEST Reas*22", NMEA0183_FIR },
  { "$FRFIR,D,143509,FD,PT,000,001,X,,Fire Disabled: TEST PT1 Name TEST DZ1 Name*7C", NMEA0183_FIR },
  { "$FREVE,143504,FP00001,Outp On  : TEST FP1 Name*7D", NMEA0183_EVE },
  { "$FREVE,143639,Sm00003,======System status: FINISHED=====*4D", NMEA0183_EVE },
  { "$FREVE,143643,Sm00002,======Alive: Communication OK=====*71", NMEA0183_EVE },
  { "$FREVE,143645,Sm00002,======Alive: Communication OK=====*77", NMEA0183_EVE },
  { "$FRALA,143726,FR,OT,000,901,H,V,Syst Fault : AutroSafe comm. FAULT*3D", NMEA0183_ALA },
  { "$FREVE,143732,Sm00002,======Alive: Communication FAULT==*05", NMEA0183_EVE },
  { "$FREVE,143735,Sm00002,======Alive: Communication FAULT==*02", NMEA0183_EVE },
  { "$FREVE,143740,Sm00003,======System status: START========*2D", NMEA0183_EVE },
  { "$FREVE,143740,Sm00003,======System status: FINISHED=====*42", NMEA0183_EVE },
  { "$FRALA,143740,FR,OT,000,901,N,V,Syst Fault : AutroSafe comm. OK*75", NMEA0183_ALA },
  { "$FREVE,143747,Sm00002,======Alive: Communication OK=====*74", NMEA0183_EVE },
  { "$CRNRX,007,001,00,IE69,1,135600,27,06,2001,241,3,A,==========================*09", NMEA0183_NRX },
  { "$CRNRX,007,002,00,,,,,,,,,,========^0D^0AISSUED ON SATURDAY 06 JANUARY 2001.*29", NMEA0183_NRX },
  { "$CRNRX,007,003,00,,,,,,,,,,^0D^0AINSHORE WATERS FORECAST TO 12 MILES^0D^0AOFF*0D", NMEA0183_NRX },
  { "$CRNRX,007,004,00,,,,,,,,,,SHORE FROM 1700 UT^2A TO 0500 UTC.^0D^0A^0D^0ANORT*70", NMEA0183_NRX },
  { "$CRNRX,007,005,00,,,,,,,,,,H FORELAND TO SE^2A^2AEY BILL.^0D^0A12 HOURS FOREC*16", NMEA0183_NRX },
  { "$CRNRX,007,007,00,,,,,,,,,,^0A^0A*79", NMEA0183_NRX },
  { "$CRNRX,003,001,01,TD02,0,044113,24,12,2011,097,0,A,==========================*13", NMEA0183_NRX },
  { "$CRNRX,003,002,01,,,,,,,,,,========^0D^0AISSUED ON SATURDAY 12 DECEMBER 2011.*6D", NMEA0183_NRX },
  { "$CRNRX,003,003,01,,,,,,,,,, ^0D^0ASIRIUS3 TEST MESSAGE^0D^0A*31", NMEA0183_NRX },
  { "$CRNRX,002,001,02,RD15,3,044329,24,12,2011,062,0,A,^0A1 2 3 4 5 6 7 8 9 0 A B*1E", NMEA0183_NRX },
  { "$CRNRX,002,002,02,,,,,,,,,, C D E F G H I J K L M N O P Q R S T U*19", NMEA0183_NRX },
  { "$GNGFA,224229.00,0001.7,0002.9,000.43,000.22,014.4868,000.83,0010.0,SCC*0C", NMEA0183_GFA },
};

static void Maker_Examples(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  for (size_t i = 0; i < sizeof(ManualExamples) / sizeof(ManualExamples[0]); ++i)
  {
    LINE(ManualExamples[i].Frame);
    CHECK(E == ERR_OK && D.SentenceID == ManualExamples[i].ID && D.ParseIsValid, "example %s (error 0x%X)", ManualExamples[i].Frame, (unsigned)E);
  }
  // NAVTEX message of the Samyung SNX-300 manual: first sentence, then a following one
  LINE("$CRNRX,007,001,00,IE69,1,135600,27,06,2001,241,3,A,==========================*09");
  CHECK(D.NRX.TotalSentences == 7 && D.NRX.SentenceNumber == 1 && D.NRX.SequentialID == 0 && IsStr(D.NRX.MessageCode, "IE69") && D.NRX.FrequencyIndex == 1, "NRX: message");
  CHECK(D.NRX.Time.Hour == 13 && D.NRX.Time.Minute == 56 && D.NRX.Date.Day == 27 && D.NRX.Date.Month == 6 && D.NRX.Date.Year == 2001, "NRX: date and time");
  CHECK(D.NRX.CharacterCount == 241u && D.NRX.BadCharacterCount == 3u && D.NRX.Status == 'A' && IsStr(D.NRX.Body, "=========================="), "NRX: counts, status and body '%s'", D.NRX.Body);
  LINE("$CRNRX,007,002,00,,,,,,,,,,========^0D^0AISSUED ON SATURDAY 06 JANUARY 2001.*29");
  CHECK(D.NRX.SentenceNumber == 2 && D.NRX.MessageCode[0] == '\0' && D.NRX.Date.Year == (uint16_t)NMEA0183_NO_VALUE && D.NRX.Status == ' ', "NRX: following sentence");
  CHECK(IsStr(D.NRX.Body, "========^0D^0AISSUED ON SATURDAY 06 JANUARY 2001."), "NRX: whole body '%s'", D.NRX.Body);
  // GFA example of the NavCom Sapphire manual
  LINE("$GNGFA,224229.00,0001.7,0002.9,000.43,000.22,014.4868,000.83,0010.0,SCC*0C");
  CHECK(D.GFA.Time.Hour == 22 && D.GFA.HorizontalProtectionLevel == 170u && D.GFA.VerticalProtectionLevel == 290u && D.GFA.StdDevSemiMajor == 43u && D.GFA.StdDevSemiMinor == 22u, "GFA: levels");
  CHECK(D.GFA.Orientation == 144868u && D.GFA.StdDevAltitude == 83u && D.GFA.SelectedAccuracy == 1000u && IsStr(D.GFA.Integrity, "SCC"), "GFA: orientation, accuracy and integrity");
  // Autronica examples
  LINE("$FRDOR,E,233042,FD,FP,000,010,O,C,Door Open (Ac: TEST FPA Name*4D");
  CHECK(D.DOR.MessageType == 'E' && D.DOR.Time.Hour == 23 && IsStr(D.DOR.System, "FD") && IsStr(D.DOR.Division1, "FP") && D.DOR.Division2 == 0 && D.DOR.DoorNumber == 10, "DOR: door");
  CHECK(D.DOR.Status == 'O' && D.DOR.SwitchSetting == 'C' && IsStr(D.DOR.Text, "Door Open (Ac: TEST FPA Name"), "DOR: status and text '%s'", D.DOR.Text);
  LINE("$FREVE,103002,DZ00002,Fire Alarm On: TEST DZ2 Name*0F");
  CHECK(D.EVE.Time.Minute == 30 && IsStr(D.EVE.TagCode, "DZ00002") && IsStr(D.EVE.Text, "Fire Alarm On: TEST DZ2 Name"), "EVE: '%s' '%s'", D.EVE.TagCode, D.EVE.Text);
  LINE("$FRFIR,F,112600,FD,PT,000,007,X,,Fire Fault : TEST PT7 Name 9;1; TEST Reaso*60");
  CHECK(D.FIR.MessageType == 'F' && IsStr(D.FIR.System, "FD") && IsStr(D.FIR.Division1, "PT") && D.FIR.DetectorNumber == 7 && D.FIR.Condition == 'X' && D.FIR.AckState == ' ', "FIR: fault without acknowledge state");
  LINE("$FRALA,143935,FR,OT,00,901,H,V,Syst Fault   : AutroSafe comm. OK*4F");
  CHECK(IsStr(D.ALA.System, "FR") && IsStr(D.ALA.SubSystem, "OT") && D.ALA.Instance == 0 && D.ALA.AlarmNumber == 901 && D.ALA.Condition == 'H' && D.ALA.AckState == 'V', "ALA: system fault");
}
static TestRegistrar _reg_Maker_Examples("Maker_Examples", Maker_Examples);

//-----------------------------------------------------------------------------
int main(void) { return RunAllTests(); }
