// Tests of the sentences added in the version 1.2.0 of the NMEA0183 library (formats of NMEA 0183 v3.01 and 4.x, see Docs/): ACK, ALR, BWC, BWR, DTM, GBS, GNS, GRS, GST, HSC, MDA, MWD, RMB, ROT, RPM, RSA, THS, VBW, VDM, VDO, VDR, VLW, VPW, VWR, WPL, XDR, XTE, XTR, ZFO, ZTG
// and of the corrections made with them: no value of the signed values, conversions of the coordinates, 4 digits year of the GPS class, '!' sentences.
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
// Build the frame "<start><body>*<crc>" (the checksum is the XOR of the characters between the start character and '*')
static const char* MakeFrameStart(char start, const char* body, bool crlf)
{
  static char Frames[8][256];
  static unsigned Index = 0;
  char* Out = Frames[Index++ & 7u];
  uint8_t Crc = 0;
  for (const char* p = body; *p != '\0'; ++p) Crc ^= (uint8_t)*p;
  snprintf(Out, 256, "%c%s*%02X%s", start, body, Crc, crlf ? "\r\n" : "");
  return Out;
}
static const char* MakeFrame(const char* body, bool crlf = false) { return MakeFrameStart('$', body, crlf); }
static const char* MakeAisFrame(const char* body, bool crlf = false) { return MakeFrameStart('!', body, crlf); }

// Decode a frame in the data D (set to 0xAA before to find the fields that are not set) and keep the error in E
#define DECODE(body)  do { memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine(MakeFrame(body), &D); } while (0)

static bool IsStr(const char* a, const char* b) { return strcmp(a, b) == 0; }
static bool Coord(const NMEA0183_Coordinate& c, char dir, uint8_t deg, uint32_t minute) { return (c.Direction == dir) && (c.Degree == deg) && (c.Minute == minute); }

//-----------------------------------------------------------------------------
// Alarms: ACK, ALR
static void Alarms(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("GPACK,123");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ACK && D.ParseIsValid && D.ACK.AlarmNumber == 123, "ACK 123 (error 0x%X)", (unsigned)E);
  DECODE("GPACK,");
  CHECK(E == ERR_OK && D.ACK.AlarmNumber == (uint16_t)NMEA0183_NO_VALUE, "ACK without number: no value");
  DECODE("GPACK,12,3");
  CHECK(E == ERR__PARSE_ERROR, "ACK with a field too many: ERR__PARSE_ERROR");

  DECODE("GPALR,123045.00,015,V,A,Engine failure");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ALR, "ALR (error 0x%X)", (unsigned)E);
  CHECK(D.ALR.Time.Hour == 12 && D.ALR.Time.Minute == 30 && D.ALR.Time.Second == 45 && D.ALR.AlarmNumber == 15 && D.ALR.Condition == 'V' && D.ALR.AckState == 'A', "ALR: time, number, condition and acknowledge state");
  CHECK(IsStr(D.ALR.Text, "Engine failure"), "ALR: text '%s'", D.ALR.Text);
  DECODE("GPALR,123045.00,015,V,A,");
  CHECK(E == ERR_OK && IsStr(D.ALR.Text, ""), "ALR with an empty text");
  DECODE("GPALR,123045.00,015,V,A,0123456789012345678901234567890123456789012345678901234567890123456789");
  CHECK(E == ERR_OK && strlen(D.ALR.Text) == NMEA0183_ALR_TEXT_MAX_SIZE - 1, "ALR with a text too long: truncated (%u)", (unsigned)strlen(D.ALR.Text));
}
static TestRegistrar _reg_Alarms("Alarms", Alarms);

//-----------------------------------------------------------------------------
// Navigation: BWC, BWR, RMB, WPL, XTE, XTR, ZFO, ZTG, HSC
static void Navigation(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("GPBWC,225444,4917.24,N,12309.57,W,051.9,T,031.6,M,001.3,N,004");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_BWC, "BWC (error 0x%X)", (unsigned)E);
  CHECK(D.BWC.Time.Hour == 22 && D.BWC.Time.Minute == 54 && D.BWC.Time.Second == 44, "BWC: time");
  CHECK(Coord(D.BWC.WaypointLat, 'N', 49, 172400000u) && Coord(D.BWC.WaypointLong, 'W', 123, 95700000u), "BWC: waypoint position");
  CHECK(D.BWC.BearingTrue == 5190 && D.BWC.BearingMagnetic == 3160 && D.BWC.Distance == 130 && IsStr(D.BWC.WaypointID, "004") && D.BWC.FAAmode == ' ', "BWC: bearings, distance, waypoint and no FAA mode");
  DECODE("GPBWR,225444,4917.24,N,12309.57,W,051.9,T,031.6,M,001.3,N,004,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_BWR && D.BWR.FAAmode == 'A' && D.BWR.Distance == 130, "BWR with FAA mode (error 0x%X)", (unsigned)E);
  DECODE("GPBWC,225444,4917.24,N,12309.57,W,051.9,X,031.6,M,001.3,N,004");
  CHECK(E == ERR__PARSE_ERROR, "BWC with the unit 'X': ERR__PARSE_ERROR");
  DECODE("GPBWC,,,,,,,,,,,,");
  CHECK(E == ERR_OK && D.BWC.BearingTrue == (uint16_t)NMEA0183_NO_VALUE && D.BWC.Distance == (uint32_t)NMEA0183_NO_VALUE && IsStr(D.BWC.WaypointID, ""), "BWC with empty fields: no value (error 0x%X)", (unsigned)E);

  DECODE("GPRMB,A,0.66,L,003,004,4917.24,N,12309.57,W,001.3,052.5,000.5,V");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RMB, "RMB (error 0x%X)", (unsigned)E);
  CHECK(D.RMB.Status == 'A' && D.RMB.CrossTrackError == 66 && D.RMB.DirectionToSteer == 'L' && IsStr(D.RMB.OriginWaypointID, "003") && IsStr(D.RMB.DestWaypointID, "004"), "RMB: status, cross track error, origin and destination");
  CHECK(Coord(D.RMB.DestLatitude, 'N', 49, 172400000u) && Coord(D.RMB.DestLongitude, 'W', 123, 95700000u), "RMB: destination position");
  CHECK(D.RMB.Range == 130 && D.RMB.BearingTrue == 5250 && D.RMB.ClosingVelocity == 50 && D.RMB.ArrivalStatus == 'V' && D.RMB.FAAmode == ' ', "RMB: range, bearing, closing velocity, arrival and no FAA mode");
  DECODE("GPRMB,A,0.66,R,003,004,4917.24,S,12309.57,E,001.3,052.5,-0.5,A,D");
  CHECK(E == ERR_OK && D.RMB.ClosingVelocity == -50 && D.RMB.FAAmode == 'D' && D.RMB.DirectionToSteer == 'R' && D.RMB.DestLatitude.Direction == 'S', "RMB with a negative closing velocity and the FAA mode (error 0x%X)", (unsigned)E);
  DECODE("GPRMB,V,,,,,,,,,,,,V");
  CHECK(E == ERR_OK && D.RMB.Status == 'V' && D.RMB.CrossTrackError == (uint32_t)NMEA0183_NO_VALUE && D.RMB.ClosingVelocity == NMEA0183_NO_VALUE_S32 && D.RMB.DirectionToSteer == ' ' && D.RMB.DestLatitude.Minute == NMEA0183_NO_VALUE, "RMB without navigation: no value (error 0x%X)", (unsigned)E);

  DECODE("GPWPL,4917.16,N,12310.64,W,003");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_WPL && Coord(D.WPL.Latitude, 'N', 49, 171600000u) && Coord(D.WPL.Longitude, 'W', 123, 106400000u) && IsStr(D.WPL.WaypointID, "003"), "WPL (error 0x%X)", (unsigned)E);
  DECODE("GPWPL,4917.16,N");
  CHECK(E == ERR__PARSE_ERROR, "WPL without longitude: ERR__PARSE_ERROR");
  DECODE("GPWPL,4917.16,N,12310.64,W,0123456789012345678901234567890123456789");
  CHECK(E == ERR_OK && strlen(D.WPL.WaypointID) == NMEA0183_WAYPOINT_ID_MAX_SIZE - 1, "WPL with a waypoint ID too long: truncated");

  DECODE("GPXTE,A,A,0.67,L,N");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_XTE && D.XTE.Status1 == 'A' && D.XTE.Status2 == 'A' && D.XTE.Magnitude == 67 && D.XTE.DirectionToSteer == 'L' && D.XTE.FAAmode == ' ', "XTE (error 0x%X)", (unsigned)E);
  DECODE("GPXTE,V,V,,R,N,N");
  CHECK(E == ERR_OK && D.XTE.Status1 == 'V' && D.XTE.Magnitude == (uint32_t)NMEA0183_NO_VALUE && D.XTE.FAAmode == 'N', "XTE with FAA mode and no magnitude (error 0x%X)", (unsigned)E);
  DECODE("GPXTR,0.67,L,N");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_XTR && D.XTR.Magnitude == 67 && D.XTR.DirectionToSteer == 'L', "XTR (error 0x%X)", (unsigned)E);
  DECODE("GPXTR,0.67,L,K");
  CHECK(E == ERR__PARSE_ERROR, "XTR with the unit 'K': ERR__PARSE_ERROR");

  DECODE("GPZTG,094530.00,012000.00,DEST");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ZTG && D.ZTG.Time.Hour == 9 && D.ZTG.Time.Minute == 45 && D.ZTG.Time.Second == 30 && D.ZTG.Duration.Hour == 1 && D.ZTG.Duration.Minute == 20 && D.ZTG.Duration.Second == 0 && IsStr(D.ZTG.WaypointID, "DEST"), "ZTG (error 0x%X)", (unsigned)E);
  DECODE("GPZFO,094530.00,000130.50,ORIG");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ZFO && D.ZFO.Duration.Minute == 1 && D.ZFO.Duration.Second == 30 && D.ZFO.Duration.MilliS == 500 && IsStr(D.ZFO.WaypointID, "ORIG"), "ZFO (error 0x%X)", (unsigned)E);

  DECODE("FTHSC,172.5,T,170.1,M");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_HSC && D.HSC.HeadingTrue == 17250 && D.HSC.HeadingMagnetic == 17010, "HSC (error 0x%X)", (unsigned)E);
  DECODE("FTHSC,172.5,,170.1,");
  CHECK(E == ERR_OK && D.HSC.HeadingTrue == 17250, "HSC with empty units is decoded (error 0x%X)", (unsigned)E);
}
static TestRegistrar _reg_Navigation("Navigation", Navigation);

