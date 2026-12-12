// Unit tests of the NMEA0183 library for Visual Studio (CppUnitTest): standard sentences added in the version 1.3.0 (AIS management, heading/track control, radar targets, routes...)
// Same tests as the ones of the bench (Tests/test_NMEA0183_Standard.cpp)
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

    //-----------------------------------------------------------------------------
    // ACA: AIS Regional Channel Assignment Message

    //-----------------------------------------------------------------------------
    // ACS: AIS Channel Management Information Source

    //-----------------------------------------------------------------------------
    // AIR: AIS Interrogation Request

    //-----------------------------------------------------------------------------
    // CUR: Water Current Layer - Multi-layer Water Current Data

    //-----------------------------------------------------------------------------
    // HMR: Heading - Monitor Receive

    //-----------------------------------------------------------------------------
    // HMS: Heading - Monitor Set

    //-----------------------------------------------------------------------------
    // HTC: Heading/Track Control Command

    //-----------------------------------------------------------------------------
    // HTD: Heading/Track Control Data

    //-----------------------------------------------------------------------------
    // LR1: Long-Range Reply with destination for function request "A"

    //-----------------------------------------------------------------------------
    // LR2: Long-Range Reply for function requests "B", "C", "E" and "F"

    //-----------------------------------------------------------------------------
    // LR3: Long-Range Reply for function request "I", "O", "P", "U" and "W"

    //-----------------------------------------------------------------------------
    // LRF: Long-Range Function

    //-----------------------------------------------------------------------------
    // LRI: Long-Range Interrogation

    //-----------------------------------------------------------------------------
    // MSK: Control for a Beacon Receiver

    //-----------------------------------------------------------------------------
    // MSS: MSK Receiver Signal Status

    //-----------------------------------------------------------------------------
    // OSD: Own Ship Data

    //-----------------------------------------------------------------------------
    // RSD: RADAR System Data

    //-----------------------------------------------------------------------------
    // RTE: Routes

    //-----------------------------------------------------------------------------
    // SFI: Scanning Frequency Information

    //-----------------------------------------------------------------------------
    // SSD: Ship Static Data

    //-----------------------------------------------------------------------------
    // STN: Multiple Data ID

    //-----------------------------------------------------------------------------
    // TLB: Target Label

    //-----------------------------------------------------------------------------
    // TLL: Target Latitude and Longitude

    //-----------------------------------------------------------------------------
    // TTM: Tracked Target Message

    //-----------------------------------------------------------------------------
    // TUT: Transmission of Multi-language Text

    //-----------------------------------------------------------------------------
    // VSD: UAIS Voyage Static Data

    //-----------------------------------------------------------------------------
    // WCV: Waypoint Closure Velocity

    //-----------------------------------------------------------------------------
    // WNC: Distance - Waypoint to Waypoint

    //-----------------------------------------------------------------------------
    // ZDL: Time and Distance to Variable Point

    TEST_CLASS(Standard_Sentences)
    {
    public:

        TEST_METHOD(Test_Std_ABK)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIABK,1234568,B,15.6,24,25");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ABK && D.ParseIsValid, L"ABK decoded (error 0x?)");
          Assert::IsTrue(D.ABK.MMSI == 1234568u, L"ABK: MMSI == 1234568u");
          Assert::IsTrue(D.ABK.Channel == 'B', L"ABK: Channel == 'B'");
          Assert::IsTrue(D.ABK.MessageID == 156, L"ABK: MessageID == 156");
          Assert::IsTrue(D.ABK.SequenceNumber == 24, L"ABK: SequenceNumber == 24");
          Assert::IsTrue(D.ABK.AckType == 25, L"ABK: AckType == 25");
          DECODE("IIABK,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ABK with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ABK.MMSI == (uint32_t)NMEA0183_NO_VALUE && D.ABK.Channel == ' ' && D.ABK.MessageID == (uint16_t)NMEA0183_NO_VALUE && D.ABK.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.ABK.AckType == (uint8_t)NMEA0183_NO_VALUE, L"ABK with empty fields: no value");
          DECODE("IIABK,1234568,B,15.6,24,25,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ABK with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIABK,1234568,B,15.6,24,25"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ABK: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_ACA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIACA,21,4917.24,N,12309.57,W,4917.24,N,12309.57,W,26,127,28,129,30,31,32,A,34,123456.78");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ACA && D.ParseIsValid, L"ACA decoded (error 0x?)");
          Assert::IsTrue(D.ACA.SequenceNumber == 21, L"ACA: SequenceNumber == 21");
          Assert::IsTrue(D.ACA.NorthEastLatitude.Direction == 'N', L"ACA: NorthEastLatitude.Direction == 'N'");
          Assert::IsTrue(D.ACA.NorthEastLatitude.Degree == 49, L"ACA: NorthEastLatitude.Degree == 49");
          Assert::IsTrue(D.ACA.NorthEastLatitude.Minute == 172400000u, L"ACA: NorthEastLatitude.Minute == 172400000u");
          Assert::IsTrue(D.ACA.NorthEastLongitude.Direction == 'W', L"ACA: NorthEastLongitude.Direction == 'W'");
          Assert::IsTrue(D.ACA.NorthEastLongitude.Degree == 123, L"ACA: NorthEastLongitude.Degree == 123");
          Assert::IsTrue(D.ACA.NorthEastLongitude.Minute == 95700000u, L"ACA: NorthEastLongitude.Minute == 95700000u");
          Assert::IsTrue(D.ACA.SouthWestLatitude.Direction == 'N', L"ACA: SouthWestLatitude.Direction == 'N'");
          Assert::IsTrue(D.ACA.SouthWestLatitude.Degree == 49, L"ACA: SouthWestLatitude.Degree == 49");
          Assert::IsTrue(D.ACA.SouthWestLatitude.Minute == 172400000u, L"ACA: SouthWestLatitude.Minute == 172400000u");
          Assert::IsTrue(D.ACA.SouthWestLongitude.Direction == 'W', L"ACA: SouthWestLongitude.Direction == 'W'");
          Assert::IsTrue(D.ACA.SouthWestLongitude.Degree == 123, L"ACA: SouthWestLongitude.Degree == 123");
          Assert::IsTrue(D.ACA.SouthWestLongitude.Minute == 95700000u, L"ACA: SouthWestLongitude.Minute == 95700000u");
          Assert::IsTrue(D.ACA.TransitionZoneSize == 26, L"ACA: TransitionZoneSize == 26");
          Assert::IsTrue(D.ACA.ChannelA == 127, L"ACA: ChannelA == 127");
          Assert::IsTrue(D.ACA.ChannelABandwidth == 28, L"ACA: ChannelABandwidth == 28");
          Assert::IsTrue(D.ACA.ChannelB == 129, L"ACA: ChannelB == 129");
          Assert::IsTrue(D.ACA.ChannelBBandwidth == 30, L"ACA: ChannelBBandwidth == 30");
          Assert::IsTrue(D.ACA.TxRxMode == 31, L"ACA: TxRxMode == 31");
          Assert::IsTrue(D.ACA.PowerLevel == 32, L"ACA: PowerLevel == 32");
          Assert::IsTrue(D.ACA.InformationSource == 'A', L"ACA: InformationSource == 'A'");
          Assert::IsTrue(D.ACA.InUseFlag == 34, L"ACA: InUseFlag == 34");
          Assert::IsTrue(D.ACA.TimeOfInUseChange.Hour == 12, L"ACA: TimeOfInUseChange.Hour == 12");
          Assert::IsTrue(D.ACA.TimeOfInUseChange.Minute == 34, L"ACA: TimeOfInUseChange.Minute == 34");
          Assert::IsTrue(D.ACA.TimeOfInUseChange.Second == 56, L"ACA: TimeOfInUseChange.Second == 56");
          Assert::IsTrue(D.ACA.TimeOfInUseChange.MilliS == 780, L"ACA: TimeOfInUseChange.MilliS == 780");
          DECODE("IIACA,,,,,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ACA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ACA.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.ACA.NorthEastLatitude.Minute == NMEA0183_NO_VALUE && D.ACA.NorthEastLatitude.Direction == ' ' && D.ACA.NorthEastLongitude.Minute == NMEA0183_NO_VALUE && D.ACA.NorthEastLongitude.Direction == ' ' && D.ACA.SouthWestLatitude.Minute == NMEA0183_NO_VALUE && D.ACA.SouthWestLatitude.Direction == ' ' && D.ACA.SouthWestLongitude.Minute == NMEA0183_NO_VALUE && D.ACA.SouthWestLongitude.Direction == ' ' && D.ACA.TransitionZoneSize == (uint8_t)NMEA0183_NO_VALUE && D.ACA.ChannelA == (uint16_t)NMEA0183_NO_VALUE && D.ACA.ChannelABandwidth == (uint8_t)NMEA0183_NO_VALUE && D.ACA.ChannelB == (uint16_t)NMEA0183_NO_VALUE && D.ACA.ChannelBBandwidth == (uint8_t)NMEA0183_NO_VALUE && D.ACA.TxRxMode == (uint8_t)NMEA0183_NO_VALUE && D.ACA.PowerLevel == (uint8_t)NMEA0183_NO_VALUE && D.ACA.InformationSource == ' ' && D.ACA.InUseFlag == (uint8_t)NMEA0183_NO_VALUE && D.ACA.TimeOfInUseChange.Hour == (uint8_t)NMEA0183_NO_VALUE && D.ACA.TimeOfInUseChange.MilliS == (uint16_t)NMEA0183_NO_VALUE, L"ACA with empty fields: no value");
          DECODE("IIACA,21,4917.24,N,12309.57,W,4917.24,N,12309.57,W,26,127,28,129,30,31,32,A,34,123456.78,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ACA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIACA,21,4917.24,N,12309.57,W,4917.24,N,12309.57,W,26,127,28,129,30,31,32,A,34,123456.78"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ACA: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_ACS)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIACS,21,1234569,123456.78,24,25,126");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ACS && D.ParseIsValid, L"ACS decoded (error 0x?)");
          Assert::IsTrue(D.ACS.SequenceNumber == 21, L"ACS: SequenceNumber == 21");
          Assert::IsTrue(D.ACS.MMSI == 1234569u, L"ACS: MMSI == 1234569u");
          Assert::IsTrue(D.ACS.Time.Hour == 12, L"ACS: Time.Hour == 12");
          Assert::IsTrue(D.ACS.Time.Minute == 34, L"ACS: Time.Minute == 34");
          Assert::IsTrue(D.ACS.Time.Second == 56, L"ACS: Time.Second == 56");
          Assert::IsTrue(D.ACS.Time.MilliS == 780, L"ACS: Time.MilliS == 780");
          Assert::IsTrue(D.ACS.Day == 24, L"ACS: Day == 24");
          Assert::IsTrue(D.ACS.Month == 25, L"ACS: Month == 25");
          Assert::IsTrue(D.ACS.Year == 126, L"ACS: Year == 126");
          DECODE("IIACS,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ACS with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ACS.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.ACS.MMSI == (uint32_t)NMEA0183_NO_VALUE && D.ACS.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.ACS.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.ACS.Day == (uint8_t)NMEA0183_NO_VALUE && D.ACS.Month == (uint8_t)NMEA0183_NO_VALUE && D.ACS.Year == (uint16_t)NMEA0183_NO_VALUE, L"ACS with empty fields: no value");
          DECODE("IIACS,21,1234569,123456.78,24,25,126,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ACS with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIACS,21,1234569,123456.78,24,25,126"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ACS: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_AIR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIAIR,1234568,14.9,23,16.3,25,1234573,19.4,28");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_AIR && D.ParseIsValid, L"AIR decoded (error 0x?)");
          Assert::IsTrue(D.AIR.MMSI1 == 1234568u, L"AIR: MMSI1 == 1234568u");
          Assert::IsTrue(D.AIR.Message1 == 149, L"AIR: Message1 == 149");
          Assert::IsTrue(D.AIR.SubSection1 == 23, L"AIR: SubSection1 == 23");
          Assert::IsTrue(D.AIR.Message1b == 163, L"AIR: Message1b == 163");
          Assert::IsTrue(D.AIR.SubSection1b == 25, L"AIR: SubSection1b == 25");
          Assert::IsTrue(D.AIR.MMSI2 == 1234573u, L"AIR: MMSI2 == 1234573u");
          Assert::IsTrue(D.AIR.Message2 == 194, L"AIR: Message2 == 194");
          Assert::IsTrue(D.AIR.SubSection2 == 28, L"AIR: SubSection2 == 28");
          DECODE("IIAIR,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"AIR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.AIR.MMSI1 == (uint32_t)NMEA0183_NO_VALUE && D.AIR.Message1 == (uint16_t)NMEA0183_NO_VALUE && D.AIR.SubSection1 == (uint8_t)NMEA0183_NO_VALUE && D.AIR.Message1b == (uint16_t)NMEA0183_NO_VALUE && D.AIR.SubSection1b == (uint8_t)NMEA0183_NO_VALUE && D.AIR.MMSI2 == (uint32_t)NMEA0183_NO_VALUE && D.AIR.Message2 == (uint16_t)NMEA0183_NO_VALUE && D.AIR.SubSection2 == (uint8_t)NMEA0183_NO_VALUE, L"AIR with empty fields: no value");
          DECODE("IIAIR,1234568,14.9,23,16.3,25,1234573,19.4,28,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"AIR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIAIR,1234568,14.9,23,16.3,25,1234573,19.4,28"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"AIR: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_CUR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IICUR,A,22,23,16.53,17.60,T,19.74,20.81,21.88,M,W,");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_CUR && D.ParseIsValid, L"CUR decoded (error 0x?)");
          Assert::IsTrue(D.CUR.Validity == 'A', L"CUR: Validity == 'A'");
          Assert::IsTrue(D.CUR.DataSetNumber == 22, L"CUR: DataSetNumber == 22");
          Assert::IsTrue(D.CUR.LayerNumber == 23, L"CUR: LayerNumber == 23");
          Assert::IsTrue(D.CUR.Depth == 1653, L"CUR: Depth == 1653");
          Assert::IsTrue(D.CUR.Direction == 1760, L"CUR: Direction == 1760");
          Assert::IsTrue(D.CUR.DirectionReference == 'T', L"CUR: DirectionReference == 'T'");
          Assert::IsTrue(D.CUR.Speed == 1974, L"CUR: Speed == 1974");
          Assert::IsTrue(D.CUR.ReferenceLayerDepth == 2081, L"CUR: ReferenceLayerDepth == 2081");
          Assert::IsTrue(D.CUR.Heading == 2188, L"CUR: Heading == 2188");
          Assert::IsTrue(D.CUR.HeadingReference == 'M', L"CUR: HeadingReference == 'M'");
          Assert::IsTrue(D.CUR.SpeedReference == 'W', L"CUR: SpeedReference == 'W'");
          DECODE("IICUR,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"CUR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.CUR.Validity == ' ' && D.CUR.DataSetNumber == (uint8_t)NMEA0183_NO_VALUE && D.CUR.LayerNumber == (uint8_t)NMEA0183_NO_VALUE && D.CUR.Depth == (uint16_t)NMEA0183_NO_VALUE && D.CUR.Direction == (uint16_t)NMEA0183_NO_VALUE && D.CUR.DirectionReference == ' ' && D.CUR.Speed == (uint16_t)NMEA0183_NO_VALUE && D.CUR.ReferenceLayerDepth == (uint16_t)NMEA0183_NO_VALUE && D.CUR.Heading == (uint16_t)NMEA0183_NO_VALUE && D.CUR.HeadingReference == ' ' && D.CUR.SpeedReference == ' ', L"CUR with empty fields: no value");
          DECODE("IICUR,A,22,23,16.53,17.60,T,19.74,20.81,21.88,M,W,,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"CUR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IICUR,A,22,23,16.53,17.60,T,19.74,20.81,21.88,M,W,"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"CUR: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_HMR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIHMR,S1,S2,15.46,16.53,A,18.67,A,M,21.88,E,23.02,A,T,26.23,W,28.37,E");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_HMR && D.ParseIsValid, L"HMR decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.HMR.Sensor1ID, "S1"), L"HMR: IsStr(Sensor1ID, 'S1')");
          Assert::IsTrue(IsStr(D.HMR.Sensor2ID, "S2"), L"HMR: IsStr(Sensor2ID, 'S2')");
          Assert::IsTrue(D.HMR.DifferenceLimit == 1546, L"HMR: DifferenceLimit == 1546");
          Assert::IsTrue(D.HMR.ActualDifference == 1653, L"HMR: ActualDifference == 1653");
          Assert::IsTrue(D.HMR.WarningFlag == 'A', L"HMR: WarningFlag == 'A'");
          Assert::IsTrue(D.HMR.Reading1 == 1867, L"HMR: Reading1 == 1867");
          Assert::IsTrue(D.HMR.Status1 == 'A', L"HMR: Status1 == 'A'");
          Assert::IsTrue(D.HMR.Type1 == 'M', L"HMR: Type1 == 'M'");
          Assert::IsTrue(D.HMR.Deviation1 == 2188, L"HMR: Deviation1 == 2188");
          Assert::IsTrue(D.HMR.DeviationDirection1 == 'E', L"HMR: DeviationDirection1 == 'E'");
          Assert::IsTrue(D.HMR.Reading2 == 2302, L"HMR: Reading2 == 2302");
          Assert::IsTrue(D.HMR.Status2 == 'A', L"HMR: Status2 == 'A'");
          Assert::IsTrue(D.HMR.Type2 == 'T', L"HMR: Type2 == 'T'");
          Assert::IsTrue(D.HMR.Deviation2 == 2623, L"HMR: Deviation2 == 2623");
          Assert::IsTrue(D.HMR.DeviationDirection2 == 'W', L"HMR: DeviationDirection2 == 'W'");
          Assert::IsTrue(D.HMR.Variation == 2837, L"HMR: Variation == 2837");
          Assert::IsTrue(D.HMR.VariationDirection == 'E', L"HMR: VariationDirection == 'E'");
          DECODE("IIHMR,,,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"HMR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.HMR.Sensor1ID[0] == '\0' && D.HMR.Sensor2ID[0] == '\0' && D.HMR.DifferenceLimit == (uint16_t)NMEA0183_NO_VALUE && D.HMR.ActualDifference == (uint16_t)NMEA0183_NO_VALUE && D.HMR.WarningFlag == ' ' && D.HMR.Reading1 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.Status1 == ' ' && D.HMR.Type1 == ' ' && D.HMR.Deviation1 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.DeviationDirection1 == ' ' && D.HMR.Reading2 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.Status2 == ' ' && D.HMR.Type2 == ' ' && D.HMR.Deviation2 == (uint16_t)NMEA0183_NO_VALUE && D.HMR.DeviationDirection2 == ' ' && D.HMR.Variation == (uint16_t)NMEA0183_NO_VALUE && D.HMR.VariationDirection == ' ', L"HMR with empty fields: no value");
          DECODE("IIHMR,S1,S2,15.46,16.53,A,18.67,A,M,21.88,E,23.02,A,T,26.23,W,28.37,E,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"HMR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIHMR,S1,S2,15.46,16.53,A,18.67,A,M,21.88,E,23.02,A,T,26.23,W,28.37,E"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"HMR: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_HMS)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIHMS,S1,S2,15.46");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_HMS && D.ParseIsValid, L"HMS decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.HMS.Sensor1ID, "S1"), L"HMS: IsStr(Sensor1ID, 'S1')");
          Assert::IsTrue(IsStr(D.HMS.Sensor2ID, "S2"), L"HMS: IsStr(Sensor2ID, 'S2')");
          Assert::IsTrue(D.HMS.MaximumDifference == 1546, L"HMS: MaximumDifference == 1546");
          DECODE("IIHMS,,,");
          Assert::IsTrue(E == ERR_OK, L"HMS with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.HMS.Sensor1ID[0] == '\0' && D.HMS.Sensor2ID[0] == '\0' && D.HMS.MaximumDifference == (uint16_t)NMEA0183_NO_VALUE, L"HMS with empty fields: no value");
          DECODE("IIHMS,S1,S2,15.46,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"HMS with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIHMS,S1,S2,15.46"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"HMS: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_HTC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIHTC,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_HTC && D.ParseIsValid, L"HTC decoded (error 0x?)");
          Assert::IsTrue(D.HTC.Override == 'V', L"HTC: Override == 'V'");
          Assert::IsTrue(D.HTC.RudderAngle == -539, L"HTC: RudderAngle == -539");
          Assert::IsTrue(D.HTC.RudderDirection == 'L', L"HTC: RudderDirection == 'L'");
          Assert::IsTrue(D.HTC.SteeringMode == 'H', L"HTC: SteeringMode == 'H'");
          Assert::IsTrue(D.HTC.TurnMode == 'R', L"HTC: TurnMode == 'R'");
          Assert::IsTrue(D.HTC.RudderLimit == 1867, L"HTC: RudderLimit == 1867");
          Assert::IsTrue(D.HTC.OffHeadingLimit == 1974, L"HTC: OffHeadingLimit == 1974");
          Assert::IsTrue(D.HTC.TurnRadius == 2081, L"HTC: TurnRadius == 2081");
          Assert::IsTrue(D.HTC.TurnRate == -788, L"HTC: TurnRate == -788");
          Assert::IsTrue(D.HTC.HeadingToSteer == 2295, L"HTC: HeadingToSteer == 2295");
          Assert::IsTrue(D.HTC.OffTrackLimit == 2302, L"HTC: OffTrackLimit == 2302");
          Assert::IsTrue(D.HTC.Track == 2409, L"HTC: Track == 2409");
          Assert::IsTrue(D.HTC.HeadingReference == 'T', L"HTC: HeadingReference == 'T'");
          DECODE("IIHTC,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"HTC with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.HTC.Override == ' ' && D.HTC.RudderAngle == NMEA0183_NO_VALUE_S32 && D.HTC.RudderDirection == ' ' && D.HTC.SteeringMode == ' ' && D.HTC.TurnMode == ' ' && D.HTC.RudderLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTC.OffHeadingLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTC.TurnRadius == (uint16_t)NMEA0183_NO_VALUE && D.HTC.TurnRate == NMEA0183_NO_VALUE_S32 && D.HTC.HeadingToSteer == (uint16_t)NMEA0183_NO_VALUE && D.HTC.OffTrackLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTC.Track == (uint16_t)NMEA0183_NO_VALUE && D.HTC.HeadingReference == ' ', L"HTC with empty fields: no value");
          DECODE("IIHTC,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"HTC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIHTC,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"HTC: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_HTD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIHTD,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,A,A,V,29.44");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_HTD && D.ParseIsValid, L"HTD decoded (error 0x?)");
          Assert::IsTrue(D.HTD.Override == 'V', L"HTD: Override == 'V'");
          Assert::IsTrue(D.HTD.RudderAngle == -539, L"HTD: RudderAngle == -539");
          Assert::IsTrue(D.HTD.RudderDirection == 'L', L"HTD: RudderDirection == 'L'");
          Assert::IsTrue(D.HTD.SteeringMode == 'H', L"HTD: SteeringMode == 'H'");
          Assert::IsTrue(D.HTD.TurnMode == 'R', L"HTD: TurnMode == 'R'");
          Assert::IsTrue(D.HTD.RudderLimit == 1867, L"HTD: RudderLimit == 1867");
          Assert::IsTrue(D.HTD.OffHeadingLimit == 1974, L"HTD: OffHeadingLimit == 1974");
          Assert::IsTrue(D.HTD.TurnRadius == 2081, L"HTD: TurnRadius == 2081");
          Assert::IsTrue(D.HTD.TurnRate == -788, L"HTD: TurnRate == -788");
          Assert::IsTrue(D.HTD.HeadingToSteer == 2295, L"HTD: HeadingToSteer == 2295");
          Assert::IsTrue(D.HTD.OffTrackLimit == 2302, L"HTD: OffTrackLimit == 2302");
          Assert::IsTrue(D.HTD.Track == 2409, L"HTD: Track == 2409");
          Assert::IsTrue(D.HTD.HeadingReference == 'T', L"HTD: HeadingReference == 'T'");
          Assert::IsTrue(D.HTD.RudderStatus == 'A', L"HTD: RudderStatus == 'A'");
          Assert::IsTrue(D.HTD.OffHeadingStatus == 'A', L"HTD: OffHeadingStatus == 'A'");
          Assert::IsTrue(D.HTD.OffTrackStatus == 'V', L"HTD: OffTrackStatus == 'V'");
          Assert::IsTrue(D.HTD.VesselHeading == 2944, L"HTD: VesselHeading == 2944");
          DECODE("IIHTD,,,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"HTD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.HTD.Override == ' ' && D.HTD.RudderAngle == NMEA0183_NO_VALUE_S32 && D.HTD.RudderDirection == ' ' && D.HTD.SteeringMode == ' ' && D.HTD.TurnMode == ' ' && D.HTD.RudderLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTD.OffHeadingLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTD.TurnRadius == (uint16_t)NMEA0183_NO_VALUE && D.HTD.TurnRate == NMEA0183_NO_VALUE_S32 && D.HTD.HeadingToSteer == (uint16_t)NMEA0183_NO_VALUE && D.HTD.OffTrackLimit == (uint16_t)NMEA0183_NO_VALUE && D.HTD.Track == (uint16_t)NMEA0183_NO_VALUE && D.HTD.HeadingReference == ' ' && D.HTD.RudderStatus == ' ' && D.HTD.OffHeadingStatus == ' ' && D.HTD.OffTrackStatus == ' ' && D.HTD.VesselHeading == (uint16_t)NMEA0183_NO_VALUE, L"HTD with empty fields: no value");
          DECODE("IIHTD,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,A,A,V,29.44,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"HTD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIHTD,V,-5.39,L,H,R,18.67,19.74,20.81,-7.88,22.95,23.02,24.09,T,A,A,V,29.44"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"HTD: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_LR1)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IILR1,21,1234569,1234570,S4,S5,1234573");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_LR1 && D.ParseIsValid, L"LR1 decoded (error 0x?)");
          Assert::IsTrue(D.LR1.SequenceNumber == 21, L"LR1: SequenceNumber == 21");
          Assert::IsTrue(D.LR1.MMSIResponder == 1234569u, L"LR1: MMSIResponder == 1234569u");
          Assert::IsTrue(D.LR1.MMSIRequestor == 1234570u, L"LR1: MMSIRequestor == 1234570u");
          Assert::IsTrue(IsStr(D.LR1.ShipName, "S4"), L"LR1: IsStr(ShipName, 'S4')");
          Assert::IsTrue(IsStr(D.LR1.CallSign, "S5"), L"LR1: IsStr(CallSign, 'S5')");
          Assert::IsTrue(D.LR1.IMOnumber == 1234573u, L"LR1: IMOnumber == 1234573u");
          DECODE("IILR1,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"LR1 with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.LR1.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LR1.MMSIResponder == (uint32_t)NMEA0183_NO_VALUE && D.LR1.MMSIRequestor == (uint32_t)NMEA0183_NO_VALUE && D.LR1.ShipName[0] == '\0' && D.LR1.CallSign[0] == '\0' && D.LR1.IMOnumber == (uint32_t)NMEA0183_NO_VALUE, L"LR1 with empty fields: no value");
          DECODE("IILR1,21,1234569,1234570,S4,S5,1234573,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"LR1 with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IILR1,21,1234569,1234570,S4,S5,1234573"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"LR1: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_LR2)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IILR2,21,1234569,1234570,123456.78,4917.24,N,12309.57,W,19.74,T,21.88,N");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_LR2 && D.ParseIsValid, L"LR2 decoded (error 0x?)");
          Assert::IsTrue(D.LR2.SequenceNumber == 21, L"LR2: SequenceNumber == 21");
          Assert::IsTrue(D.LR2.MMSIResponder == 1234569u, L"LR2: MMSIResponder == 1234569u");
          Assert::IsTrue(D.LR2.Date == 1234570u, L"LR2: Date == 1234570u");
          Assert::IsTrue(D.LR2.Time.Hour == 12, L"LR2: Time.Hour == 12");
          Assert::IsTrue(D.LR2.Time.Minute == 34, L"LR2: Time.Minute == 34");
          Assert::IsTrue(D.LR2.Time.Second == 56, L"LR2: Time.Second == 56");
          Assert::IsTrue(D.LR2.Time.MilliS == 780, L"LR2: Time.MilliS == 780");
          Assert::IsTrue(D.LR2.Latitude.Direction == 'N', L"LR2: Latitude.Direction == 'N'");
          Assert::IsTrue(D.LR2.Latitude.Degree == 49, L"LR2: Latitude.Degree == 49");
          Assert::IsTrue(D.LR2.Latitude.Minute == 172400000u, L"LR2: Latitude.Minute == 172400000u");
          Assert::IsTrue(D.LR2.Longitude.Direction == 'W', L"LR2: Longitude.Direction == 'W'");
          Assert::IsTrue(D.LR2.Longitude.Degree == 123, L"LR2: Longitude.Degree == 123");
          Assert::IsTrue(D.LR2.Longitude.Minute == 95700000u, L"LR2: Longitude.Minute == 95700000u");
          Assert::IsTrue(D.LR2.CourseTrue == 1974, L"LR2: CourseTrue == 1974");
          Assert::IsTrue(D.LR2.SpeedKnots == 2188, L"LR2: SpeedKnots == 2188");
          DECODE("IILR2,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"LR2 with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.LR2.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LR2.MMSIResponder == (uint32_t)NMEA0183_NO_VALUE && D.LR2.Date == (uint32_t)NMEA0183_NO_VALUE && D.LR2.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.LR2.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.LR2.Latitude.Minute == NMEA0183_NO_VALUE && D.LR2.Latitude.Direction == ' ' && D.LR2.Longitude.Minute == NMEA0183_NO_VALUE && D.LR2.Longitude.Direction == ' ' && D.LR2.CourseTrue == (uint16_t)NMEA0183_NO_VALUE && D.LR2.SpeedKnots == (uint16_t)NMEA0183_NO_VALUE, L"LR2 with empty fields: no value");
          DECODE("IILR2,21,1234569,1234570,123456.78,4917.24,N,12309.57,W,19.74,T,21.88,N,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"LR2 with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IILR2,21,1234569,1234570,123456.78,4917.24,N,12309.57,W,19.74,T,21.88,N"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"LR2: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_LR3)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IILR3,21,1234569,S3,1234571,123456.78,18.67,19.74,20.81,21.88,22.95,23.02");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_LR3 && D.ParseIsValid, L"LR3 decoded (error 0x?)");
          Assert::IsTrue(D.LR3.SequenceNumber == 21, L"LR3: SequenceNumber == 21");
          Assert::IsTrue(D.LR3.MMSIResponder == 1234569u, L"LR3: MMSIResponder == 1234569u");
          Assert::IsTrue(IsStr(D.LR3.Destination, "S3"), L"LR3: IsStr(Destination, 'S3')");
          Assert::IsTrue(D.LR3.ETAdate == 1234571u, L"LR3: ETAdate == 1234571u");
          Assert::IsTrue(D.LR3.ETAtime.Hour == 12, L"LR3: ETAtime.Hour == 12");
          Assert::IsTrue(D.LR3.ETAtime.Minute == 34, L"LR3: ETAtime.Minute == 34");
          Assert::IsTrue(D.LR3.ETAtime.Second == 56, L"LR3: ETAtime.Second == 56");
          Assert::IsTrue(D.LR3.ETAtime.MilliS == 780, L"LR3: ETAtime.MilliS == 780");
          Assert::IsTrue(D.LR3.Draught == 1867, L"LR3: Draught == 1867");
          Assert::IsTrue(D.LR3.ShipCargo == 1974, L"LR3: ShipCargo == 1974");
          Assert::IsTrue(D.LR3.ShipLength == 2081, L"LR3: ShipLength == 2081");
          Assert::IsTrue(D.LR3.ShipBreadth == 2188, L"LR3: ShipBreadth == 2188");
          Assert::IsTrue(D.LR3.ShipType == 2295, L"LR3: ShipType == 2295");
          Assert::IsTrue(D.LR3.PersonsOnBoard == 2302, L"LR3: PersonsOnBoard == 2302");
          DECODE("IILR3,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"LR3 with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.LR3.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LR3.MMSIResponder == (uint32_t)NMEA0183_NO_VALUE && D.LR3.Destination[0] == '\0' && D.LR3.ETAdate == (uint32_t)NMEA0183_NO_VALUE && D.LR3.ETAtime.Hour == (uint8_t)NMEA0183_NO_VALUE && D.LR3.ETAtime.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.LR3.Draught == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipCargo == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipLength == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipBreadth == (uint16_t)NMEA0183_NO_VALUE && D.LR3.ShipType == (uint16_t)NMEA0183_NO_VALUE && D.LR3.PersonsOnBoard == (uint16_t)NMEA0183_NO_VALUE, L"LR3 with empty fields: no value");
          DECODE("IILR3,21,1234569,S3,1234571,123456.78,18.67,19.74,20.81,21.88,22.95,23.02,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"LR3 with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IILR3,21,1234569,S3,1234571,123456.78,18.67,19.74,20.81,21.88,22.95,23.02"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"LR3: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_LRF)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IILRF,21,1234569,S3,S4,S5");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_LRF && D.ParseIsValid, L"LRF decoded (error 0x?)");
          Assert::IsTrue(D.LRF.SequenceNumber == 21, L"LRF: SequenceNumber == 21");
          Assert::IsTrue(D.LRF.MMSIRequestor == 1234569u, L"LRF: MMSIRequestor == 1234569u");
          Assert::IsTrue(IsStr(D.LRF.NameOfRequestor, "S3"), L"LRF: IsStr(NameOfRequestor, 'S3')");
          Assert::IsTrue(IsStr(D.LRF.FunctionRequest, "S4"), L"LRF: IsStr(FunctionRequest, 'S4')");
          Assert::IsTrue(IsStr(D.LRF.FunctionReplyStatus, "S5"), L"LRF: IsStr(FunctionReplyStatus, 'S5')");
          DECODE("IILRF,,,,,");
          Assert::IsTrue(E == ERR_OK, L"LRF with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.LRF.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LRF.MMSIRequestor == (uint32_t)NMEA0183_NO_VALUE && D.LRF.NameOfRequestor[0] == '\0' && D.LRF.FunctionRequest[0] == '\0' && D.LRF.FunctionReplyStatus[0] == '\0', L"LRF with empty fields: no value");
          DECODE("IILRF,21,1234569,S3,S4,S5,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"LRF with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IILRF,21,1234569,S3,S4,S5"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"LRF: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_LRI)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IILRI,21,B,1234570,1234571,4917.24,N,12309.57,W,4917.24,N,12309.57,W");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_LRI && D.ParseIsValid, L"LRI decoded (error 0x?)");
          Assert::IsTrue(D.LRI.SequenceNumber == 21, L"LRI: SequenceNumber == 21");
          Assert::IsTrue(D.LRI.ControlFlag == 'B', L"LRI: ControlFlag == 'B'");
          Assert::IsTrue(D.LRI.MMSIRequestor == 1234570u, L"LRI: MMSIRequestor == 1234570u");
          Assert::IsTrue(D.LRI.MMSIDestination == 1234571u, L"LRI: MMSIDestination == 1234571u");
          Assert::IsTrue(D.LRI.NorthEastLatitude.Direction == 'N', L"LRI: NorthEastLatitude.Direction == 'N'");
          Assert::IsTrue(D.LRI.NorthEastLatitude.Degree == 49, L"LRI: NorthEastLatitude.Degree == 49");
          Assert::IsTrue(D.LRI.NorthEastLatitude.Minute == 172400000u, L"LRI: NorthEastLatitude.Minute == 172400000u");
          Assert::IsTrue(D.LRI.NorthEastLongitude.Direction == 'W', L"LRI: NorthEastLongitude.Direction == 'W'");
          Assert::IsTrue(D.LRI.NorthEastLongitude.Degree == 123, L"LRI: NorthEastLongitude.Degree == 123");
          Assert::IsTrue(D.LRI.NorthEastLongitude.Minute == 95700000u, L"LRI: NorthEastLongitude.Minute == 95700000u");
          Assert::IsTrue(D.LRI.SouthWestLatitude.Direction == 'N', L"LRI: SouthWestLatitude.Direction == 'N'");
          Assert::IsTrue(D.LRI.SouthWestLatitude.Degree == 49, L"LRI: SouthWestLatitude.Degree == 49");
          Assert::IsTrue(D.LRI.SouthWestLatitude.Minute == 172400000u, L"LRI: SouthWestLatitude.Minute == 172400000u");
          Assert::IsTrue(D.LRI.SouthWestLongitude.Direction == 'W', L"LRI: SouthWestLongitude.Direction == 'W'");
          Assert::IsTrue(D.LRI.SouthWestLongitude.Degree == 123, L"LRI: SouthWestLongitude.Degree == 123");
          Assert::IsTrue(D.LRI.SouthWestLongitude.Minute == 95700000u, L"LRI: SouthWestLongitude.Minute == 95700000u");
          DECODE("IILRI,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"LRI with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.LRI.SequenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.LRI.ControlFlag == ' ' && D.LRI.MMSIRequestor == (uint32_t)NMEA0183_NO_VALUE && D.LRI.MMSIDestination == (uint32_t)NMEA0183_NO_VALUE && D.LRI.NorthEastLatitude.Minute == NMEA0183_NO_VALUE && D.LRI.NorthEastLatitude.Direction == ' ' && D.LRI.NorthEastLongitude.Minute == NMEA0183_NO_VALUE && D.LRI.NorthEastLongitude.Direction == ' ' && D.LRI.SouthWestLatitude.Minute == NMEA0183_NO_VALUE && D.LRI.SouthWestLatitude.Direction == ' ' && D.LRI.SouthWestLongitude.Minute == NMEA0183_NO_VALUE && D.LRI.SouthWestLongitude.Direction == ' ', L"LRI with empty fields: no value");
          DECODE("IILRI,21,B,1234570,1234571,4917.24,N,12309.57,W,4917.24,N,12309.57,W,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"LRI with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IILRI,21,B,1234570,1234571,4917.24,N,12309.57,W,4917.24,N,12309.57,W"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"LRI: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_MSK)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIMSK,13.2,A,123,M,25,26");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_MSK && D.ParseIsValid, L"MSK decoded (error 0x?)");
          Assert::IsTrue(D.MSK.Frequency == 132, L"MSK: Frequency == 132");
          Assert::IsTrue(D.MSK.FrequencyMode == 'A', L"MSK: FrequencyMode == 'A'");
          Assert::IsTrue(D.MSK.BitRate == 123, L"MSK: BitRate == 123");
          Assert::IsTrue(D.MSK.BitRateMode == 'M', L"MSK: BitRateMode == 'M'");
          Assert::IsTrue(D.MSK.StatusInterval == 25, L"MSK: StatusInterval == 25");
          Assert::IsTrue(D.MSK.Channel == 26, L"MSK: Channel == 26");
          DECODE("IIMSK,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"MSK with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.MSK.Frequency == (uint16_t)NMEA0183_NO_VALUE && D.MSK.FrequencyMode == ' ' && D.MSK.BitRate == (uint16_t)NMEA0183_NO_VALUE && D.MSK.BitRateMode == ' ' && D.MSK.StatusInterval == (uint8_t)NMEA0183_NO_VALUE && D.MSK.Channel == (uint8_t)NMEA0183_NO_VALUE, L"MSK with empty fields: no value");
          DECODE("IIMSK,13.2,A,123,M,25,26,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"MSK with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIMSK,13.2,A,123,M,25,26"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"MSK: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_MSS)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIMSS,121,122,15.6,124,25");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_MSS && D.ParseIsValid, L"MSS decoded (error 0x?)");
          Assert::IsTrue(D.MSS.SignalStrength == 121, L"MSS: SignalStrength == 121");
          Assert::IsTrue(D.MSS.SNR == 122, L"MSS: SNR == 122");
          Assert::IsTrue(D.MSS.Frequency == 156, L"MSS: Frequency == 156");
          Assert::IsTrue(D.MSS.BitRate == 124, L"MSS: BitRate == 124");
          Assert::IsTrue(D.MSS.Channel == 25, L"MSS: Channel == 25");
          DECODE("IIMSS,,,,,");
          Assert::IsTrue(E == ERR_OK, L"MSS with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.MSS.SignalStrength == (uint16_t)NMEA0183_NO_VALUE && D.MSS.SNR == (uint16_t)NMEA0183_NO_VALUE && D.MSS.Frequency == (uint16_t)NMEA0183_NO_VALUE && D.MSS.BitRate == (uint16_t)NMEA0183_NO_VALUE && D.MSS.Channel == (uint8_t)NMEA0183_NO_VALUE, L"MSS with empty fields: no value");
          DECODE("IIMSS,121,122,15.6,124,25,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"MSS with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIMSS,121,122,15.6,124,25"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"MSS: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_OSD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIOSD,13.32,A,15.46,B,17.60,W,19.74,20.81,N");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_OSD && D.ParseIsValid, L"OSD decoded (error 0x?)");
          Assert::IsTrue(D.OSD.Heading == 1332, L"OSD: Heading == 1332");
          Assert::IsTrue(D.OSD.HeadingStatus == 'A', L"OSD: HeadingStatus == 'A'");
          Assert::IsTrue(D.OSD.Course == 1546, L"OSD: Course == 1546");
          Assert::IsTrue(D.OSD.CourseReference == 'B', L"OSD: CourseReference == 'B'");
          Assert::IsTrue(D.OSD.Speed == 1760, L"OSD: Speed == 1760");
          Assert::IsTrue(D.OSD.SpeedReference == 'W', L"OSD: SpeedReference == 'W'");
          Assert::IsTrue(D.OSD.Set == 1974, L"OSD: Set == 1974");
          Assert::IsTrue(D.OSD.Drift == 2081, L"OSD: Drift == 2081");
          Assert::IsTrue(D.OSD.SpeedUnits == 'N', L"OSD: SpeedUnits == 'N'");
          DECODE("IIOSD,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"OSD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.OSD.Heading == (uint16_t)NMEA0183_NO_VALUE && D.OSD.HeadingStatus == ' ' && D.OSD.Course == (uint16_t)NMEA0183_NO_VALUE && D.OSD.CourseReference == ' ' && D.OSD.Speed == (uint16_t)NMEA0183_NO_VALUE && D.OSD.SpeedReference == ' ' && D.OSD.Set == (uint16_t)NMEA0183_NO_VALUE && D.OSD.Drift == (uint16_t)NMEA0183_NO_VALUE && D.OSD.SpeedUnits == ' ', L"OSD with empty fields: no value");
          DECODE("IIOSD,13.32,A,15.46,B,17.60,W,19.74,20.81,N,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"OSD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIOSD,13.32,A,15.46,B,17.60,W,19.74,20.81,N"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"OSD: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_RSD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIRSD,13.32,14.39,15.46,16.53,17.60,18.67,19.74,20.81,21.88,22.95,23.02,N,N");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RSD && D.ParseIsValid, L"RSD decoded (error 0x?)");
          Assert::IsTrue(D.RSD.Origin1Range == 1332, L"RSD: Origin1Range == 1332");
          Assert::IsTrue(D.RSD.Origin1Bearing == 1439, L"RSD: Origin1Bearing == 1439");
          Assert::IsTrue(D.RSD.VRM1 == 1546, L"RSD: VRM1 == 1546");
          Assert::IsTrue(D.RSD.EBL1 == 1653, L"RSD: EBL1 == 1653");
          Assert::IsTrue(D.RSD.Origin2Range == 1760, L"RSD: Origin2Range == 1760");
          Assert::IsTrue(D.RSD.Origin2Bearing == 1867, L"RSD: Origin2Bearing == 1867");
          Assert::IsTrue(D.RSD.VRM2 == 1974, L"RSD: VRM2 == 1974");
          Assert::IsTrue(D.RSD.EBL2 == 2081, L"RSD: EBL2 == 2081");
          Assert::IsTrue(D.RSD.CursorRange == 2188, L"RSD: CursorRange == 2188");
          Assert::IsTrue(D.RSD.CursorBearing == 2295, L"RSD: CursorBearing == 2295");
          Assert::IsTrue(D.RSD.RangeScale == 2302, L"RSD: RangeScale == 2302");
          Assert::IsTrue(D.RSD.RangeUnits == 'N', L"RSD: RangeUnits == 'N'");
          Assert::IsTrue(D.RSD.DisplayRotation == 'N', L"RSD: DisplayRotation == 'N'");
          DECODE("IIRSD,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"RSD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.RSD.Origin1Range == (uint16_t)NMEA0183_NO_VALUE && D.RSD.Origin1Bearing == (uint16_t)NMEA0183_NO_VALUE && D.RSD.VRM1 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.EBL1 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.Origin2Range == (uint16_t)NMEA0183_NO_VALUE && D.RSD.Origin2Bearing == (uint16_t)NMEA0183_NO_VALUE && D.RSD.VRM2 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.EBL2 == (uint16_t)NMEA0183_NO_VALUE && D.RSD.CursorRange == (uint16_t)NMEA0183_NO_VALUE && D.RSD.CursorBearing == (uint16_t)NMEA0183_NO_VALUE && D.RSD.RangeScale == (uint16_t)NMEA0183_NO_VALUE && D.RSD.RangeUnits == ' ' && D.RSD.DisplayRotation == ' ', L"RSD with empty fields: no value");
          DECODE("IIRSD,13.32,14.39,15.46,16.53,17.60,18.67,19.74,20.81,21.88,22.95,23.02,N,N,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"RSD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIRSD,13.32,14.39,15.46,16.53,17.60,18.67,19.74,20.81,21.88,22.95,23.02,N,N"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"RSD: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_RTE)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIRTE,21,22,c,S4,S16,S17");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RTE && D.ParseIsValid, L"RTE decoded (error 0x?)");
          Assert::IsTrue(D.RTE.TotalSentences == 21, L"RTE: TotalSentences == 21");
          Assert::IsTrue(D.RTE.SentenceNumber == 22, L"RTE: SentenceNumber == 22");
          Assert::IsTrue(D.RTE.Mode == 'c', L"RTE: Mode == 'c'");
          Assert::IsTrue(IsStr(D.RTE.RouteID, "S4"), L"RTE: IsStr(RouteID, 'S4')");
          Assert::IsTrue(IsStr(D.RTE.Waypoints[0], "S16"), L"RTE: IsStr(Waypoints[0], 'S16')");
          Assert::IsTrue(IsStr(D.RTE.Waypoints[1], "S17"), L"RTE: IsStr(Waypoints[1], 'S17')");
          Assert::IsTrue(D.RTE.WaypointsCount == 2, L"RTE: WaypointsCount == 2");
          DECODE("IIRTE,,,,");
          Assert::IsTrue(E == ERR_OK, L"RTE with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.RTE.TotalSentences == (uint8_t)NMEA0183_NO_VALUE && D.RTE.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.RTE.Mode == ' ' && D.RTE.RouteID[0] == '\0' && D.RTE.WaypointsCount == 0, L"RTE with empty fields: no value");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIRTE,21,22,c,S4,S16,S17"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"RTE: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_SFI)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISFI,21,22,1234577,d,1234578,d");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SFI && D.ParseIsValid, L"SFI decoded (error 0x?)");
          Assert::IsTrue(D.SFI.TotalSentences == 21, L"SFI: TotalSentences == 21");
          Assert::IsTrue(D.SFI.SentenceNumber == 22, L"SFI: SentenceNumber == 22");
          Assert::IsTrue(D.SFI.Frequencies[0].Frequency == 1234577u, L"SFI: Frequencies[0].Frequency == 1234577u");
          Assert::IsTrue(D.SFI.Frequencies[0].Mode == 'd', L"SFI: Frequencies[0].Mode == 'd'");
          Assert::IsTrue(D.SFI.Frequencies[1].Frequency == 1234578u, L"SFI: Frequencies[1].Frequency == 1234578u");
          Assert::IsTrue(D.SFI.Frequencies[1].Mode == 'd', L"SFI: Frequencies[1].Mode == 'd'");
          Assert::IsTrue(D.SFI.FrequenciesCount == 2, L"SFI: FrequenciesCount == 2");
          DECODE("IISFI,,");
          Assert::IsTrue(E == ERR_OK, L"SFI with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.SFI.TotalSentences == (uint8_t)NMEA0183_NO_VALUE && D.SFI.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.SFI.FrequenciesCount == 0, L"SFI with empty fields: no value");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISFI,21,22,1234577,d,1234578,d"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SFI: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_SSD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISSD,S1,S2,123,124,25,26,0,S8");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SSD && D.ParseIsValid, L"SSD decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.SSD.CallSign, "S1"), L"SSD: IsStr(CallSign, 'S1')");
          Assert::IsTrue(IsStr(D.SSD.Name, "S2"), L"SSD: IsStr(Name, 'S2')");
          Assert::IsTrue(D.SSD.RefPointFromBow == 123, L"SSD: RefPointFromBow == 123");
          Assert::IsTrue(D.SSD.RefPointFromStern == 124, L"SSD: RefPointFromStern == 124");
          Assert::IsTrue(D.SSD.RefPointFromPort == 25, L"SSD: RefPointFromPort == 25");
          Assert::IsTrue(D.SSD.RefPointFromStarboard == 26, L"SSD: RefPointFromStarboard == 26");
          Assert::IsTrue(D.SSD.DTEflag == '0', L"SSD: DTEflag == '0'");
          Assert::IsTrue(IsStr(D.SSD.SourceID, "S8"), L"SSD: IsStr(SourceID, 'S8')");
          DECODE("IISSD,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"SSD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.SSD.CallSign[0] == '\0' && D.SSD.Name[0] == '\0' && D.SSD.RefPointFromBow == (uint16_t)NMEA0183_NO_VALUE && D.SSD.RefPointFromStern == (uint16_t)NMEA0183_NO_VALUE && D.SSD.RefPointFromPort == (uint8_t)NMEA0183_NO_VALUE && D.SSD.RefPointFromStarboard == (uint8_t)NMEA0183_NO_VALUE && D.SSD.DTEflag == ' ' && D.SSD.SourceID[0] == '\0', L"SSD with empty fields: no value");
          DECODE("IISSD,S1,S2,123,124,25,26,0,S8,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SSD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISSD,S1,S2,123,124,25,26,0,S8"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SSD: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_STN)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISTN,21");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_STN && D.ParseIsValid, L"STN decoded (error 0x?)");
          Assert::IsTrue(D.STN.TalkerNumber == 21, L"STN: TalkerNumber == 21");
          DECODE("IISTN,");
          Assert::IsTrue(E == ERR_OK, L"STN with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.STN.TalkerNumber == (uint8_t)NMEA0183_NO_VALUE, L"STN with empty fields: no value");
          DECODE("IISTN,21,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"STN with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISTN,21"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"STN: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_TLB)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITLB,124,S4,125,S5");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TLB && D.ParseIsValid, L"TLB decoded (error 0x?)");
          Assert::IsTrue(D.TLB.Labels[0].TargetNumber == 124, L"TLB: Labels[0].TargetNumber == 124");
          Assert::IsTrue(IsStr(D.TLB.Labels[0].Label, "S4"), L"TLB: IsStr(Labels[0].Label, 'S4')");
          Assert::IsTrue(D.TLB.Labels[1].TargetNumber == 125, L"TLB: Labels[1].TargetNumber == 125");
          Assert::IsTrue(IsStr(D.TLB.Labels[1].Label, "S5"), L"TLB: IsStr(Labels[1].Label, 'S5')");
          Assert::IsTrue(D.TLB.LabelsCount == 2, L"TLB: LabelsCount == 2");
          DECODE("IITLB,");
          Assert::IsTrue(E == ERR_OK, L"TLB with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TLB.LabelsCount == 0, L"TLB with empty fields: no value");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITLB,124,S4,125,S5"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TLB: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_TLL)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITLL,21,4917.24,N,12309.57,W,S4,123456.78,T,R");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TLL && D.ParseIsValid, L"TLL decoded (error 0x?)");
          Assert::IsTrue(D.TLL.TargetNumber == 21, L"TLL: TargetNumber == 21");
          Assert::IsTrue(D.TLL.Latitude.Direction == 'N', L"TLL: Latitude.Direction == 'N'");
          Assert::IsTrue(D.TLL.Latitude.Degree == 49, L"TLL: Latitude.Degree == 49");
          Assert::IsTrue(D.TLL.Latitude.Minute == 172400000u, L"TLL: Latitude.Minute == 172400000u");
          Assert::IsTrue(D.TLL.Longitude.Direction == 'W', L"TLL: Longitude.Direction == 'W'");
          Assert::IsTrue(D.TLL.Longitude.Degree == 123, L"TLL: Longitude.Degree == 123");
          Assert::IsTrue(D.TLL.Longitude.Minute == 95700000u, L"TLL: Longitude.Minute == 95700000u");
          Assert::IsTrue(IsStr(D.TLL.Name, "S4"), L"TLL: IsStr(Name, 'S4')");
          Assert::IsTrue(D.TLL.Time.Hour == 12, L"TLL: Time.Hour == 12");
          Assert::IsTrue(D.TLL.Time.Minute == 34, L"TLL: Time.Minute == 34");
          Assert::IsTrue(D.TLL.Time.Second == 56, L"TLL: Time.Second == 56");
          Assert::IsTrue(D.TLL.Time.MilliS == 780, L"TLL: Time.MilliS == 780");
          Assert::IsTrue(D.TLL.Status == 'T', L"TLL: Status == 'T'");
          Assert::IsTrue(D.TLL.Reference == 'R', L"TLL: Reference == 'R'");
          DECODE("IITLL,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"TLL with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TLL.TargetNumber == (uint8_t)NMEA0183_NO_VALUE && D.TLL.Latitude.Minute == NMEA0183_NO_VALUE && D.TLL.Latitude.Direction == ' ' && D.TLL.Longitude.Minute == NMEA0183_NO_VALUE && D.TLL.Longitude.Direction == ' ' && D.TLL.Name[0] == '\0' && D.TLL.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.TLL.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.TLL.Status == ' ' && D.TLL.Reference == ' ', L"TLL with empty fields: no value");
          DECODE("IITLL,21,4917.24,N,12309.57,W,S4,123456.78,T,R,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TLL with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITLL,21,4917.24,N,12309.57,W,S4,123456.78,T,R"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TLL: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_TTM)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITTM,21,14.39,15.46,T,17.60,18.67,R,20.81,-7.88,N,S11,T,R,123456.78,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TTM && D.ParseIsValid, L"TTM decoded (error 0x?)");
          Assert::IsTrue(D.TTM.TargetNumber == 21, L"TTM: TargetNumber == 21");
          Assert::IsTrue(D.TTM.Distance == 1439, L"TTM: Distance == 1439");
          Assert::IsTrue(D.TTM.Bearing == 1546, L"TTM: Bearing == 1546");
          Assert::IsTrue(D.TTM.BearingReference == 'T', L"TTM: BearingReference == 'T'");
          Assert::IsTrue(D.TTM.Speed == 1760, L"TTM: Speed == 1760");
          Assert::IsTrue(D.TTM.Course == 1867, L"TTM: Course == 1867");
          Assert::IsTrue(D.TTM.CourseReference == 'R', L"TTM: CourseReference == 'R'");
          Assert::IsTrue(D.TTM.CPAdistance == 2081, L"TTM: CPAdistance == 2081");
          Assert::IsTrue(D.TTM.TimeToCPA == -788, L"TTM: TimeToCPA == -788");
          Assert::IsTrue(D.TTM.Units == 'N', L"TTM: Units == 'N'");
          Assert::IsTrue(IsStr(D.TTM.Name, "S11"), L"TTM: IsStr(Name, 'S11')");
          Assert::IsTrue(D.TTM.Status == 'T', L"TTM: Status == 'T'");
          Assert::IsTrue(D.TTM.Reference == 'R', L"TTM: Reference == 'R'");
          Assert::IsTrue(D.TTM.Time.Hour == 12, L"TTM: Time.Hour == 12");
          Assert::IsTrue(D.TTM.Time.Minute == 34, L"TTM: Time.Minute == 34");
          Assert::IsTrue(D.TTM.Time.Second == 56, L"TTM: Time.Second == 56");
          Assert::IsTrue(D.TTM.Time.MilliS == 780, L"TTM: Time.MilliS == 780");
          Assert::IsTrue(D.TTM.Acquisition == 'A', L"TTM: Acquisition == 'A'");
          DECODE("IITTM,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"TTM with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TTM.TargetNumber == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Distance == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Bearing == (uint16_t)NMEA0183_NO_VALUE && D.TTM.BearingReference == ' ' && D.TTM.Speed == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Course == (uint16_t)NMEA0183_NO_VALUE && D.TTM.CourseReference == ' ' && D.TTM.CPAdistance == (uint16_t)NMEA0183_NO_VALUE && D.TTM.TimeToCPA == NMEA0183_NO_VALUE_S32 && D.TTM.Units == ' ' && D.TTM.Name[0] == '\0' && D.TTM.Status == ' ' && D.TTM.Reference == ' ' && D.TTM.Time.Hour == (uint8_t)NMEA0183_NO_VALUE && D.TTM.Time.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.TTM.Acquisition == ' ', L"TTM with empty fields: no value");
          DECODE("IITTM,21,14.39,15.46,T,17.60,18.67,R,20.81,-7.88,N,S11,T,R,123456.78,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TTM with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITTM,21,14.39,15.46,T,17.60,18.67,R,20.81,-7.88,N,S11,T,R,123456.78,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TTM: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_TUT)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITUT,S1,1F,1F,24,S5,S6");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TUT && D.ParseIsValid, L"TUT decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.TUT.SourceID, "S1"), L"TUT: IsStr(SourceID, 'S1')");
          Assert::IsTrue(D.TUT.TotalSentences == 0x1F, L"TUT: TotalSentences == 0x1F");
          Assert::IsTrue(D.TUT.SentenceNumber == 0x1F, L"TUT: SentenceNumber == 0x1F");
          Assert::IsTrue(D.TUT.SequentialID == 24, L"TUT: SequentialID == 24");
          Assert::IsTrue(IsStr(D.TUT.TranslationCode, "S5"), L"TUT: IsStr(TranslationCode, 'S5')");
          Assert::IsTrue(IsStr(D.TUT.TextBody, "S6"), L"TUT: IsStr(TextBody, 'S6')");
          DECODE("IITUT,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"TUT with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TUT.SourceID[0] == '\0' && D.TUT.TotalSentences == (uint8_t)NMEA0183_NO_VALUE && D.TUT.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE && D.TUT.SequentialID == (uint8_t)NMEA0183_NO_VALUE && D.TUT.TranslationCode[0] == '\0' && D.TUT.TextBody[0] == '\0', L"TUT with empty fields: no value");
          DECODE("IITUT,S1,1F,1F,24,S5,S6,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TUT with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITUT,S1,1F,1F,24,S5,S6"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TUT: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_VSD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIVSD,21,2.9,123,S4,123456.78,26,27,28,29");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_VSD && D.ParseIsValid, L"VSD decoded (error 0x?)");
          Assert::IsTrue(D.VSD.ShipType == 21, L"VSD: ShipType == 21");
          Assert::IsTrue(D.VSD.Draught == 29, L"VSD: Draught == 29");
          Assert::IsTrue(D.VSD.PersonsOnBoard == 123, L"VSD: PersonsOnBoard == 123");
          Assert::IsTrue(IsStr(D.VSD.Destination, "S4"), L"VSD: IsStr(Destination, 'S4')");
          Assert::IsTrue(D.VSD.ETA.Hour == 12, L"VSD: ETA.Hour == 12");
          Assert::IsTrue(D.VSD.ETA.Minute == 34, L"VSD: ETA.Minute == 34");
          Assert::IsTrue(D.VSD.ETA.Second == 56, L"VSD: ETA.Second == 56");
          Assert::IsTrue(D.VSD.ETA.MilliS == 780, L"VSD: ETA.MilliS == 780");
          Assert::IsTrue(D.VSD.ETAday == 26, L"VSD: ETAday == 26");
          Assert::IsTrue(D.VSD.ETAmonth == 27, L"VSD: ETAmonth == 27");
          Assert::IsTrue(D.VSD.NavigationalStatus == 28, L"VSD: NavigationalStatus == 28");
          Assert::IsTrue(D.VSD.RegionalFlags == 29, L"VSD: RegionalFlags == 29");
          DECODE("IIVSD,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"VSD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.VSD.ShipType == (uint8_t)NMEA0183_NO_VALUE && D.VSD.Draught == (uint8_t)NMEA0183_NO_VALUE && D.VSD.PersonsOnBoard == (uint16_t)NMEA0183_NO_VALUE && D.VSD.Destination[0] == '\0' && D.VSD.ETA.Hour == (uint8_t)NMEA0183_NO_VALUE && D.VSD.ETA.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.VSD.ETAday == (uint8_t)NMEA0183_NO_VALUE && D.VSD.ETAmonth == (uint8_t)NMEA0183_NO_VALUE && D.VSD.NavigationalStatus == (uint8_t)NMEA0183_NO_VALUE && D.VSD.RegionalFlags == (uint8_t)NMEA0183_NO_VALUE, L"VSD with empty fields: no value");
          DECODE("IIVSD,21,2.9,123,S4,123456.78,26,27,28,29,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"VSD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIVSD,21,2.9,123,S4,123456.78,26,27,28,29"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"VSD: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_WCV)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIWCV,-4.32,N,S3,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_WCV && D.ParseIsValid, L"WCV decoded (error 0x?)");
          Assert::IsTrue(D.WCV.Velocity == -432, L"WCV: Velocity == -432");
          Assert::IsTrue(IsStr(D.WCV.WaypointID, "S3"), L"WCV: IsStr(WaypointID, 'S3')");
          Assert::IsTrue(D.WCV.ModeIndicator == 'A', L"WCV: ModeIndicator == 'A'");
          DECODE("IIWCV,,,,");
          Assert::IsTrue(E == ERR_OK, L"WCV with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.WCV.Velocity == NMEA0183_NO_VALUE_S32 && D.WCV.WaypointID[0] == '\0' && D.WCV.ModeIndicator == ' ', L"WCV with empty fields: no value");
          DECODE("IIWCV,-4.32,N,S3,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"WCV with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIWCV,-4.32,N,S3,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"WCV: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_WNC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIWNC,1235.32,N,1237.46,K,S5,S6");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_WNC && D.ParseIsValid, L"WNC decoded (error 0x?)");
          Assert::IsTrue(D.WNC.DistanceNM == 123532u, L"WNC: DistanceNM == 123532u");
          Assert::IsTrue(D.WNC.DistanceKm == 123746u, L"WNC: DistanceKm == 123746u");
          Assert::IsTrue(IsStr(D.WNC.ToWaypointID, "S5"), L"WNC: IsStr(ToWaypointID, 'S5')");
          Assert::IsTrue(IsStr(D.WNC.FromWaypointID, "S6"), L"WNC: IsStr(FromWaypointID, 'S6')");
          DECODE("IIWNC,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"WNC with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.WNC.DistanceNM == (uint32_t)NMEA0183_NO_VALUE && D.WNC.DistanceKm == (uint32_t)NMEA0183_NO_VALUE && D.WNC.ToWaypointID[0] == '\0' && D.WNC.FromWaypointID[0] == '\0', L"WNC with empty fields: no value");
          DECODE("IIWNC,1235.32,N,1237.46,K,S5,S6,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"WNC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIWNC,1235.32,N,1237.46,K,S5,S6"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"WNC: frame cut at any position"); }
        }

        TEST_METHOD(Test_Std_ZDL)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIZDL,123456.78,1236.39,T");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ZDL && D.ParseIsValid, L"ZDL decoded (error 0x?)");
          Assert::IsTrue(D.ZDL.TimeToPoint.Hour == 12, L"ZDL: TimeToPoint.Hour == 12");
          Assert::IsTrue(D.ZDL.TimeToPoint.Minute == 34, L"ZDL: TimeToPoint.Minute == 34");
          Assert::IsTrue(D.ZDL.TimeToPoint.Second == 56, L"ZDL: TimeToPoint.Second == 56");
          Assert::IsTrue(D.ZDL.TimeToPoint.MilliS == 780, L"ZDL: TimeToPoint.MilliS == 780");
          Assert::IsTrue(D.ZDL.DistanceNM == 123639u, L"ZDL: DistanceNM == 123639u");
          Assert::IsTrue(D.ZDL.PointType == 'T', L"ZDL: PointType == 'T'");
          DECODE("IIZDL,,,");
          Assert::IsTrue(E == ERR_OK, L"ZDL with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ZDL.TimeToPoint.Hour == (uint8_t)NMEA0183_NO_VALUE && D.ZDL.TimeToPoint.MilliS == (uint16_t)NMEA0183_NO_VALUE && D.ZDL.DistanceNM == (uint32_t)NMEA0183_NO_VALUE && D.ZDL.PointType == ' ', L"ZDL with empty fields: no value");
          DECODE("IIZDL,123456.78,1236.39,T,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ZDL with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIZDL,123456.78,1236.39,T"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ZDL: frame cut at any position"); }
        }
    };
}
