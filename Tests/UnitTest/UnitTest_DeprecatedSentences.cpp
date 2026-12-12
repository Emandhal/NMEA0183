// Unit tests of the NMEA0183 library for Visual Studio (CppUnitTest): other sentences not recommended for new designs
// Same tests as the ones of the bench (Tests/test_NMEA0183_Deprecated.cpp)
#include "pch.h"
#include "CppUnitTest.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace NMEA0183test
{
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

    // One frame of each sentence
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


    TEST_CLASS(Deprecated_Sentences)
    {
    public:

        // Autopilot and waypoints: APA, BER, BPI, WDC, WDR, WFM, WNR
        TEST_METHOD(Test_DeprecatedAutopilot)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIAPA,A,V,0.105,R,N,A,V,011.25,M,DEST1");
          Assert::IsTrue(DECODED(NMEA0183_APA), L"APA decoded (error 0x?)");
          Assert::IsTrue((D.APA.Status == 'A') && (D.APA.CycleLockStatus == 'V'), L"APA warning flags");
          Assert::IsTrue((D.APA.MagnitudeXTE == 105u) && (D.APA.DirectionSteer == 'R'), L"APA cross-track error");
          Assert::IsTrue((D.APA.ArrivalStatus == 'A') && (D.APA.PerpendicularStatus == 'V'), L"APA arrival status");
          Assert::IsTrue((D.APA.BearingMagnetic == 1125u) && IsStr(D.APA.WaypointID, "DEST1"), L"APA bearing and waypoint");

          DECODE("IIBER,220516,4917.24,N,12309.57,W,213.8,T,218.0,M,4.6,N,POINTB");
          Assert::IsTrue(DECODED(NMEA0183_BER), L"BER decoded (error 0x?)");
          Assert::IsTrue(IsTime(D.BER.Time, 22, 5, 16), L"BER time");
          Assert::IsTrue(IsCoord(D.BER.WaypointLat, 49, 172400000u, 'N') && IsCoord(D.BER.WaypointLong, 123, 95700000u, 'W'), L"BER position");
          Assert::IsTrue((D.BER.BearingTrue == 21380u) && (D.BER.BearingMagnetic == 21800u) && (D.BER.Distance == 460u), L"BER bearings and distance");
          Assert::IsTrue(IsStr(D.BER.WaypointID, "POINTB") && (D.BER.FAAmode == ' '), L"BER waypoint, no mode");

          DECODE("IIBPI,081530,4807.038,S,01131.000,E,10.5,T,12.0,M,100.25,N,POINTP");
          Assert::IsTrue(DECODED(NMEA0183_BPI), L"BPI decoded (error 0x?)");
          Assert::IsTrue(IsTime(D.BPI.Time, 8, 15, 30) && IsCoord(D.BPI.WaypointLat, 48, 70380000u, 'S') && IsCoord(D.BPI.WaypointLong, 11, 310000000u, 'E'), L"BPI time and position");
          Assert::IsTrue((D.BPI.BearingTrue == 1050u) && (D.BPI.BearingMagnetic == 1200u) && (D.BPI.Distance == 10025u) && IsStr(D.BPI.WaypointID, "POINTP"), L"BPI bearings, distance and waypoint");

          DECODE("IIWDC,12.5,N,WPT9");
          Assert::IsTrue(DECODED(NMEA0183_WDC) && (D.WDC.Distance == 1250u) && IsStr(D.WDC.WaypointID, "WPT9"), L"WDC decoded (error 0x?)");
          DECODE("IIWDR,7.25,N,WPT3");
          Assert::IsTrue(DECODED(NMEA0183_WDR) && (D.WDR.Distance == 725u) && IsStr(D.WDR.WaypointID, "WPT3"), L"WDR decoded (error 0x?)");
          DECODE("IIWDC,12.5,K,WPT9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"WDC with a wrong unit: ERR__PARSE_ERROR");

          DECODE("IIWFM,A");
          Assert::IsTrue(DECODED(NMEA0183_WFM) && (D.WFM.Mode == 'A'), L"WFM decoded (error 0x?)");

          DECODE("IIWNR,10.5,N,19.45,K,TOWP,FROMWP");
          Assert::IsTrue(DECODED(NMEA0183_WNR), L"WNR decoded (error 0x?)");
          Assert::IsTrue((D.WNR.DistanceNM == 1050u) && (D.WNR.DistanceKm == 1945u) && IsStr(D.WNR.ToWaypointID, "TOWP") && IsStr(D.WNR.FromWaypointID, "FROMWP"), L"WNR fields");
        }

        // Rnn: Routes. The two last characters of the address are the number of the route
        TEST_METHOD(Test_DeprecatedRoutes)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIR07,WPA,WPB,WPC");
          Assert::IsTrue(DECODED(NMEA0183_RNN), L"R07 decoded (error 0x?)");
          Assert::IsTrue((D.RNN.RouteNumber == 7u) && (D.RNN.WaypointsCount == 3u), L"R07: route number and count");
          Assert::IsTrue(IsStr(D.RNN.Waypoints[0], "WPA") && IsStr(D.RNN.Waypoints[1], "WPB") && IsStr(D.RNN.Waypoints[2], "WPC") && IsStr(D.RNN.Waypoints[3], ""), L"R07: waypoints");

          DECODE("IIR99,W1,W2,W3,W4,W5,W6,W7,W8,W9,W10,W11,W12,W13,W14");
          Assert::IsTrue(DECODED(NMEA0183_RNN) && (D.RNN.RouteNumber == 99u) && (D.RNN.WaypointsCount == 14u) && IsStr(D.RNN.Waypoints[13], "W14"), L"R99 with 14 waypoints (error 0x?)");
          DECODE("IIR99,W1,W2,W3,W4,W5,W6,W7,W8,W9,W10,W11,W12,W13,W14,W15");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"Rnn with 15 waypoints: ERR__PARSE_ERROR");

          DECODE("IIR00,START,,,,,,,,,,,,,END");
          Assert::IsTrue(DECODED(NMEA0183_RNN) && (D.RNN.RouteNumber == 0u) && (D.RNN.WaypointsCount == 14u), L"R00 with empty fields (error 0x?)");
          Assert::IsTrue(IsStr(D.RNN.Waypoints[0], "START") && IsStr(D.RNN.Waypoints[1], "") && IsStr(D.RNN.Waypoints[13], "END"), L"R00: waypoints");

          DECODE("IIR1A,WPA");
          Assert::IsTrue(D.SentenceID == NMEA0183_UNKNOWN, L"R1A is not a route");
          DECODE("IIRPM,E,1,2400,10.5,A");
          Assert::IsTrue(D.SentenceID == NMEA0183_RPM, L"RPM is not a route");
        }

        // Heading: HCC, HCD, HVD, HVM
        TEST_METHOD(Test_DeprecatedHeading)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIHCC,123.4");
          Assert::IsTrue(DECODED(NMEA0183_HCC) && (D.HCC.Heading == 12340u), L"HCC decoded (error 0x?)");
          DECODE("IIHCD,101.5,M,103.0,H,1.5,E");
          Assert::IsTrue(DECODED(NMEA0183_HCD), L"HCD decoded (error 0x?)");
          Assert::IsTrue((D.HCD.HeadingMagnetic == 10150u) && (D.HCD.HeadingCompass == 10300u) && (D.HCD.Deviation.Value == 150u) && (D.HCD.Deviation.Direction == 'E'), L"HCD fields");
          DECODE("IIHVD,3.2,W");
          Assert::IsTrue(DECODED(NMEA0183_HVD) && (D.HVD.Variation.Value == 320u) && (D.HVD.Variation.Direction == 'W'), L"HVD decoded (error 0x?)");
          DECODE("IIHVM,1.25,E");
          Assert::IsTrue(DECODED(NMEA0183_HVM) && (D.HVM.Variation.Value == 125u) && (D.HVM.Variation.Direction == 'E'), L"HVM decoded (error 0x?)");
        }

        // Positions: GDA, GDF, GDP, SGD, SSF
        TEST_METHOD(Test_DeprecatedPositions)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIGDA,123519,4807.038,N,01131.000,E,WP01");
          Assert::IsTrue(DECODED(NMEA0183_GDA) && IsTime(D.GDA.Time, 12, 35, 19) && IsCoord(D.GDA.Latitude, 48, 70380000u, 'N') && IsCoord(D.GDA.Longitude, 11, 310000000u, 'E') && IsStr(D.GDA.WaypointID, "WP01"), L"GDA decoded (error 0x?)");
          DECODE("IIGDF,010203,4917.24,S,12309.57,W,WP02");
          Assert::IsTrue(DECODED(NMEA0183_GDF) && IsTime(D.GDF.Time, 1, 2, 3) && IsCoord(D.GDF.Latitude, 49, 172400000u, 'S') && IsStr(D.GDF.WaypointID, "WP02"), L"GDF decoded (error 0x?)");
          DECODE("IIGDP,235958,4917.24,N,12309.57,W,WP03");
          Assert::IsTrue(DECODED(NMEA0183_GDP) && IsTime(D.GDP.Time, 23, 59, 58) && IsCoord(D.GDP.Longitude, 123, 95700000u, 'W') && IsStr(D.GDP.WaypointID, "WP03"), L"GDP decoded (error 0x?)");

          DECODE("IISGD,0.0125,N,75.5,f");
          Assert::IsTrue(DECODED(NMEA0183_SGD) && (D.SGD.AccuracyNM == 125u) && (D.SGD.AccuracyFeet == 7550u), L"SGD decoded (error 0x?)");
          DECODE("IISSF,0.0123,N,1.5,W");
          Assert::IsTrue(DECODED(NMEA0183_SSF) && (D.SSF.LatitudeOffset == 123u) && (D.SSF.LatitudeDirection == 'N') && (D.SSF.LongitudeOffset == 15000u) && (D.SSF.LongitudeDirection == 'W'), L"SSF decoded (error 0x?)");
        }

        // Depth and water: DRU, YWP, YWS
        TEST_METHOD(Test_DeprecatedWater)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIDRU,12.34,A,-5.5,V,-75");
          Assert::IsTrue(DECODED(NMEA0183_DRU), L"DRU decoded (error 0x?)");
          Assert::IsTrue((D.DRU.Depth == 1234u) && (D.DRU.DepthStatus == 'A') && (D.DRU.TurnRate == -550) && (D.DRU.TurnStatus == 'V') && (D.DRU.ShaftRotation == -7500), L"DRU fields");
          DECODE("IIYWP,4921.5,f,1500.15,M");
          Assert::IsTrue(DECODED(NMEA0183_YWP) && (D.YWP.SpeedFeet == 492150u) && (D.YWP.SpeedMeters == 150015u), L"YWP decoded (error 0x?)");
          DECODE("IIYWS,35.1,19.4,-1.5,C,32.8,f,10.0,M");
          Assert::IsTrue(DECODED(NMEA0183_YWS), L"YWS decoded (error 0x?)");
          Assert::IsTrue((D.YWS.Salinity == 3510u) && (D.YWS.Chlorinity == 1940u) && (D.YWS.Temperature == -150) && (D.YWS.DepthFeet == 3280u) && (D.YWS.DepthMeters == 1000u), L"YWS fields");
        }

        // Weather: MHU, MMB, MTA, MWH, MWS, VWE, VWT
        TEST_METHOD(Test_DeprecatedWeather)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIMHU,65.5,10.25,-3.5,C");
          Assert::IsTrue(DECODED(NMEA0183_MHU) && (D.MHU.RelativeHumidity == 6550u) && (D.MHU.AbsoluteHumidity == 1025u) && (D.MHU.DewPoint == -350), L"MHU decoded (error 0x?)");
          DECODE("IIMMB,29.92,I,1.0132,B");
          Assert::IsTrue(DECODED(NMEA0183_MMB) && (D.MMB.PressureInches == 299200u) && (D.MMB.PressureBars == 10132u), L"MMB decoded (error 0x?)");
          DECODE("IIMTA,-12.5,C");
          Assert::IsTrue(DECODED(NMEA0183_MTA) && (D.MTA.AirTemperature == -1250), L"MTA decoded (error 0x?)");
          DECODE("IIMWH,6.6,f,2.0,M");
          Assert::IsTrue(DECODED(NMEA0183_MWH) && (D.MWH.HeightFeet == 660u) && (D.MWH.HeightMeters == 200u), L"MWH decoded (error 0x?)");
          DECODE("IIMWS,05,03");
          Assert::IsTrue(DECODED(NMEA0183_MWS) && (D.MWS.WindForce == 5u) && (D.MWS.SeaState == 3u), L"MWS decoded (error 0x?)");
          DECODE("IIVWE,87.5");
          Assert::IsTrue(DECODED(NMEA0183_VWE) && (D.VWE.Efficiency == 8750u), L"VWE decoded (error 0x?)");
          DECODE("IIVWT,045.0,L,12.5,N,6.4,M,23.2,K");
          Assert::IsTrue(DECODED(NMEA0183_VWT), L"VWT decoded (error 0x?)");
          Assert::IsTrue((D.VWT.WindAngle == 4500u) && (D.VWT.Side == 'L') && (D.VWT.SpeedKnots == 1250u) && (D.VWT.SpeedMS == 640u) && (D.VWT.SpeedKmHr == 2320u), L"VWT fields");
        }

        // Others: IMA, SNC, SPS, STC, STR, SYS, TEC, VCD, VPE, VTA, VTI
        TEST_METHOD(Test_DeprecatedOthers)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIIMA,SEA BIRD ONE,ABC1234,4807.038,N,01131.000,W,45.5,T,42.0,M,12.5,N");
          Assert::IsTrue(DECODED(NMEA0183_IMA), L"IMA decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.IMA.VesselName, "SEA BIRD ONE") && IsStr(D.IMA.CallSign, "ABC1234"), L"IMA name and call sign");
          Assert::IsTrue(IsCoord(D.IMA.Latitude, 48, 70380000u, 'N') && IsCoord(D.IMA.Longitude, 11, 310000000u, 'W'), L"IMA position");
          Assert::IsTrue((D.IMA.HeadingTrue == 4550u) && (D.IMA.HeadingMagnetic == 4200u) && (D.IMA.Speed == 1250u), L"IMA heading and speed");

          DECODE("IISNC,G");
          Assert::IsTrue(DECODED(NMEA0183_SNC) && (D.SNC.Basis == 'G'), L"SNC decoded (error 0x?)");
          DECODE("IISPS,42");
          Assert::IsTrue(DECODED(NMEA0183_SPS) && (D.SPS.Strength == 4200), L"SPS decoded (error 0x?)");
          DECODE("IISTC,120");
          Assert::IsTrue(DECODED(NMEA0183_STC) && (D.STC.TimeConstant == 120u), L"STC decoded (error 0x?)");
          DECODE("IISTR,V");
          Assert::IsTrue(DECODED(NMEA0183_STR) && (D.STR.Reference == 'V'), L"STR decoded (error 0x?)");
          DECODE("IISYS,L,,T,G,");
          Assert::IsTrue(DECODED(NMEA0183_SYS), L"SYS decoded (error 0x?)");
          Assert::IsTrue((D.SYS.LoranC == 'L') && (D.SYS.Omega == ' ') && (D.SYS.Transit == 'T') && (D.SYS.GPS == 'G') && (D.SYS.Decca == ' '), L"SYS fields");
          DECODE("IITEC,A,V,A");
          Assert::IsTrue(DECODED(NMEA0183_TEC) && (D.TEC.MaximumAngleStatus == 'A') && (D.TEC.DopplerCountStatus == 'V') && (D.TEC.IterationStatus == 'A'), L"TEC decoded (error 0x?)");
          DECODE("IIVCD,32.8,f,10.0,M,1.5,N,0.77,M");
          Assert::IsTrue(DECODED(NMEA0183_VCD) && (D.VCD.DepthFeet == 3280u) && (D.VCD.DepthMeters == 1000u) && (D.VCD.CurrentKnots == 150u) && (D.VCD.CurrentMS == 77u), L"VCD decoded (error 0x?)");
          DECODE("IIVPE,-3.5,N,-1.8,M");
          Assert::IsTrue(DECODED(NMEA0183_VPE) && (D.VPE.SpeedKnots == -350) && (D.VPE.SpeedMS == -180), L"VPE decoded (error 0x?)");
          DECODE("IIVTA,054.7,T,034.4,M,5.5,N,12.3,N");
          Assert::IsTrue(DECODED(NMEA0183_VTA) && (D.VTA.TrackTrue == 5470u) && (D.VTA.TrackMagnetic == 3440u) && (D.VTA.SpeedKnots == 550u) && (D.VTA.Distance == 1230u), L"VTA decoded (error 0x?)");
          DECODE("IIVTI,180.0,T,178.5,M,6.0,N,3.25,N");
          Assert::IsTrue(DECODED(NMEA0183_VTI) && (D.VTI.TrackTrue == 18000u) && (D.VTI.TrackMagnetic == 17850u) && (D.VTI.SpeedKnots == 600u) && (D.VTI.Distance == 325u), L"VTI decoded (error 0x?)");
        }

        // Times: ZCD, ZEV, ZFI, ZPI, ZTA, ZTE, ZTI, ZWP, ZLZ, ZZU
        TEST_METHOD(Test_DeprecatedTimes)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;

          DECODE("IIZCD,000600,-");
          Assert::IsTrue(DECODED(NMEA0183_ZCD) && (D.ZCD.InitialValue == 600u) && (D.ZCD.Control == '-'), L"ZCD decoded (error 0x?)");
          DECODE("IIZEV,123519,000500,+,WPEV");
          Assert::IsTrue(DECODED(NMEA0183_ZEV) && IsTime(D.ZEV.Time, 12, 35, 19) && IsTime(D.ZEV.InitialValue, 0, 5, 0) && (D.ZEV.Control == '+') && IsStr(D.ZEV.WaypointID, "WPEV"), L"ZEV decoded (error 0x?)");

          DECODE("IIZFI,123519,011522,WPFI");
          Assert::IsTrue(DECODED(NMEA0183_ZFI) && IsTime(D.ZFI.Time, 12, 35, 19) && IsTime(D.ZFI.Duration, 1, 15, 22) && IsStr(D.ZFI.WaypointID, "WPFI"), L"ZFI decoded (error 0x?)");
          DECODE("IIZPI,010000,020304,WPPI");
          Assert::IsTrue(DECODED(NMEA0183_ZPI) && IsTime(D.ZPI.Duration, 2, 3, 4) && IsStr(D.ZPI.WaypointID, "WPPI"), L"ZPI decoded (error 0x?)");
          DECODE("IIZTA,010000,050607,WPTA");
          Assert::IsTrue(DECODED(NMEA0183_ZTA) && IsTime(D.ZTA.Duration, 5, 6, 7) && IsStr(D.ZTA.WaypointID, "WPTA"), L"ZTA decoded (error 0x?)");
          DECODE("IIZTE,010000,080910,WPTE");
          Assert::IsTrue(DECODED(NMEA0183_ZTE) && IsTime(D.ZTE.Duration, 8, 9, 10) && IsStr(D.ZTE.WaypointID, "WPTE"), L"ZTE decoded (error 0x?)");
          DECODE("IIZTI,010000,111213,WPTI");
          Assert::IsTrue(DECODED(NMEA0183_ZTI) && IsTime(D.ZTI.Duration, 11, 12, 13) && IsStr(D.ZTI.WaypointID, "WPTI"), L"ZTI decoded (error 0x?)");
          DECODE("IIZWP,010000,141516,WPWP");
          Assert::IsTrue(DECODED(NMEA0183_ZWP) && IsTime(D.ZWP.Duration, 14, 15, 16) && IsStr(D.ZWP.WaypointID, "WPWP"), L"ZWP decoded (error 0x?)");

          DECODE("IIZLZ,123519,113519,-01");
          Assert::IsTrue(DECODED(NMEA0183_ZLZ) && IsTime(D.ZLZ.Time, 12, 35, 19) && IsTime(D.ZLZ.LocalTime, 11, 35, 19) && (D.ZLZ.ZoneDescription == -1), L"ZLZ decoded (error 0x?)");
          DECODE("IIZLZ,123519,113519,");
          Assert::IsTrue(DECODED(NMEA0183_ZLZ) && (D.ZLZ.ZoneDescription == (int8_t)NMEA0183_NO_VALUE_S8), L"ZLZ without zone (error 0x?)");
          DECODE("IIZZU,235959");
          Assert::IsTrue(DECODED(NMEA0183_ZZU) && IsTime(D.ZZU.Time, 23, 59, 59), L"ZZU decoded (error 0x?)");
        }

        TEST_METHOD(Test_DeprecatedAllSentences)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          const size_t Count = sizeof(DeprecatedFrames) / sizeof(DeprecatedFrames[0]);
          Assert::IsTrue(Count == 47u, L"47 sentences (and Rnn tested apart)");
          for (size_t z = 0; z < Count; ++z)
          {
            const char* Full = DeprecatedFrames[z].Body;
            const eNMEA0183_SentencesID ID = DeprecatedFrames[z].ID;
            char Body[200];

            DECODE(Full);
            Assert::IsTrue(DECODED(ID), L"? decoded (error 0x?)");

            size_t Length = 5;                                                    // Same sentence with all the fields empty
            memcpy(Body, Full, Length);
            for (const char* p = Full; *p != '\0'; ++p) if (*p == ',') Body[Length++] = ',';
            Body[Length] = '\0';
            DECODE(Body);
            Assert::IsTrue(E == ERR_OK, L"? with empty fields is decoded (error 0x?)");

            const bool HasOptionalMode = (ID == NMEA0183_BER) || (ID == NMEA0183_BPI); // BER and BPI share the structure of BWC: an FAA mode field is accepted
            snprintf(Body, sizeof(Body), "%s%s,9", Full, (HasOptionalMode ? ",A" : "")); // A field too many
            DECODE(Body);
            Assert::IsTrue(E == ERR__PARSE_ERROR, L"? with a field too many: ERR__PARSE_ERROR");

            bool Ok = true;                                                       // Frame cut at any position: no crash, and the result of the parse is the error returned
            for (size_t Len = 0; Len < strlen(Full); ++Len)
            {
              memcpy(Body, Full, Len); Body[Len] = '\0';
              DECODE(Body);
              if (D.ParseIsValid != (E == ERR_OK)) Ok = false;
            }
            Assert::IsTrue(Ok, L"?: frame cut at any position");

            memset(&D, 0xAA, sizeof(D));                                          // These sentences are not encapsulation sentences
            E = NMEA0183_ProcessLine(MakeFrame(Full, '!'), &D);
            Assert::IsTrue(D.SentenceID == NMEA0183_UNKNOWN, L"? with '!': unknown");
          }
        }

    };
}