//-----------------------------------------------------------------------------
// GNSS: DTM, GBS, GNS, GRS, GST, THS
static void Gnss(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("GPDTM,W84,,0.0,N,0.0,E,0.0,W84");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DTM && IsStr(D.DTM.LocalDatum, "W84") && D.DTM.LocalDatumSubdivision == ' ' && IsStr(D.DTM.ReferenceDatum, "W84"), "DTM W84 (error 0x%X)", (unsigned)E);
  CHECK(D.DTM.LatitudeOffset == 0 && D.DTM.LatitudeDirection == 'N' && D.DTM.LongitudeOffset == 0 && D.DTM.LongitudeDirection == 'E' && D.DTM.AltitudeOffset == 0, "DTM: no offset");
  DECODE("GPDTM,999,X,0.0012,S,1.5,W,-12.3,W84");
  CHECK(E == ERR_OK && IsStr(D.DTM.LocalDatum, "999") && D.DTM.LocalDatumSubdivision == 'X' && D.DTM.LatitudeOffset == 12000u && D.DTM.LatitudeDirection == 'S' && D.DTM.LongitudeOffset == 15000000u && D.DTM.LongitudeDirection == 'W' && D.DTM.AltitudeOffset == -1230, "DTM with offsets (error 0x%X)", (unsigned)E);

  DECODE("GPGBS,235458.00,1.4,1.3,3.1,03,,-21.4,3.8");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GBS && D.GBS.Time.Hour == 23 && D.GBS.Time.Minute == 54 && D.GBS.Time.Second == 58, "GBS (error 0x%X)", (unsigned)E);
  CHECK(D.GBS.ErrorLatitude == 1400 && D.GBS.ErrorLongitude == 1300 && D.GBS.ErrorAltitude == 3100 && D.GBS.FailedSatelliteID == 3 && D.GBS.MissedProbability == (uint32_t)NMEA0183_NO_VALUE && D.GBS.EstimatedBias == -21400 && D.GBS.BiasStdDev == 3800, "GBS: errors, failed satellite, bias");
  CHECK(D.GBS.SystemID == 0xFF && D.GBS.SignalID == 0xFF, "GBS without system ID and signal ID: 0xFF");
  DECODE("GNGBS,235458.00,1.4,1.3,3.1,03,0.5,-21.4,3.8,1,A");
  CHECK(E == ERR_OK && D.GBS.SystemID == 1 && D.GBS.SignalID == 10 && D.GBS.MissedProbability == 500, "GBS with system ID and signal ID (error 0x%X)", (unsigned)E);

  DECODE("GNGNS,103600.01,5114.51176,N,00012.29380,W,ANNN,07,1.18,111.5,45.6,,,V");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GNS && D.TalkerID == NMEA0183_GN, "GNS (error 0x%X)", (unsigned)E);
  CHECK(D.GNS.Time.Hour == 10 && D.GNS.Time.Minute == 36 && D.GNS.Time.Second == 0 && D.GNS.Time.MilliS == 10, "GNS: time 10:36:00.010");
  CHECK(Coord(D.GNS.Latitude, 'N', 51, 145117600u) && Coord(D.GNS.Longitude, 'W', 0, 122938000u), "GNS: position");
  CHECK(IsStr(D.GNS.ModeIndicator, "ANNN") && D.GNS.SatellitesUsed == 7 && D.GNS.HDOP == 118 && D.GNS.Altitude == 11150 && D.GNS.GeoidSeparation == 4560, "GNS: mode, satellites, HDOP, altitude and geoid");
  CHECK(D.GNS.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE && D.GNS.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE && D.GNS.NavigationStatus == 'V', "GNS: no differential data and navigation status 'V'");
  DECODE("GPGNS,122310.2,3722.425671,N,12258.814863,W,DAD,14,0.9,1005.543,6.5,5.2,23");
  CHECK(E == ERR_OK && IsStr(D.GNS.ModeIndicator, "DAD") && D.GNS.Time.MilliS == 200 && D.GNS.Altitude == 100554 && D.GNS.AgeOfDiffCorr == 520 && D.GNS.DiffRefStationID == 23 && D.GNS.NavigationStatus == ' ', "GNS of NMEA 2.3 (error 0x%X)", (unsigned)E);
  DECODE("GNGNS,,,,,,NN,00,99.99,,,,,");
  CHECK(E == ERR_OK && D.GNS.Latitude.Minute == NMEA0183_NO_VALUE && D.GNS.Altitude == NMEA0183_NO_VALUE_S32 && D.GNS.GeoidSeparation == NMEA0183_NO_VALUE_S32 && D.GNS.HDOP == 9999, "GNS with no fix (error 0x%X)", (unsigned)E);
  DECODE("GNGNS,103600.01,5114.51176,N,00012.29380,W,ANNNANNNANNN,07,1.18,111.5,45.6,,,V");
  CHECK(E == ERR_OK && strlen(D.GNS.ModeIndicator) == NMEA0183_GNS_MODE_MAX_SIZE - 1, "GNS with too many mode indicators: truncated");

  DECODE("GNGRS,024603.00,1,-1.8,-2.7,0.3,,,,,,,,,");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GRS && D.GRS.Mode == 1 && D.GRS.Time.Minute == 46, "GRS (error 0x%X)", (unsigned)E);
  CHECK(D.GRS.Residual[0] == -180 && D.GRS.Residual[1] == -270 && D.GRS.Residual[2] == 30 && D.GRS.Residual[3] == NMEA0183_NO_VALUE_S32 && D.GRS.Residual[11] == NMEA0183_NO_VALUE_S32, "GRS: residuals");
  CHECK(D.GRS.SystemID == 0xFF && D.GRS.SignalID == 0xFF, "GRS without system ID and signal ID: 0xFF");
  DECODE("GNGRS,024603.00,0,-1.8,-2.7,0.3,,,,,,,,,,2,1");
  CHECK(E == ERR_OK && D.GRS.Mode == 0 && D.GRS.SystemID == 2 && D.GRS.SignalID == 1, "GRS with system ID and signal ID (error 0x%X)", (unsigned)E);
  DECODE("GNGRS,024603.00,1,-1.8,-2.7");
  CHECK(E == ERR__PARSE_ERROR, "GRS with only 2 residuals: ERR__PARSE_ERROR");

  DECODE("GPGST,172814.0,0.006,0.023,0.020,273.6,0.023,0.020,0.031");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GST && D.GST.Time.Hour == 17 && D.GST.Time.MilliS == 0, "GST (error 0x%X)", (unsigned)E);
  CHECK(D.GST.TotalRMS == 6 && D.GST.StdDevSemiMajor == 23 && D.GST.StdDevSemiMinor == 20 && D.GST.OrientationSemiMajor == 27360 && D.GST.StdDevLatitude == 23 && D.GST.StdDevLongitude == 20 && D.GST.StdDevAltitude == 31, "GST: deviations");

  DECODE("HETHS,77.52,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_THS && D.THS.HeadingTrue == 7752 && D.THS.Mode == 'A', "THS (error 0x%X)", (unsigned)E);
  DECODE("HETHS,,V");
  CHECK(E == ERR_OK && D.THS.HeadingTrue == (uint16_t)NMEA0183_NO_VALUE && D.THS.Mode == 'V', "THS without heading: no value");
}
static TestRegistrar _reg_Gnss("Gnss", Gnss);

