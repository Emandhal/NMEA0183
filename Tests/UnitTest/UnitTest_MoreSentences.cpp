// Unit tests of the NMEA0183 library for Visual Studio (CppUnitTest): sentences added in the version 1.2.0, no value of the signed values, conversions of the coordinates, AIS sentences
// Same tests as the ones of the bench (Tests/test_NMEA0183_More.cpp)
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

    //-----------------------------------------------------------------------------
    // Navigation: BWC, BWR, RMB, WPL, XTE, XTR, ZFO, ZTG, HSC

    //-----------------------------------------------------------------------------
    // GNSS: DTM, GBS, GNS, GRS, GST, THS

    //-----------------------------------------------------------------------------
    // Instruments: MDA, MWD, VWR, VPW, VBW, VDR, VLW, ROT, RPM, RSA, XDR

    //-----------------------------------------------------------------------------
    // AIS: VDM, VDO ('!' sentences)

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


    //-----------------------------------------------------------------------------
    // The signed values that are empty are different from the value -1

    //-----------------------------------------------------------------------------
    // Conversions of the coordinates: the sign and the reverse conversions
    static bool Near(double a, double b) { return fabs(a - b) < 1e-9; }


    //-----------------------------------------------------------------------------
    // Year of the GPS class and GNS sentence
    static void Feed(GPSdecoder& gps, const char* text) { for (const char* p = text; *p != '\0'; ++p) (void)gps.ProcessCharacter(*p); }
    static void FeedFrame(GPSdecoder& gps, const char* body) { Feed(gps, MakeFrame(body)); (void)gps.ProcessCharacter('\r'); }


    //-----------------------------------------------------------------------------
    // Talkers and decoding of a talker that is not in the list

    TEST_CLASS(More_Sentences)
    {
    public:

        TEST_METHOD(Test_Alarms)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("GPACK,123");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ACK && D.ParseIsValid && D.ACK.AlarmNumber == 123, L"ACK 123 (error 0x?)");
          DECODE("GPACK,");
          Assert::IsTrue(E == ERR_OK && D.ACK.AlarmNumber == (uint16_t)NMEA0183_NO_VALUE, L"ACK without number: no value");
          DECODE("GPACK,12,3");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ACK with a field too many: ERR__PARSE_ERROR");

          DECODE("GPALR,123045.00,015,V,A,Engine failure");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ALR, L"ALR (error 0x?)");
          Assert::IsTrue(D.ALR.Time.Hour == 12 && D.ALR.Time.Minute == 30 && D.ALR.Time.Second == 45 && D.ALR.AlarmNumber == 15 && D.ALR.Condition == 'V' && D.ALR.AckState == 'A', L"ALR: time, number, condition and acknowledge state");
          Assert::IsTrue(IsStr(D.ALR.Text, "Engine failure"), L"ALR: text '?'");
          DECODE("GPALR,123045.00,015,V,A,");
          Assert::IsTrue(E == ERR_OK && IsStr(D.ALR.Text, ""), L"ALR with an empty text");
          DECODE("GPALR,123045.00,015,V,A,0123456789012345678901234567890123456789012345678901234567890123456789");
          Assert::IsTrue(E == ERR_OK && strlen(D.ALR.Text) == NMEA0183_ALR_TEXT_MAX_SIZE - 1, L"ALR with a text too long: truncated (?)");
        }

        TEST_METHOD(Test_Navigation)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("GPBWC,225444,4917.24,N,12309.57,W,051.9,T,031.6,M,001.3,N,004");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_BWC, L"BWC (error 0x?)");
          Assert::IsTrue(D.BWC.Time.Hour == 22 && D.BWC.Time.Minute == 54 && D.BWC.Time.Second == 44, L"BWC: time");
          Assert::IsTrue(Coord(D.BWC.WaypointLat, 'N', 49, 172400000u) && Coord(D.BWC.WaypointLong, 'W', 123, 95700000u), L"BWC: waypoint position");
          Assert::IsTrue(D.BWC.BearingTrue == 5190 && D.BWC.BearingMagnetic == 3160 && D.BWC.Distance == 130 && IsStr(D.BWC.WaypointID, "004") && D.BWC.FAAmode == ' ', L"BWC: bearings, distance, waypoint and no FAA mode");
          DECODE("GPBWR,225444,4917.24,N,12309.57,W,051.9,T,031.6,M,001.3,N,004,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_BWR && D.BWR.FAAmode == 'A' && D.BWR.Distance == 130, L"BWR with FAA mode (error 0x?)");
          DECODE("GPBWC,225444,4917.24,N,12309.57,W,051.9,X,031.6,M,001.3,N,004");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"BWC with the unit 'X': ERR__PARSE_ERROR");
          DECODE("GPBWC,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK && D.BWC.BearingTrue == (uint16_t)NMEA0183_NO_VALUE && D.BWC.Distance == (uint32_t)NMEA0183_NO_VALUE && IsStr(D.BWC.WaypointID, ""), L"BWC with empty fields: no value (error 0x?)");

          DECODE("GPRMB,A,0.66,L,003,004,4917.24,N,12309.57,W,001.3,052.5,000.5,V");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RMB, L"RMB (error 0x?)");
          Assert::IsTrue(D.RMB.Status == 'A' && D.RMB.CrossTrackError == 66 && D.RMB.DirectionToSteer == 'L' && IsStr(D.RMB.OriginWaypointID, "003") && IsStr(D.RMB.DestWaypointID, "004"), L"RMB: status, cross track error, origin and destination");
          Assert::IsTrue(Coord(D.RMB.DestLatitude, 'N', 49, 172400000u) && Coord(D.RMB.DestLongitude, 'W', 123, 95700000u), L"RMB: destination position");
          Assert::IsTrue(D.RMB.Range == 130 && D.RMB.BearingTrue == 5250 && D.RMB.ClosingVelocity == 50 && D.RMB.ArrivalStatus == 'V' && D.RMB.FAAmode == ' ', L"RMB: range, bearing, closing velocity, arrival and no FAA mode");
          DECODE("GPRMB,A,0.66,R,003,004,4917.24,S,12309.57,E,001.3,052.5,-0.5,A,D");
          Assert::IsTrue(E == ERR_OK && D.RMB.ClosingVelocity == -50 && D.RMB.FAAmode == 'D' && D.RMB.DirectionToSteer == 'R' && D.RMB.DestLatitude.Direction == 'S', L"RMB with a negative closing velocity and the FAA mode (error 0x?)");
          DECODE("GPRMB,V,,,,,,,,,,,,V");
          Assert::IsTrue(E == ERR_OK && D.RMB.Status == 'V' && D.RMB.CrossTrackError == (uint32_t)NMEA0183_NO_VALUE && D.RMB.ClosingVelocity == NMEA0183_NO_VALUE_S32 && D.RMB.DirectionToSteer == ' ' && D.RMB.DestLatitude.Minute == NMEA0183_NO_VALUE, L"RMB without navigation: no value (error 0x?)");

          DECODE("GPWPL,4917.16,N,12310.64,W,003");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_WPL && Coord(D.WPL.Latitude, 'N', 49, 171600000u) && Coord(D.WPL.Longitude, 'W', 123, 106400000u) && IsStr(D.WPL.WaypointID, "003"), L"WPL (error 0x?)");
          DECODE("GPWPL,4917.16,N");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"WPL without longitude: ERR__PARSE_ERROR");
          DECODE("GPWPL,4917.16,N,12310.64,W,0123456789012345678901234567890123456789");
          Assert::IsTrue(E == ERR_OK && strlen(D.WPL.WaypointID) == NMEA0183_WAYPOINT_ID_MAX_SIZE - 1, L"WPL with a waypoint ID too long: truncated");

          DECODE("GPXTE,A,A,0.67,L,N");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_XTE && D.XTE.Status1 == 'A' && D.XTE.Status2 == 'A' && D.XTE.Magnitude == 67 && D.XTE.DirectionToSteer == 'L' && D.XTE.FAAmode == ' ', L"XTE (error 0x?)");
          DECODE("GPXTE,V,V,,R,N,N");
          Assert::IsTrue(E == ERR_OK && D.XTE.Status1 == 'V' && D.XTE.Magnitude == (uint32_t)NMEA0183_NO_VALUE && D.XTE.FAAmode == 'N', L"XTE with FAA mode and no magnitude (error 0x?)");
          DECODE("GPXTR,0.67,L,N");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_XTR && D.XTR.Magnitude == 67 && D.XTR.DirectionToSteer == 'L', L"XTR (error 0x?)");
          DECODE("GPXTR,0.67,L,K");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"XTR with the unit 'K': ERR__PARSE_ERROR");

          DECODE("GPZTG,094530.00,012000.00,DEST");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ZTG && D.ZTG.Time.Hour == 9 && D.ZTG.Time.Minute == 45 && D.ZTG.Time.Second == 30 && D.ZTG.Duration.Hour == 1 && D.ZTG.Duration.Minute == 20 && D.ZTG.Duration.Second == 0 && IsStr(D.ZTG.WaypointID, "DEST"), L"ZTG (error 0x?)");
          DECODE("GPZFO,094530.00,000130.50,ORIG");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ZFO && D.ZFO.Duration.Minute == 1 && D.ZFO.Duration.Second == 30 && D.ZFO.Duration.MilliS == 500 && IsStr(D.ZFO.WaypointID, "ORIG"), L"ZFO (error 0x?)");

          DECODE("FTHSC,172.5,T,170.1,M");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_HSC && D.HSC.HeadingTrue == 17250 && D.HSC.HeadingMagnetic == 17010, L"HSC (error 0x?)");
          DECODE("FTHSC,172.5,,170.1,");
          Assert::IsTrue(E == ERR_OK && D.HSC.HeadingTrue == 17250, L"HSC with empty units is decoded (error 0x?)");
        }

        TEST_METHOD(Test_Gnss)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("GPDTM,W84,,0.0,N,0.0,E,0.0,W84");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DTM && IsStr(D.DTM.LocalDatum, "W84") && D.DTM.LocalDatumSubdivision == ' ' && IsStr(D.DTM.ReferenceDatum, "W84"), L"DTM W84 (error 0x?)");
          Assert::IsTrue(D.DTM.LatitudeOffset == 0 && D.DTM.LatitudeDirection == 'N' && D.DTM.LongitudeOffset == 0 && D.DTM.LongitudeDirection == 'E' && D.DTM.AltitudeOffset == 0, L"DTM: no offset");
          DECODE("GPDTM,999,X,0.0012,S,1.5,W,-12.3,W84");
          Assert::IsTrue(E == ERR_OK && IsStr(D.DTM.LocalDatum, "999") && D.DTM.LocalDatumSubdivision == 'X' && D.DTM.LatitudeOffset == 12000u && D.DTM.LatitudeDirection == 'S' && D.DTM.LongitudeOffset == 15000000u && D.DTM.LongitudeDirection == 'W' && D.DTM.AltitudeOffset == -1230, L"DTM with offsets (error 0x?)");

          DECODE("GPGBS,235458.00,1.4,1.3,3.1,03,,-21.4,3.8");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GBS && D.GBS.Time.Hour == 23 && D.GBS.Time.Minute == 54 && D.GBS.Time.Second == 58, L"GBS (error 0x?)");
          Assert::IsTrue(D.GBS.ErrorLatitude == 1400 && D.GBS.ErrorLongitude == 1300 && D.GBS.ErrorAltitude == 3100 && D.GBS.FailedSatelliteID == 3 && D.GBS.MissedProbability == (uint32_t)NMEA0183_NO_VALUE && D.GBS.EstimatedBias == -21400 && D.GBS.BiasStdDev == 3800, L"GBS: errors, failed satellite, bias");
          Assert::IsTrue(D.GBS.SystemID == 0xFF && D.GBS.SignalID == 0xFF, L"GBS without system ID and signal ID: 0xFF");
          DECODE("GNGBS,235458.00,1.4,1.3,3.1,03,0.5,-21.4,3.8,1,A");
          Assert::IsTrue(E == ERR_OK && D.GBS.SystemID == 1 && D.GBS.SignalID == 10 && D.GBS.MissedProbability == 500, L"GBS with system ID and signal ID (error 0x?)");

          DECODE("GNGNS,103600.01,5114.51176,N,00012.29380,W,ANNN,07,1.18,111.5,45.6,,,V");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GNS && D.TalkerID == NMEA0183_GN, L"GNS (error 0x?)");
          Assert::IsTrue(D.GNS.Time.Hour == 10 && D.GNS.Time.Minute == 36 && D.GNS.Time.Second == 0 && D.GNS.Time.MilliS == 10, L"GNS: time 10:36:00.010");
          Assert::IsTrue(Coord(D.GNS.Latitude, 'N', 51, 145117600u) && Coord(D.GNS.Longitude, 'W', 0, 122938000u), L"GNS: position");
          Assert::IsTrue(IsStr(D.GNS.ModeIndicator, "ANNN") && D.GNS.SatellitesUsed == 7 && D.GNS.HDOP == 118 && D.GNS.Altitude == 11150 && D.GNS.GeoidSeparation == 4560, L"GNS: mode, satellites, HDOP, altitude and geoid");
          Assert::IsTrue(D.GNS.AgeOfDiffCorr == (uint16_t)NMEA0183_NO_VALUE && D.GNS.DiffRefStationID == (uint16_t)NMEA0183_NO_VALUE && D.GNS.NavigationStatus == 'V', L"GNS: no differential data and navigation status 'V'");
          DECODE("GPGNS,122310.2,3722.425671,N,12258.814863,W,DAD,14,0.9,1005.543,6.5,5.2,23");
          Assert::IsTrue(E == ERR_OK && IsStr(D.GNS.ModeIndicator, "DAD") && D.GNS.Time.MilliS == 200 && D.GNS.Altitude == 100554 && D.GNS.AgeOfDiffCorr == 520 && D.GNS.DiffRefStationID == 23 && D.GNS.NavigationStatus == ' ', L"GNS of NMEA 2.3 (error 0x?)");
          DECODE("GNGNS,,,,,,NN,00,99.99,,,,,");
          Assert::IsTrue(E == ERR_OK && D.GNS.Latitude.Minute == NMEA0183_NO_VALUE && D.GNS.Altitude == NMEA0183_NO_VALUE_S32 && D.GNS.GeoidSeparation == NMEA0183_NO_VALUE_S32 && D.GNS.HDOP == 9999, L"GNS with no fix (error 0x?)");
          DECODE("GNGNS,103600.01,5114.51176,N,00012.29380,W,ANNNANNNANNN,07,1.18,111.5,45.6,,,V");
          Assert::IsTrue(E == ERR_OK && strlen(D.GNS.ModeIndicator) == NMEA0183_GNS_MODE_MAX_SIZE - 1, L"GNS with too many mode indicators: truncated");

          DECODE("GNGRS,024603.00,1,-1.8,-2.7,0.3,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GRS && D.GRS.Mode == 1 && D.GRS.Time.Minute == 46, L"GRS (error 0x?)");
          Assert::IsTrue(D.GRS.Residual[0] == -180 && D.GRS.Residual[1] == -270 && D.GRS.Residual[2] == 30 && D.GRS.Residual[3] == NMEA0183_NO_VALUE_S32 && D.GRS.Residual[11] == NMEA0183_NO_VALUE_S32, L"GRS: residuals");
          Assert::IsTrue(D.GRS.SystemID == 0xFF && D.GRS.SignalID == 0xFF, L"GRS without system ID and signal ID: 0xFF");
          DECODE("GNGRS,024603.00,0,-1.8,-2.7,0.3,,,,,,,,,,2,1");
          Assert::IsTrue(E == ERR_OK && D.GRS.Mode == 0 && D.GRS.SystemID == 2 && D.GRS.SignalID == 1, L"GRS with system ID and signal ID (error 0x?)");
          DECODE("GNGRS,024603.00,1,-1.8,-2.7");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GRS with only 2 residuals: ERR__PARSE_ERROR");

          DECODE("GPGST,172814.0,0.006,0.023,0.020,273.6,0.023,0.020,0.031");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GST && D.GST.Time.Hour == 17 && D.GST.Time.MilliS == 0, L"GST (error 0x?)");
          Assert::IsTrue(D.GST.TotalRMS == 6 && D.GST.StdDevSemiMajor == 23 && D.GST.StdDevSemiMinor == 20 && D.GST.OrientationSemiMajor == 27360 && D.GST.StdDevLatitude == 23 && D.GST.StdDevLongitude == 20 && D.GST.StdDevAltitude == 31, L"GST: deviations");

          DECODE("HETHS,77.52,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_THS && D.THS.HeadingTrue == 7752 && D.THS.Mode == 'A', L"THS (error 0x?)");
          DECODE("HETHS,,V");
          Assert::IsTrue(E == ERR_OK && D.THS.HeadingTrue == (uint16_t)NMEA0183_NO_VALUE && D.THS.Mode == 'V', L"THS without heading: no value");
        }

        TEST_METHOD(Test_Instruments)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("WIMDA,29.7544,I,1.0076,B,25.6,C,26.5,C,,,17.2,C,270.5,T,270.5,M,10.3,N,5.3,M");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_MDA, L"MDA (error 0x?)");
          Assert::IsTrue(D.MDA.PressureInches == 297544 && D.MDA.PressureBars == 10076 && D.MDA.AirTemperature == 2560 && D.MDA.WaterTemperature == 2650 && D.MDA.DewPoint == 1720, L"MDA: pressures and temperatures");
          Assert::IsTrue(D.MDA.RelativeHumidity == (uint32_t)NMEA0183_NO_VALUE && D.MDA.AbsoluteHumidity == (uint32_t)NMEA0183_NO_VALUE, L"MDA: no humidity");
          Assert::IsTrue(D.MDA.WindDirectionTrue == 27050 && D.MDA.WindDirectionMagnetic == 27050 && D.MDA.WindSpeedKnots == 1030 && D.MDA.WindSpeedMS == 530, L"MDA: wind");
          DECODE("WIMDA,29.7544,I,1.0076,B,-5.6,C,,C,45.5,,-7.2,C,,T,,M,,N,,M");
          Assert::IsTrue(E == ERR_OK && D.MDA.AirTemperature == -560 && D.MDA.WaterTemperature == NMEA0183_NO_VALUE_S32 && D.MDA.DewPoint == -720 && D.MDA.RelativeHumidity == 4550 && D.MDA.WindSpeedMS == (uint32_t)NMEA0183_NO_VALUE, L"MDA with negative temperatures and empty fields (error 0x?)");
          DECODE("WIMDA,29.7544,I,1.0076,B,25.6,C");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"MDA cut after the air temperature: ERR__PARSE_ERROR");
          DECODE("WIMDA,29.7544,I,1.0076,B,25.6,C,26.5,C,60.25,12.5,17.2,C,270.5,T,270.5,M,10.3,N,5.3,M");
          Assert::IsTrue(E == ERR_OK && D.MDA.RelativeHumidity == 6025 && D.MDA.AbsoluteHumidity == 1250, L"MDA with the relative and absolute humidity (error 0x?)");

          DECODE("WIMWD,046.,T,046.,M,10.1,N,5.2,M");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_MWD && D.MWD.DirectionTrue == 4600 && D.MWD.DirectionMagnetic == 4600 && D.MWD.SpeedKnots == 1010 && D.MWD.SpeedMS == 520, L"MWD (error 0x?)");
          DECODE("IIVWR,75,R,1.0,N,0.51,M,1.85,K");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VWR && D.VWR.WindAngle == 7500 && D.VWR.Side == 'R' && D.VWR.SpeedKnots == 100 && D.VWR.SpeedMS == 51 && D.VWR.SpeedKmHr == 185, L"VWR (error 0x?)");
          DECODE("IIVPW,4.5,N,-2.3,M");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VPW && D.VPW.SpeedKnots == 450 && D.VPW.SpeedMS == -230, L"VPW (error 0x?)");

          DECODE("VDVBW,1.2,-0.4,A,1.5,0.1,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VBW && D.VBW.WaterSpeedLongitudinal == 120 && D.VBW.WaterSpeedTransverse == -40 && D.VBW.WaterSpeedStatus == 'A' && D.VBW.GroundSpeedLongitudinal == 150 && D.VBW.GroundSpeedTransverse == 10 && D.VBW.GroundSpeedStatus == 'A', L"VBW (error 0x?)");
          Assert::IsTrue(D.VBW.SternWaterSpeed == NMEA0183_NO_VALUE_S32 && D.VBW.SternWaterSpeedStatus == ' ' && D.VBW.SternGroundSpeed == NMEA0183_NO_VALUE_S32 && D.VBW.SternGroundSpeedStatus == ' ', L"VBW without the stern speeds");
          DECODE("VDVBW,1.2,-0.4,A,1.5,0.1,V,0.3,A,-0.2,V");
          Assert::IsTrue(E == ERR_OK && D.VBW.GroundSpeedStatus == 'V' && D.VBW.SternWaterSpeed == 30 && D.VBW.SternWaterSpeedStatus == 'A' && D.VBW.SternGroundSpeed == -20 && D.VBW.SternGroundSpeedStatus == 'V', L"VBW with the stern speeds (error 0x?)");

          DECODE("IIVDR,10.1,T,12.3,M,1.2,N");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VDR && D.VDR.SetTrue == 1010 && D.VDR.SetMagnetic == 1230 && D.VDR.DriftKnots == 120, L"VDR (error 0x?)");
          DECODE("IIVLW,10521.3,N,0.8,N");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VLW && D.VLW.TotalWaterDistance == 1052130 && D.VLW.TripWaterDistance == 80 && D.VLW.TotalGroundDistance == (uint32_t)NMEA0183_NO_VALUE && D.VLW.TripGroundDistance == (uint32_t)NMEA0183_NO_VALUE, L"VLW without the ground distances (error 0x?)");
          DECODE("IIVLW,10521.3,N,0.8,N,20000.5,N,1.5,N");
          Assert::IsTrue(E == ERR_OK && D.VLW.TotalGroundDistance == 2000050 && D.VLW.TripGroundDistance == 150, L"VLW with the ground distances (error 0x?)");
          DECODE("IIVLW,10521.3,N,0.8,N,20000.5,N");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"VLW with only one ground distance: ERR__PARSE_ERROR");

          DECODE("HEROT,35.6,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ROT && D.ROT.RateOfTurn == 3560 && D.ROT.Status == 'A', L"ROT (error 0x?)");
          DECODE("HEROT,-0.01,A");
          Assert::IsTrue(E == ERR_OK && D.ROT.RateOfTurn == -1, L"ROT of -0.01 degree per minute is not 'no value' (?)");
          DECODE("HEROT,,V");
          Assert::IsTrue(E == ERR_OK && D.ROT.RateOfTurn == NMEA0183_NO_VALUE_S32 && D.ROT.Status == 'V', L"ROT without value");
          DECODE("IIRPM,E,1,2418.2,10.5,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RPM && D.RPM.Source == 'E' && D.RPM.SourceNumber == 1 && D.RPM.Speed == 241820 && D.RPM.Pitch == 1050 && D.RPM.Status == 'A', L"RPM (error 0x?)");
          DECODE("IIRPM,S,,-120.0,-5.0,V");
          Assert::IsTrue(E == ERR_OK && D.RPM.SourceNumber == 0xFF && D.RPM.Speed == -12000 && D.RPM.Pitch == -500 && D.RPM.Status == 'V', L"RPM astern (error 0x?)");
          DECODE("IIRSA,10.5,A,,V");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RSA && D.RSA.StarboardRudder == 1050 && D.RSA.StarboardStatus == 'A' && D.RSA.PortRudder == NMEA0183_NO_VALUE_S32 && D.RSA.PortStatus == 'V', L"RSA (error 0x?)");
          DECODE("IIRSA,-5.0,A");
          Assert::IsTrue(E == ERR_OK && D.RSA.StarboardRudder == -500 && D.RSA.PortRudder == NMEA0183_NO_VALUE_S32 && D.RSA.PortStatus == ' ', L"RSA of a single rudder (error 0x?)");
          DECODE("IIRSA,-5.0,A,4.5,A");
          Assert::IsTrue(E == ERR_OK && D.RSA.PortRudder == 450 && D.RSA.PortStatus == 'A', L"RSA of twin rudders (error 0x?)");

          DECODE("IIXDR,C,25.1,C,AIRTEMP,P,1013.5,B,BARO,A,-3.5,D,PTCH");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_XDR && D.XDR.Count == 3, L"XDR with 3 measurements (error 0x?, count ?)");
          Assert::IsTrue(D.XDR.Measurement[0].Type == 'C' && D.XDR.Measurement[0].Value == 25100 && D.XDR.Measurement[0].Unit == 'C' && IsStr(D.XDR.Measurement[0].Name, "AIRTEMP"), L"XDR: temperature");
          Assert::IsTrue(D.XDR.Measurement[1].Type == 'P' && D.XDR.Measurement[1].Value == 1013500 && D.XDR.Measurement[1].Unit == 'B' && IsStr(D.XDR.Measurement[1].Name, "BARO"), L"XDR: pressure");
          Assert::IsTrue(D.XDR.Measurement[2].Type == 'A' && D.XDR.Measurement[2].Value == -3500 && D.XDR.Measurement[2].Unit == 'D' && IsStr(D.XDR.Measurement[2].Name, "PTCH"), L"XDR: angle");
          DECODE("IIXDR,");
          Assert::IsTrue(E == ERR_OK && D.XDR.Count == 0, L"XDR without measurement (error 0x?)");
          DECODE("IIXDR,C,,C,AIRTEMP");
          Assert::IsTrue(E == ERR_OK && D.XDR.Count == 1 && D.XDR.Measurement[0].Value == NMEA0183_NO_VALUE_S32, L"XDR with an empty value: no value");
          DECODE("IIXDR,C,1,C,A,C,2,C,B,C,3,C,C,C,4,C,D,C,5,C,E,C,6,C,F,C,7,C,G");
          Assert::IsTrue(E == ERR_OK && D.XDR.Count == NMEA0183_XDR_MEASUREMENT_MAX_COUNT && D.XDR.Measurement[NMEA0183_XDR_MEASUREMENT_MAX_COUNT - 1].Value == 6000, L"XDR with 7 measurements: the first ? are kept (error 0x?, count ?)");
          DECODE("IIXDR,C,25.1,C");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"XDR with an incomplete measurement: ERR__PARSE_ERROR");
          DECODE("IIXDR,C,25.1,C,AIRTEMPXXXXXXXXXXXXXXXXX");
          Assert::IsTrue(E == ERR_OK && strlen(D.XDR.Measurement[0].Name) == NMEA0183_XDR_NAME_MAX_SIZE - 1, L"XDR with an ID too long: truncated");
        }

        TEST_METHOD(Test_Ais)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          const char* const Vdm = "!AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0*24";
          memset(&D, 0xAA, sizeof(D));
          E = NMEA0183_ProcessLine(Vdm, &D);
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VDM && D.TalkerID == NMEA0183_AI && D.ParseIsValid, L"VDM (error 0x?)");
          Assert::IsTrue(D.VDM.TotalFragments == 1 && D.VDM.FragmentNumber == 1 && D.VDM.SequentialID == 0xFF && D.VDM.Channel == 'A' && D.VDM.FillBits == 0 && IsStr(D.VDM.Payload, "13u?etPv2;0n:dDPwUM1U1Cb069D"), L"VDM: fields");
          Assert::IsTrue(NMEA0183_VDMgetBits(&D.VDM, 0, 6) == 1, L"AIS message type 1");
          Assert::IsTrue(NMEA0183_VDMgetBits(&D.VDM, 8, 30) == 265547250u, L"AIS MMSI 265547250");
          Assert::IsTrue(NMEA0183_VDMgetBits(&D.VDM, 50, 10) == 139u, L"AIS speed over ground 13.9 knots");
          Assert::IsTrue(NMEA0183_VDMgetBits(&D.VDM, 0, 32) == 0x043F4FB7u, L"the first 32 bits of the message (0x?)");
          Assert::IsTrue(NMEA0183_VDMgetBits(&D.VDM, 160, 8) == 0x54u && NMEA0183_VDMgetBits(&D.VDM, 160, 16) == 0x5400u, L"the bits after the end of the payload (168 bits) are 0");
          Assert::IsTrue(NMEA0183_VDMgetBits(&D.VDM, 0, 0) == 0 && NMEA0183_VDMgetBits(&D.VDM, 0, 40) == NMEA0183_VDMgetBits(&D.VDM, 0, 32), L"no bit: 0 ; more than 32 bits: 32");

          memset(&D, 0xAA, sizeof(D));
          E = NMEA0183_ProcessLine(MakeAisFrame("AIVDO,2,1,3,B,15M67FC000G?ufbE`FepT@3n00Sa,0"), &D);
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VDO && D.VDO.TotalFragments == 2 && D.VDO.SequentialID == 3 && D.VDO.Channel == 'B', L"VDO of the first of 2 sentences (error 0x?)");
          E = NMEA0183_ProcessLine(MakeAisFrame("AIVDM,2,2,3,B,;;;;;;;;;;;;;;,2"), &D);
          Assert::IsTrue(E == ERR_OK && D.VDM.FragmentNumber == 2 && D.VDM.FillBits == 2, L"VDM of the second of 2 sentences (error 0x?)");

          // '$' and '!' are not interchangeable
          E = NMEA0183_ProcessLine(MakeFrame("AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0"), &D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN, L"VDM with '$': unknown sentence");
          E = NMEA0183_ProcessLine(MakeAisFrame("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,"), &D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT && D.SentenceID == NMEA0183_UNKNOWN && D.Frame[0] == '!', L"GGA with '!': unknown sentence, the frame is kept");
          E = NMEA0183_ProcessLine(MakeAisFrame("AIZZZ,1,1,,A,0"), &D);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT, L"encapsulation sentence not supported: unknown");

          // By the character decoder
          NMEA0183decoder N;
          for (const char* p = Vdm; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
          Assert::IsTrue(!N.IsFrameReadyToProcess(), L"VDM without end: not ready");
          (void)N.AddReceivedCharacter('\r'); (void)N.AddReceivedCharacter('\n');
          Assert::IsTrue(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR_OK && D.SentenceID == NMEA0183_VDM && NMEA0183_VDMgetBits(&D.VDM, 8, 30) == 265547250u, L"VDM by the character decoder");
          // A '!' in the frame that is being received is a character of the frame
          const char* Txt = MakeFrame("GPTXT,01,01,02,HELLO!");
          for (const char* p = Txt; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
          (void)N.AddReceivedCharacter('\r');
          Assert::IsTrue(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR_OK && D.SentenceID == NMEA0183_TXT && IsStr(D.TXT.TextMessage, "HELLO!"), L"TXT with a '!': decoded");
          // A '$' frame followed by a '!' frame
          const char* Gll = MakeFrame("GPGLL,,,,,,V,N");
          for (const char* p = Gll; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
          for (const char* p = Vdm; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p); // The GLL has no end: the '!' is in the frame, the CRC is bad
          (void)N.AddReceivedCharacter('\r');
          Assert::IsTrue(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR__CRC_ERROR, L"a '!' in a frame without end: the frame is refused");
          for (const char* p = Vdm; *p != '\0'; ++p) (void)N.AddReceivedCharacter(*p);
          (void)N.AddReceivedCharacter('\n');
          Assert::IsTrue(N.IsFrameReadyToProcess() && N.ProcessFrame(&D) == ERR_OK && D.SentenceID == NMEA0183_VDM, L"a VDM after the refused frame: decoded");
        }

        TEST_METHOD(Test_SentenceEnd)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          char Body[200];
          bool AllValid = true, AllRefused = true, CutOk = true;
          for (size_t i = 0; i < sizeof(ValidBodies) / sizeof(ValidBodies[0]); ++i)
          {
            DECODE(ValidBodies[i]);
            if (E != ERR_OK) { AllValid = false;  }
            snprintf(Body, sizeof(Body), "%s,9", ValidBodies[i]);   // A field too many after the end of the sentence
            DECODE(Body);
            if (E != ERR__PARSE_ERROR) { AllRefused = false;  }
            for (size_t len = 0; len < strlen(ValidBodies[i]); ++len)   // Frame cut at each position: no crash, and the result of the parse is the error returned
            {
              memcpy(Body, ValidBodies[i], len); Body[len] = '\0';
              DECODE(Body);
              if (D.ParseIsValid != (E == ERR_OK)) CutOk = false;
            }
          }
          Assert::IsTrue(AllValid, L"all the sentences added are decoded");
          Assert::IsTrue(AllRefused, L"a field after the last one of the sentence: ERR__PARSE_ERROR");
          Assert::IsTrue(CutOk, L"a frame cut at any position: ParseIsValid is the result of the parse");
          memset(&D, 0xAA, sizeof(D));
          E = NMEA0183_ProcessLine(MakeAisFrame("AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0,9"), &D);
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"VDM with a field too many: ERR__PARSE_ERROR");
        }

        TEST_METHOD(Test_SignedNoValue)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,-0.01,M,-0.01,M");
          Assert::IsTrue(E == ERR_OK && D.GGA.Altitude == -1 && D.GGA.GeoidSeparation == -1, L"GGA with an altitude and a geoid separation of -0.01 m: -1, -1 (?, ?)");
          DECODE("GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,,M,,M");
          Assert::IsTrue(E == ERR_OK && D.GGA.Altitude == NMEA0183_NO_VALUE_S32 && D.GGA.GeoidSeparation == NMEA0183_NO_VALUE_S32, L"GGA with an empty altitude and an empty geoid separation: no value");
          DECODE("IIMTW,-0.01,C");
          Assert::IsTrue(E == ERR_OK && D.MTW.WaterTemp == -1, L"MTW of -0.01 degree: -1");
          DECODE("IIMTW,,C");
          Assert::IsTrue(E == ERR_OK && D.MTW.WaterTemp == NMEA0183_NO_VALUE_S16, L"MTW without value: no value");
          DECODE("GPZDA,201530.00,04,07,2002,-01,00");
          Assert::IsTrue(E == ERR_OK && D.ZDA.LocalZoneHour == -1 && D.ZDA.LocalZoneMinute == 0, L"ZDA with a time zone of -1 hour (?:?)");
          DECODE("GPZDA,201530.00,04,07,2002,-00,30");
          Assert::IsTrue(E == ERR_OK && D.ZDA.LocalZoneHour == 0 && D.ZDA.LocalZoneMinute == -30, L"ZDA with a time zone of -00:30");
          DECODE("GPZDA,201530.00,04,07,2002,,");
          Assert::IsTrue(E == ERR_OK && D.ZDA.LocalZoneHour == NMEA0183_NO_VALUE_S8 && D.ZDA.LocalZoneMinute == NMEA0183_NO_VALUE_S8, L"ZDA without time zone: no value");
          DECODE("GPZDA,201530.00,04,07,2002,-00,");
          Assert::IsTrue(E == ERR_OK && D.ZDA.LocalZoneMinute == NMEA0183_NO_VALUE_S8, L"ZDA of -00 hour and no minute: no value");
          DECODE("GPAPB,A,A,,L,N,V,V,011,M,DEST,011,M,011,M");
          Assert::IsTrue(E == ERR_OK && D.APB.MagnitudeXTE == NMEA0183_NO_VALUE_S32, L"APB without cross-track error: no value");
          DECODE("GPAPB,A,A,-0.0001,L,N,V,V,011,M,DEST,011,M,011,M");
          Assert::IsTrue(E == ERR_OK && D.APB.MagnitudeXTE == -1, L"APB with a cross-track error of -0.0001: -1");
        }

        TEST_METHOD(Test_ConversionSign)
        {
          NMEA0183_Coordinate C; NMEA0183_DegreeMinute Dm; NMEA0183_DegreeMinuteSeconds Dms; double Dd;

          // A coordinate in the south: -61 deg 7.788' (the degree is negative, the minute positive), and the reverse conversion gives the same value
          C.Direction = 'S'; C.Degree = 61; C.Minute = 77880000;
          Assert::IsTrue(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && Dm.Degree == -61 && Near(Dm.Minute, 7.788), L"S 61 deg 7.788: -61 deg 7.788' (? ?)");
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, -61.1298), L"-61 deg 7.788' to degree: -61.1298 (?)");
          Assert::IsTrue(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == -61 && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-6, L"S 61 deg 7.788: -61 deg 7' 47.28\"");
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, -61.1298), L"-61 deg 7' 47.28\" to degree: -61.1298 (?)");
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegreeMinuteSeconds(&Dm, &Dms) == ERR_OK && Dms.Degree == -61 && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-6, L"-61 deg 7.788' to degrees minutes seconds");
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == -61 && Near(Dm.Minute, 7.788), L"-61 deg 7' 47.28\" to degrees minutes");
          Assert::IsTrue(NMEA0183_DegreeToDegreeMinute(-61.1298, &Dm) == ERR_OK && Dm.Degree == -61 && fabs(Dm.Minute - 7.788) < 1e-6, L"-61.1298 to degrees minutes: -61 deg 7.788' (? ?)");
          Assert::IsTrue(NMEA0183_DegreeToDegreeMinuteSeconds(-61.1298, &Dms) == ERR_OK && Dms.Degree == -61 && Dms.Minute == 7 && fabs(Dms.Seconds - 47.28) < 1e-6, L"-61.1298 to degrees minutes seconds");

          // A coordinate between -1 and 0 degree: the sign is on the minute
          C.Direction = 'W'; C.Degree = 0; C.Minute = 300000000;
          Assert::IsTrue(NMEA0183_CoordinateToDegree(&C, &Dd) == ERR_OK && Near(Dd, -0.5), L"W 0 deg 30': -0.5 degree");
          Assert::IsTrue(NMEA0183_CoordinateToDegreeMinute(&C, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -30.0), L"W 0 deg 30': 0 deg -30' (? ?)");
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, -0.5), L"0 deg -30' to degree: -0.5");
          Assert::IsTrue(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == -30 && Dms.Seconds == 0.0, L"W 0 deg 30': 0 deg -30' 0\" (? ? ?)");
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, -0.5), L"0 deg -30' 0\" to degree: -0.5");
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegreeMinuteSeconds(&Dm, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == -30, L"0 deg -30' to degrees minutes seconds");
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -30.0), L"0 deg -30' 0\" to degrees minutes");
          Assert::IsTrue(NMEA0183_DegreeToDegreeMinute(-0.5, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -30.0), L"-0.5 to degrees minutes: 0 deg -30'");
          Assert::IsTrue(NMEA0183_DegreeToDegreeMinuteSeconds(-0.5, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == -30, L"-0.5 to degrees minutes seconds: 0 deg -30' 0\"");

          // A coordinate of 30 seconds: the sign is on the seconds
          C.Direction = 'S'; C.Degree = 0; C.Minute = 5000000; // 0 deg 0.5' = 30"
          Assert::IsTrue(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && fabs(Dms.Seconds + 30.0) < 1e-6, L"S 0 deg 0.5': 0 deg 0' -30\" (?)");
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, -30.0 / 3600.0), L"0 deg 0' -30\" to degree");
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, -0.5), L"0 deg 0' -30\" to degrees minutes: 0 deg -0.5'");
          Assert::IsTrue(NMEA0183_DegreeToDegreeMinuteSeconds(-30.0 / 3600.0, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && fabs(Dms.Seconds + 30.0) < 1e-6, L"-30\" to degrees minutes seconds");

          // Positive values and the values that are all negative (-61 deg -7.788') are the same
          Dm.Degree = -61; Dm.Minute = -7.788;
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, -61.1298), L"-61 deg -7.788' is -61.1298 too");
          Dm.Degree = 61; Dm.Minute = 7.788;
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, 61.1298), L"61 deg 7.788' = 61.1298");

          // The positive values around 0 are not negative
          Dm.Degree = 0; Dm.Minute = 30.0;
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegree(&Dm, &Dd) == ERR_OK && Near(Dd, 0.5), L"0 deg 30' = +0.5");
          Dms.Degree = 0; Dms.Minute = 0; Dms.Seconds = 30.0;
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, 30.0 / 3600.0), L"0 deg 0' 30\" = +30\"");
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegreeMinute(&Dms, &Dm) == ERR_OK && Dm.Degree == 0 && Near(Dm.Minute, 0.5), L"0 deg 0' 30\" to degrees minutes: 0 deg 0.5'");
          Dms.Degree = 0; Dms.Minute = 5; Dms.Seconds = 0.0;
          Assert::IsTrue(NMEA0183_DegreeMinuteSecondsToDegree(&Dms, &Dd) == ERR_OK && Near(Dd, 5.0 / 60.0), L"0 deg 5' 0\" = +5'");
          Dm.Degree = 0; Dm.Minute = 0.0;
          Assert::IsTrue(NMEA0183_DegreeMinuteToDegreeMinuteSeconds(&Dm, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && Dms.Seconds == 0.0, L"0 deg 0' to degrees minutes seconds");
          C.Direction = 'N'; C.Degree = 0; C.Minute = 5000000;
          Assert::IsTrue(NMEA0183_CoordinateToDegreeMinuteSeconds(&C, &Dms) == ERR_OK && Dms.Degree == 0 && Dms.Minute == 0 && fabs(Dms.Seconds - 30.0) < 1e-6, L"N 0 deg 0.5': 0 deg 0' +30\"");
          Assert::IsTrue(NMEA0183_DegreeToDegreeMinute(32768.0, &Dm) == ERR__NO_DATA_AVAILABLE && NMEA0183_DegreeToDegreeMinuteSeconds(-32768.0, &Dms) == ERR__NO_DATA_AVAILABLE, L"32768 degrees do not fit in the 16 bits of the degree");
          Assert::IsTrue(NMEA0183_DegreeToDegreeMinute(32767.5, &Dm) == ERR_OK && Dm.Degree == 32767, L"32767.5 degrees fit");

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
          Assert::IsTrue(RoundTripOk, L"degrees -> degrees minutes (seconds) -> degrees: same value on a range of values");

          Assert::IsTrue(NMEA0183_DegreeToDegreeMinute(INFINITY, &Dm) == ERR__NO_DATA_AVAILABLE && NMEA0183_DegreeToDegreeMinuteSeconds(1.0e9, &Dms) == ERR__NO_DATA_AVAILABLE && NMEA0183_DegreeToDegreeMinute(NAN, &Dm) == ERR__NO_DATA_AVAILABLE, L"infinite, too big and NaN degrees: ERR__NO_DATA_AVAILABLE");
        }

        TEST_METHOD(Test_YearAndGps)
        {
          Assert::IsTrue(NMEA0183_YearToFullYear(94) == 1994 && NMEA0183_YearToFullYear(80) == 1980 && NMEA0183_YearToFullYear(99) == 1999, L"years 80 to 99: 1980 to 1999");
          Assert::IsTrue(NMEA0183_YearToFullYear(0) == 2000 && NMEA0183_YearToFullYear(26) == 2026 && NMEA0183_YearToFullYear(79) == 2079, L"years 00 to 79: 2000 to 2079");
          Assert::IsTrue(NMEA0183_YearToFullYear(2002) == 2002 && NMEA0183_YearToFullYear(100) == 100 && NMEA0183_YearToFullYear(0xFFFF) == 0xFFFF, L"a full year or no value is not changed");

          GPSdecoder G;
          FeedFrame(G, "GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,230394,003.1,W");
          Assert::IsTrue(G.IsNewDateAvailable() && G.GetDate().Year == 1994 && G.GetDate().Month == 3 && G.GetDate().Day == 23, L"RMC of 1994: year 1994");
          FeedFrame(G, "GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,151126,003.1,W");
          Assert::IsTrue(G.IsNewDateAvailable() && G.GetDate().Year == 2026, L"RMC of 2026: year 2026 (?)");
          FeedFrame(G, "GPZDA,201530.00,04,07,2002,00,00");
          Assert::IsTrue(G.IsNewDateAvailable() && G.GetDate().Year == 2002, L"ZDA: year 2002");
          FeedFrame(G, "GPRMC,,V,,,,,,,,,,N");
          Assert::IsTrue(!G.IsNewDateAvailable(), L"RMC without date: no new date");

          // GNS
          GPSdecoder H;
          FeedFrame(H, "GNGNS,103600.01,5114.51176,S,00012.29380,W,ANNN,07,1.18,111.5,45.6,,,V");
          Assert::IsTrue(H.IsNewTimeAvailable() && H.GetTime().Hour == 10 && H.GetTime().Minute == 36 && H.GetTime().MilliS == 10, L"GNS: time");
          Assert::IsTrue(H.IsNewLatitudeAvailable() && fabs(H.GetLatitudeInDegree() + 51.241863) < 1e-6 && H.IsNewLongitudeAvailable() && fabs(H.GetLongitudeInDegree() + 0.204897) < 1e-6, L"GNS: position south and west is negative (? ?)");
          Assert::IsTrue(H.IsNewAltitudeAvailable() && fabs(H.GetAltitudeInMeter() - 111.5) < 1e-9 && H.IsNewHDOPAvailable() && fabs(H.GetHDOP() - 1.18) < 1e-9, L"GNS: altitude and HDOP");
          FeedFrame(H, "GNGNS,103601.00,5114.51176,S,00012.29380,W,ANNN,07,1.18,-0.01,45.6,,,V");
          Assert::IsTrue(H.IsNewAltitudeAvailable() && fabs(H.GetAltitudeInMeter() + 0.01) < 1e-9, L"GNS: altitude of -0.01 m is available (?)");
          FeedFrame(H, "GNGNS,103602.00,5114.51176,S,00012.29380,W,ANNN,07,1.18,,45.6,,,V");
          Assert::IsTrue(!H.IsNewAltitudeAvailable() && isnan(H.GetAltitudeInMeter()), L"GNS without altitude: not available");

          // Latitude of the GPS class between -1 and 0 degree
          FeedFrame(H, "GPGLL,0030.0000,S,00012.2938,W,161229.487,A,A");
          NMEA0183_DegreeMinute Lat = H.GetLatitudeInDegreeMinute();
          Assert::IsTrue(fabs(H.GetLatitudeInDegree() + 0.5) < 1e-9 && Lat.Degree == 0 && fabs(Lat.Minute + 30.0) < 1e-6, L"latitude of 30' south: -0.5 degree, 0 deg -30' (? ?)");
          FeedFrame(H, "GPGLL,3723.2475,S,12158.3416,W,161229.487,A,A");
          Lat = H.GetLatitudeInDegreeMinute();
          Assert::IsTrue(Lat.Degree == -37 && fabs(Lat.Minute - 23.2475) < 1e-6, L"latitude of the south in degrees minutes: -37 deg 23.2475' (? ?)");
        }

        TEST_METHOD(Test_Talkers)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("BDGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,");
          Assert::IsTrue(E == ERR_OK && D.TalkerID == NMEA0183_BD && D.SentenceID == NMEA0183_GGA, L"GGA of the BeiDou talker 'BD' (error 0x?)");
          DECODE("IIMWV,214.8,R,0.1,K,A");
          Assert::IsTrue(E == ERR_OK && D.TalkerID == NMEA0183_II && D.SentenceID == NMEA0183_MWV, L"MWV of the integrated instrumentation 'II'");
          DECODE("ZZMWV,214.8,R,0.1,K,A");
          Assert::IsTrue(E == ERR_OK && D.TalkerID == (eNMEA0183_TalkerID)NMEA0183_TALKER_ID('Z', 'Z'), L"MWV of a talker that is not in the list is decoded too");
          Assert::IsTrue(NMEA0183_WI == NMEA0183_TALKER_ID('W', 'I') && NMEA0183_HC == NMEA0183_TALKER_ID('H', 'C') && NMEA0183_SD == NMEA0183_TALKER_ID('S', 'D') && NMEA0183_YX == NMEA0183_TALKER_ID('Y', 'X'), L"talker IDs");
        }

        // Formats of the other versions: WCV without mode, TTM without time and acquisition, sentence status flag of HSC and FSI
        TEST_METHOD(Test_OtherVersions)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("GPWCV,1.50,N,WPT");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_WCV && D.WCV.Velocity == 150 && IsStr(D.WCV.WaypointID, "WPT") && D.WCV.ModeIndicator == ' ', L"WCV before NMEA 2.30: no mode (error 0x?)");
          DECODE("GPWCV,1.50,N,WPT,D");
          Assert::IsTrue(E == ERR_OK && D.WCV.ModeIndicator == 'D', L"WCV with the mode (error 0x?)");
          DECODE("GPWCV,1.50,N,WPT,");
          Assert::IsTrue(E == ERR_OK && D.WCV.ModeIndicator == ' ', L"WCV with an empty mode (error 0x?)");
          DECODE("GPWCV,1.50,N");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"WCV without waypoint: ERR__PARSE_ERROR");

          DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,R");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TTM && D.TTM.TargetNumber == 11 && D.TTM.TimeToCPA == -2020 && D.TTM.Status == 'Q' && D.TTM.Reference == 'R', L"TTM of an older talker (error 0x?)");
          Assert::IsTrue(D.TTM.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.Minute == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.Second == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Acquisition == ' ', L"TTM of an older talker: no time, no acquisition");
          DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,");
          Assert::IsTrue(E == ERR_OK && D.TTM.Reference == ' ' && D.TTM.Acquisition == ' ', L"TTM of an older talker with an empty reference (error 0x?)");
          DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,R,175550.00,M");
          Assert::IsTrue(E == ERR_OK && D.TTM.Time.Hour == 17 && D.TTM.Time.Second == 50 && D.TTM.Acquisition == 'M', L"TTM with the time and the acquisition (error 0x?)");
          DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q,R,175550.00");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TTM with the time but no acquisition: ERR__PARSE_ERROR");
          DECODE("RATTM,11,25.30,13.70,T,7.00,20.00,T,10.10,-20.20,N,NAME,Q");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TTM without the reference field: ERR__PARSE_ERROR");

          DECODE("FTHSC,172.5,T,170.1,M");
          Assert::IsTrue(E == ERR_OK && D.HSC.Status == ' ', L"HSC without status flag (error 0x?)");
          DECODE("FTHSC,172.5,T,170.1,M,C");
          Assert::IsTrue(E == ERR_OK && D.HSC.HeadingTrue == 17250 && D.HSC.HeadingMagnetic == 17010 && D.HSC.Status == 'C', L"HSC command (error 0x?)");
          DECODE("FTHSC,,,,,R");
          Assert::IsTrue(E == ERR_OK && D.HSC.Status == 'R', L"HSC with only the status flag (error 0x?)");
          DECODE("FTHSC,172.5,T,170.1,M,C,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"HSC with a field after the status flag: ERR__PARSE_ERROR");

          DECODE("CTFSI,020230,026140,m,5");
          Assert::IsTrue(E == ERR_OK && D.FSI.Status == ' ', L"FSI without status flag (error 0x?)");
          DECODE("CTFSI,020230,026140,m,5,R");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_FSI && D.FSI.TxFrequency == 20230000u && D.FSI.PowerLevel == '5' && D.FSI.Status == 'R', L"FSI report (error 0x?)");
          DECODE("CTFSI,,,,,");
          Assert::IsTrue(E == ERR_OK && D.FSI.PowerLevel == ' ' && D.FSI.Status == ' ', L"FSI with all fields empty (error 0x?)");
          DECODE("CTFSI,020230,026140,m,5,R,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"FSI with a field after the status flag: ERR__PARSE_ERROR");
        }
    };
}
