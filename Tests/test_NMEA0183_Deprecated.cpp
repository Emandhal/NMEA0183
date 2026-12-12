// Tests of the other sentences not recommended for new designs (NMEA list of 10/2008, in Docs/): APA, BER, BPI, DRU, GDA, GDF, GDP, HCC, HCD, HVD, HVM, IMA, MHU,
// MMB, MTA, MWH, MWS, Rnn, SGD, SNC, SPS, SSF, STC, STR, SYS, TEC, VCD, VPE, VTA, VTI, VWE, VWT, WDC, WDR, WFM, WNR, YWP, YWS, ZCD, ZEV, ZFI, ZLZ, ZPI, ZTA, ZTE,
// ZTI, ZWP and ZZU. The frames are written from the formats of the document (it has no example) and the expected values computed from them, not by the library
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
#define DECODED(id)     (E == ERR_OK && D.SentenceID == (id) && D.ParseIsValid)

static bool IsStr(const char* a, const char* b) { return strcmp(a, b) == 0; }
static bool IsTime(const NMEA0183_Time& t, unsigned h, unsigned m, unsigned s) { return (t.Hour == h) && (t.Minute == m) && (t.Second == s); }
static bool IsCoord(const NMEA0183_Coordinate& c, unsigned degree, uint32_t minute, char direction) { return (c.Degree == degree) && (c.Minute == minute) && (c.Direction == direction); }

//-----------------------------------------------------------------------------
// Autopilot and waypoints: APA, BER, BPI, WDC, WDR, WFM, WNR
static void Deprecated_Autopilot(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIAPA,A,V,0.105,R,N,A,V,011.25,M,DEST1");
  CHECK(DECODED(NMEA0183_APA), "APA decoded (error 0x%X)", (unsigned)E);
  CHECK((D.APA.Status == 'A') && (D.APA.CycleLockStatus == 'V'), "APA warning flags");
  CHECK((D.APA.MagnitudeXTE == 105u) && (D.APA.DirectionSteer == 'R'), "APA cross-track error");
  CHECK((D.APA.ArrivalStatus == 'A') && (D.APA.PerpendicularStatus == 'V'), "APA arrival status");
  CHECK((D.APA.BearingMagnetic == 1125u) && IsStr(D.APA.WaypointID, "DEST1"), "APA bearing and waypoint");

  DECODE("IIBER,220516,4917.24,N,12309.57,W,213.8,T,218.0,M,4.6,N,POINTB");
  CHECK(DECODED(NMEA0183_BER), "BER decoded (error 0x%X)", (unsigned)E);
  CHECK(IsTime(D.BER.Time, 22, 5, 16), "BER time");
  CHECK(IsCoord(D.BER.WaypointLat, 49, 172400000u, 'N') && IsCoord(D.BER.WaypointLong, 123, 95700000u, 'W'), "BER position");
  CHECK((D.BER.BearingTrue == 21380u) && (D.BER.BearingMagnetic == 21800u) && (D.BER.Distance == 460u), "BER bearings and distance");
  CHECK(IsStr(D.BER.WaypointID, "POINTB") && (D.BER.FAAmode == ' '), "BER waypoint, no mode");

  DECODE("IIBPI,081530,4807.038,S,01131.000,E,10.5,T,12.0,M,100.25,N,POINTP");
  CHECK(DECODED(NMEA0183_BPI), "BPI decoded (error 0x%X)", (unsigned)E);
  CHECK(IsTime(D.BPI.Time, 8, 15, 30) && IsCoord(D.BPI.WaypointLat, 48, 70380000u, 'S') && IsCoord(D.BPI.WaypointLong, 11, 310000000u, 'E'), "BPI time and position");
  CHECK((D.BPI.BearingTrue == 1050u) && (D.BPI.BearingMagnetic == 1200u) && (D.BPI.Distance == 10025u) && IsStr(D.BPI.WaypointID, "POINTP"), "BPI bearings, distance and waypoint");

  DECODE("IIWDC,12.5,N,WPT9");
  CHECK(DECODED(NMEA0183_WDC) && (D.WDC.Distance == 1250u) && IsStr(D.WDC.WaypointID, "WPT9"), "WDC decoded (error 0x%X)", (unsigned)E);
  DECODE("IIWDR,7.25,N,WPT3");
  CHECK(DECODED(NMEA0183_WDR) && (D.WDR.Distance == 725u) && IsStr(D.WDR.WaypointID, "WPT3"), "WDR decoded (error 0x%X)", (unsigned)E);
  DECODE("IIWDC,12.5,K,WPT9");
  CHECK(E == ERR__PARSE_ERROR, "WDC with a wrong unit: ERR__PARSE_ERROR");

  DECODE("IIWFM,A");
  CHECK(DECODED(NMEA0183_WFM) && (D.WFM.Mode == 'A'), "WFM decoded (error 0x%X)", (unsigned)E);

  DECODE("IIWNR,10.5,N,19.45,K,TOWP,FROMWP");
  CHECK(DECODED(NMEA0183_WNR), "WNR decoded (error 0x%X)", (unsigned)E);
  CHECK((D.WNR.DistanceNM == 1050u) && (D.WNR.DistanceKm == 1945u) && IsStr(D.WNR.ToWaypointID, "TOWP") && IsStr(D.WNR.FromWaypointID, "FROMWP"), "WNR fields");
}
static TestRegistrar _reg_Deprecated_Autopilot("Deprecated_Autopilot", Deprecated_Autopilot);