//-----------------------------------------------------------------------------
// Instruments: MDA, MWD, VWR, VPW, VBW, VDR, VLW, ROT, RPM, RSA, XDR
static void Instruments(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("WIMDA,29.7544,I,1.0076,B,25.6,C,26.5,C,,,17.2,C,270.5,T,270.5,M,10.3,N,5.3,M");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_MDA, "MDA (error 0x%X)", (unsigned)E);
  CHECK(D.MDA.PressureInches == 297544 && D.MDA.PressureBars == 10076 && D.MDA.AirTemperature == 2560 && D.MDA.WaterTemperature == 2650 && D.MDA.DewPoint == 1720, "MDA: pressures and temperatures");
  CHECK(D.MDA.RelativeHumidity == (uint32_t)NMEA0183_NO_VALUE && D.MDA.AbsoluteHumidity == (uint32_t)NMEA0183_NO_VALUE, "MDA: no humidity");
  CHECK(D.MDA.WindDirectionTrue == 27050 && D.MDA.WindDirectionMagnetic == 27050 && D.MDA.WindSpeedKnots == 1030 && D.MDA.WindSpeedMS == 530, "MDA: wind");
  DECODE("WIMDA,29.7544,I,1.0076,B,-5.6,C,,C,45.5,,-7.2,C,,T,,M,,N,,M");
  CHECK(E == ERR_OK && D.MDA.AirTemperature == -560 && D.MDA.WaterTemperature == NMEA0183_NO_VALUE_S32 && D.MDA.DewPoint == -720 && D.MDA.RelativeHumidity == 4550 && D.MDA.WindSpeedMS == (uint32_t)NMEA0183_NO_VALUE, "MDA with negative temperatures and empty fields (error 0x%X)", (unsigned)E);
  DECODE("WIMDA,29.7544,I,1.0076,B,25.6,C");
  CHECK(E == ERR__PARSE_ERROR, "MDA cut after the air temperature: ERR__PARSE_ERROR");
  DECODE("WIMDA,29.7544,I,1.0076,B,25.6,C,26.5,C,60.25,12.5,17.2,C,270.5,T,270.5,M,10.3,N,5.3,M");
  CHECK(E == ERR_OK && D.MDA.RelativeHumidity == 6025 && D.MDA.AbsoluteHumidity == 1250, "MDA with the relative and absolute humidity (error 0x%X)", (unsigned)E);

  DECODE("WIMWD,046.,T,046.,M,10.1,N,5.2,M");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_MWD && D.MWD.DirectionTrue == 4600 && D.MWD.DirectionMagnetic == 4600 && D.MWD.SpeedKnots == 1010 && D.MWD.SpeedMS == 520, "MWD (error 0x%X)", (unsigned)E);
  DECODE("IIVWR,75,R,1.0,N,0.51,M,1.85,K");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VWR && D.VWR.WindAngle == 7500 && D.VWR.Side == 'R' && D.VWR.SpeedKnots == 100 && D.VWR.SpeedMS == 51 && D.VWR.SpeedKmHr == 185, "VWR (error 0x%X)", (unsigned)E);
  DECODE("IIVPW,4.5,N,-2.3,M");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VPW && D.VPW.SpeedKnots == 450 && D.VPW.SpeedMS == -230, "VPW (error 0x%X)", (unsigned)E);

  DECODE("VDVBW,1.2,-0.4,A,1.5,0.1,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VBW && D.VBW.WaterSpeedLongitudinal == 120 && D.VBW.WaterSpeedTransverse == -40 && D.VBW.WaterSpeedStatus == 'A' && D.VBW.GroundSpeedLongitudinal == 150 && D.VBW.GroundSpeedTransverse == 10 && D.VBW.GroundSpeedStatus == 'A', "VBW (error 0x%X)", (unsigned)E);
  CHECK(D.VBW.SternWaterSpeed == NMEA0183_NO_VALUE_S32 && D.VBW.SternWaterSpeedStatus == ' ' && D.VBW.SternGroundSpeed == NMEA0183_NO_VALUE_S32 && D.VBW.SternGroundSpeedStatus == ' ', "VBW without the stern speeds");
  DECODE("VDVBW,1.2,-0.4,A,1.5,0.1,V,0.3,A,-0.2,V");
  CHECK(E == ERR_OK && D.VBW.GroundSpeedStatus == 'V' && D.VBW.SternWaterSpeed == 30 && D.VBW.SternWaterSpeedStatus == 'A' && D.VBW.SternGroundSpeed == -20 && D.VBW.SternGroundSpeedStatus == 'V', "VBW with the stern speeds (error 0x%X)", (unsigned)E);

  DECODE("IIVDR,10.1,T,12.3,M,1.2,N");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VDR && D.VDR.SetTrue == 1010 && D.VDR.SetMagnetic == 1230 && D.VDR.DriftKnots == 120, "VDR (error 0x%X)", (unsigned)E);
  DECODE("IIVLW,10521.3,N,0.8,N");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VLW && D.VLW.TotalWaterDistance == 1052130 && D.VLW.TripWaterDistance == 80 && D.VLW.TotalGroundDistance == (uint32_t)NMEA0183_NO_VALUE && D.VLW.TripGroundDistance == (uint32_t)NMEA0183_NO_VALUE, "VLW without the ground distances (error 0x%X)", (unsigned)E);
  DECODE("IIVLW,10521.3,N,0.8,N,20000.5,N,1.5,N");
  CHECK(E == ERR_OK && D.VLW.TotalGroundDistance == 2000050 && D.VLW.TripGroundDistance == 150, "VLW with the ground distances (error 0x%X)", (unsigned)E);
  DECODE("IIVLW,10521.3,N,0.8,N,20000.5,N");
  CHECK(E == ERR__PARSE_ERROR, "VLW with only one ground distance: ERR__PARSE_ERROR");

  DECODE("HEROT,35.6,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_ROT && D.ROT.RateOfTurn == 3560 && D.ROT.Status == 'A', "ROT (error 0x%X)", (unsigned)E);
  DECODE("HEROT,-0.01,A");
  CHECK(E == ERR_OK && D.ROT.RateOfTurn == -1, "ROT of -0.01 degree per minute is not 'no value' (%d)", (int)D.ROT.RateOfTurn);
  DECODE("HEROT,,V");
  CHECK(E == ERR_OK && D.ROT.RateOfTurn == NMEA0183_NO_VALUE_S32 && D.ROT.Status == 'V', "ROT without value");
  DECODE("IIRPM,E,1,2418.2,10.5,A");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RPM && D.RPM.Source == 'E' && D.RPM.SourceNumber == 1 && D.RPM.Speed == 241820 && D.RPM.Pitch == 1050 && D.RPM.Status == 'A', "RPM (error 0x%X)", (unsigned)E);
  DECODE("IIRPM,S,,-120.0,-5.0,V");
  CHECK(E == ERR_OK && D.RPM.SourceNumber == 0xFF && D.RPM.Speed == -12000 && D.RPM.Pitch == -500 && D.RPM.Status == 'V', "RPM astern (error 0x%X)", (unsigned)E);
  DECODE("IIRSA,10.5,A,,V");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RSA && D.RSA.StarboardRudder == 1050 && D.RSA.StarboardStatus == 'A' && D.RSA.PortRudder == NMEA0183_NO_VALUE_S32 && D.RSA.PortStatus == 'V', "RSA (error 0x%X)", (unsigned)E);
  DECODE("IIRSA,-5.0,A");
  CHECK(E == ERR_OK && D.RSA.StarboardRudder == -500 && D.RSA.PortRudder == NMEA0183_NO_VALUE_S32 && D.RSA.PortStatus == ' ', "RSA of a single rudder (error 0x%X)", (unsigned)E);
  DECODE("IIRSA,-5.0,A,4.5,A");
  CHECK(E == ERR_OK && D.RSA.PortRudder == 450 && D.RSA.PortStatus == 'A', "RSA of twin rudders (error 0x%X)", (unsigned)E);

  DECODE("IIXDR,C,25.1,C,AIRTEMP,P,1013.5,B,BARO,A,-3.5,D,PTCH");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_XDR && D.XDR.Count == 3, "XDR with 3 measurements (error 0x%X, count %u)", (unsigned)E, (unsigned)D.XDR.Count);
  CHECK(D.XDR.Measurement[0].Type == 'C' && D.XDR.Measurement[0].Value == 25100 && D.XDR.Measurement[0].Unit == 'C' && IsStr(D.XDR.Measurement[0].Name, "AIRTEMP"), "XDR: temperature");
  CHECK(D.XDR.Measurement[1].Type == 'P' && D.XDR.Measurement[1].Value == 1013500 && D.XDR.Measurement[1].Unit == 'B' && IsStr(D.XDR.Measurement[1].Name, "BARO"), "XDR: pressure");
  CHECK(D.XDR.Measurement[2].Type == 'A' && D.XDR.Measurement[2].Value == -3500 && D.XDR.Measurement[2].Unit == 'D' && IsStr(D.XDR.Measurement[2].Name, "PTCH"), "XDR: angle");
  DECODE("IIXDR,");
  CHECK(E == ERR_OK && D.XDR.Count == 0, "XDR without measurement (error 0x%X)", (unsigned)E);
  DECODE("IIXDR,C,,C,AIRTEMP");
  CHECK(E == ERR_OK && D.XDR.Count == 1 && D.XDR.Measurement[0].Value == NMEA0183_NO_VALUE_S32, "XDR with an empty value: no value");
  DECODE("IIXDR,C,1,C,A,C,2,C,B,C,3,C,C,C,4,C,D,C,5,C,E,C,6,C,F,C,7,C,G");
  CHECK(E == ERR_OK && D.XDR.Count == NMEA0183_XDR_MEASUREMENT_MAX_COUNT && D.XDR.Measurement[NMEA0183_XDR_MEASUREMENT_MAX_COUNT - 1].Value == 6000, "XDR with 7 measurements: the first %d are kept (error 0x%X, count %u)", NMEA0183_XDR_MEASUREMENT_MAX_COUNT, (unsigned)E, (unsigned)D.XDR.Count);
  DECODE("IIXDR,C,25.1,C");
  CHECK(E == ERR__PARSE_ERROR, "XDR with an incomplete measurement: ERR__PARSE_ERROR");
  DECODE("IIXDR,C,25.1,C,AIRTEMPXXXXXXXXXXXXXXXXX");
  CHECK(E == ERR_OK && strlen(D.XDR.Measurement[0].Name) == NMEA0183_XDR_NAME_MAX_SIZE - 1, "XDR with an ID too long: truncated");
}
static TestRegistrar _reg_Instruments("Instruments", Instruments);

