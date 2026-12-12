// Tests of the NMEA0183 library used in C (no class): decoder with its input buffer, whole line, tools. The library sources are built as C through NMEA0183_AsC.c
// Run it alone with 'python run_test.py' (this folder is self-contained), or on all the targets with Tests/Drivers/build_tests.py. The build lines below are read by both scripts (paths relative to this folder)
// TEST-SOURCES: NMEA0183_AsC.c
// TEST-INCLUDES: ..
#include "NMEA0183.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "UnitTest.h"

//-----------------------------------------------------------------------------
// Build the frame "$<body>*<crc>\r\n" (the checksum is the XOR of the characters between '$' and '*')
static const char* MakeFrame(const char* body)
{
  static char Frames[4][256];
  static unsigned Index = 0;
  char* Out = Frames[Index++ & 3u];
  uint8_t Crc = 0;
  for (const char* p = body; *p != '\0'; ++p) Crc ^= (uint8_t)*p;
  snprintf(Out, 256, "$%s*%02X\r\n", body, Crc);
  return Out;
}

// Feed the decoder, returns the error of the last character
static eERRORRESULT Feed(NMEA0183_DecodeInput* pDecoder, const char* text)
{
  eERRORRESULT Error = ERR_OK;
  for (const char* p = text; *p != '\0'; ++p) Error = NMEA0183_AddReceivedCharacter(pDecoder, *p);
  return Error;
}