//-----------------------------------------------------------------------------
// Rnn: Routes. The two last characters of the address are the number of the route
static void Deprecated_Routes(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIR07,WPA,WPB,WPC");
  CHECK(DECODED(NMEA0183_RNN), "R07 decoded (error 0x%X)", (unsigned)E);
  CHECK((D.RNN.RouteNumber == 7u) && (D.RNN.WaypointsCount == 3u), "R07: route number and count");
  CHECK(IsStr(D.RNN.Waypoints[0], "WPA") && IsStr(D.RNN.Waypoints[1], "WPB") && IsStr(D.RNN.Waypoints[2], "WPC") && IsStr(D.RNN.Waypoints[3], ""), "R07: waypoints");

  DECODE("IIR99,W1,W2,W3,W4,W5,W6,W7,W8,W9,W10,W11,W12,W13,W14");
  CHECK(DECODED(NMEA0183_RNN) && (D.RNN.RouteNumber == 99u) && (D.RNN.WaypointsCount == 14u) && IsStr(D.RNN.Waypoints[13], "W14"), "R99 with 14 waypoints (error 0x%X)", (unsigned)E);
  DECODE("IIR99,W1,W2,W3,W4,W5,W6,W7,W8,W9,W10,W11,W12,W13,W14,W15");
  CHECK(E == ERR__PARSE_ERROR, "Rnn with 15 waypoints: ERR__PARSE_ERROR");

  DECODE("IIR00,START,,,,,,,,,,,,,END");
  CHECK(DECODED(NMEA0183_RNN) && (D.RNN.RouteNumber == 0u) && (D.RNN.WaypointsCount == 14u), "R00 with empty fields (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.RNN.Waypoints[0], "START") && IsStr(D.RNN.Waypoints[1], "") && IsStr(D.RNN.Waypoints[13], "END"), "R00: waypoints");

  DECODE("IIR1A,WPA");
  CHECK(D.SentenceID == NMEA0183_UNKNOWN, "R1A is not a route");
  DECODE("IIRPM,E,1,2400,10.5,A");
  CHECK(D.SentenceID == NMEA0183_RPM, "RPM is not a route");
}
static TestRegistrar _reg_Deprecated_Routes("Deprecated_Routes", Deprecated_Routes);

//-----------------------------------------------------------------------------
// Heading: HCC, HCD, HVD, HVM
static void Deprecated_Heading(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIHCC,123.4");
  CHECK(DECODED(NMEA0183_HCC) && (D.HCC.Heading == 12340u), "HCC decoded (error 0x%X)", (unsigned)E);
  DECODE("IIHCD,101.5,M,103.0,H,1.5,E");
  CHECK(DECODED(NMEA0183_HCD), "HCD decoded (error 0x%X)", (unsigned)E);
  CHECK((D.HCD.HeadingMagnetic == 10150u) && (D.HCD.HeadingCompass == 10300u) && (D.HCD.Deviation.Value == 150u) && (D.HCD.Deviation.Direction == 'E'), "HCD fields");
  DECODE("IIHVD,3.2,W");
  CHECK(DECODED(NMEA0183_HVD) && (D.HVD.Variation.Value == 320u) && (D.HVD.Variation.Direction == 'W'), "HVD decoded (error 0x%X)", (unsigned)E);
  DECODE("IIHVM,1.25,E");
  CHECK(DECODED(NMEA0183_HVM) && (D.HVM.Variation.Value == 125u) && (D.HVM.Variation.Direction == 'E'), "HVM decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Deprecated_Heading("Deprecated_Heading", Deprecated_Heading);

//-----------------------------------------------------------------------------
// Positions: GDA, GDF, GDP, SGD, SSF
static void Deprecated_Positions(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIGDA,123519,4807.038,N,01131.000,E,WP01");
  CHECK(DECODED(NMEA0183_GDA) && IsTime(D.GDA.Time, 12, 35, 19) && IsCoord(D.GDA.Latitude, 48, 70380000u, 'N') && IsCoord(D.GDA.Longitude, 11, 310000000u, 'E') && IsStr(D.GDA.WaypointID, "WP01"), "GDA decoded (error 0x%X)", (unsigned)E);
  DECODE("IIGDF,010203,4917.24,S,12309.57,W,WP02");
  CHECK(DECODED(NMEA0183_GDF) && IsTime(D.GDF.Time, 1, 2, 3) && IsCoord(D.GDF.Latitude, 49, 172400000u, 'S') && IsStr(D.GDF.WaypointID, "WP02"), "GDF decoded (error 0x%X)", (unsigned)E);
  DECODE("IIGDP,235958,4917.24,N,12309.57,W,WP03");
  CHECK(DECODED(NMEA0183_GDP) && IsTime(D.GDP.Time, 23, 59, 58) && IsCoord(D.GDP.Longitude, 123, 95700000u, 'W') && IsStr(D.GDP.WaypointID, "WP03"), "GDP decoded (error 0x%X)", (unsigned)E);

  DECODE("IISGD,0.0125,N,75.5,f");
  CHECK(DECODED(NMEA0183_SGD) && (D.SGD.AccuracyNM == 125u) && (D.SGD.AccuracyFeet == 7550u), "SGD decoded (error 0x%X)", (unsigned)E);
  DECODE("IISSF,0.0123,N,1.5,W");
  CHECK(DECODED(NMEA0183_SSF) && (D.SSF.LatitudeOffset == 123u) && (D.SSF.LatitudeDirection == 'N') && (D.SSF.LongitudeOffset == 15000u) && (D.SSF.LongitudeDirection == 'W'), "SSF decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Deprecated_Positions("Deprecated_Positions", Deprecated_Positions);

//-----------------------------------------------------------------------------
// Depth and water: DRU, YWP, YWS
static void Deprecated_Water(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIDRU,12.34,A,-5.5,V,-75");
  CHECK(DECODED(NMEA0183_DRU), "DRU decoded (error 0x%X)", (unsigned)E);
  CHECK((D.DRU.Depth == 1234u) && (D.DRU.DepthStatus == 'A') && (D.DRU.TurnRate == -550) && (D.DRU.TurnStatus == 'V') && (D.DRU.ShaftRotation == -7500), "DRU fields");
  DECODE("IIYWP,4921.5,f,1500.15,M");
  CHECK(DECODED(NMEA0183_YWP) && (D.YWP.SpeedFeet == 492150u) && (D.YWP.SpeedMeters == 150015u), "YWP decoded (error 0x%X)", (unsigned)E);
  DECODE("IIYWS,35.1,19.4,-1.5,C,32.8,f,10.0,M");
  CHECK(DECODED(NMEA0183_YWS), "YWS decoded (error 0x%X)", (unsigned)E);
  CHECK((D.YWS.Salinity == 3510u) && (D.YWS.Chlorinity == 1940u) && (D.YWS.Temperature == -150) && (D.YWS.DepthFeet == 3280u) && (D.YWS.DepthMeters == 1000u), "YWS fields");
}
static TestRegistrar _reg_Deprecated_Water("Deprecated_Water", Deprecated_Water);

//-----------------------------------------------------------------------------
// Weather: MHU, MMB, MTA, MWH, MWS, VWE, VWT
static void Deprecated_Weather(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIMHU,65.5,10.25,-3.5,C");
  CHECK(DECODED(NMEA0183_MHU) && (D.MHU.RelativeHumidity == 6550u) && (D.MHU.AbsoluteHumidity == 1025u) && (D.MHU.DewPoint == -350), "MHU decoded (error 0x%X)", (unsigned)E);
  DECODE("IIMMB,29.92,I,1.0132,B");
  CHECK(DECODED(NMEA0183_MMB) && (D.MMB.PressureInches == 299200u) && (D.MMB.PressureBars == 10132u), "MMB decoded (error 0x%X)", (unsigned)E);
  DECODE("IIMTA,-12.5,C");
  CHECK(DECODED(NMEA0183_MTA) && (D.MTA.AirTemperature == -1250), "MTA decoded (error 0x%X)", (unsigned)E);
  DECODE("IIMWH,6.6,f,2.0,M");
  CHECK(DECODED(NMEA0183_MWH) && (D.MWH.HeightFeet == 660u) && (D.MWH.HeightMeters == 200u), "MWH decoded (error 0x%X)", (unsigned)E);
  DECODE("IIMWS,05,03");
  CHECK(DECODED(NMEA0183_MWS) && (D.MWS.WindForce == 5u) && (D.MWS.SeaState == 3u), "MWS decoded (error 0x%X)", (unsigned)E);
  DECODE("IIVWE,87.5");
  CHECK(DECODED(NMEA0183_VWE) && (D.VWE.Efficiency == 8750u), "VWE decoded (error 0x%X)", (unsigned)E);
  DECODE("IIVWT,045.0,L,12.5,N,6.4,M,23.2,K");
  CHECK(DECODED(NMEA0183_VWT), "VWT decoded (error 0x%X)", (unsigned)E);
  CHECK((D.VWT.WindAngle == 4500u) && (D.VWT.Side == 'L') && (D.VWT.SpeedKnots == 1250u) && (D.VWT.SpeedMS == 640u) && (D.VWT.SpeedKmHr == 2320u), "VWT fields");
}
static TestRegistrar _reg_Deprecated_Weather("Deprecated_Weather", Deprecated_Weather);

//-----------------------------------------------------------------------------
// Others: IMA, SNC, SPS, STC, STR, SYS, TEC, VCD, VPE, VTA, VTI
static void Deprecated_Others(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIIMA,SEA BIRD ONE,ABC1234,4807.038,N,01131.000,W,45.5,T,42.0,M,12.5,N");
  CHECK(DECODED(NMEA0183_IMA), "IMA decoded (error 0x%X)", (unsigned)E);
  CHECK(IsStr(D.IMA.VesselName, "SEA BIRD ONE") && IsStr(D.IMA.CallSign, "ABC1234"), "IMA name and call sign");
  CHECK(IsCoord(D.IMA.Latitude, 48, 70380000u, 'N') && IsCoord(D.IMA.Longitude, 11, 310000000u, 'W'), "IMA position");
  CHECK((D.IMA.HeadingTrue == 4550u) && (D.IMA.HeadingMagnetic == 4200u) && (D.IMA.Speed == 1250u), "IMA heading and speed");

  DECODE("IISNC,G");
  CHECK(DECODED(NMEA0183_SNC) && (D.SNC.Basis == 'G'), "SNC decoded (error 0x%X)", (unsigned)E);
  DECODE("IISPS,42");
  CHECK(DECODED(NMEA0183_SPS) && (D.SPS.Strength == 4200), "SPS decoded (error 0x%X)", (unsigned)E);
  DECODE("IISTC,120");
  CHECK(DECODED(NMEA0183_STC) && (D.STC.TimeConstant == 120u), "STC decoded (error 0x%X)", (unsigned)E);
  DECODE("IISTR,V");
  CHECK(DECODED(NMEA0183_STR) && (D.STR.Reference == 'V'), "STR decoded (error 0x%X)", (unsigned)E);
  DECODE("IISYS,L,,T,G,");
  CHECK(DECODED(NMEA0183_SYS), "SYS decoded (error 0x%X)", (unsigned)E);
  CHECK((D.SYS.LoranC == 'L') && (D.SYS.Omega == ' ') && (D.SYS.Transit == 'T') && (D.SYS.GPS == 'G') && (D.SYS.Decca == ' '), "SYS fields");
  DECODE("IITEC,A,V,A");
  CHECK(DECODED(NMEA0183_TEC) && (D.TEC.MaximumAngleStatus == 'A') && (D.TEC.DopplerCountStatus == 'V') && (D.TEC.IterationStatus == 'A'), "TEC decoded (error 0x%X)", (unsigned)E);
  DECODE("IIVCD,32.8,f,10.0,M,1.5,N,0.77,M");
  CHECK(DECODED(NMEA0183_VCD) && (D.VCD.DepthFeet == 3280u) && (D.VCD.DepthMeters == 1000u) && (D.VCD.CurrentKnots == 150u) && (D.VCD.CurrentMS == 77u), "VCD decoded (error 0x%X)", (unsigned)E);
  DECODE("IIVPE,-3.5,N,-1.8,M");
  CHECK(DECODED(NMEA0183_VPE) && (D.VPE.SpeedKnots == -350) && (D.VPE.SpeedMS == -180), "VPE decoded (error 0x%X)", (unsigned)E);
  DECODE("IIVTA,054.7,T,034.4,M,5.5,N,12.3,N");
  CHECK(DECODED(NMEA0183_VTA) && (D.VTA.TrackTrue == 5470u) && (D.VTA.TrackMagnetic == 3440u) && (D.VTA.SpeedKnots == 550u) && (D.VTA.Distance == 1230u), "VTA decoded (error 0x%X)", (unsigned)E);
  DECODE("IIVTI,180.0,T,178.5,M,6.0,N,3.25,N");
  CHECK(DECODED(NMEA0183_VTI) && (D.VTI.TrackTrue == 18000u) && (D.VTI.TrackMagnetic == 17850u) && (D.VTI.SpeedKnots == 600u) && (D.VTI.Distance == 325u), "VTI decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Deprecated_Others("Deprecated_Others", Deprecated_Others);

//-----------------------------------------------------------------------------
// Times: ZCD, ZEV, ZFI, ZPI, ZTA, ZTE, ZTI, ZWP, ZLZ, ZZU
static void Deprecated_Times(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;

  DECODE("IIZCD,000600,-");
  CHECK(DECODED(NMEA0183_ZCD) && (D.ZCD.InitialValue == 600u) && (D.ZCD.Control == '-'), "ZCD decoded (error 0x%X)", (unsigned)E);
  DECODE("IIZEV,123519,000500,+,WPEV");
  CHECK(DECODED(NMEA0183_ZEV) && IsTime(D.ZEV.Time, 12, 35, 19) && IsTime(D.ZEV.InitialValue, 0, 5, 0) && (D.ZEV.Control == '+') && IsStr(D.ZEV.WaypointID, "WPEV"), "ZEV decoded (error 0x%X)", (unsigned)E);

  DECODE("IIZFI,123519,011522,WPFI");
  CHECK(DECODED(NMEA0183_ZFI) && IsTime(D.ZFI.Time, 12, 35, 19) && IsTime(D.ZFI.Duration, 1, 15, 22) && IsStr(D.ZFI.WaypointID, "WPFI"), "ZFI decoded (error 0x%X)", (unsigned)E);
  DECODE("IIZPI,010000,020304,WPPI");
  CHECK(DECODED(NMEA0183_ZPI) && IsTime(D.ZPI.Duration, 2, 3, 4) && IsStr(D.ZPI.WaypointID, "WPPI"), "ZPI decoded (error 0x%X)", (unsigned)E);
  DECODE("IIZTA,010000,050607,WPTA");
  CHECK(DECODED(NMEA0183_ZTA) && IsTime(D.ZTA.Duration, 5, 6, 7) && IsStr(D.ZTA.WaypointID, "WPTA"), "ZTA decoded (error 0x%X)", (unsigned)E);
  DECODE("IIZTE,010000,080910,WPTE");
  CHECK(DECODED(NMEA0183_ZTE) && IsTime(D.ZTE.Duration, 8, 9, 10) && IsStr(D.ZTE.WaypointID, "WPTE"), "ZTE decoded (error 0x%X)", (unsigned)E);
  DECODE("IIZTI,010000,111213,WPTI");
  CHECK(DECODED(NMEA0183_ZTI) && IsTime(D.ZTI.Duration, 11, 12, 13) && IsStr(D.ZTI.WaypointID, "WPTI"), "ZTI decoded (error 0x%X)", (unsigned)E);
  DECODE("IIZWP,010000,141516,WPWP");
  CHECK(DECODED(NMEA0183_ZWP) && IsTime(D.ZWP.Duration, 14, 15, 16) && IsStr(D.ZWP.WaypointID, "WPWP"), "ZWP decoded (error 0x%X)", (unsigned)E);

  DECODE("IIZLZ,123519,113519,-01");
  CHECK(DECODED(NMEA0183_ZLZ) && IsTime(D.ZLZ.Time, 12, 35, 19) && IsTime(D.ZLZ.LocalTime, 11, 35, 19) && (D.ZLZ.ZoneDescription == -1), "ZLZ decoded (error 0x%X)", (unsigned)E);
  DECODE("IIZLZ,123519,113519,");
  CHECK(DECODED(NMEA0183_ZLZ) && (D.ZLZ.ZoneDescription == (int8_t)NMEA0183_NO_VALUE_S8), "ZLZ without zone (error 0x%X)", (unsigned)E);
  DECODE("IIZZU,235959");
  CHECK(DECODED(NMEA0183_ZZU) && IsTime(D.ZZU.Time, 23, 59, 59), "ZZU decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Deprecated_Times("Deprecated_Times", Deprecated_Times);

//-----------------------------------------------------------------------------
// All the sentences: empty fields, a field too many, a frame cut at any position, and the encapsulation delimiter
struct DeprecatedFrame { eNMEA0183_SentencesID ID; const char* Body; };
static const DeprecatedFrame DeprecatedFrames[] = {
  { NMEA0183_APA, "IIAPA,A,V,0.105,R,N,A,V,011.25,M,DEST1" },
  { NMEA0183_BER, "IIBER,220516,4917.24,N,12309.57,W,213.8,T,218.0,M,4.6,N,POINTB" },
  { NMEA0183_BPI, "IIBPI,081530,4807.038,S,01131.000,E,10.5,T,12.0,M,100.25,N,POINTP" },
  { NMEA0183_DRU, "IIDRU,12.34,A,-5.5,V,-75" },
  { NMEA0183_GDA, "IIGDA,123519,4807.038,N,01131.000,E,WP01" },
  { NMEA0183_GDF, "IIGDF,010203,4917.24,S,12309.57,W,WP02" },
  { NMEA0183_GDP, "IIGDP,235958,4917.24,N,12309.57,W,WP03" },
  { NMEA0183_HCC, "IIHCC,123.4" },
  { NMEA0183_HCD, "IIHCD,101.5,M,103.0,H,1.5,E" },
  { NMEA0183_HVD, "IIHVD,3.2,W" },
  { NMEA0183_HVM, "IIHVM,1.25,E" },
  { NMEA0183_IMA, "IIIMA,SEA BIRD ONE,ABC1234,4807.038,N,01131.000,W,45.5,T,42.0,M,12.5,N" },
  { NMEA0183_MHU, "IIMHU,65.5,10.25,-3.5,C" },
  { NMEA0183_MMB, "IIMMB,29.92,I,1.0132,B" },
  { NMEA0183_MTA, "IIMTA,-12.5,C" },
  { NMEA0183_MWH, "IIMWH,6.6,f,2.0,M" },
  { NMEA0183_MWS, "IIMWS,05,03" },
  { NMEA0183_SGD, "IISGD,0.0125,N,75.5,f" },
  { NMEA0183_SNC, "IISNC,G" },
  { NMEA0183_SPS, "IISPS,42" },
  { NMEA0183_SSF, "IISSF,0.0123,N,1.5,W" },
  { NMEA0183_STC, "IISTC,120" },
  { NMEA0183_STR, "IISTR,V" },
  { NMEA0183_SYS, "IISYS,L,O,T,G,D" },
  { NMEA0183_TEC, "IITEC,A,V,A" },
  { NMEA0183_VCD, "IIVCD,32.8,f,10.0,M,1.5,N,0.77,M" },
  { NMEA0183_VPE, "IIVPE,-3.5,N,-1.8,M" },
  { NMEA0183_VTA, "IIVTA,054.7,T,034.4,M,5.5,N,12.3,N" },
  { NMEA0183_VTI, "IIVTI,180.0,T,178.5,M,6.0,N,3.25,N" },
  { NMEA0183_VWE, "IIVWE,87.5" },
  { NMEA0183_VWT, "IIVWT,045.0,L,12.5,N,6.4,M,23.2,K" },
  { NMEA0183_WDC, "IIWDC,12.5,N,WPT9" },
  { NMEA0183_WDR, "IIWDR,7.25,N,WPT3" },
  { NMEA0183_WFM, "IIWFM,A" },
  { NMEA0183_WNR, "IIWNR,10.5,N,19.45,K,TOWP,FROMWP" },
  { NMEA0183_YWP, "IIYWP,4921.5,f,1500.15,M" },
  { NMEA0183_YWS, "IIYWS,35.1,19.4,-1.5,C,32.8,f,10.0,M" },
  { NMEA0183_ZCD, "IIZCD,000600,-" },
  { NMEA0183_ZEV, "IIZEV,123519,000500,+,WPEV" },
  { NMEA0183_ZFI, "IIZFI,123519,011522,WPFI" },
  { NMEA0183_ZLZ, "IIZLZ,123519,113519,-01" },
  { NMEA0183_ZPI, "IIZPI,010000,020304,WPPI" },
  { NMEA0183_ZTA, "IIZTA,010000,050607,WPTA" },
  { NMEA0183_ZTE, "IIZTE,010000,080910,WPTE" },
  { NMEA0183_ZTI, "IIZTI,010000,111213,WPTI" },
  { NMEA0183_ZWP, "IIZWP,010000,141516,WPWP" },
  { NMEA0183_ZZU, "IIZZU,235959" },
};

static void Deprecated_AllSentences(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  const size_t Count = sizeof(DeprecatedFrames) / sizeof(DeprecatedFrames[0]);
  CHECK(Count == 47u, "47 sentences (and Rnn tested apart)");
  for (size_t z = 0; z < Count; ++z)
  {
    const char* Full = DeprecatedFrames[z].Body;
    const eNMEA0183_SentencesID ID = DeprecatedFrames[z].ID;
    char Body[200];

    DECODE(Full);
    CHECK(DECODED(ID), "%.5s decoded (error 0x%X)", Full, (unsigned)E);

    size_t Length = 5;                                                    // Same sentence with all the fields empty
    memcpy(Body, Full, Length);
    for (const char* p = Full; *p != '\0'; ++p) if (*p == ',') Body[Length++] = ',';
    Body[Length] = '\0';
    DECODE(Body);
    CHECK(E == ERR_OK, "%.5s with empty fields is decoded (error 0x%X)", Full, (unsigned)E);

    const bool HasOptionalMode = (ID == NMEA0183_BER) || (ID == NMEA0183_BPI); // BER and BPI share the structure of BWC: an FAA mode field is accepted
    snprintf(Body, sizeof(Body), "%s%s,9", Full, (HasOptionalMode ? ",A" : "")); // A field too many
    DECODE(Body);
    CHECK(E == ERR__PARSE_ERROR, "%.5s with a field too many: ERR__PARSE_ERROR", Full);

    bool Ok = true;                                                       // Frame cut at any position: no crash, and the result of the parse is the error returned
    for (size_t Len = 0; Len < strlen(Full); ++Len)
    {
      memcpy(Body, Full, Len); Body[Len] = '\0';
      DECODE(Body);
      if (D.ParseIsValid != (E == ERR_OK)) Ok = false;
    }
    CHECK(Ok, "%.5s: frame cut at any position", Full);

    memset(&D, 0xAA, sizeof(D));                                          // These sentences are not encapsulation sentences
    E = NMEA0183_ProcessLine(MakeFrame(Full, '!'), &D);
    CHECK(D.SentenceID == NMEA0183_UNKNOWN, "%.5s with '!': unknown", Full);
  }
}
static TestRegistrar _reg_Deprecated_AllSentences("Deprecated_AllSentences", Deprecated_AllSentences);

int main(void) { return RunAllTests(); }