//-----------------------------------------------------------------------------
// AIS: VDM, VDO ('!' sentences)
static void Ais(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  const char* const Vdm = "!AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0*24";
  memset(&D, 0xAA, sizeof(D));
  E = NMEA0183_ProcessLine(Vdm, &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VDM && D.TalkerID == NMEA0183_AI && D.ParseIsValid, "VDM (error 0x%X)", (unsigned)E);
  CHECK(D.VDM.TotalFragments == 1 && D.VDM.FragmentNumber == 1 && D.VDM.SequentialID == 0xFF && D.VDM.Channel == 'A' && D.VDM.FillBits == 0 && IsStr(D.VDM.Payload, "13u?etPv2;0n:dDPwUM1U1Cb069D"), "VDM: fields");
  CHECK(NMEA0183_VDMgetBits(&D.VDM, 0, 6) == 1, "AIS message type 1");
  CHECK(NMEA0183_VDMgetBits(&D.VDM, 8, 30) == 265547250u, "AIS MMSI 265547250");
  CHECK(NMEA0183_VDMgetBits(&D.VDM, 50, 10) == 139u, "AIS speed over ground 13.9 knots");
  CHECK(NMEA0183_VDMgetBits(&D.VDM, 0, 32) == 0x043F4FB7u, "the first 32 bits of the message (0x%08X)", (unsigned)NMEA0183_VDMgetBits(&D.VDM, 0, 32));
  CHECK(NMEA0183_VDMgetBits(&D.VDM, 160, 8) == 0x54u && NMEA0183_VDMgetBits(&D.VDM, 160, 16) == 0x5400u, "the bits after the end of the payload (168 bits) are 0");
  CHECK(NMEA0183_VDMgetBits(&D.VDM, 0, 0) == 0 && NMEA0183_VDMgetBits(&D.VDM, 0, 40) == NMEA0183_VDMgetBits(&D.VDM, 0, 32), "no bit: 0 ; more than 32 bits: 32");

  memset(&D, 0xAA, sizeof(D));
  E = NMEA0183_ProcessLine(MakeAisFrame("AIVDO,2,1,3,B,15M67FC000G?ufbE`FepT@3n00Sa,0"), &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VDO && D.VDO.TotalFragments == 2 && D.VDO.SequentialID == 3 && D.VDO.Channel == 'B', "VDO of the first of 2 sentences (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeAisFrame("AIVDM,2,2,3,B,;;;;;;;;;;;;;;,2"), &D);
  CHECK(E == ERR_OK && D.VDM.FragmentNumber == 2 && D.VDM.FillBits == 2, "VDM of the second of 2 sentences (error 0x%X)", (unsigned)E);

  // '$' and '!' are not interchangeable
  E = NMEA0183_ProcessLine(MakeFrame("AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0"), &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN, "VDM with '$': unknown sentence");
  E = NMEA0183_ProcessLine(MakeAisFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,"), &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN && D.Frame[0] == '!', "GGA with '!': unknown sentence, the frame is kept");
  E = NMEA0183_ProcessLine(MakeAisFrame("AIZZZ,1,1,,A,0"), &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT, "encapsulation sentence not supported: unknown");

  // By the character decoder
  NMEA0183decoder N;
  for (const char* p = Vdm; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
  CHECK(!N.IsFrameReadyToProcess(), "VDM without end: not ready");
  (void)N.AddReceivedCharacter('\r'); (void)N.AddReceivedCharacter('\n');
  CHECK(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR_OK && D.SentenceID == NMEA0183_VDM && NMEA0183_VDMgetBits(&D.VDM, 8, 30) == 265547250u, "VDM by the character decoder");
  // A '!' in the frame that is being received is a character of the frame
  const char* Txt = MakeFrame("GPTXT,01,01,02,HELLO!");
  for (const char* p = Txt; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
  (void)N.AddReceivedCharacter('\r');
  CHECK(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR_OK && D.SentenceID == NMEA0183_TXT && IsStr(D.TXT.TextMessage, "HELLO!"), "TXT with a '!': decoded");
  // A '$' frame followed by a '!' frame
  const char* Gll = MakeFrame("GPGLL,,,,,,V,N");
  for (const char* p = Gll; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
  for (const char* p = Vdm; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p); // The GLL has no end: the '!' is in the frame, the CRC is bad
  (void)N.AddReceivedCharacter('\r');
  CHECK(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR__CRC_ERROR, "a '!' in a frame without end: the frame is refused");
  for (const char* p = Vdm; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
  (void)N.AddReceivedCharacter('\n');
  CHECK(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR_OK && D.SentenceID == NMEA0183_VDM, "a VDM after the refused frame: decoded");
}
static TestRegistrar _reg_Ais("Ais", Ais);

//-----------------------------------------------------------------------------
// A field after the last one of the sentence is refused, and a frame cut anywhere is decoded without a problem
static const char* const ValidBodies[] =
{
  "GPACK,12", "GPALR,123045.00,015,V,A,Engine failure", "GPBWC,225444,4917.24,N,12309.57,W,051.9,T,031.6,M,001.3,N,004,A", "GPBWR,225444,4917.24,N,12309.57,W,051.9,T,031.6,M,001.3,N,004,D",
  "GPDTM,W84,,0.0,N,0.0,E,0.0,W84", "GPGBS,235458.00,1.4,1.3,3.1,03,,-21.4,3.8,1,1", "GNGNS,103600.01,5114.51176,N,00012.29380,W,ANNN,07,1.18,111.5,45.6,,,V",
  "GNGRS,024603.00,1,-1.8,-2.7,0.3,,,,,,,,,,2,1", "GPGST,172814.0,0.006,0.023,0.020,273.6,0.023,0.020,0.031", "FTHSC,172.5,T,170.1,M,C",
  "WIMDA,29.7544,I,1.0076,B,25.6,C,26.5,C,,,17.2,C,270.5,T,270.5,M,10.3,N,5.3,M", "WIMWD,046.,T,046.,M,10.1,N,5.2,M",
  "GPRMB,A,0.66,L,003,004,4917.24,N,12309.57,W,001.3,052.5,000.5,V,A", "HEROT,35.6,A", "IIRPM,E,1,2418.2,10.5,A", "IIRSA,10.5,A,4.5,A", "HETHS,77.52,A",
  "VDVBW,1.2,-0.4,A,1.5,0.1,V,0.3,A,-0.2,V", "IIVDR,10.1,T,12.3,M,1.2,N", "IIVLW,10521.3,N,0.8,N,20000.5,N,1.5,N", "IIVPW,4.5,N,-2.3,M", "IIVWR,75,R,1.0,N,0.51,M,1.85,K",
  "GPWPL,4917.16,N,12310.64,W,003", "IIXDR,C,25.1,C,AIRTEMP,P,1013.5,B,BARO", "GPXTE,A,A,0.67,L,N,A", "GPXTR,0.67,L,N", "GPZTG,094530.00,012000.00,DEST", "GPZFO,094530.00,000130.50,ORIG",
};

static void SentenceEnd(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  char Body[200];
  bool AllValid = true, AllRefused = true, CutOk = true;
  for (size_t i = 0; i < sizeof(ValidBodies) / sizeof(ValidBodies[0]); ++i)
  {
    DECODE(ValidBodies[i]);
    if (E != ERR_OK) { AllValid = false; printf("  not decoded: %s (error 0x%X)\n", ValidBodies[i], (unsigned)E); }
    snprintf(Body, sizeof(Body), "%s,9", ValidBodies[i]);   // A field too many after the end of the sentence
    DECODE(Body);
    if (E != ERR__PARSE_ERROR) { AllRefused = false; printf("  field too many accepted: %s (error 0x%X)\n", Body, (unsigned)E); }
    for (size_t len = 0; len < strlen(ValidBodies[i]); ++len)   // Frame cut at each position: no crash, and the result of the parse is the error returned
    {
      memcpy(Body, ValidBodies[i], len); Body[len] = '\0';
      DECODE(Body);
      if (D.ParseIsValid != (E == ERR_OK)) CutOk = false;
    }
  }
  CHECK(AllValid, "all the sentences added are decoded");
  CHECK(AllRefused, "a field after the last one of the sentence: ERR__PARSE_ERROR");
  CHECK(CutOk, "a frame cut at any position: ParseIsValid is the result of the parse");
  memset(&D, 0xAA, sizeof(D));
  E = NMEA0183_ProcessLine(MakeAisFrame("AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0,9"), &D);
  CHECK(E == ERR__PARSE_ERROR, "VDM with a field too many: ERR__PARSE_ERROR");
}
static TestRegistrar _reg_SentenceEnd("SentenceEnd", SentenceEnd);

//-----------------------------------------------------------------------------
// The signed values that are empty are different from the value -1
static void SignedNoValue(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,-0.01,M,-0.01,M");
  CHECK(E == ERR_OK && D.GGA.Altitude == -1 && D.GGA.GeoidSeparation == -1, "GGA with an altitude and a geoid separation of -0.01 m: -1, -1 (%d, %d)", (int)D.GGA.Altitude, (int)D.GGA.GeoidSeparation);
  DECODE("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,,M,,M");
  CHECK(E == ERR_OK && D.GGA.Altitude == NMEA0183_NO_VALUE_S32 && D.GGA.GeoidSeparation == NMEA0183_NO_VALUE_S32, "GGA with an empty altitude and an empty geoid separation: no value");
  DECODE("IIMTW,-0.01,C");
  CHECK(E == ERR_OK && D.MTW.WaterTemp == -1, "MTW of -0.01 degree: -1");
  DECODE("IIMTW,,C");
  CHECK(E == ERR_OK && D.MTW.WaterTemp == NMEA0183_NO_VALUE_S16, "MTW without value: no value");
  DECODE("GPZDA,201530.00,04,07,2002,-01,00");
  CHECK(E == ERR_OK && D.ZDA.LocalZoneHour == -1 && D.ZDA.LocalZoneMinute == 0, "ZDA with a time zone of -1 hour (%d:%d)", (int)D.ZDA.LocalZoneHour, (int)D.ZDA.LocalZoneMinute);
  DECODE("GPZDA,201530.00,04,07,2002,-00,30");
  CHECK(E == ERR_OK && D.ZDA.LocalZoneHour == 0 && D.ZDA.LocalZoneMinute == -30, "ZDA with a time zone of -00:30");
  DECODE("GPZDA,201530.00,04,07,2002,,");
  CHECK(E == ERR_OK && D.ZDA.LocalZoneHour == NMEA0183_NO_VALUE_S8 && D.ZDA.LocalZoneMinute == NMEA0183_NO_VALUE_S8, "ZDA without time zone: no value");
  DECODE("GPZDA,201530.00,04,07,2002,-00,");
  CHECK(E == ERR_OK && D.ZDA.LocalZoneMinute == NMEA0183_NO_VALUE_S8, "ZDA of -00 hour and no minute: no value");
  DECODE("GPAPB,A,A,,L,N,V,V,011,M,DEST,011,M,011,M");
  CHECK(E == ERR_OK && D.APB.MagnitudeXTE == NMEA0183_NO_VALUE_S32, "APB without cross-track error: no value");
  DECODE("GPAPB,A,A,-0.0001,L,N,V,V,011,M,DEST,011,M,011,M");
  CHECK(E == ERR_OK && D.APB.MagnitudeXTE == -1, "APB with a cross-track error of -0.0001: -1");
}
static TestRegistrar _reg_SignedNoValue("SignedNoValue", SignedNoValue);

//-----------------------------------------------------------------------------
// Conversions of the coordinates: the sign and the reverse conversions
static bool Near(double a, double b) { return fabs(a - b) < 1e-9; }

static void ConversionSign(void)
{
  NMEA0183_Coordinate C; NMEA0183_DegreeMinute Dm; NMEA0183_DegreeMinuteSeconds Dms; double Dd;

  // A coordinate in the south: -61 deg 7.788' (the degree is negative, the minute positive), and the reverse conversion gives the same value
  C.Direction = 'S'; C.Degree = 61; C.Minute = 77880000;
  CHECK(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && Dm.Degree == -61 && Near(Dm.Minute, 7.788), "S 61 deg 7.788: -61 deg 7.788' (%d %.4f)", Dm.Degree, Dm.Minute);
  CHECK(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, -61.1298), "-61 deg 7.788' to degree: -61.1298 (%.6f)", Dd);
  CHECK(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == -61 && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-6, "S 61 deg 7.788: -61 deg 7' 47.28\"");
  CHECK(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, -61.1298), "-61 deg 7' 47.28\" to degree: -61.1298 (%.6f)", Dd);
  CHECK(NMEA0183_DegreeMinuteToDegreeMinuteSeconds(&Dm, &Dms) == ERR_OK && Dms.Degree == -61 && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-6, "-61 deg 7.788' to degrees minutes seconds");
  CHECK(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == -61 && Near(Dm.Minute, 7.788), "-61 deg 7' 47.28\" to degrees minutes");
  CHECK(NMEA0183_DegreeToDegreeMinute(-61.1298, &Dm) == ERR_OK && Dm.Degree == -61 && fabs(Dm.Minute - 7.788) < 1e-6, "-61.1298 to degrees minutes: -61 deg 7.788' (%d %.6f)", Dm.Degree, Dm.Minute);
  CHECK(NMEA0183_DegreeToDegreeMinuteSeconds(-61.1298, &Dms) == ERR_OK && Dms.Degree == -61 && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-6, "-61.1298 to degrees minutes seconds");

  // A coordinate between -1 and 0 degree: the sign is on the minute
  C.Direction = 'W'; C.Degree = 0; C.Minute = 300000000;
  CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && Near(Dd, -0.5), "W 0 deg 30': -0.5 degree");
  CHECK(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -30.0), "W 0 deg 30': 0 deg -30' (%d %.4f)", Dm.Degree, Dm.Minute);
  CHECK(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, -0.5), "0 deg -30' to degree: -0.5");
  CHECK(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == -30 && Dms.Seconds == 0.0, "W 0 deg 30': 0 deg -30' 0\" (%d %d %.4f)", Dms.Degree, Dms.Minute, Dms.Seconds);
  CHECK(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, -0.5), "0 deg -30' 0\" to degree: -0.5");
  CHECK(NMEA0183_DegreeMinuteToDegreeMinuteSeconds(&Dm, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == -30, "0 deg -30' to degrees minutes seconds");
  CHECK(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -30.0), "0 deg -30' 0\" to degrees minutes");
  CHECK(NMEA0183_DegreeToDegreeMinute(-0.5, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -30.0), "-0.5 to degrees minutes: 0 deg -30'");
  CHECK(NMEA0183_DegreeToDegreeMinuteSeconds(-0.5, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == -30, "-0.5 to degrees minutes seconds: 0 deg -30' 0\"");

  // A coordinate of 30 seconds: the sign is on the seconds
  C.Direction = 'S'; C.Degree = 0; C.Minute = 5000000; // 0 deg 0.5' = 30"
  CHECK(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && fabs(Dms.Seconds + 30.0) < 1e-6, "S 0 deg 0.5': 0 deg 0' -30\" (%.4f)", Dms.Seconds);
  CHECK(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, -30.0 / 3600.0), "0 deg 0' -30\" to degree");
  CHECK(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -0.5), "0 deg 0' -30\" to degrees minutes: 0 deg -0.5'");
  CHECK(NMEA0183_DegreeToDegreeMinuteSeconds(-30.0 / 3600.0, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && fabs(Dms.Seconds + 30.0) < 1e-6, "-30\" to degrees minutes seconds");

  // Positive values and the values that are all negative (-61 deg -7.788') are the same
  Dm.Degree = -61; Dm.Minute = -7.788;
  CHECK(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, -61.1298), "-61 deg -7.788' is -61.1298 too");
  Dm.Degree = 61; Dm.Minute = 7.788;
  CHECK(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, 61.1298), "61 deg 7.788' = 61.1298");

  // The positive values around 0 are not negative
  Dm.Degree = 0; Dm.Minute = 30.0;
  CHECK(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, 0.5), "0 deg 30' = +0.5");
  Dms.Degree = 0; Dms.Minute = 0; Dms.Seconds = 30.0;
  CHECK(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, 30.0 / 3600.0), "0 deg 0' 30\" = +30\"");
  CHECK(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, 0.5), "0 deg 0' 30\" to degrees minutes: 0 deg 0.5'");
  Dms.Degree = 0; Dms.Minute = 5; Dms.Seconds = 0.0;
  CHECK(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, 5.0 / 60.0), "0 deg 5' 0\" = +5'");
  Dm.Degree = 0; Dm.Minute = 0.0;
  CHECK(NMEA0183_DegreeMinuteToDegreeMinuteSeconds(&Dm, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && Dms.Seconds == 0.0, "0 deg 0' to degrees minutes seconds");
  C.Direction = 'N'; C.Degree = 0; C.Minute = 5000000;
  CHECK(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && fabs(Dms.Seconds - 30.0) < 1e-6, "N 0 deg 0.5': 0 deg 0' +30\"");
  CHECK(NMEA0183_DegreeToDegreeMinute(32768.0, &Dm) == ERR__NO_DATA_AVAILABLE && NMEA0183_DegreeToDegreeMinuteSeconds(-32768.0, &Dms) == ERR__NO_DATA_AVAILABLE, "32768 degrees do not fit in the 16 bits of the degree");
  CHECK(NMEA0183_DegreeToDegreeMinute(32767.5, &Dm) == ERR_OK && Dm.Degree == 32767, "32767.5 degrees fit");

  // Round trip on a range of values
  bool RoundTripOk = true;
  for (double v = -179.9999; v < 180.0; v += 7.3)
  {
    double R1, R2;
    RoundTripOk &= (NMEA0183_DegreeToDegreeMinute(v, &Dm) == ERR_OK) && (NMEA0183_DegreeMinuteToDegree(&Dm, &R1) == ERR_OK) && fabs(R1 - v) < 1e-9;
    RoundTripOk &= (NMEA0183_DegreeToDegreeMinuteSeconds(v, &Dms) == ERR_OK) && (NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &R2) == ERR_OK) && fabs(R2 - v) < 1e-9;
  }
  for (double v = -0.99; v < 1.0; v += 0.0731)
  {
    double R1, R2;
    RoundTripOk &= (NMEA0183_DegreeToDegreeMinute(v, &Dm) == ERR_OK) && (NMEA0183_DegreeMinuteToDegree(&Dm, &R1) == ERR_OK) && fabs(R1 - v) < 1e-9;
    RoundTripOk &= (NMEA0183_DegreeToDegreeMinuteSeconds(v, &Dms) == ERR_OK) && (NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &R2) == ERR_OK) && fabs(R2 - v) < 1e-9;
  }
  CHECK(RoundTripOk, "degrees -> degrees minutes (seconds) -> degrees: same value on a range of values");

  CHECK(NMEA0183_DegreeToDegreeMinute(INFINITY, &Dm) == ERR__NO_DATA_AVAILABLE && NMEA0183_DegreeToDegreeMinuteSeconds(1.0e9, &Dms) == ERR__NO_DATA_AVAILABLE && NMEA0183_DegreeToDegreeMinute(NAN, &Dm) == ERR__NO_DATA_AVAILABLE, "infinite, too big and NaN degrees: ERR__NO_DATA_AVAILABLE");
}
static TestRegistrar _reg_ConversionSign("ConversionSign", ConversionSign);

