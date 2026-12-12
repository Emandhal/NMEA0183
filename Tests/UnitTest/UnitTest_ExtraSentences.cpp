// Unit tests of the NMEA0183 library for Visual Studio (CppUnitTest): DSC sentences, ABM, BBM, GMP, MLA, RLM and the sentences of the obsolete navigation systems
// Same tests as the ones of the bench (Tests/test_NMEA0183_Extra.cpp)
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
    #define DECODEe(body)   do { memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine(MakeFrame(body, '!'), &D); } while (0) // Encapsulation sentence

    static bool IsStr(const char* a, const char* b) { return strcmp(a, b) == 0; }


    TEST_CLASS(Extra_Sentences)
    {
    public:

        // ABM: UAIS Addressed Binary and Safety Related Message
        TEST_METHOD(Test_ABM)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODEe("IIABM,3,4,5,70039,7,8,Q6,10");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ABM && D.ParseIsValid, L"ABM decoded (error 0x?)");
          Assert::IsTrue(D.ABM.TotalSentences == 3u, L"ABM: D.ABM.TotalSentences == 3u");
          Assert::IsTrue(D.ABM.SentenceNumber == 4u, L"ABM: D.ABM.SentenceNumber == 4u");
          Assert::IsTrue(D.ABM.SequentialID == 5u, L"ABM: D.ABM.SequentialID == 5u");
          Assert::IsTrue(D.ABM.MMSI == 70039u, L"ABM: D.ABM.MMSI == 70039u");
          Assert::IsTrue(D.ABM.Channel == 7u, L"ABM: D.ABM.Channel == 7u");
          Assert::IsTrue(D.ABM.MessageID == 8u, L"ABM: D.ABM.MessageID == 8u");
          Assert::IsTrue(IsStr(D.ABM.Data, "Q6"), L"ABM: IsStr(D.ABM.Data, \"Q6\")");
          Assert::IsTrue(D.ABM.FillBits == 10u, L"ABM: D.ABM.FillBits == 10u");
          DECODEe("IIABM,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ABM with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ABM.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"ABM empty fields: no value");
          Assert::IsTrue(D.ABM.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"ABM empty fields: no value");
          Assert::IsTrue(D.ABM.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"ABM empty fields: no value");
          Assert::IsTrue(D.ABM.MMSI == (uint32_t)NMEA0183_NO_VALUE, L"ABM empty fields: no value");
          Assert::IsTrue(D.ABM.Channel == (uint8_t)NMEA0183_NO_VALUE, L"ABM empty fields: no value");
          Assert::IsTrue(D.ABM.MessageID == (uint8_t)NMEA0183_NO_VALUE, L"ABM empty fields: no value");
          Assert::IsTrue(D.ABM.Data[0] == '\0', L"ABM empty fields: no value");
          Assert::IsTrue(D.ABM.FillBits == (uint8_t)NMEA0183_NO_VALUE, L"ABM empty fields: no value");
          DECODEe("IIABM,3,4,5,70039,7,8,Q6,10,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ABM with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIABM,3,4,5,70039,7,8,Q6,10"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ABM: frame cut at any position"); }
          DECODE("IIABM,3,4,5,70039,7,8,Q6,10");
          Assert::IsTrue(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, L"ABM is an encapsulation sentence: with '$' it is unknown");
        }

        // BBM: UAIS Broadcast Binary Message
        TEST_METHOD(Test_BBM)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODEe("IIBBM,3,4,5,6,7,Q5,9");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_BBM && D.ParseIsValid, L"BBM decoded (error 0x?)");
          Assert::IsTrue(D.AISbroadcast.TotalSentences == 3u, L"BBM: D.AISbroadcast.TotalSentences == 3u");
          Assert::IsTrue(D.AISbroadcast.SentenceNumber == 4u, L"BBM: D.AISbroadcast.SentenceNumber == 4u");
          Assert::IsTrue(D.AISbroadcast.SequentialID == 5u, L"BBM: D.AISbroadcast.SequentialID == 5u");
          Assert::IsTrue(D.AISbroadcast.Channel == 6u, L"BBM: D.AISbroadcast.Channel == 6u");
          Assert::IsTrue(D.AISbroadcast.MessageID == 7u, L"BBM: D.AISbroadcast.MessageID == 7u");
          Assert::IsTrue(IsStr(D.AISbroadcast.Data, "Q5"), L"BBM: IsStr(D.AISbroadcast.Data, \"Q5\")");
          Assert::IsTrue(D.AISbroadcast.FillBits == 9u, L"BBM: D.AISbroadcast.FillBits == 9u");
          DECODEe("IIBBM,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"BBM with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.AISbroadcast.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"BBM empty fields: no value");
          Assert::IsTrue(D.AISbroadcast.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"BBM empty fields: no value");
          Assert::IsTrue(D.AISbroadcast.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"BBM empty fields: no value");
          Assert::IsTrue(D.AISbroadcast.Channel == (uint8_t)NMEA0183_NO_VALUE, L"BBM empty fields: no value");
          Assert::IsTrue(D.AISbroadcast.MessageID == (uint8_t)NMEA0183_NO_VALUE, L"BBM empty fields: no value");
          Assert::IsTrue(D.AISbroadcast.Data[0] == '\0', L"BBM empty fields: no value");
          Assert::IsTrue(D.AISbroadcast.FillBits == (uint8_t)NMEA0183_NO_VALUE, L"BBM empty fields: no value");
          DECODEe("IIBBM,3,4,5,6,7,Q5,9,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"BBM with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIBBM,3,4,5,6,7,Q5,9"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"BBM: frame cut at any position"); }
          DECODE("IIBBM,3,4,5,6,7,Q5,9");
          Assert::IsTrue(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, L"BBM is an encapsulation sentence: with '$' it is unknown");
        }

        // DCN: Decca Position
        TEST_METHOD(Test_DCN)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDCN,Q0,Q1,700.263,D,Q4,700.653,G,Q7,701.043,A,B,C,D,701.693,N,18");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DCN && D.ParseIsValid, L"DCN decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.DCN.ChainID, "Q0"), L"DCN: IsStr(D.DCN.ChainID, \"Q0\")");
          Assert::IsTrue(IsStr(D.DCN.RedZone, "Q1"), L"DCN: IsStr(D.DCN.RedZone, \"Q1\")");
          Assert::IsTrue(D.DCN.RedLOP == 700263u, L"DCN: D.DCN.RedLOP == 700263u");
          Assert::IsTrue(D.DCN.RedStatus == 'D', L"DCN: D.DCN.RedStatus == 'D'");
          Assert::IsTrue(IsStr(D.DCN.GreenZone, "Q4"), L"DCN: IsStr(D.DCN.GreenZone, \"Q4\")");
          Assert::IsTrue(D.DCN.GreenLOP == 700653u, L"DCN: D.DCN.GreenLOP == 700653u");
          Assert::IsTrue(D.DCN.GreenStatus == 'G', L"DCN: D.DCN.GreenStatus == 'G'");
          Assert::IsTrue(IsStr(D.DCN.PurpleZone, "Q7"), L"DCN: IsStr(D.DCN.PurpleZone, \"Q7\")");
          Assert::IsTrue(D.DCN.PurpleLOP == 701043u, L"DCN: D.DCN.PurpleLOP == 701043u");
          Assert::IsTrue(D.DCN.PurpleStatus == 'A', L"DCN: D.DCN.PurpleStatus == 'A'");
          Assert::IsTrue(D.DCN.RedNavigationUse == 'B', L"DCN: D.DCN.RedNavigationUse == 'B'");
          Assert::IsTrue(D.DCN.GreenNavigationUse == 'C', L"DCN: D.DCN.GreenNavigationUse == 'C'");
          Assert::IsTrue(D.DCN.PurpleNavigationUse == 'D', L"DCN: D.DCN.PurpleNavigationUse == 'D'");
          Assert::IsTrue(D.DCN.Uncertainty == 701693u, L"DCN: D.DCN.Uncertainty == 701693u");
          Assert::IsTrue(D.DCN.FixDataBasis == 18u, L"DCN: D.DCN.FixDataBasis == 18u");
          DECODE("IIDCN,,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"DCN with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DCN.ChainID[0] == '\0', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.RedZone[0] == '\0', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.RedLOP == (uint32_t)NMEA0183_NO_VALUE, L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.RedStatus == ' ', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.GreenZone[0] == '\0', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.GreenLOP == (uint32_t)NMEA0183_NO_VALUE, L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.GreenStatus == ' ', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.PurpleZone[0] == '\0', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.PurpleLOP == (uint32_t)NMEA0183_NO_VALUE, L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.PurpleStatus == ' ', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.RedNavigationUse == ' ', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.GreenNavigationUse == ' ', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.PurpleNavigationUse == ' ', L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.Uncertainty == (uint32_t)NMEA0183_NO_VALUE, L"DCN empty fields: no value");
          Assert::IsTrue(D.DCN.FixDataBasis == (uint8_t)NMEA0183_NO_VALUE, L"DCN empty fields: no value");
          DECODE("IIDCN,Q0,Q1,700.263,D,Q4,700.653,G,Q7,701.043,A,B,C,D,701.693,N,18,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DCN with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDCN,Q0,Q1,700.263,D,Q4,700.653,G,Q7,701.043,A,B,C,D,701.693,N,18"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DCN: frame cut at any position"); }
        }

        // DSC: Digital Selective Calling Information
        TEST_METHOD(Test_DSC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDSC,3,Q1,5,6,7,Q5,Q6,Q7,11,A,B");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DSC && D.ParseIsValid, L"DSC decoded (error 0x?)");
          Assert::IsTrue(D.DSC.FormatSpecifier == 3u, L"DSC: D.DSC.FormatSpecifier == 3u");
          Assert::IsTrue(IsStr(D.DSC.Address, "Q1"), L"DSC: IsStr(D.DSC.Address, \"Q1\")");
          Assert::IsTrue(D.DSC.Category == 5u, L"DSC: D.DSC.Category == 5u");
          Assert::IsTrue(D.DSC.Nature == 6u, L"DSC: D.DSC.Nature == 6u");
          Assert::IsTrue(D.DSC.CommunicationType == 7u, L"DSC: D.DSC.CommunicationType == 7u");
          Assert::IsTrue(IsStr(D.DSC.Position, "Q5"), L"DSC: IsStr(D.DSC.Position, \"Q5\")");
          Assert::IsTrue(IsStr(D.DSC.TimeOrPhone, "Q6"), L"DSC: IsStr(D.DSC.TimeOrPhone, \"Q6\")");
          Assert::IsTrue(IsStr(D.DSC.DistressMMSI, "Q7"), L"DSC: IsStr(D.DSC.DistressMMSI, \"Q7\")");
          Assert::IsTrue(D.DSC.DistressNature == 11u, L"DSC: D.DSC.DistressNature == 11u");
          Assert::IsTrue(D.DSC.Acknowledgement == 'A', L"DSC: D.DSC.Acknowledgement == 'A'");
          Assert::IsTrue(D.DSC.Expansion == 'B', L"DSC: D.DSC.Expansion == 'B'");
          DECODE("IIDSC,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"DSC with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DSC.FormatSpecifier == (uint8_t)NMEA0183_NO_VALUE, L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.Address[0] == '\0', L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.Category == (uint8_t)NMEA0183_NO_VALUE, L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.Nature == (uint8_t)NMEA0183_NO_VALUE, L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.CommunicationType == (uint8_t)NMEA0183_NO_VALUE, L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.Position[0] == '\0', L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.TimeOrPhone[0] == '\0', L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.DistressMMSI[0] == '\0', L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.DistressNature == (uint8_t)NMEA0183_NO_VALUE, L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.Acknowledgement == ' ', L"DSC empty fields: no value");
          Assert::IsTrue(D.DSC.Expansion == ' ', L"DSC empty fields: no value");
          DECODE("IIDSC,3,Q1,5,6,7,Q5,Q6,Q7,11,A,B,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DSC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDSC,3,Q1,5,6,7,Q5,Q6,Q7,11,A,B"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DSC: frame cut at any position"); }
        }

        // DSE: Expanded Digital Selective Calling
        TEST_METHOD(Test_DSE)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDSE,3,4,C,Q3,00,46500000,C01,TEXT");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DSE && D.ParseIsValid, L"DSE decoded (error 0x?)");
          Assert::IsTrue(D.DSE.TotalSentences == 3u, L"DSE: D.DSE.TotalSentences == 3u");
          Assert::IsTrue(D.DSE.SentenceNumber == 4u, L"DSE: D.DSE.SentenceNumber == 4u");
          Assert::IsTrue(D.DSE.Flag == 'C', L"DSE: D.DSE.Flag == 'C'");
          Assert::IsTrue(IsStr(D.DSE.MMSI, "Q3"), L"DSE: IsStr(D.DSE.MMSI, \"Q3\")");
          Assert::IsTrue((D.DSE.DataSetsCount == 2) && IsStr(D.DSE.DataSets[0].Code, "00") && IsStr(D.DSE.DataSets[0].Data, "46500000") && IsStr(D.DSE.DataSets[1].Code, "C01") && IsStr(D.DSE.DataSets[1].Data, "TEXT"), L"DSE: (D.DSE.DataSetsCount == 2) && IsStr(D.DSE.DataSets[0].Code, \"00\") && IsStr(D.DSE.DataSets[0].Data, \"46500000\") && Is");
          DECODE("IIDSE,,,,");
          Assert::IsTrue(E == ERR_OK, L"DSE with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DSE.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"DSE empty fields: no value");
          Assert::IsTrue(D.DSE.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"DSE empty fields: no value");
          Assert::IsTrue(D.DSE.Flag == ' ', L"DSE empty fields: no value");
          Assert::IsTrue(D.DSE.MMSI[0] == '\0', L"DSE empty fields: no value");
          Assert::IsTrue(D.DSE.DataSetsCount == 0, L"DSE empty fields: no value");
          DECODE("IIDSE,3,4,C,Q3,00,46500000,C01,TEXT,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DSE with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDSE,3,4,C,Q3,00,46500000,C01,TEXT"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DSE: frame cut at any position"); }
        }

        // DSI: DSC Transponder Initialize
        TEST_METHOD(Test_DSI)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDSI,3,4,Q2,1021,7,Q5,00,46500000,C01,TEXT,E");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DSI && D.ParseIsValid, L"DSI decoded (error 0x?)");
          Assert::IsTrue(D.DSCinit.TotalSentences == 3u, L"DSI: D.DSCinit.TotalSentences == 3u");
          Assert::IsTrue(D.DSCinit.SentenceNumber == 4u, L"DSI: D.DSCinit.SentenceNumber == 4u");
          Assert::IsTrue(IsStr(D.DSCinit.MMSI, "Q2"), L"DSI: IsStr(D.DSCinit.MMSI, \"Q2\")");
          Assert::IsTrue(D.DSCinit.Course == 1021u, L"DSI: D.DSCinit.Course == 1021u");
          Assert::IsTrue(D.DSCinit.VesselType == 7u, L"DSI: D.DSCinit.VesselType == 7u");
          Assert::IsTrue(IsStr(D.DSCinit.Area, "Q5"), L"DSI: IsStr(D.DSCinit.Area, \"Q5\")");
          Assert::IsTrue((D.DSCinit.DataSetsCount == 2) && IsStr(D.DSCinit.DataSets[0].Code, "00") && IsStr(D.DSCinit.DataSets[0].Data, "46500000") && IsStr(D.DSCinit.DataSets[1].Code, "C01") && IsStr(D.DSCinit.DataSets[1].Data, "TEXT"), L"DSI: (D.DSCinit.DataSetsCount == 2) && IsStr(D.DSCinit.DataSets[0].Code, \"00\") && IsStr(D.DSCinit.DataSets[0].Data, \"46500");
          Assert::IsTrue(D.DSCinit.Expansion == 'E', L"DSI: D.DSCinit.Expansion == 'E'");
          DECODE("IIDSI,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"DSI with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DSCinit.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"DSI empty fields: no value");
          Assert::IsTrue(D.DSCinit.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"DSI empty fields: no value");
          Assert::IsTrue(D.DSCinit.MMSI[0] == '\0', L"DSI empty fields: no value");
          Assert::IsTrue(D.DSCinit.Course == (uint16_t)NMEA0183_NO_VALUE, L"DSI empty fields: no value");
          Assert::IsTrue(D.DSCinit.VesselType == (uint8_t)NMEA0183_NO_VALUE, L"DSI empty fields: no value");
          Assert::IsTrue(D.DSCinit.Area[0] == '\0', L"DSI empty fields: no value");
          Assert::IsTrue(D.DSCinit.Expansion == ' ', L"DSI empty fields: no value");
          Assert::IsTrue(D.DSCinit.DataSetsCount == 0, L"DSI empty fields: no value");
          DECODE("IIDSI,3,4,Q2,1021,7,Q5,00,46500000,C01,TEXT,E,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DSI with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDSI,3,4,Q2,1021,7,Q5,00,46500000,C01,TEXT,E"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DSI: frame cut at any position"); }
        }

        // DSR: DSC Transponder Response
        TEST_METHOD(Test_DSR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDSR,3,4,Q2,00,46500000,C01,TEXT,E");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DSR && D.ParseIsValid, L"DSR decoded (error 0x?)");
          Assert::IsTrue(D.DSR.TotalSentences == 3u, L"DSR: D.DSR.TotalSentences == 3u");
          Assert::IsTrue(D.DSR.SentenceNumber == 4u, L"DSR: D.DSR.SentenceNumber == 4u");
          Assert::IsTrue(IsStr(D.DSR.MMSI, "Q2"), L"DSR: IsStr(D.DSR.MMSI, \"Q2\")");
          Assert::IsTrue((D.DSR.DataSetsCount == 2) && IsStr(D.DSR.DataSets[0].Code, "00") && IsStr(D.DSR.DataSets[0].Data, "46500000") && IsStr(D.DSR.DataSets[1].Code, "C01") && IsStr(D.DSR.DataSets[1].Data, "TEXT"), L"DSR: (D.DSR.DataSetsCount == 2) && IsStr(D.DSR.DataSets[0].Code, \"00\") && IsStr(D.DSR.DataSets[0].Data, \"46500000\") && Is");
          Assert::IsTrue(D.DSR.Expansion == 'E', L"DSR: D.DSR.Expansion == 'E'");
          DECODE("IIDSR,,,,");
          Assert::IsTrue(E == ERR_OK, L"DSR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DSR.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"DSR empty fields: no value");
          Assert::IsTrue(D.DSR.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"DSR empty fields: no value");
          Assert::IsTrue(D.DSR.MMSI[0] == '\0', L"DSR empty fields: no value");
          Assert::IsTrue(D.DSR.Expansion == ' ', L"DSR empty fields: no value");
          Assert::IsTrue(D.DSR.DataSetsCount == 0, L"DSR empty fields: no value");
          DECODE("IIDSR,3,4,Q2,00,46500000,C01,TEXT,E,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DSR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDSR,3,4,Q2,00,46500000,C01,TEXT,E"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DSR: frame cut at any position"); }
        }

        // GLC: Geographic Position, Loran-C
        TEST_METHOD(Test_GLC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIGLC,1000,700.133,C,700.393,E,700.653,G,700.913,J,701.173,B,701.433,D");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GLC && D.ParseIsValid, L"GLC decoded (error 0x?)");
          Assert::IsTrue(D.GLC.GRI == 1000u, L"GLC: D.GLC.GRI == 1000u");
          Assert::IsTrue(D.GLC.MasterTOA == 700133u, L"GLC: D.GLC.MasterTOA == 700133u");
          Assert::IsTrue(D.GLC.MasterStatus == 'C', L"GLC: D.GLC.MasterStatus == 'C'");
          Assert::IsTrue(D.GLC.TD1 == 700393u, L"GLC: D.GLC.TD1 == 700393u");
          Assert::IsTrue(D.GLC.TD1status == 'E', L"GLC: D.GLC.TD1status == 'E'");
          Assert::IsTrue(D.GLC.TD2 == 700653u, L"GLC: D.GLC.TD2 == 700653u");
          Assert::IsTrue(D.GLC.TD2status == 'G', L"GLC: D.GLC.TD2status == 'G'");
          Assert::IsTrue(D.GLC.TD3 == 700913u, L"GLC: D.GLC.TD3 == 700913u");
          Assert::IsTrue(D.GLC.TD3status == 'J', L"GLC: D.GLC.TD3status == 'J'");
          Assert::IsTrue(D.GLC.TD4 == 701173u, L"GLC: D.GLC.TD4 == 701173u");
          Assert::IsTrue(D.GLC.TD4status == 'B', L"GLC: D.GLC.TD4status == 'B'");
          Assert::IsTrue(D.GLC.TD5 == 701433u, L"GLC: D.GLC.TD5 == 701433u");
          Assert::IsTrue(D.GLC.TD5status == 'D', L"GLC: D.GLC.TD5status == 'D'");
          DECODE("IIGLC,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"GLC with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.GLC.GRI == (uint16_t)NMEA0183_NO_VALUE, L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.MasterTOA == (uint32_t)NMEA0183_NO_VALUE, L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.MasterStatus == ' ', L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD1 == (uint32_t)NMEA0183_NO_VALUE, L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD1status == ' ', L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD2 == (uint32_t)NMEA0183_NO_VALUE, L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD2status == ' ', L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD3 == (uint32_t)NMEA0183_NO_VALUE, L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD3status == ' ', L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD4 == (uint32_t)NMEA0183_NO_VALUE, L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD4status == ' ', L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD5 == (uint32_t)NMEA0183_NO_VALUE, L"GLC empty fields: no value");
          Assert::IsTrue(D.GLC.TD5status == ' ', L"GLC empty fields: no value");
          DECODE("IIGLC,1000,700.133,C,700.393,E,700.653,G,700.913,J,701.173,B,701.433,D,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GLC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIGLC,1000,700.133,C,700.393,E,700.653,G,700.913,J,701.173,B,701.433,D"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"GLC: frame cut at any position"); }
        }

        // GMP: GNSS Map Projection Fix Data
        TEST_METHOD(Test_GMP)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIGMP,123519.25,Q1,Q2,-3.58,-3.69,Q5,9,104.93,-4.13,-4.24,7013.03,1077");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GMP && D.ParseIsValid, L"GMP decoded (error 0x?)");
          Assert::IsTrue((D.GMP.Time.Hour == 12) && (D.GMP.Time.Minute == 35) && (D.GMP.Time.Second == 19) && (D.GMP.Time.MilliS == 250), L"GMP: (D.GMP.Time.Hour == 12) && (D.GMP.Time.Minute == 35) && (D.GMP.Time.Second == 19) && (D.GMP.Time.MilliS == 250)");
          Assert::IsTrue(IsStr(D.GMP.Projection, "Q1"), L"GMP: IsStr(D.GMP.Projection, \"Q1\")");
          Assert::IsTrue(IsStr(D.GMP.MapZone, "Q2"), L"GMP: IsStr(D.GMP.MapZone, \"Q2\")");
          Assert::IsTrue(D.GMP.X == -358, L"GMP: D.GMP.X == -358");
          Assert::IsTrue(D.GMP.Y == -369, L"GMP: D.GMP.Y == -369");
          Assert::IsTrue(IsStr(D.GMP.Mode, "Q5"), L"GMP: IsStr(D.GMP.Mode, \"Q5\")");
          Assert::IsTrue(D.GMP.SatellitesInUse == 9u, L"GMP: D.GMP.SatellitesInUse == 9u");
          Assert::IsTrue(D.GMP.HDOP == 10493u, L"GMP: D.GMP.HDOP == 10493u");
          Assert::IsTrue(D.GMP.Altitude == -413, L"GMP: D.GMP.Altitude == -413");
          Assert::IsTrue(D.GMP.GeoidalSeparation == -424, L"GMP: D.GMP.GeoidalSeparation == -424");
          Assert::IsTrue(D.GMP.DiffAge == 701303u, L"GMP: D.GMP.DiffAge == 701303u");
          Assert::IsTrue(D.GMP.DiffStation == 1077u, L"GMP: D.GMP.DiffStation == 1077u");
          DECODE("IIGMP,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"GMP with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.GMP.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.Projection[0] == '\0', L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.MapZone[0] == '\0', L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.X == NMEA0183_NO_VALUE_S32, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.Y == NMEA0183_NO_VALUE_S32, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.Mode[0] == '\0', L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.SatellitesInUse == (uint8_t)NMEA0183_NO_VALUE, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.HDOP == (uint16_t)NMEA0183_NO_VALUE, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.Altitude == NMEA0183_NO_VALUE_S32, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.GeoidalSeparation == NMEA0183_NO_VALUE_S32, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.DiffAge == (uint32_t)NMEA0183_NO_VALUE, L"GMP empty fields: no value");
          Assert::IsTrue(D.GMP.DiffStation == (uint16_t)NMEA0183_NO_VALUE, L"GMP empty fields: no value");
          DECODE("IIGMP,123519.25,Q1,Q2,-3.58,-3.69,Q5,9,104.93,-4.13,-4.24,7013.03,1077,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GMP with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIGMP,123519.25,Q1,Q2,-3.58,-3.69,Q5,9,104.93,-4.13,-4.24,7013.03,1077"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"GMP: frame cut at any position"); }
        }

        // LCD: Loran-C Signal Data
        TEST_METHOD(Test_LCD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IILCD,1000,100,-10,101,-11,102,-12,103,-13,104,-14,105,-15");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_LCD && D.ParseIsValid, L"LCD decoded (error 0x?)");
          Assert::IsTrue(D.LoranLCD.GRI == 1000u, L"LCD: D.LoranLCD.GRI == 1000u");
          Assert::IsTrue((D.LoranLCD.SNR[0] == 100) && (D.LoranLCD.ECD[0] == -10) && (D.LoranLCD.SNR[5] == 105) && (D.LoranLCD.ECD[5] == -15), L"LCD: (D.LoranLCD.SNR[0] == 100) && (D.LoranLCD.ECD[0] == -10) && (D.LoranLCD.SNR[5] == 105) && (D.LoranLCD.ECD[5] == -15)");
          DECODE("IILCD,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"LCD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.LoranLCD.GRI == (uint16_t)NMEA0183_NO_VALUE, L"LCD empty fields: no value");
          Assert::IsTrue((D.LoranLCD.SNR[3] == (uint16_t)NMEA0183_NO_VALUE) && (D.LoranLCD.ECD[3] == NMEA0183_NO_VALUE_S16), L"LCD empty fields: no value");
          DECODE("IILCD,1000,100,-10,101,-11,102,-12,103,-13,104,-14,105,-15,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"LCD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IILCD,1000,100,-10,101,-11,102,-12,103,-13,104,-14,105,-15"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"LCD: frame cut at any position"); }
        }

        // MLA: GLONASS Almanac Data
        TEST_METHOD(Test_MLA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIMLA,3,4,5,1021,A1,1F29,9F,1F27,1F26,3C4D55,3C4D54,3C4D53,3C4D52,1F21,1F20");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_MLA && D.ParseIsValid, L"MLA decoded (error 0x?)");
          Assert::IsTrue(D.MLA.TotalSentences == 3u, L"MLA: D.MLA.TotalSentences == 3u");
          Assert::IsTrue(D.MLA.SentenceNumber == 4u, L"MLA: D.MLA.SentenceNumber == 4u");
          Assert::IsTrue(D.MLA.SatelliteID == 5u, L"MLA: D.MLA.SatelliteID == 5u");
          Assert::IsTrue(D.MLA.CalendarDay == 1021u, L"MLA: D.MLA.CalendarDay == 1021u");
          Assert::IsTrue(D.MLA.HealthAndFrequency == 0xA1u, L"MLA: D.MLA.HealthAndFrequency == 0xA1u");
          Assert::IsTrue(D.MLA.Eccentricity == 0x1F29u, L"MLA: D.MLA.Eccentricity == 0x1F29u");
          Assert::IsTrue(D.MLA.DeltaTdot == 0x9Fu, L"MLA: D.MLA.DeltaTdot == 0x9Fu");
          Assert::IsTrue(D.MLA.ArgumentOfPerigee == 0x1F27u, L"MLA: D.MLA.ArgumentOfPerigee == 0x1F27u");
          Assert::IsTrue(D.MLA.TimeScaleCorrectionMSB == 0x1F26u, L"MLA: D.MLA.TimeScaleCorrectionMSB == 0x1F26u");
          Assert::IsTrue(D.MLA.DeltaT == 0x3C4D55u, L"MLA: D.MLA.DeltaT == 0x3C4D55u");
          Assert::IsTrue(D.MLA.AscendingNodeTime == 0x3C4D54u, L"MLA: D.MLA.AscendingNodeTime == 0x3C4D54u");
          Assert::IsTrue(D.MLA.AscendingNodeLongitude == 0x3C4D53u, L"MLA: D.MLA.AscendingNodeLongitude == 0x3C4D53u");
          Assert::IsTrue(D.MLA.InclinationCorrection == 0x3C4D52u, L"MLA: D.MLA.InclinationCorrection == 0x3C4D52u");
          Assert::IsTrue(D.MLA.TimeScaleCorrectionLSB == 0x1F21u, L"MLA: D.MLA.TimeScaleCorrectionLSB == 0x1F21u");
          Assert::IsTrue(D.MLA.TimeScaleShift == 0x1F20u, L"MLA: D.MLA.TimeScaleShift == 0x1F20u");
          DECODE("IIMLA,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"MLA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.MLA.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.SatelliteID == (uint8_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.CalendarDay == (uint16_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.HealthAndFrequency == (uint8_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.Eccentricity == (uint16_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.DeltaTdot == (uint8_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.ArgumentOfPerigee == (uint16_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.TimeScaleCorrectionMSB == (uint16_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.DeltaT == (uint32_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.AscendingNodeTime == (uint32_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.AscendingNodeLongitude == (uint32_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.InclinationCorrection == (uint32_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.TimeScaleCorrectionLSB == (uint16_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          Assert::IsTrue(D.MLA.TimeScaleShift == (uint16_t)NMEA0183_NO_VALUE, L"MLA empty fields: no value");
          DECODE("IIMLA,3,4,5,1021,A1,1F29,9F,1F27,1F26,3C4D55,3C4D54,3C4D53,3C4D52,1F21,1F20,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"MLA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIMLA,3,4,5,1021,A1,1F29,9F,1F27,1F26,3C4D55,3C4D54,3C4D53,3C4D52,1F21,1F20"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"MLA: frame cut at any position"); }
        }

        // RMA: Recommended Minimum Specific Loran-C Data
        TEST_METHOD(Test_RMA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIRMA,A,4807.038,N,01131.500,W,700.393,700.523,70.0653,70.0783,3.1,E,J");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RMA && D.ParseIsValid, L"RMA decoded (error 0x?)");
          Assert::IsTrue(D.RMA.Status == 'A', L"RMA: D.RMA.Status == 'A'");
          Assert::IsTrue((D.RMA.Latitude.Degree == 48) && (D.RMA.Latitude.Minute == 70380000u) && (D.RMA.Latitude.Direction == 'N'), L"RMA: (D.RMA.Latitude.Degree == 48) && (D.RMA.Latitude.Minute == 70380000u) && (D.RMA.Latitude.Direction == 'N')");
          Assert::IsTrue((D.RMA.Longitude.Degree == 11) && (D.RMA.Longitude.Minute == 315000000u) && (D.RMA.Longitude.Direction == 'W'), L"RMA: (D.RMA.Longitude.Degree == 11) && (D.RMA.Longitude.Minute == 315000000u) && (D.RMA.Longitude.Direction == 'W')");
          Assert::IsTrue(D.RMA.TDA == 700393u, L"RMA: D.RMA.TDA == 700393u");
          Assert::IsTrue(D.RMA.TDB == 700523u, L"RMA: D.RMA.TDB == 700523u");
          Assert::IsTrue(D.RMA.Speed == 700653u, L"RMA: D.RMA.Speed == 700653u");
          Assert::IsTrue(D.RMA.Track == 700783u, L"RMA: D.RMA.Track == 700783u");
          Assert::IsTrue((D.RMA.Variation.Value == 310) && (D.RMA.Variation.Direction == 'E'), L"RMA: (D.RMA.Variation.Value == 310) && (D.RMA.Variation.Direction == 'E')");
          Assert::IsTrue(D.RMA.Mode == 'J', L"RMA: D.RMA.Mode == 'J'");
          DECODE("IIRMA,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"RMA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.RMA.Status == ' ', L"RMA empty fields: no value");
          Assert::IsTrue((D.RMA.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.RMA.Latitude.Direction == ' '), L"RMA empty fields: no value");
          Assert::IsTrue((D.RMA.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.RMA.Longitude.Direction == ' '), L"RMA empty fields: no value");
          Assert::IsTrue(D.RMA.TDA == (uint32_t)NMEA0183_NO_VALUE, L"RMA empty fields: no value");
          Assert::IsTrue(D.RMA.TDB == (uint32_t)NMEA0183_NO_VALUE, L"RMA empty fields: no value");
          Assert::IsTrue(D.RMA.Speed == (uint32_t)NMEA0183_NO_VALUE, L"RMA empty fields: no value");
          Assert::IsTrue(D.RMA.Track == (uint32_t)NMEA0183_NO_VALUE, L"RMA empty fields: no value");
          Assert::IsTrue(D.RMA.Variation.Value == (uint16_t)NMEA0183_NO_VALUE, L"RMA empty fields: no value");
          Assert::IsTrue(D.RMA.Mode == ' ', L"RMA empty fields: no value");
          DECODE("IIRMA,A,4807.038,N,01131.500,W,700.393,700.523,70.0653,70.0783,3.1,E,J,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"RMA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIRMA,A,4807.038,N,01131.500,W,700.393,700.523,70.0653,70.0783,3.1,E,J"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"RMA: frame cut at any position"); }
        }

        // RLM: Return Link Message
        TEST_METHOD(Test_RLM)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIRLM,Q0,123519.25,C,Q3");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RLM && D.ParseIsValid, L"RLM decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.RLM.Beacon, "Q0"), L"RLM: IsStr(D.RLM.Beacon, \"Q0\")");
          Assert::IsTrue((D.RLM.Time.Hour == 12) && (D.RLM.Time.Minute == 35) && (D.RLM.Time.Second == 19) && (D.RLM.Time.MilliS == 250), L"RLM: (D.RLM.Time.Hour == 12) && (D.RLM.Time.Minute == 35) && (D.RLM.Time.Second == 19) && (D.RLM.Time.MilliS == 250)");
          Assert::IsTrue(D.RLM.MessageCode == 'C', L"RLM: D.RLM.MessageCode == 'C'");
          Assert::IsTrue(IsStr(D.RLM.Body, "Q3"), L"RLM: IsStr(D.RLM.Body, \"Q3\")");
          DECODE("IIRLM,,,,");
          Assert::IsTrue(E == ERR_OK, L"RLM with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.RLM.Beacon[0] == '\0', L"RLM empty fields: no value");
          Assert::IsTrue(D.RLM.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"RLM empty fields: no value");
          Assert::IsTrue(D.RLM.MessageCode == ' ', L"RLM empty fields: no value");
          Assert::IsTrue(D.RLM.Body[0] == '\0', L"RLM empty fields: no value");
          DECODE("IIRLM,Q0,123519.25,C,Q3,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"RLM with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIRLM,Q0,123519.25,C,Q3"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"RLM: frame cut at any position"); }
        }

        // GLA: Position Fix of a Loran-C or Omega Receiver
        TEST_METHOD(Test_GLA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIGLA,123519.25,4807.038,N,01131.500,W,Q3");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GLA && D.ParseIsValid, L"GLA decoded (error 0x?)");
          Assert::IsTrue((D.GLA.Time.Hour == 12) && (D.GLA.Time.Minute == 35) && (D.GLA.Time.Second == 19) && (D.GLA.Time.MilliS == 250), L"GLA: (D.GLA.Time.Hour == 12) && (D.GLA.Time.Minute == 35) && (D.GLA.Time.Second == 19) && (D.GLA.Time.MilliS == 250)");
          Assert::IsTrue((D.GLA.Latitude.Degree == 48) && (D.GLA.Latitude.Minute == 70380000u) && (D.GLA.Latitude.Direction == 'N'), L"GLA: (D.GLA.Latitude.Degree == 48) && (D.GLA.Latitude.Minute == 70380000u) && (D.GLA.Latitude.Direction == 'N')");
          Assert::IsTrue((D.GLA.Longitude.Degree == 11) && (D.GLA.Longitude.Minute == 315000000u) && (D.GLA.Longitude.Direction == 'W'), L"GLA: (D.GLA.Longitude.Degree == 11) && (D.GLA.Longitude.Minute == 315000000u) && (D.GLA.Longitude.Direction == 'W')");
          Assert::IsTrue(IsStr(D.GLA.WaypointID, "Q3"), L"GLA: IsStr(D.GLA.WaypointID, \"Q3\")");
          DECODE("IIGLA,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"GLA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.GLA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"GLA empty fields: no value");
          Assert::IsTrue((D.GLA.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GLA.Latitude.Direction == ' '), L"GLA empty fields: no value");
          Assert::IsTrue((D.GLA.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GLA.Longitude.Direction == ' '), L"GLA empty fields: no value");
          Assert::IsTrue(D.GLA.WaypointID[0] == '\0', L"GLA empty fields: no value");
          DECODE("IIGLA,123519.25,4807.038,N,01131.500,W,Q3,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GLA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIGLA,123519.25,4807.038,N,01131.500,W,Q3"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"GLA: frame cut at any position"); }
          DECODE("IIGLF,123519.25,4807.038,N,01131.500,W,Q3");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GLF && (D.GLF.Time.Hour == 12) && (D.GLF.Time.Minute == 35) && (D.GLF.Time.Second == 19) && (D.GLF.Time.MilliS == 250), L"GLF decoded (error 0x?)");
          DECODE("IIGLP,123519.25,4807.038,N,01131.500,W,Q3");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GLP && (D.GLP.Time.Hour == 12) && (D.GLP.Time.Minute == 35) && (D.GLP.Time.Second == 19) && (D.GLP.Time.MilliS == 250), L"GLP decoded (error 0x?)");
          DECODE("IIGOA,123519.25,4807.038,N,01131.500,W,Q3");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GOA && (D.GOA.Time.Hour == 12) && (D.GOA.Time.Minute == 35) && (D.GOA.Time.Second == 19) && (D.GOA.Time.MilliS == 250), L"GOA decoded (error 0x?)");
          DECODE("IIGOF,123519.25,4807.038,N,01131.500,W,Q3");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GOF && (D.GOF.Time.Hour == 12) && (D.GOF.Time.Minute == 35) && (D.GOF.Time.Second == 19) && (D.GOF.Time.MilliS == 250), L"GOF decoded (error 0x?)");
          DECODE("IIGOP,123519.25,4807.038,N,01131.500,W,Q3");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GOP && (D.GOP.Time.Hour == 12) && (D.GOP.Time.Minute == 35) && (D.GOP.Time.Second == 19) && (D.GOP.Time.MilliS == 250), L"GOP decoded (error 0x?)");
        }

        // GXA: Position Fix of a Transit Receiver
        TEST_METHOD(Test_GXA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIGXA,123519.25,4807.038,N,01131.500,W,Q3,7");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GXA && D.ParseIsValid, L"GXA decoded (error 0x?)");
          Assert::IsTrue((D.GXA.Time.Hour == 12) && (D.GXA.Time.Minute == 35) && (D.GXA.Time.Second == 19) && (D.GXA.Time.MilliS == 250), L"GXA: (D.GXA.Time.Hour == 12) && (D.GXA.Time.Minute == 35) && (D.GXA.Time.Second == 19) && (D.GXA.Time.MilliS == 250)");
          Assert::IsTrue((D.GXA.Latitude.Degree == 48) && (D.GXA.Latitude.Minute == 70380000u) && (D.GXA.Latitude.Direction == 'N'), L"GXA: (D.GXA.Latitude.Degree == 48) && (D.GXA.Latitude.Minute == 70380000u) && (D.GXA.Latitude.Direction == 'N')");
          Assert::IsTrue((D.GXA.Longitude.Degree == 11) && (D.GXA.Longitude.Minute == 315000000u) && (D.GXA.Longitude.Direction == 'W'), L"GXA: (D.GXA.Longitude.Degree == 11) && (D.GXA.Longitude.Minute == 315000000u) && (D.GXA.Longitude.Direction == 'W')");
          Assert::IsTrue(IsStr(D.GXA.WaypointID, "Q3"), L"GXA: IsStr(D.GXA.WaypointID, \"Q3\")");
          Assert::IsTrue(D.GXA.SatelliteNumber == 7u, L"GXA: D.GXA.SatelliteNumber == 7u");
          DECODE("IIGXA,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"GXA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.GXA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"GXA empty fields: no value");
          Assert::IsTrue((D.GXA.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GXA.Latitude.Direction == ' '), L"GXA empty fields: no value");
          Assert::IsTrue((D.GXA.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.GXA.Longitude.Direction == ' '), L"GXA empty fields: no value");
          Assert::IsTrue(D.GXA.WaypointID[0] == '\0', L"GXA empty fields: no value");
          Assert::IsTrue(D.GXA.SatelliteNumber == (uint8_t)NMEA0183_NO_VALUE, L"GXA empty fields: no value");
          DECODE("IIGXA,123519.25,4807.038,N,01131.500,W,Q3,7,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GXA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIGXA,123519.25,4807.038,N,01131.500,W,Q3,7"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"GXA: frame cut at any position"); }
          DECODE("IIGXF,123519.25,4807.038,N,01131.500,W,Q3,7");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GXF && (D.GXF.Time.Hour == 12) && (D.GXF.Time.Minute == 35) && (D.GXF.Time.Second == 19) && (D.GXF.Time.MilliS == 250), L"GXF decoded (error 0x?)");
          DECODE("IIGXP,123519.25,4807.038,N,01131.500,W,Q3,7");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GXP && (D.GXP.Time.Hour == 12) && (D.GXP.Time.Minute == 35) && (D.GXP.Time.Second == 19) && (D.GXP.Time.MilliS == 250), L"GXP decoded (error 0x?)");
        }

        // GTD: Geographic Position in Loran-C Time Differences
        TEST_METHOD(Test_GTD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIGTD,700.003,700.133,700.263,700.393,700.523");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GTD && D.ParseIsValid, L"GTD decoded (error 0x?)");
          Assert::IsTrue(D.GTD.TD1 == 700003u, L"GTD: D.GTD.TD1 == 700003u");
          Assert::IsTrue(D.GTD.TD2 == 700133u, L"GTD: D.GTD.TD2 == 700133u");
          Assert::IsTrue(D.GTD.TD3 == 700263u, L"GTD: D.GTD.TD3 == 700263u");
          Assert::IsTrue(D.GTD.TD4 == 700393u, L"GTD: D.GTD.TD4 == 700393u");
          Assert::IsTrue(D.GTD.TD5 == 700523u, L"GTD: D.GTD.TD5 == 700523u");
          DECODE("IIGTD,,,,,");
          Assert::IsTrue(E == ERR_OK, L"GTD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.GTD.TD1 == (uint32_t)NMEA0183_NO_VALUE, L"GTD empty fields: no value");
          Assert::IsTrue(D.GTD.TD2 == (uint32_t)NMEA0183_NO_VALUE, L"GTD empty fields: no value");
          Assert::IsTrue(D.GTD.TD3 == (uint32_t)NMEA0183_NO_VALUE, L"GTD empty fields: no value");
          Assert::IsTrue(D.GTD.TD4 == (uint32_t)NMEA0183_NO_VALUE, L"GTD empty fields: no value");
          Assert::IsTrue(D.GTD.TD5 == (uint32_t)NMEA0183_NO_VALUE, L"GTD empty fields: no value");
          DECODE("IIGTD,700.003,700.133,700.263,700.393,700.523,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GTD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIGTD,700.003,700.133,700.263,700.393,700.523"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"GTD: frame cut at any position"); }
        }

        // OLN: Omega Lane Numbers
        TEST_METHOD(Test_OLN)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIOLN,SA,1007,1014,SD,1028,1035,SG,1049,1056");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_OLN && D.ParseIsValid, L"OLN decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.OLN.Pair1, "SA"), L"OLN: IsStr(D.OLN.Pair1, \"SA\")");
          Assert::IsTrue(D.OLN.Lane1 == 1007u, L"OLN: D.OLN.Lane1 == 1007u");
          Assert::IsTrue(D.OLN.Centilane1 == 1014u, L"OLN: D.OLN.Centilane1 == 1014u");
          Assert::IsTrue(IsStr(D.OLN.Pair2, "SD"), L"OLN: IsStr(D.OLN.Pair2, \"SD\")");
          Assert::IsTrue(D.OLN.Lane2 == 1028u, L"OLN: D.OLN.Lane2 == 1028u");
          Assert::IsTrue(D.OLN.Centilane2 == 1035u, L"OLN: D.OLN.Centilane2 == 1035u");
          Assert::IsTrue(IsStr(D.OLN.Pair3, "SG"), L"OLN: IsStr(D.OLN.Pair3, \"SG\")");
          Assert::IsTrue(D.OLN.Lane3 == 1049u, L"OLN: D.OLN.Lane3 == 1049u");
          Assert::IsTrue(D.OLN.Centilane3 == 1056u, L"OLN: D.OLN.Centilane3 == 1056u");
          DECODE("IIOLN,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"OLN with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.OLN.Pair1[0] == '\0', L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Lane1 == (uint16_t)NMEA0183_NO_VALUE, L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Centilane1 == (uint16_t)NMEA0183_NO_VALUE, L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Pair2[0] == '\0', L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Lane2 == (uint16_t)NMEA0183_NO_VALUE, L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Centilane2 == (uint16_t)NMEA0183_NO_VALUE, L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Pair3[0] == '\0', L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Lane3 == (uint16_t)NMEA0183_NO_VALUE, L"OLN empty fields: no value");
          Assert::IsTrue(D.OLN.Centilane3 == (uint16_t)NMEA0183_NO_VALUE, L"OLN empty fields: no value");
          DECODE("IIOLN,SA,1007,1014,SD,1028,1035,SG,1049,1056,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"OLN with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIOLN,SA,1007,1014,SD,1028,1035,SG,1049,1056"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"OLN: frame cut at any position"); }
        }

        // OLW: Omega Lane Width
        TEST_METHOD(Test_OLW)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIOLW,700.003,N,70026,M");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_OLW && D.ParseIsValid, L"OLW decoded (error 0x?)");
          Assert::IsTrue(D.OLW.WidthNM == 700003u, L"OLW: D.OLW.WidthNM == 700003u");
          Assert::IsTrue(D.OLW.WidthMeters == 70026u, L"OLW: D.OLW.WidthMeters == 70026u");
          DECODE("IIOLW,,,,");
          Assert::IsTrue(E == ERR_OK, L"OLW with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.OLW.WidthNM == (uint32_t)NMEA0183_NO_VALUE, L"OLW empty fields: no value");
          Assert::IsTrue(D.OLW.WidthMeters == (uint32_t)NMEA0183_NO_VALUE, L"OLW empty fields: no value");
          DECODE("IIOLW,700.003,N,70026,M,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"OLW with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIOLW,700.003,N,70026,M"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"OLW: frame cut at any position"); }
        }

        // OMP: Omega Station Pairs
        TEST_METHOD(Test_OMP)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIOMP,1,SB,2,SD,3,SF");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_OMP && D.ParseIsValid, L"OMP decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.OMP.Pair1, "SB"), L"OMP: IsStr(D.OMP.Pair1, \"SB\")");
          Assert::IsTrue(IsStr(D.OMP.Pair2, "SD"), L"OMP: IsStr(D.OMP.Pair2, \"SD\")");
          Assert::IsTrue(IsStr(D.OMP.Pair3, "SF"), L"OMP: IsStr(D.OMP.Pair3, \"SF\")");
          DECODE("IIOMP,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"OMP with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.OMP.Pair1[0] == '\0', L"OMP empty fields: no value");
          Assert::IsTrue(D.OMP.Pair2[0] == '\0', L"OMP empty fields: no value");
          Assert::IsTrue(D.OMP.Pair3[0] == '\0', L"OMP empty fields: no value");
          DECODE("IIOMP,1,SB,2,SD,3,SF,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"OMP with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIOMP,1,SB,2,SD,3,SF"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"OMP: frame cut at any position"); }
        }

        // ONZ: Omega Zone Number
        TEST_METHOD(Test_ONZ)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIONZ,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ONZ && D.ParseIsValid, L"ONZ decoded (error 0x?)");
          Assert::IsTrue(D.ONZ.Zone == 'A', L"ONZ: D.ONZ.Zone == 'A'");
          DECODE("IIONZ,");
          Assert::IsTrue(E == ERR_OK, L"ONZ with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ONZ.Zone == ' ', L"ONZ empty fields: no value");
          DECODE("IIONZ,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ONZ with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIONZ,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ONZ: frame cut at any position"); }
        }

        // SBK: Loran-C Warning Status
        TEST_METHOD(Test_SBK)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISBK,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SBK && D.ParseIsValid, L"SBK decoded (error 0x?)");
          Assert::IsTrue(D.SBK.WarningFlag == 'A', L"SBK: D.SBK.WarningFlag == 'A'");
          DECODE("IISBK,");
          Assert::IsTrue(E == ERR_OK, L"SBK with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.SBK.WarningFlag == ' ', L"SBK empty fields: no value");
          DECODE("IISBK,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SBK with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISBK,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SBK: frame cut at any position"); }
          DECODE("IISCY,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SCY && D.SCY.WarningFlag == 'A', L"SCY decoded (error 0x?)");
          DECODE("IISNU,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SNU && D.SNU.WarningFlag == 'A', L"SNU decoded (error 0x?)");
        }

        // SCD: Loran-C ECDs
        TEST_METHOD(Test_SCD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISCD,0,-20,1,-11,2,-2,3,7,4,16,5,25");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SCD && D.ParseIsValid, L"SCD decoded (error 0x?)");
          Assert::IsTrue((D.LoranSCD.ECD[0] == -20) && (D.LoranSCD.ECD[1] == -11) && (D.LoranSCD.ECD[5] == 25), L"SCD: (D.LoranSCD.ECD[0] == -20) && (D.LoranSCD.ECD[1] == -11) && (D.LoranSCD.ECD[5] == 25)");
          DECODE("IISCD,0,,1,,2,,3,,4,,5,");
          Assert::IsTrue(E == ERR_OK, L"SCD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.LoranSCD.ECD[5] == NMEA0183_NO_VALUE_S16, L"SCD empty fields: no value");
          DECODE("IISCD,0,-20,1,-11,2,-2,3,7,4,16,5,25,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SCD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISCD,0,-20,1,-11,2,-2,3,7,4,16,5,25"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SCD: frame cut at any position"); }
        }

        // SDB: Loran-C Signal Strength
        TEST_METHOD(Test_SDB)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISDB,-3.25");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SDB && D.ParseIsValid, L"SDB decoded (error 0x?)");
          Assert::IsTrue(D.SDB.Strength == -325, L"SDB: D.SDB.Strength == -325");
          DECODE("IISDB,");
          Assert::IsTrue(E == ERR_OK, L"SDB with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.SDB.Strength == NMEA0183_NO_VALUE_S32, L"SDB empty fields: no value");
          DECODE("IISDB,-3.25,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SDB with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISDB,-3.25"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SDB: frame cut at any position"); }
        }

        // SGR: Loran-C Chain Identifier
        TEST_METHOD(Test_SGR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISGR,1000");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SGR && D.ParseIsValid, L"SGR decoded (error 0x?)");
          Assert::IsTrue(D.SGR.GRI == 1000u, L"SGR: D.SGR.GRI == 1000u");
          DECODE("IISGR,");
          Assert::IsTrue(E == ERR_OK, L"SGR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.SGR.GRI == (uint16_t)NMEA0183_NO_VALUE, L"SGR empty fields: no value");
          DECODE("IISGR,1000,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SGR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISGR,1000"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SGR: frame cut at any position"); }
        }

        // SIU: Loran-C Stations in Use
        TEST_METHOD(Test_SIU)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISIU,1,2,,4,5,6,7,8");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SIU && D.ParseIsValid, L"SIU decoded (error 0x?)");
          Assert::IsTrue((D.SIU.Stations[0] == 1) && (D.SIU.Stations[2] == (uint8_t)NMEA0183_NO_VALUE) && (D.SIU.Stations[7] == 8), L"SIU: (D.SIU.Stations[0] == 1) && (D.SIU.Stations[2] == (uint8_t)NMEA0183_NO_VALUE) && (D.SIU.Stations[7] == 8)");
          DECODE("IISIU,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"SIU with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.SIU.Stations[0] == (uint8_t)NMEA0183_NO_VALUE, L"SIU empty fields: no value");
          DECODE("IISIU,1,2,,4,5,6,7,8,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SIU with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISIU,1,2,,4,5,6,7,8"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SIU: frame cut at any position"); }
        }

        // SLC: Loran-C Status
        TEST_METHOD(Test_SLC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IISLC,A,V,B,100,A,V,A,V,200,A,V,A,V,201,A,V,A,V,202,A,V,A,V,203,A,V,A,V,204");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_SLC && D.ParseIsValid, L"SLC decoded (error 0x?)");
          Assert::IsTrue((D.SLC.Stations[0].Used == ' ') && (D.SLC.Stations[0].Blink == 'A') && (D.SLC.Stations[0].CycleLock == 'V') && (D.SLC.Stations[0].SNRwarning == 'B') && (D.SLC.Stations[0].SNR == 100), L"SLC: (D.SLC.Stations[0].Used == ' ') && (D.SLC.Stations[0].Blink == 'A') && (D.SLC.Stations[0].CycleLock == 'V') && (D.SLC.St");
          Assert::IsTrue((D.SLC.Stations[5].Used == 'A') && (D.SLC.Stations[5].Blink == 'V') && (D.SLC.Stations[5].SNR == 204), L"SLC: (D.SLC.Stations[5].Used == 'A') && (D.SLC.Stations[5].Blink == 'V') && (D.SLC.Stations[5].SNR == 204)");
          DECODE("IISLC,,,,,,,,,,,,,,,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"SLC with empty fields is decoded (error 0x?)");
          Assert::IsTrue((D.SLC.Stations[5].Used == ' ') && (D.SLC.Stations[5].SNR == (uint16_t)NMEA0183_NO_VALUE), L"SLC empty fields: no value");
          DECODE("IISLC,A,V,B,100,A,V,A,V,200,A,V,A,V,201,A,V,A,V,202,A,V,A,V,203,A,V,A,V,204,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SLC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IISLC,A,V,B,100,A,V,A,V,200,A,V,A,V,201,A,V,A,V,202,A,V,A,V,203,A,V,A,V,204"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"SLC: frame cut at any position"); }
        }

        // TEP: Transit Satellite Predicted Elevation
        TEST_METHOD(Test_TEP)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITEP,100.03,D");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TEP && D.ParseIsValid, L"TEP decoded (error 0x?)");
          Assert::IsTrue(D.TEP.Elevation == 10003u, L"TEP: D.TEP.Elevation == 10003u");
          DECODE("IITEP,,");
          Assert::IsTrue(E == ERR_OK, L"TEP with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TEP.Elevation == (uint16_t)NMEA0183_NO_VALUE, L"TEP empty fields: no value");
          DECODE("IITEP,100.03,D,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TEP with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITEP,100.03,D"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TEP: frame cut at any position"); }
        }

        // TGA: Transit Satellite Antenna and Geoidal Heights
        TEST_METHOD(Test_TGA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITGA,-3.25,M,-3.47,M,-3.69,M");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TGA && D.ParseIsValid, L"TGA decoded (error 0x?)");
          Assert::IsTrue(D.TGA.AntennaHeight == -325, L"TGA: D.TGA.AntennaHeight == -325");
          Assert::IsTrue(D.TGA.GeoidalHeight == -347, L"TGA: D.TGA.GeoidalHeight == -347");
          Assert::IsTrue(D.TGA.AntennaGeoidalHeight == -369, L"TGA: D.TGA.AntennaGeoidalHeight == -369");
          DECODE("IITGA,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"TGA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TGA.AntennaHeight == NMEA0183_NO_VALUE_S32, L"TGA empty fields: no value");
          Assert::IsTrue(D.TGA.GeoidalHeight == NMEA0183_NO_VALUE_S32, L"TGA empty fields: no value");
          Assert::IsTrue(D.TGA.AntennaGeoidalHeight == NMEA0183_NO_VALUE_S32, L"TGA empty fields: no value");
          DECODE("IITGA,-3.25,M,-3.47,M,-3.69,M,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TGA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITGA,-3.25,M,-3.47,M,-3.69,M"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TGA: frame cut at any position"); }
        }

        // TIF: Transit Satellite Initial Flag
        TEST_METHOD(Test_TIF)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITIF,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TIF && D.ParseIsValid, L"TIF decoded (error 0x?)");
          Assert::IsTrue(D.TIF.Flag == 'A', L"TIF: D.TIF.Flag == 'A'");
          DECODE("IITIF,");
          Assert::IsTrue(E == ERR_OK, L"TIF with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TIF.Flag == ' ', L"TIF empty fields: no value");
          DECODE("IITIF,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TIF with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITIF,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TIF: frame cut at any position"); }
        }

        // TRF: Transit Fix Data
        TEST_METHOD(Test_TRF)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITRF,123519.25,030298,4807.038,N,01131.500,W,102.83,1035,1042,7009.13,1056,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TRF && D.ParseIsValid, L"TRF decoded (error 0x?)");
          Assert::IsTrue((D.TRF.Time.Hour == 12) && (D.TRF.Time.Minute == 35) && (D.TRF.Time.Second == 19) && (D.TRF.Time.MilliS == 250), L"TRF: (D.TRF.Time.Hour == 12) && (D.TRF.Time.Minute == 35) && (D.TRF.Time.Second == 19) && (D.TRF.Time.MilliS == 250)");
          Assert::IsTrue((D.TRF.Date.Day == 3) && (D.TRF.Date.Month == 2) && (D.TRF.Date.Year == 98), L"TRF: (D.TRF.Date.Day == 3) && (D.TRF.Date.Month == 2) && (D.TRF.Date.Year == 98)");
          Assert::IsTrue((D.TRF.Latitude.Degree == 48) && (D.TRF.Latitude.Minute == 70380000u) && (D.TRF.Latitude.Direction == 'N'), L"TRF: (D.TRF.Latitude.Degree == 48) && (D.TRF.Latitude.Minute == 70380000u) && (D.TRF.Latitude.Direction == 'N')");
          Assert::IsTrue((D.TRF.Longitude.Degree == 11) && (D.TRF.Longitude.Minute == 315000000u) && (D.TRF.Longitude.Direction == 'W'), L"TRF: (D.TRF.Longitude.Degree == 11) && (D.TRF.Longitude.Minute == 315000000u) && (D.TRF.Longitude.Direction == 'W')");
          Assert::IsTrue(D.TRF.Elevation == 10283u, L"TRF: D.TRF.Elevation == 10283u");
          Assert::IsTrue(D.TRF.Iterations == 1035u, L"TRF: D.TRF.Iterations == 1035u");
          Assert::IsTrue(D.TRF.DopplerIntervals == 1042u, L"TRF: D.TRF.DopplerIntervals == 1042u");
          Assert::IsTrue(D.TRF.UpdateDistance == 700913u, L"TRF: D.TRF.UpdateDistance == 700913u");
          Assert::IsTrue(D.TRF.SatelliteID == 1056u, L"TRF: D.TRF.SatelliteID == 1056u");
          Assert::IsTrue(D.TRF.Status == 'A', L"TRF: D.TRF.Status == 'A'");
          DECODE("IITRF,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"TRF with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TRF.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"TRF empty fields: no value");
          Assert::IsTrue(D.TRF.Date.Day == (uint8_t)NMEA0183_NO_VALUE, L"TRF empty fields: no value");
          Assert::IsTrue((D.TRF.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.TRF.Latitude.Direction == ' '), L"TRF empty fields: no value");
          Assert::IsTrue((D.TRF.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.TRF.Longitude.Direction == ' '), L"TRF empty fields: no value");
          Assert::IsTrue(D.TRF.Elevation == (uint16_t)NMEA0183_NO_VALUE, L"TRF empty fields: no value");
          Assert::IsTrue(D.TRF.Iterations == (uint16_t)NMEA0183_NO_VALUE, L"TRF empty fields: no value");
          Assert::IsTrue(D.TRF.DopplerIntervals == (uint16_t)NMEA0183_NO_VALUE, L"TRF empty fields: no value");
          Assert::IsTrue(D.TRF.UpdateDistance == (uint32_t)NMEA0183_NO_VALUE, L"TRF empty fields: no value");
          Assert::IsTrue(D.TRF.SatelliteID == (uint16_t)NMEA0183_NO_VALUE, L"TRF empty fields: no value");
          Assert::IsTrue(D.TRF.Status == ' ', L"TRF empty fields: no value");
          DECODE("IITRF,123519.25,030298,4807.038,N,01131.500,W,102.83,1035,1042,7009.13,1056,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TRF with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITRF,123519.25,030298,4807.038,N,01131.500,W,102.83,1035,1042,7009.13,1056,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TRF: frame cut at any position"); }
        }

        // TRP: Transit Satellite Predicted Direction of Rise
        TEST_METHOD(Test_TRP)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITRP,SA");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TRP && D.ParseIsValid, L"TRP decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.TRP.Direction, "SA"), L"TRP: IsStr(D.TRP.Direction, \"SA\")");
          DECODE("IITRP,");
          Assert::IsTrue(E == ERR_OK, L"TRP with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TRP.Direction[0] == '\0', L"TRP empty fields: no value");
          DECODE("IITRP,SA,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TRP with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITRP,SA"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TRP: frame cut at any position"); }
        }

        // TRS: Transit Satellite Operating Status
        TEST_METHOD(Test_TRS)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IITRS,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TRS && D.ParseIsValid, L"TRS decoded (error 0x?)");
          Assert::IsTrue(D.TRS.Status == 'A', L"TRS: D.TRS.Status == 'A'");
          DECODE("IITRS,");
          Assert::IsTrue(E == ERR_OK, L"TRS with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TRS.Status == ' ', L"TRS empty fields: no value");
          DECODE("IITRS,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TRS with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITRS,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TRS: frame cut at any position"); }
        }

        // Special cases
        TEST_METHOD(Test_Cases)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          // RLM examples of the u-blox M10 interface description (UBX-21035062): the checksums printed there (*57) are wrong, the right ones are used
          memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine("$GARLM,00000078A9FBAD5,083559.00,3,C45B*09", &D);
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_RLM && IsStr(D.RLM.Beacon, "00000078A9FBAD5") && D.RLM.MessageCode == '3' && IsStr(D.RLM.Body, "C45B") && D.RLM.Time.Hour == 8, L"u-blox RLM short example (error 0x?)");
          memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine("$GARLM,F7129D41BC6A78C,034433.02,3,B63CA732AFD419D2*03", &D);
          Assert::IsTrue(E == ERR_OK && IsStr(D.RLM.Body, "B63CA732AFD419D2") && D.RLM.Time.MilliS == 20, L"u-blox RLM long example (error 0x?)");
          // DSC data sets: a field alone is not a pair
          DECODE("CDDSE,1,1,A,3664325260,00,45894494,01");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DSE with a data set of one field: ERR__PARSE_ERROR");
          DECODE("CDDSE,1,1,A,3664325260");
          Assert::IsTrue(E == ERR_OK && D.DSE.DataSetsCount == 0, L"DSE without data set");
          DECODE("CDDSR,1,1,3664325260,00,1,E");
          Assert::IsTrue(E == ERR_OK && D.DSR.DataSetsCount == 1 && D.DSR.Expansion == 'E' && IsStr(D.DSR.DataSets[0].Data, "1"), L"DSR with one data set and the expansion");
          // More data sets than the library keeps: they are ignored
          DECODE("CDDSE,1,1,A,3664325260,1,a,2,b,3,c,4,d,5,e,6,f,7,g,8,h,9,i,10,j");
          Assert::IsTrue(E == ERR_OK && D.DSE.DataSetsCount == NMEA0183_DSC_SET_MAX_COUNT && IsStr(D.DSE.DataSets[7].Code, "8"), L"DSE: ? data sets kept");
          // RMA of a version before 2.30: no mode
          DECODE("LCRMA,A,4807.038,N,01131.000,E,100.0,200.0,5.5,45.0,3.1,W");
          Assert::IsTrue(E == ERR_OK && D.RMA.Mode == ' ' && D.RMA.Variation.Direction == 'W' && D.RMA.Speed == 55000u, L"RMA without mode (error 0x?)");
          // SCD: the station numbers shall be in order
          DECODE("LCSCD,0,1,2,2,3,3,4,4,5,5,6,6");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"SCD with a wrong station number: ERR__PARSE_ERROR");
          // OMP: the pair numbers are literal fields
          DECODE("OMOMP,1,AB,3,CD,3,EF");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"OMP with a wrong pair number: ERR__PARSE_ERROR");
        }

    };
}