int main(void)
{
  NMEA0183_DecodeInput Decoder;
  NMEA0183_DecodedData D;
  eERRORRESULT E;

  //--- Decoder with the input buffer ---
  CHECK(Init_NMEA0183(&Decoder) == ERR_OK, "Init_NMEA0183");
  CHECK(NMEA0183_GetDecoderState(&Decoder) == NMEA0183_WAIT_START, "state after the init: wait start");
  CHECK(!NMEA0183_IsFrameReadyToProcess(&Decoder), "no frame ready");
  E = Feed(&Decoder, MakeFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,") + 0);
  CHECK(E == ERR_OK && NMEA0183_IsFrameReadyToProcess(&Decoder), "frame with its end: ready (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessFrame(&Decoder, &D);
  CHECK(E == ERR_OK && D.ParseIsValid, "GGA decoded (error 0x%X)", (unsigned)E);
  CHECK(D.TalkerID == NMEA0183_GP && D.SentenceID == NMEA0183_GGA, "GGA: IDs");
  CHECK(D.GGA.Time.Hour == 12 && D.GGA.Time.Minute == 35 && D.GGA.Time.Second == 19 && D.GGA.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE, "GGA: time");
  CHECK(D.GGA.Latitude.Degree == 48 && D.GGA.Latitude.Minute == 70380000u && D.GGA.Latitude.Direction == 'N', "GGA: latitude");
  CHECK(D.GGA.Longitude.Degree == 11 && D.GGA.Longitude.Minute == 310000000u && D.GGA.Longitude.Direction == 'E', "GGA: longitude");
  CHECK(D.GGA.GPSquality == '1' && D.GGA.SatellitesUsed == 8 && D.GGA.HDOP == 90 && D.GGA.Altitude == 54540 && D.GGA.GeoidSeparation == 4690, "GGA: values");
  CHECK(NMEA0183_GetDecoderState(&Decoder) == NMEA0183_WAIT_START, "after the process: wait start");

  //--- Frame in error ---
  (void)Feed(&Decoder, "$GPGGA,123519*00\r");
  CHECK(NMEA0183_ProcessFrame(&Decoder, &D) == ERR__CRC_ERROR && !D.ParseIsValid, "bad checksum: ERR__CRC_ERROR");
  (void)Feed(&Decoder, "GPGGA,123519*00\r");
  CHECK(NMEA0183_GetDecoderState(&Decoder) == NMEA0183_WAIT_START, "no '$': the decoder waits for the start");
  (void)Feed(&Decoder, MakeFrame("XXZZZ,data,00"));
  E = NMEA0183_ProcessFrame(&Decoder, &D);
  CHECK(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN && D.TalkerID == NMEA0183_TALKER_ID('X', 'X'), "unknown sentence: ERR__UNKNOWN_ELEMENT");
  CHECK(strncmp(D.Frame, "$XXZZZ,data,00*", 15) == 0, "unknown sentence: the frame is given");

  //--- Whole lines ---
  E = NMEA0183_ProcessLine(MakeFrame("GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W"), &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RMC, "RMC decoded (error 0x%X)", (unsigned)E);
  CHECK(D.RMC.Status == 'A' && D.RMC.Speed == 224000u && D.RMC.Track == 844000u && D.RMC.Date.Day == 23 && D.RMC.Date.Month == 3 && D.RMC.Date.Year == 94, "RMC: values");
  CHECK(D.RMC.Variation.Value == 310 && D.RMC.Variation.Direction == 'W' && D.RMC.FAAmode == ' ' && D.RMC.NavigationStatus == ' ', "RMC: variation, no mode, no status");
  E = NMEA0183_ProcessLine(MakeFrame("GPGGA,,,,,,0,00,99.99,,,,,,"), &D);
  CHECK(E == ERR_OK && D.GGA.GPSquality == '0' && D.GGA.Latitude.Minute == NMEA0183_NO_VALUE, "GGA with no fix is decoded (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GPGSV,3,3,11,22,34,150,41,24,48,314,37,3"), &D);
  CHECK(E == ERR_OK && D.GSV.SatView[1].SatelliteID == 24 && D.GSV.SatView[2].SatelliteID == 0xFF && D.GSV.SignalID == 3, "GSV with signal ID (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GNGSA,A,3,04,05,,09,12,,,24,,,,,2.5,1.3,2.1,1"), &D);
  CHECK(E == ERR_OK && D.GSA.SystemID == 1 && D.GSA.HDOP == 130, "GSA with system ID (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("SDDBS,12.3,f,3.75,M,2.05,F"), &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_DBS && D.DBS.DepthMeter == 3750, "DBS decoded (error 0x%X)", (unsigned)E);
  CHECK(NMEA0183_ProcessLine("GPGLL,,,,,,V,N*64", &D) == ERR__BAD_FRAME_TYPE, "line without '$'");
  CHECK(NMEA0183_ProcessLine("$GPGLL,,,,,,V,N", &D) == ERR__CRC_ERROR, "line without checksum");
  CHECK(NMEA0183_ProcessLine("$GPGLL,,,,,,V,N*6", &D) == ERR__CRC_ERROR, "line with one digit of checksum");

  //--- Sentences added in the version 1.2.0 ---
  E = NMEA0183_ProcessLine(MakeFrame("GNGNS,103600.01,5114.51176,S,00012.29380,W,ANNN,07,1.18,-0.01,45.6,,,V"), &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_GNS && strcmp(D.GNS.ModeIndicator, "ANNN") == 0 && D.GNS.Altitude == -1 && D.GNS.NavigationStatus == 'V', "GNS decoded (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GNGNS,,,,,,NN,00,99.99,,,,,"), &D);
  CHECK(E == ERR_OK && D.GNS.Altitude == NMEA0183_NO_VALUE_S32 && D.GNS.GeoidSeparation == NMEA0183_NO_VALUE_S32, "GNS with no fix: no value of the signed values (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("GPRMB,A,0.66,L,003,004,4917.24,N,12309.57,W,001.3,052.5,-0.5,V"), &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_RMB && D.RMB.CrossTrackError == 66 && D.RMB.ClosingVelocity == -50 && strcmp(D.RMB.DestWaypointID, "004") == 0, "RMB decoded (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine(MakeFrame("IIXDR,C,25.1,C,AIRTEMP,A,-3.5,D,PTCH"), &D);
  CHECK(E == ERR_OK && D.XDR.Count == 2 && D.XDR.Measurement[1].Value == -3500 && strcmp(D.XDR.Measurement[1].Name, "PTCH") == 0, "XDR decoded (error 0x%X)", (unsigned)E);
  E = NMEA0183_ProcessLine("!AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0*24", &D);
  CHECK(E == ERR_OK && D.SentenceID == NMEA0183_VDM && NMEA0183_VDMgetBits(&D.VDM, 0, 6) == 1 && NMEA0183_VDMgetBits(&D.VDM, 8, 30) == 265547250u, "VDM decoded: AIS type 1 of the MMSI 265547250 (error 0x%X)", (unsigned)E);
  (void)Feed(&Decoder, "!AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0*24\r\n");
  CHECK(NMEA0183_IsFrameReadyToProcess(&Decoder) && NMEA0183_ProcessFrame(&Decoder, &D) == ERR_OK && D.SentenceID == NMEA0183_VDM, "VDM by the decoder with its input buffer");
  CHECK(NMEA0183_ProcessLine("$AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0*24", &D) == ERR__UNKNOWN_ELEMENT, "VDM with '$': unknown sentence");

  //--- Tools ---
  {
    NMEA0183_Coordinate C; double Dd = 0;
    C.Degree = 61; C.Minute = 77880000;
    C.Direction = 'N'; CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && fabs(Dd - 61.1298) < 1e-7, "N: +61.1298");
    C.Direction = 'E'; CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && fabs(Dd - 61.1298) < 1e-7, "E: +61.1298");
    C.Direction = 'S'; CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && fabs(Dd + 61.1298) < 1e-7, "S: -61.1298");
    C.Direction = 'W'; CHECK(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && fabs(Dd + 61.1298) < 1e-7, "W: -61.1298");
    NMEA0183_DegreeMinute Dm; NMEA0183_DegreeMinuteSeconds Dms;
    CHECK(NMEA0183_DegreeToDegreeMinute(61.1298, &Dm) == ERR_OK && Dm.Degree == 61 && fabs(Dm.Minute - 7.788) < 1e-6, "61.1298 = 61 deg 7.788'");
    CHECK(NMEA0183_DegreeToDegreeMinuteSeconds(61.1298, &Dms) == ERR_OK && Dms.Degree == 61 && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-4, "61.1298 = 61 deg 7' 47.28\"");
    CHECK(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && fabs(Dd - 61.1298) < 1e-6, "back to degrees from degrees minutes");
    CHECK(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && fabs(Dd - 61.1298) < 1e-6, "back to degrees from degrees minutes seconds");
    C.Direction = 'S';
    CHECK(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && fabs(Dd + 61.1298) < 1e-6, "S: degrees minutes and back to degrees: -61.1298");
    C.Degree = 0; C.Minute = 300000000u; C.Direction = 'W';
    CHECK(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && Dm.Degree == 0 && fabs(Dm.Minute + 30.0) < 1e-9 && NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && fabs(Dd + 0.5) < 1e-9, "W 0 deg 30': the minute is negative, -0.5 degree");
    CHECK(NMEA0183_YearToFullYear(94) == 1994 && NMEA0183_YearToFullYear(26) == 2026 && NMEA0183_YearToFullYear(2002) == 2002, "years of 2 digits");
  }

  return Fails != 0;
}