//-----------------------------------------------------------------------------
// Year of the GPS class and GNS sentence
static void Feed(GPSdecoder& gps, const char* text) { for (const char* p = text; *p != '\0'; ++p) (void)gps.ProcessCharacter(*p); }
static void FeedFrame(GPSdecoder& gps, const char* body) { Feed(gps, MakeFrame(body)); (void)gps.ProcessCharacter('\r'); }

static void YearAndGps(void)
{
  CHECK(NMEA0183_YearToFullYear(94) == 1994 && NMEA0183_YearToFullYear(80) == 1980 && NMEA0183_YearToFullYear(99) == 1999, "years 80 to 99: 1980 to 1999");
  CHECK(NMEA0183_YearToFullYear(0) == 2000 && NMEA0183_YearToFullYear(26) == 2026 && NMEA0183_YearToFullYear(79) == 2079, "years 00 to 79: 2000 to 2079");
  CHECK(NMEA0183_YearToFullYear(2002) == 2002 && NMEA0183_YearToFullYear(100) == 100 && NMEA0183_YearToFullYear(0xFFFF) == 0xFFFF, "a full year or no value is not changed");

  GPSdecoder G;
  FeedFrame(G, "GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W");
  CHECK(G.IsNewDateAvailable() && G.GetDate().Year == 1994 && G.GetDate().Month == 3 && G.GetDate().Day == 23, "RMC of 1994: year 1994");
  FeedFrame(G, "GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,151126,003.1,W");
  CHECK(G.IsNewDateAvailable() && G.GetDate().Year == 2026, "RMC of 2026: year 2026 (%u)", (unsigned)G.GetDate().Year);
  FeedFrame(G, "GPZDA,201530.00,04,07,2002,00,00");
  CHECK(G.IsNewDateAvailable() && G.GetDate().Year == 2002, "ZDA: year 2002");
  FeedFrame(G, "GPRMC,,V,,,,,,,,,,N");
  CHECK(!G.IsNewDateAvailable(), "RMC without date: no new date");

  // GNS
  GPSdecoder H;
  FeedFrame(H, "GNGNS,103600.01,5114.51176,S,00012.29380,W,ANNN,07,1.18,111.5,45.6,,,V");
  CHECK(H.IsNewTimeAvailable() && H.GetTime().Hour == 10 && H.GetTime().Minute == 36 && H.GetTime().MilliS == 10, "GNS: time");
  CHECK(H.IsNewLatitudeAvailable() && fabs(H.GetLatitudeInDegree() + 51.241863) < 1e-6 && H.IsNewLongitudeAvailable() && fabs(H.GetLongitudeInDegree() + 0.204897) < 1e-6, "GNS: position south and west is negative (%.6f %.6f)", H.GetLatitudeInDegree(), H.GetLongitudeInDegree());
  CHECK(H.IsNewAltitudeAvailable() && fabs(H.GetAltitudeInMeter() - 111.5) < 1e-9 && H.IsNewHDOPAvailable() && fabs(H.GetHDOP() - 1.18) < 1e-9, "GNS: altitude and HDOP");
  FeedFrame(H, "GNGNS,103601.00,5114.51176,S,00012.29380,W,ANNN,07,1.18,-0.01,45.6,,,V");
  CHECK(H.IsNewAltitudeAvailable() && fabs(H.GetAltitudeInMeter() + 0.01) < 1e-9, "GNS: altitude of -0.01 m is available (%.4f)", H.GetAltitudeInMeter());
  FeedFrame(H, "GNGNS,103602.00,5114.51176,S,00012.29380,W,ANNN,07,1.18,,45.6,,,V");
  CHECK(!H.IsNewAltitudeAvailable() && isnan(H.GetAltitudeInMeter()), "GNS without altitude: not available");

  // Latitude of the GPS class between -1 and 0 degree
  FeedFrame(H, "GPGLL,0030.0000,S,00012.2938,W,161229.487,A,A");
  NMEA0183_DegreeMinute Lat = H.GetLatitudeInDegreeMinute();
  CHECK(fabs(H.GetLatitudeInDegree() + 0.5) < 1e-9 && Lat.Degree == 0 && fabs(Lat.Minute + 30.0) < 1e-6, "latitude of 30' south: -0.5 degree, 0 deg -30' (%d %.4f)", Lat.Degree, Lat.Minute);
  FeedFrame(H, "GPGLL,3723.2475,S,12158.3416,W,161229.487,A,A");
  Lat = H.GetLatitudeInDegreeMinute();
  CHECK(Lat.Degree == -37 && fabs(Lat.Minute - 23.2475) < 1e-6, "latitude of the south in degrees minutes: -37 deg 23.2475' (%d %.4f)", Lat.Degree, Lat.Minute);
}
static TestRegistrar _reg_YearAndGps("YearAndGps", YearAndGps);

//-----------------------------------------------------------------------------
// Talkers and decoding of a talker that is not in the list
static void Talkers(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("BDGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
  CHECK(E == ERR_OK && D.TalkerID == NMEA0183_BD && D.SentenceID == NMEA0183_GGA, "GGA of the BeiDou talker 'BD' (error 0x%X)", (unsigned)E);
  DECODE("IIMWV,214.8,R,0.1,K,A");
  CHECK(E == ERR_OK && D.TalkerID == NMEA0183_II && D.SentenceID == NMEA0183_MWV, "MWV of the integrated instrumentation 'II'");
  DECODE("ZZMWV,214.8,R,0.1,K,A");
  CHECK(E == ERR_OK && D.TalkerID == (eNMEA0183_TalkerID)NMEA0183_TALKER_ID('Z', 'Z'), "MWV of a talker that is not in the list is decoded too");
  CHECK(NMEA0183_WI == NMEA0183_TALKER_ID('W', 'I') && NMEA0183_HC == NMEA0183_TALKER_ID('H', 'C') && NMEA0183_SD == NMEA0183_TALKER_ID('S', 'D') && NMEA0183_YX == NMEA0183_TALKER_ID('Y', 'X'), "talker IDs");
}
static TestRegistrar _reg_Talkers("Talkers", Talkers);

//-----------------------------------------------------------------------------
// Formats of the other versions: WCV without mode, TTM without time and acquisition, sentence status flag of HSC and FSI
static void OtherVersions(void)
{
  NMEA0183_DecodedData D; eERRORRESULT E;
  DECODE("GPWCV,1.50,N,WPT");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_WCV && D.WCV.Velocity == 150 && IsStr(D.WCV.WaypointID, "WPT") && D.WCV.ModeIndicator == ' ', "WCV before NMEA 2.30: no mode (error 0x%X)", (unsigned)E);
  DECODE("GPWCV,1.50,N,WPT,D");
  CHECK(E == ERR_OK && D.WCV.ModeIndicator == 'D', "WCV with the mode (error 0x%X)", (unsigned)E);
  DECODE("GPWCV,1.50,N,WPT,");
  CHECK(E == ERR_OK && D.WCV.ModeIndicator == ' ', "WCV with an empty mode (error 0x%X)", (unsigned)E);
  DECODE("GPWCV,1.50,N");
  CHECK(E == ERR__PARSE_ERROR, "WCV without waypoint: ERR__PARSE_ERROR");

  DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,R");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_TTM && D.TTM.TargetNumber == 11 && D.TTM.TimeToCPA == -2020 && D.TTM.Status == 'Q' && D.TTM.Reference == 'R', "TTM of an older talker (error 0x%X)", (unsigned)E);
  CHECK(D.TTM.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.Minute == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.Second == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Acquisition == ' ', "TTM of an older talker: no time, no acquisition");
  DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,");
  CHECK(E == ERR_OK && D.TTM.Reference == ' ' && D.TTM.Acquisition == ' ', "TTM of an older talker with an empty reference (error 0x%X)", (unsigned)E);
  DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,R,175550.00,M");
  CHECK(E == ERR_OK && D.TTM.Time.Hour == 17 && D.TTM.Time.Second == 50 && D.TTM.Acquisition == 'M', "TTM with the time and the acquisition (error 0x%X)", (unsigned)E);
  DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,R,175550.00");
  CHECK(E == ERR__PARSE_ERROR, "TTM with the time but no acquisition: ERR__PARSE_ERROR");
  DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q");
  CHECK(E == ERR__PARSE_ERROR, "TTM without the reference field: ERR__PARSE_ERROR");

  DECODE("FTHSC,172.5,T,170.1,M");
  CHECK(E == ERR_OK && D.HSC.Status == ' ', "HSC without status flag (error 0x%X)", (unsigned)E);
  DECODE("FTHSC,172.5,T,170.1,M,C");
  CHECK(E == ERR_OK && D.HSC.HeadingTrue == 17250 && D.HSC.HeadingMagnetic == 17010 && D.HSC.Status == 'C', "HSC command (error 0x%X)", (unsigned)E);
  DECODE("FTHSC,,,,,R");
  CHECK(E == ERR_OK && D.HSC.Status == 'R', "HSC with only the status flag (error 0x%X)", (unsigned)E);
  DECODE("FTHSC,172.5,T,170.1,M,C,9");
  CHECK(E == ERR__PARSE_ERROR, "HSC with a field after the status flag: ERR__PARSE_ERROR");

  DECODE("CTFSI,020230,026140,m,5");
  CHECK(E == ERR_OK && D.FSI.Status == ' ', "FSI without status flag (error 0x%X)", (unsigned)E);
  DECODE("CTFSI,020230,026140,m,5,R");
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_FSI && D.FSI.TxFrequency == 20230000u && D.FSI.PowerLevel == '5' && D.FSI.Status == 'R', "FSI report (error 0x%X)", (unsigned)E);
  DECODE("CTFSI,,,,,");
  CHECK(E == ERR_OK && D.FSI.PowerLevel == ' ' && D.FSI.Status == ' ', "FSI with all fields empty (error 0x%X)", (unsigned)E);
  DECODE("CTFSI,020230,026140,m,5,R,9");
  CHECK(E == ERR__PARSE_ERROR, "FSI with a field after the status flag: ERR__PARSE_ERROR");
}
static TestRegistrar _reg_OtherVersions("OtherVersions", OtherVersions);

int main(void) { return RunAllTests(); }
