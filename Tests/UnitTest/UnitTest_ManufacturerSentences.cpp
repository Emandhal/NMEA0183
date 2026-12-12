// Unit tests of the NMEA0183 library for Visual Studio (CppUnitTest): sentences added from the manuals of the manufacturers
// Same tests as the ones of the bench (Tests/test_NMEA0183_Manufacturers.cpp)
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
    #define LINE(frame)     do { memset(&D, 0xAA, sizeof(D)); E = NMEA0183_ProcessLine(frame, &D); } while (0)

    static bool IsStr(const char* a, const char* b) { return strcmp(a, b) == 0; }

    // Example sentences of the manuals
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


    TEST_CLASS(Manufacturer_Sentences)
    {
    public:

        // ACF: General AtoN Station Configuration Command
        TEST_METHOD(Test_MakerACF)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIACF,70000,4,4807.038,N,01131.500,W,7,1035,1042,1049,1056,12,13,14,D");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ACF && D.ParseIsValid, L"ACF decoded (error 0x?)");
          Assert::IsTrue(D.ACF.MMSI == 70000u, L"ACF: D.ACF.MMSI == 70000u");
          Assert::IsTrue(D.ACF.EPFS == 4u, L"ACF: D.ACF.EPFS == 4u");
          Assert::IsTrue((D.ACF.Latitude.Degree == 48) && (D.ACF.Latitude.Minute == 70380000u) && (D.ACF.Latitude.Direction == 'N'), L"ACF: (D.ACF.Latitude.Degree == 48) && (D.ACF.Latitude.Minute == 70380000u) && (D.ACF.Latitude.Direction == 'N')");
          Assert::IsTrue((D.ACF.Longitude.Degree == 11) && (D.ACF.Longitude.Minute == 315000000u) && (D.ACF.Longitude.Direction == 'W'), L"ACF: (D.ACF.Longitude.Degree == 11) && (D.ACF.Longitude.Minute == 315000000u) && (D.ACF.Longitude.Direction == 'W')");
          Assert::IsTrue(D.ACF.PositionAccuracy == 7u, L"ACF: D.ACF.PositionAccuracy == 7u");
          Assert::IsTrue(D.ACF.RxChannel1 == 1035u, L"ACF: D.ACF.RxChannel1 == 1035u");
          Assert::IsTrue(D.ACF.RxChannel2 == 1042u, L"ACF: D.ACF.RxChannel2 == 1042u");
          Assert::IsTrue(D.ACF.TxChannel1 == 1049u, L"ACF: D.ACF.TxChannel1 == 1049u");
          Assert::IsTrue(D.ACF.TxChannel2 == 1056u, L"ACF: D.ACF.TxChannel2 == 1056u");
          Assert::IsTrue(D.ACF.PowerLevel == 12u, L"ACF: D.ACF.PowerLevel == 12u");
          Assert::IsTrue(D.ACF.AtoNtype == 13u, L"ACF: D.ACF.AtoNtype == 13u");
          Assert::IsTrue(D.ACF.Virtual == 14u, L"ACF: D.ACF.Virtual == 14u");
          Assert::IsTrue(D.ACF.StatusFlag == 'D', L"ACF: D.ACF.StatusFlag == 'D'");
          DECODE("IIACF,,,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ACF with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ACF.MMSI == (uint32_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.EPFS == (uint8_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue((D.ACF.Latitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.ACF.Latitude.Direction == ' '), L"ACF empty fields: no value");
          Assert::IsTrue((D.ACF.Longitude.Degree == (uint8_t)NMEA0183_NO_VALUE) && (D.ACF.Longitude.Direction == ' '), L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.PositionAccuracy == (uint8_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.RxChannel1 == (uint16_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.RxChannel2 == (uint16_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.TxChannel1 == (uint16_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.TxChannel2 == (uint16_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.PowerLevel == (uint8_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.AtoNtype == (uint8_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.Virtual == (uint8_t)NMEA0183_NO_VALUE, L"ACF empty fields: no value");
          Assert::IsTrue(D.ACF.StatusFlag == ' ', L"ACF empty fields: no value");
          DECODE("IIACF,70000,4,4807.038,N,01131.500,W,7,1035,1042,1049,1056,12,13,14,D,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ACF with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIACF,70000,4,4807.038,N,01131.500,W,7,1035,1042,1049,1056,12,13,14,D"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ACF: frame cut at any position"); }
        }

        // ACG: Extended General AtoN Station Configuration Command
        TEST_METHOD(Test_MakerACG)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIACG,70000,A4,1014,6,7,8,Q6,1230450607,J");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ACG && D.ParseIsValid, L"ACG decoded (error 0x?)");
          Assert::IsTrue(D.ACG.MMSI == 70000u, L"ACG: D.ACG.MMSI == 70000u");
          Assert::IsTrue(D.ACG.StatusBits == 0xA4u, L"ACG: D.ACG.StatusBits == 0xA4u");
          Assert::IsTrue(D.ACG.OffPositionThreshold == 1014u, L"ACG: D.ACG.OffPositionThreshold == 1014u");
          Assert::IsTrue(D.ACG.AckProcedure == 6u, L"ACG: D.ACG.AckProcedure == 6u");
          Assert::IsTrue(D.ACG.OffPositionBehaviour == 7u, L"ACG: D.ACG.OffPositionBehaviour == 7u");
          Assert::IsTrue(D.ACG.SyncLostBehaviour == 8u, L"ACG: D.ACG.SyncLostBehaviour == 8u");
          Assert::IsTrue(IsStr(D.ACG.Name, "Q6"), L"ACG: IsStr(D.ACG.Name, \"Q6\")");
          Assert::IsTrue((D.ACG.ToBow == 123) && (D.ACG.ToStern == 45) && (D.ACG.ToPort == 6) && (D.ACG.ToStarboard == 7), L"ACG: (D.ACG.ToBow == 123) && (D.ACG.ToStern == 45) && (D.ACG.ToPort == 6) && (D.ACG.ToStarboard == 7)");
          Assert::IsTrue(D.ACG.StatusFlag == 'J', L"ACG: D.ACG.StatusFlag == 'J'");
          DECODE("IIACG,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ACG with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ACG.MMSI == (uint32_t)NMEA0183_NO_VALUE, L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.StatusBits == (uint8_t)NMEA0183_NO_VALUE, L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.OffPositionThreshold == (uint16_t)NMEA0183_NO_VALUE, L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.AckProcedure == (uint8_t)NMEA0183_NO_VALUE, L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.OffPositionBehaviour == (uint8_t)NMEA0183_NO_VALUE, L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.SyncLostBehaviour == (uint8_t)NMEA0183_NO_VALUE, L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.Name[0] == '\0', L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.ToBow == (uint16_t)NMEA0183_NO_VALUE, L"ACG empty fields: no value");
          Assert::IsTrue(D.ACG.StatusFlag == ' ', L"ACG empty fields: no value");
          DECODE("IIACG,70000,A4,1014,6,7,8,Q6,1230450607,J,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ACG with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIACG,70000,A4,1014,6,7,8,Q6,1230450607,J"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ACG: frame cut at any position"); }
        }

        // ACM: AIS Base Station Addressed Channel Management Command
        TEST_METHOD(Test_MakerACM)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIACM,70000,70013,1014,6,1028,8,9,10,11");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ACM && D.ParseIsValid, L"ACM decoded (error 0x?)");
          Assert::IsTrue(D.ACM.MMSI1 == 70000u, L"ACM: D.ACM.MMSI1 == 70000u");
          Assert::IsTrue(D.ACM.MMSI2 == 70013u, L"ACM: D.ACM.MMSI2 == 70013u");
          Assert::IsTrue(D.ACM.ChannelA == 1014u, L"ACM: D.ACM.ChannelA == 1014u");
          Assert::IsTrue(D.ACM.BandwidthA == 6u, L"ACM: D.ACM.BandwidthA == 6u");
          Assert::IsTrue(D.ACM.ChannelB == 1028u, L"ACM: D.ACM.ChannelB == 1028u");
          Assert::IsTrue(D.ACM.BandwidthB == 8u, L"ACM: D.ACM.BandwidthB == 8u");
          Assert::IsTrue(D.ACM.TxRxMode == 9u, L"ACM: D.ACM.TxRxMode == 9u");
          Assert::IsTrue(D.ACM.PowerLevel == 10u, L"ACM: D.ACM.PowerLevel == 10u");
          Assert::IsTrue(D.ACM.BroadcastChannel == 11u, L"ACM: D.ACM.BroadcastChannel == 11u");
          DECODE("IIACM,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ACM with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ACM.MMSI1 == (uint32_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.MMSI2 == (uint32_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.ChannelA == (uint16_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.BandwidthA == (uint8_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.ChannelB == (uint16_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.BandwidthB == (uint8_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.TxRxMode == (uint8_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.PowerLevel == (uint8_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          Assert::IsTrue(D.ACM.BroadcastChannel == (uint8_t)NMEA0183_NO_VALUE, L"ACM empty fields: no value");
          DECODE("IIACM,70000,70013,1014,6,1028,8,9,10,11,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ACM with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIACM,70000,70013,1014,6,1028,8,9,10,11"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ACM: frame cut at any position"); }
        }

        // AID: AtoN Identification Configuration Command
        TEST_METHOD(Test_MakerAID)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIAID,70000,4,70026,D,E");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_AID && D.ParseIsValid, L"AID decoded (error 0x?)");
          Assert::IsTrue(D.AID.CurrentMMSI == 70000u, L"AID: D.AID.CurrentMMSI == 70000u");
          Assert::IsTrue(D.AID.Create == 4u, L"AID: D.AID.Create == 4u");
          Assert::IsTrue(D.AID.MMSI == 70026u, L"AID: D.AID.MMSI == 70026u");
          Assert::IsTrue(D.AID.AtoNkind == 'D', L"AID: D.AID.AtoNkind == 'D'");
          Assert::IsTrue(D.AID.StatusFlag == 'E', L"AID: D.AID.StatusFlag == 'E'");
          DECODE("IIAID,,,,,");
          Assert::IsTrue(E == ERR_OK, L"AID with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.AID.CurrentMMSI == (uint32_t)NMEA0183_NO_VALUE, L"AID empty fields: no value");
          Assert::IsTrue(D.AID.Create == (uint8_t)NMEA0183_NO_VALUE, L"AID empty fields: no value");
          Assert::IsTrue(D.AID.MMSI == (uint32_t)NMEA0183_NO_VALUE, L"AID empty fields: no value");
          Assert::IsTrue(D.AID.AtoNkind == ' ', L"AID empty fields: no value");
          Assert::IsTrue(D.AID.StatusFlag == ' ', L"AID empty fields: no value");
          DECODE("IIAID,70000,4,70026,D,E,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"AID with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIAID,70000,4,70026,D,E"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"AID: frame cut at any position"); }
        }

        // ASN: AIS Base Station Broadcast of Assignment Command
        TEST_METHOD(Test_MakerASN)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIASN,70000,1007,1014,6,70052,1035,1042,10,11");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ASN && D.ParseIsValid, L"ASN decoded (error 0x?)");
          Assert::IsTrue(D.ASN.MMSI1 == 70000u, L"ASN: D.ASN.MMSI1 == 70000u");
          Assert::IsTrue(D.ASN.ReportRate1 == 1007u, L"ASN: D.ASN.ReportRate1 == 1007u");
          Assert::IsTrue(D.ASN.SlotOffset1 == 1014u, L"ASN: D.ASN.SlotOffset1 == 1014u");
          Assert::IsTrue(D.ASN.Increment1 == 6u, L"ASN: D.ASN.Increment1 == 6u");
          Assert::IsTrue(D.ASN.MMSI2 == 70052u, L"ASN: D.ASN.MMSI2 == 70052u");
          Assert::IsTrue(D.ASN.ReportRate2 == 1035u, L"ASN: D.ASN.ReportRate2 == 1035u");
          Assert::IsTrue(D.ASN.SlotOffset2 == 1042u, L"ASN: D.ASN.SlotOffset2 == 1042u");
          Assert::IsTrue(D.ASN.Increment2 == 10u, L"ASN: D.ASN.Increment2 == 10u");
          Assert::IsTrue(D.ASN.BroadcastChannel == 11u, L"ASN: D.ASN.BroadcastChannel == 11u");
          DECODE("IIASN,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ASN with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ASN.MMSI1 == (uint32_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.ReportRate1 == (uint16_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.SlotOffset1 == (uint16_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.Increment1 == (uint8_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.MMSI2 == (uint32_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.ReportRate2 == (uint16_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.SlotOffset2 == (uint16_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.Increment2 == (uint8_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          Assert::IsTrue(D.ASN.BroadcastChannel == (uint8_t)NMEA0183_NO_VALUE, L"ASN empty fields: no value");
          DECODE("IIASN,70000,1007,1014,6,70052,1035,1042,10,11,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ASN with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIASN,70000,1007,1014,6,70052,1035,1042,10,11"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ASN: frame cut at any position"); }
        }

        // CBR: Configure Broadcast Rates for AIS AtoN Station Message Command
        TEST_METHOD(Test_MakerCBR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IICBR,70000,4,5,6,7,-25,-391,10,11,12,-30,-446,D");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_CBR && D.ParseIsValid, L"CBR decoded (error 0x?)");
          Assert::IsTrue(D.CBR.MMSI == 70000u, L"CBR: D.CBR.MMSI == 70000u");
          Assert::IsTrue(D.CBR.MessageID == 4u, L"CBR: D.CBR.MessageID == 4u");
          Assert::IsTrue(D.CBR.MessageIDindex == 5u, L"CBR: D.CBR.MessageIDindex == 5u");
          Assert::IsTrue(D.CBR.StartHourA == 6u, L"CBR: D.CBR.StartHourA == 6u");
          Assert::IsTrue(D.CBR.StartMinuteA == 7u, L"CBR: D.CBR.StartMinuteA == 7u");
          Assert::IsTrue(D.CBR.StartSlotA == -25, L"CBR: D.CBR.StartSlotA == -25");
          Assert::IsTrue(D.CBR.SlotIntervalA == -391, L"CBR: D.CBR.SlotIntervalA == -391");
          Assert::IsTrue(D.CBR.Setup == 10u, L"CBR: D.CBR.Setup == 10u");
          Assert::IsTrue(D.CBR.StartHourB == 11u, L"CBR: D.CBR.StartHourB == 11u");
          Assert::IsTrue(D.CBR.StartMinuteB == 12u, L"CBR: D.CBR.StartMinuteB == 12u");
          Assert::IsTrue(D.CBR.StartSlotB == -30, L"CBR: D.CBR.StartSlotB == -30");
          Assert::IsTrue(D.CBR.SlotIntervalB == -446, L"CBR: D.CBR.SlotIntervalB == -446");
          Assert::IsTrue(D.CBR.StatusFlag == 'D', L"CBR: D.CBR.StatusFlag == 'D'");
          DECODE("IICBR,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"CBR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.CBR.MMSI == (uint32_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.MessageID == (uint8_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.MessageIDindex == (uint8_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.StartHourA == (uint8_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.StartMinuteA == (uint8_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.StartSlotA == NMEA0183_NO_VALUE_S16, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.SlotIntervalA == NMEA0183_NO_VALUE_S32, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.Setup == (uint8_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.StartHourB == (uint8_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.StartMinuteB == (uint8_t)NMEA0183_NO_VALUE, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.StartSlotB == NMEA0183_NO_VALUE_S16, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.SlotIntervalB == NMEA0183_NO_VALUE_S32, L"CBR empty fields: no value");
          Assert::IsTrue(D.CBR.StatusFlag == ' ', L"CBR empty fields: no value");
          DECODE("IICBR,70000,4,5,6,7,-25,-391,10,11,12,-30,-446,D,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"CBR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IICBR,70000,4,5,6,7,-25,-391,10,11,12,-30,-446,D"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"CBR: frame cut at any position"); }
        }

        // DLM: Data Link Management Slot Allocations for Base Station Command
        TEST_METHOD(Test_MakerDLM)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDLM,3,B,L,100,3,4,500,R,2200,2,1,0");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DLM && D.ParseIsValid, L"DLM decoded (error 0x?)");
          Assert::IsTrue(D.DLM.RecordNumber == 3u, L"DLM: D.DLM.RecordNumber == 3u");
          Assert::IsTrue(D.DLM.Channel == 'B', L"DLM: D.DLM.Channel == 'B'");
          Assert::IsTrue((D.DLM.ReservationCount == 2) && (D.DLM.Reservations[0].Ownership == 'L') && (D.DLM.Reservations[0].StartSlot == 100) && (D.DLM.Reservations[0].SlotCount == 3) && (D.DLM.Reservations[0].Timeout == 4) && (D.DLM.Reservations[0].Increment == 500), L"DLM: (D.DLM.ReservationCount == 2) && (D.DLM.Reservations[0].Ownership == 'L') && (D.DLM.Reservations[0].StartSlot == 100) &&");
          Assert::IsTrue((D.DLM.Reservations[1].Ownership == 'R') && (D.DLM.Reservations[1].StartSlot == 2200) && (D.DLM.Reservations[1].Increment == 0), L"DLM: (D.DLM.Reservations[1].Ownership == 'R') && (D.DLM.Reservations[1].StartSlot == 2200) && (D.DLM.Reservations[1].Incremen");
          DECODE("IIDLM,,");
          Assert::IsTrue(E == ERR_OK, L"DLM with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DLM.RecordNumber == (uint8_t)NMEA0183_NO_VALUE, L"DLM empty fields: no value");
          Assert::IsTrue(D.DLM.Channel == ' ', L"DLM empty fields: no value");
          Assert::IsTrue(D.DLM.ReservationCount == 0, L"DLM empty fields: no value");
          DECODE("IIDLM,3,B,L,100,3,4,500,R,2200,2,1,0,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DLM with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDLM,3,B,L,100,3,4,500,R,2200,2,1,0"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DLM: frame cut at any position"); }
        }

        // MEB: Message Input for Broadcast, Command
        TEST_METHOD(Test_MakerMEB)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODEe("IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_MEB && D.ParseIsValid, L"MEB decoded (error 0x?)");
          Assert::IsTrue(D.MEB.TotalSentences == 3u, L"MEB: D.MEB.TotalSentences == 3u");
          Assert::IsTrue(D.MEB.SentenceNumber == 4u, L"MEB: D.MEB.SentenceNumber == 4u");
          Assert::IsTrue(D.MEB.SequentialID == 5u, L"MEB: D.MEB.SequentialID == 5u");
          Assert::IsTrue(D.MEB.Channel == 6u, L"MEB: D.MEB.Channel == 6u");
          Assert::IsTrue(D.MEB.MMSI == 70052u, L"MEB: D.MEB.MMSI == 70052u");
          Assert::IsTrue(D.MEB.MessageID == 8u, L"MEB: D.MEB.MessageID == 8u");
          Assert::IsTrue(D.MEB.MessageIDindex == 9u, L"MEB: D.MEB.MessageIDindex == 9u");
          Assert::IsTrue(D.MEB.Behaviour == 10u, L"MEB: D.MEB.Behaviour == 10u");
          Assert::IsTrue(D.MEB.DestinationMMSI == 70104u, L"MEB: D.MEB.DestinationMMSI == 70104u");
          Assert::IsTrue(D.MEB.BinaryDataFlag == 12u, L"MEB: D.MEB.BinaryDataFlag == 12u");
          Assert::IsTrue(D.MEB.StatusFlag == 'B', L"MEB: D.MEB.StatusFlag == 'B'");
          Assert::IsTrue(IsStr(D.MEB.Data, "Q11"), L"MEB: IsStr(D.MEB.Data, \"Q11\")");
          Assert::IsTrue(D.MEB.FillBits == 15u, L"MEB: D.MEB.FillBits == 15u");
          DECODEe("IIMEB,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"MEB with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.MEB.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.Channel == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.MMSI == (uint32_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.MessageID == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.MessageIDindex == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.Behaviour == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.DestinationMMSI == (uint32_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.BinaryDataFlag == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.StatusFlag == ' ', L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.Data[0] == '\0', L"MEB empty fields: no value");
          Assert::IsTrue(D.MEB.FillBits == (uint8_t)NMEA0183_NO_VALUE, L"MEB empty fields: no value");
          DECODEe("IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"MEB with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"MEB: frame cut at any position"); }
          DECODE("IIMEB,3,4,5,6,70052,8,9,10,70104,12,B,Q11,15");
          Assert::IsTrue(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, L"MEB is an encapsulation sentence: with '$' it is unknown");
        }

        // ACN: Alert Command
        TEST_METHOD(Test_MakerACN)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIACN,123519.25,Q1,70026,70039,E,F");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ACN && D.ParseIsValid, L"ACN decoded (error 0x?)");
          Assert::IsTrue((D.ACN.Time.Hour == 12) && (D.ACN.Time.Minute == 35) && (D.ACN.Time.Second == 19) && (D.ACN.Time.MilliS == 250), L"ACN: (D.ACN.Time.Hour == 12) && (D.ACN.Time.Minute == 35) && (D.ACN.Time.Second == 19) && (D.ACN.Time.MilliS == 250)");
          Assert::IsTrue(IsStr(D.ACN.Manufacturer, "Q1"), L"ACN: IsStr(D.ACN.Manufacturer, \"Q1\")");
          Assert::IsTrue(D.ACN.AlertID == 70026u, L"ACN: D.ACN.AlertID == 70026u");
          Assert::IsTrue(D.ACN.AlertInstance == 70039u, L"ACN: D.ACN.AlertInstance == 70039u");
          Assert::IsTrue(D.ACN.Command == 'E', L"ACN: D.ACN.Command == 'E'");
          Assert::IsTrue(D.ACN.StatusFlag == 'F', L"ACN: D.ACN.StatusFlag == 'F'");
          DECODE("IIACN,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ACN with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ACN.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"ACN empty fields: no value");
          Assert::IsTrue(D.ACN.Manufacturer[0] == '\0', L"ACN empty fields: no value");
          Assert::IsTrue(D.ACN.AlertID == (uint32_t)NMEA0183_NO_VALUE, L"ACN empty fields: no value");
          Assert::IsTrue(D.ACN.AlertInstance == (uint32_t)NMEA0183_NO_VALUE, L"ACN empty fields: no value");
          Assert::IsTrue(D.ACN.Command == ' ', L"ACN empty fields: no value");
          Assert::IsTrue(D.ACN.StatusFlag == ' ', L"ACN empty fields: no value");
          DECODE("IIACN,123519.25,Q1,70026,70039,E,F,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ACN with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIACN,123519.25,Q1,70026,70039,E,F"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ACN: frame cut at any position"); }
        }

        // ALA: Set Detail Alarm Condition
        TEST_METHOD(Test_MakerALA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIALA,123519.25,SB,SC,1021,1028,F,G,Q7");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ALA && D.ParseIsValid, L"ALA decoded (error 0x?)");
          Assert::IsTrue((D.ALA.Time.Hour == 12) && (D.ALA.Time.Minute == 35) && (D.ALA.Time.Second == 19) && (D.ALA.Time.MilliS == 250), L"ALA: (D.ALA.Time.Hour == 12) && (D.ALA.Time.Minute == 35) && (D.ALA.Time.Second == 19) && (D.ALA.Time.MilliS == 250)");
          Assert::IsTrue(IsStr(D.ALA.System, "SB"), L"ALA: IsStr(D.ALA.System, \"SB\")");
          Assert::IsTrue(IsStr(D.ALA.SubSystem, "SC"), L"ALA: IsStr(D.ALA.SubSystem, \"SC\")");
          Assert::IsTrue(D.ALA.Instance == 1021u, L"ALA: D.ALA.Instance == 1021u");
          Assert::IsTrue(D.ALA.AlarmNumber == 1028u, L"ALA: D.ALA.AlarmNumber == 1028u");
          Assert::IsTrue(D.ALA.Condition == 'F', L"ALA: D.ALA.Condition == 'F'");
          Assert::IsTrue(D.ALA.AckState == 'G', L"ALA: D.ALA.AckState == 'G'");
          Assert::IsTrue(IsStr(D.ALA.Text, "Q7"), L"ALA: IsStr(D.ALA.Text, \"Q7\")");
          DECODE("IIALA,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ALA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ALA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"ALA empty fields: no value");
          Assert::IsTrue(D.ALA.System[0] == '\0', L"ALA empty fields: no value");
          Assert::IsTrue(D.ALA.SubSystem[0] == '\0', L"ALA empty fields: no value");
          Assert::IsTrue(D.ALA.Instance == (uint16_t)NMEA0183_NO_VALUE, L"ALA empty fields: no value");
          Assert::IsTrue(D.ALA.AlarmNumber == (uint16_t)NMEA0183_NO_VALUE, L"ALA empty fields: no value");
          Assert::IsTrue(D.ALA.Condition == ' ', L"ALA empty fields: no value");
          Assert::IsTrue(D.ALA.AckState == ' ', L"ALA empty fields: no value");
          Assert::IsTrue(D.ALA.Text[0] == '\0', L"ALA empty fields: no value");
          DECODE("IIALA,123519.25,SB,SC,1021,1028,F,G,Q7,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ALA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIALA,123519.25,SB,SC,1021,1028,F,G,Q7"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ALA: frame cut at any position"); }
        }

        // ALC: Cyclic Alert List
        TEST_METHOD(Test_MakerALC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIALC,3,4,5,6,FEC,10001,2,3,,245,1,4");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ALC && D.ParseIsValid, L"ALC decoded (error 0x?)");
          Assert::IsTrue(D.ALC.TotalSentences == 3u, L"ALC: D.ALC.TotalSentences == 3u");
          Assert::IsTrue(D.ALC.SentenceNumber == 4u, L"ALC: D.ALC.SentenceNumber == 4u");
          Assert::IsTrue(D.ALC.SequentialID == 5u, L"ALC: D.ALC.SequentialID == 5u");
          Assert::IsTrue(D.ALC.AnnouncedEntries == 6u, L"ALC: D.ALC.AnnouncedEntries == 6u");
          Assert::IsTrue((D.ALC.EntryCount == 2) && IsStr(D.ALC.Entries[0].Manufacturer, "FEC") && (D.ALC.Entries[0].AlertID == 10001u) && (D.ALC.Entries[0].AlertInstance == 2u) && (D.ALC.Entries[0].RevisionCounter == 3), L"ALC: (D.ALC.EntryCount == 2) && IsStr(D.ALC.Entries[0].Manufacturer, \"FEC\") && (D.ALC.Entries[0].AlertID == 10001u) && (D.A");
          Assert::IsTrue(IsStr(D.ALC.Entries[1].Manufacturer, "") && (D.ALC.Entries[1].AlertID == 245u) && (D.ALC.Entries[1].AlertInstance == 1u) && (D.ALC.Entries[1].RevisionCounter == 4), L"ALC: IsStr(D.ALC.Entries[1].Manufacturer, \"\") && (D.ALC.Entries[1].AlertID == 245u) && (D.ALC.Entries[1].AlertInstance == 1");
          DECODE("IIALC,,,,");
          Assert::IsTrue(E == ERR_OK, L"ALC with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ALC.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"ALC empty fields: no value");
          Assert::IsTrue(D.ALC.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"ALC empty fields: no value");
          Assert::IsTrue(D.ALC.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"ALC empty fields: no value");
          Assert::IsTrue(D.ALC.AnnouncedEntries == (uint8_t)NMEA0183_NO_VALUE, L"ALC empty fields: no value");
          Assert::IsTrue(D.ALC.EntryCount == 0, L"ALC empty fields: no value");
          DECODE("IIALC,3,4,5,6,FEC,10001,2,3,,245,1,4,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ALC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIALC,3,4,5,6,FEC,10001,2,3,,245,1,4"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ALC: frame cut at any position"); }
        }

        // ALF: Alert Sentence
        TEST_METHOD(Test_MakerALF)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIALF,3,4,5,123519.25,E,F,G,Q7,70104,70117,13,14,Q12");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ALF && D.ParseIsValid, L"ALF decoded (error 0x?)");
          Assert::IsTrue(D.ALF.TotalSentences == 3u, L"ALF: D.ALF.TotalSentences == 3u");
          Assert::IsTrue(D.ALF.SentenceNumber == 4u, L"ALF: D.ALF.SentenceNumber == 4u");
          Assert::IsTrue(D.ALF.SequentialID == 5u, L"ALF: D.ALF.SequentialID == 5u");
          Assert::IsTrue((D.ALF.Time.Hour == 12) && (D.ALF.Time.Minute == 35) && (D.ALF.Time.Second == 19) && (D.ALF.Time.MilliS == 250), L"ALF: (D.ALF.Time.Hour == 12) && (D.ALF.Time.Minute == 35) && (D.ALF.Time.Second == 19) && (D.ALF.Time.MilliS == 250)");
          Assert::IsTrue(D.ALF.Category == 'E', L"ALF: D.ALF.Category == 'E'");
          Assert::IsTrue(D.ALF.Priority == 'F', L"ALF: D.ALF.Priority == 'F'");
          Assert::IsTrue(D.ALF.State == 'G', L"ALF: D.ALF.State == 'G'");
          Assert::IsTrue(IsStr(D.ALF.Manufacturer, "Q7"), L"ALF: IsStr(D.ALF.Manufacturer, \"Q7\")");
          Assert::IsTrue(D.ALF.AlertID == 70104u, L"ALF: D.ALF.AlertID == 70104u");
          Assert::IsTrue(D.ALF.AlertInstance == 70117u, L"ALF: D.ALF.AlertInstance == 70117u");
          Assert::IsTrue(D.ALF.RevisionCounter == 13u, L"ALF: D.ALF.RevisionCounter == 13u");
          Assert::IsTrue(D.ALF.EscalationCounter == 14u, L"ALF: D.ALF.EscalationCounter == 14u");
          Assert::IsTrue(IsStr(D.ALF.Text, "Q12"), L"ALF: IsStr(D.ALF.Text, \"Q12\")");
          DECODE("IIALF,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ALF with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ALF.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.Category == ' ', L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.Priority == ' ', L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.State == ' ', L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.Manufacturer[0] == '\0', L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.AlertID == (uint32_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.AlertInstance == (uint32_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.RevisionCounter == (uint8_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.EscalationCounter == (uint8_t)NMEA0183_NO_VALUE, L"ALF empty fields: no value");
          Assert::IsTrue(D.ALF.Text[0] == '\0', L"ALF empty fields: no value");
          DECODE("IIALF,3,4,5,123519.25,E,F,G,Q7,70104,70117,13,14,Q12,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ALF with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIALF,3,4,5,123519.25,E,F,G,Q7,70104,70117,13,14,Q12"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ALF: frame cut at any position"); }
        }

        // ARC: Alert Command Refused
        TEST_METHOD(Test_MakerARC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIARC,123519.25,Q1,70026,70039,E");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_ARC && D.ParseIsValid, L"ARC decoded (error 0x?)");
          Assert::IsTrue((D.ARC.Time.Hour == 12) && (D.ARC.Time.Minute == 35) && (D.ARC.Time.Second == 19) && (D.ARC.Time.MilliS == 250), L"ARC: (D.ARC.Time.Hour == 12) && (D.ARC.Time.Minute == 35) && (D.ARC.Time.Second == 19) && (D.ARC.Time.MilliS == 250)");
          Assert::IsTrue(IsStr(D.ARC.Manufacturer, "Q1"), L"ARC: IsStr(D.ARC.Manufacturer, \"Q1\")");
          Assert::IsTrue(D.ARC.AlertID == 70026u, L"ARC: D.ARC.AlertID == 70026u");
          Assert::IsTrue(D.ARC.AlertInstance == 70039u, L"ARC: D.ARC.AlertInstance == 70039u");
          Assert::IsTrue(D.ARC.Command == 'E', L"ARC: D.ARC.Command == 'E'");
          DECODE("IIARC,,,,,");
          Assert::IsTrue(E == ERR_OK, L"ARC with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.ARC.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"ARC empty fields: no value");
          Assert::IsTrue(D.ARC.Manufacturer[0] == '\0', L"ARC empty fields: no value");
          Assert::IsTrue(D.ARC.AlertID == (uint32_t)NMEA0183_NO_VALUE, L"ARC empty fields: no value");
          Assert::IsTrue(D.ARC.AlertInstance == (uint32_t)NMEA0183_NO_VALUE, L"ARC empty fields: no value");
          Assert::IsTrue(D.ARC.Command == ' ', L"ARC empty fields: no value");
          DECODE("IIARC,123519.25,Q1,70026,70039,E,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"ARC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIARC,123519.25,Q1,70026,70039,E"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"ARC: frame cut at any position"); }
        }

        // DOR: Door Status Detection
        TEST_METHOD(Test_MakerDOR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDOR,A,123519.25,SC,SD,1028,1035,G,H,Q8");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DOR && D.ParseIsValid, L"DOR decoded (error 0x?)");
          Assert::IsTrue(D.DOR.MessageType == 'A', L"DOR: D.DOR.MessageType == 'A'");
          Assert::IsTrue((D.DOR.Time.Hour == 12) && (D.DOR.Time.Minute == 35) && (D.DOR.Time.Second == 19) && (D.DOR.Time.MilliS == 250), L"DOR: (D.DOR.Time.Hour == 12) && (D.DOR.Time.Minute == 35) && (D.DOR.Time.Second == 19) && (D.DOR.Time.MilliS == 250)");
          Assert::IsTrue(IsStr(D.DOR.System, "SC"), L"DOR: IsStr(D.DOR.System, \"SC\")");
          Assert::IsTrue(IsStr(D.DOR.Division1, "SD"), L"DOR: IsStr(D.DOR.Division1, \"SD\")");
          Assert::IsTrue(D.DOR.Division2 == 1028u, L"DOR: D.DOR.Division2 == 1028u");
          Assert::IsTrue(D.DOR.DoorNumber == 1035u, L"DOR: D.DOR.DoorNumber == 1035u");
          Assert::IsTrue(D.DOR.Status == 'G', L"DOR: D.DOR.Status == 'G'");
          Assert::IsTrue(D.DOR.SwitchSetting == 'H', L"DOR: D.DOR.SwitchSetting == 'H'");
          Assert::IsTrue(IsStr(D.DOR.Text, "Q8"), L"DOR: IsStr(D.DOR.Text, \"Q8\")");
          DECODE("IIDOR,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"DOR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DOR.MessageType == ' ', L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.System[0] == '\0', L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.Division1[0] == '\0', L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.Division2 == (uint16_t)NMEA0183_NO_VALUE, L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.DoorNumber == (uint16_t)NMEA0183_NO_VALUE, L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.Status == ' ', L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.SwitchSetting == ' ', L"DOR empty fields: no value");
          Assert::IsTrue(D.DOR.Text[0] == '\0', L"DOR empty fields: no value");
          DECODE("IIDOR,A,123519.25,SC,SD,1028,1035,G,H,Q8,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DOR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDOR,A,123519.25,SC,SD,1028,1035,G,H,Q8"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DOR: frame cut at any position"); }
        }

        // EVE: General Event Message
        TEST_METHOD(Test_MakerEVE)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIEVE,123519.25,Q1,Q2");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_EVE && D.ParseIsValid, L"EVE decoded (error 0x?)");
          Assert::IsTrue((D.EVE.Time.Hour == 12) && (D.EVE.Time.Minute == 35) && (D.EVE.Time.Second == 19) && (D.EVE.Time.MilliS == 250), L"EVE: (D.EVE.Time.Hour == 12) && (D.EVE.Time.Minute == 35) && (D.EVE.Time.Second == 19) && (D.EVE.Time.MilliS == 250)");
          Assert::IsTrue(IsStr(D.EVE.TagCode, "Q1"), L"EVE: IsStr(D.EVE.TagCode, \"Q1\")");
          Assert::IsTrue(IsStr(D.EVE.Text, "Q2"), L"EVE: IsStr(D.EVE.Text, \"Q2\")");
          DECODE("IIEVE,,,");
          Assert::IsTrue(E == ERR_OK, L"EVE with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.EVE.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"EVE empty fields: no value");
          Assert::IsTrue(D.EVE.TagCode[0] == '\0', L"EVE empty fields: no value");
          Assert::IsTrue(D.EVE.Text[0] == '\0', L"EVE empty fields: no value");
          DECODE("IIEVE,123519.25,Q1,Q2,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"EVE with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIEVE,123519.25,Q1,Q2"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"EVE: frame cut at any position"); }
        }

        // FIR: Fire Detection
        TEST_METHOD(Test_MakerFIR)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIFIR,A,123519.25,SC,SD,1028,1035,G,H,Q8");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_FIR && D.ParseIsValid, L"FIR decoded (error 0x?)");
          Assert::IsTrue(D.FIR.MessageType == 'A', L"FIR: D.FIR.MessageType == 'A'");
          Assert::IsTrue((D.FIR.Time.Hour == 12) && (D.FIR.Time.Minute == 35) && (D.FIR.Time.Second == 19) && (D.FIR.Time.MilliS == 250), L"FIR: (D.FIR.Time.Hour == 12) && (D.FIR.Time.Minute == 35) && (D.FIR.Time.Second == 19) && (D.FIR.Time.MilliS == 250)");
          Assert::IsTrue(IsStr(D.FIR.System, "SC"), L"FIR: IsStr(D.FIR.System, \"SC\")");
          Assert::IsTrue(IsStr(D.FIR.Division1, "SD"), L"FIR: IsStr(D.FIR.Division1, \"SD\")");
          Assert::IsTrue(D.FIR.Division2 == 1028u, L"FIR: D.FIR.Division2 == 1028u");
          Assert::IsTrue(D.FIR.DetectorNumber == 1035u, L"FIR: D.FIR.DetectorNumber == 1035u");
          Assert::IsTrue(D.FIR.Condition == 'G', L"FIR: D.FIR.Condition == 'G'");
          Assert::IsTrue(D.FIR.AckState == 'H', L"FIR: D.FIR.AckState == 'H'");
          Assert::IsTrue(IsStr(D.FIR.Text, "Q8"), L"FIR: IsStr(D.FIR.Text, \"Q8\")");
          DECODE("IIFIR,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"FIR with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.FIR.MessageType == ' ', L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.System[0] == '\0', L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.Division1[0] == '\0', L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.Division2 == (uint16_t)NMEA0183_NO_VALUE, L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.DetectorNumber == (uint16_t)NMEA0183_NO_VALUE, L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.Condition == ' ', L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.AckState == ' ', L"FIR empty fields: no value");
          Assert::IsTrue(D.FIR.Text[0] == '\0', L"FIR empty fields: no value");
          DECODE("IIFIR,A,123519.25,SC,SD,1028,1035,G,H,Q8,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"FIR with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIFIR,A,123519.25,SC,SD,1028,1035,G,H,Q8"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"FIR: frame cut at any position"); }
        }

        // NRM: NAVTEX Receiver Mask Command
        TEST_METHOD(Test_MakerNRM)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IINRM,3,4,3C4D5C,3C4D5B,E");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_NRM && D.ParseIsValid, L"NRM decoded (error 0x?)");
          Assert::IsTrue(D.NRM.FunctionCode == 3u, L"NRM: D.NRM.FunctionCode == 3u");
          Assert::IsTrue(D.NRM.FrequencyIndex == 4u, L"NRM: D.NRM.FrequencyIndex == 4u");
          Assert::IsTrue(D.NRM.AreaMask == 0x3C4D5Cu, L"NRM: D.NRM.AreaMask == 0x3C4D5Cu");
          Assert::IsTrue(D.NRM.MessageTypeMask == 0x3C4D5Bu, L"NRM: D.NRM.MessageTypeMask == 0x3C4D5Bu");
          Assert::IsTrue(D.NRM.StatusFlag == 'E', L"NRM: D.NRM.StatusFlag == 'E'");
          DECODE("IINRM,,,,,");
          Assert::IsTrue(E == ERR_OK, L"NRM with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.NRM.FunctionCode == (uint8_t)NMEA0183_NO_VALUE, L"NRM empty fields: no value");
          Assert::IsTrue(D.NRM.FrequencyIndex == (uint8_t)NMEA0183_NO_VALUE, L"NRM empty fields: no value");
          Assert::IsTrue(D.NRM.AreaMask == (uint32_t)NMEA0183_NO_VALUE, L"NRM empty fields: no value");
          Assert::IsTrue(D.NRM.MessageTypeMask == (uint32_t)NMEA0183_NO_VALUE, L"NRM empty fields: no value");
          Assert::IsTrue(D.NRM.StatusFlag == ' ', L"NRM empty fields: no value");
          DECODE("IINRM,3,4,3C4D5C,3C4D5B,E,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"NRM with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IINRM,3,4,3C4D5C,3C4D5B,E"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"NRM: frame cut at any position"); }
        }

        // NRX: NAVTEX Received Message
        TEST_METHOD(Test_MakerNRX)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IINRX,1000,1007,5,Q3,7,123519.25,27,06,2001,70091,70104,A,Q10");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_NRX && D.ParseIsValid, L"NRX decoded (error 0x?)");
          Assert::IsTrue(D.NRX.TotalSentences == 1000u, L"NRX: D.NRX.TotalSentences == 1000u");
          Assert::IsTrue(D.NRX.SentenceNumber == 1007u, L"NRX: D.NRX.SentenceNumber == 1007u");
          Assert::IsTrue(D.NRX.SequentialID == 5u, L"NRX: D.NRX.SequentialID == 5u");
          Assert::IsTrue(IsStr(D.NRX.MessageCode, "Q3"), L"NRX: IsStr(D.NRX.MessageCode, \"Q3\")");
          Assert::IsTrue(D.NRX.FrequencyIndex == 7u, L"NRX: D.NRX.FrequencyIndex == 7u");
          Assert::IsTrue((D.NRX.Time.Hour == 12) && (D.NRX.Time.Minute == 35) && (D.NRX.Time.Second == 19) && (D.NRX.Time.MilliS == 250), L"NRX: (D.NRX.Time.Hour == 12) && (D.NRX.Time.Minute == 35) && (D.NRX.Time.Second == 19) && (D.NRX.Time.MilliS == 250)");
          Assert::IsTrue((D.NRX.Date.Day == 27) && (D.NRX.Date.Month == 6) && (D.NRX.Date.Year == 2001), L"NRX: (D.NRX.Date.Day == 27) && (D.NRX.Date.Month == 6) && (D.NRX.Date.Year == 2001)");
          Assert::IsTrue(D.NRX.CharacterCount == 70091u, L"NRX: D.NRX.CharacterCount == 70091u");
          Assert::IsTrue(D.NRX.BadCharacterCount == 70104u, L"NRX: D.NRX.BadCharacterCount == 70104u");
          Assert::IsTrue(D.NRX.Status == 'A', L"NRX: D.NRX.Status == 'A'");
          Assert::IsTrue(IsStr(D.NRX.Body, "Q10"), L"NRX: IsStr(D.NRX.Body, \"Q10\")");
          DECODE("IINRX,,,,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"NRX with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.NRX.TotalSentences == (uint16_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.SentenceNumber == (uint16_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.MessageCode[0] == '\0', L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.FrequencyIndex == (uint8_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.Date.Day == (uint8_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.CharacterCount == (uint32_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.BadCharacterCount == (uint32_t)NMEA0183_NO_VALUE, L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.Status == ' ', L"NRX empty fields: no value");
          Assert::IsTrue(D.NRX.Body[0] == '\0', L"NRX empty fields: no value");
          DECODE("IINRX,1000,1007,5,Q3,7,123519.25,27,06,2001,70091,70104,A,Q10,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"NRX with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IINRX,1000,1007,5,Q3,7,123519.25,27,06,2001,70091,70104,A,Q10"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"NRX: frame cut at any position"); }
        }

        // DDC: Display Dimming Control
        TEST_METHOD(Test_MakerDDC)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIDDC,A,4,C,D");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_DDC && D.ParseIsValid, L"DDC decoded (error 0x?)");
          Assert::IsTrue(D.DDC.Preset == 'A', L"DDC: D.DDC.Preset == 'A'");
          Assert::IsTrue(D.DDC.Brightness == 4u, L"DDC: D.DDC.Brightness == 4u");
          Assert::IsTrue(D.DDC.Palette == 'C', L"DDC: D.DDC.Palette == 'C'");
          Assert::IsTrue(D.DDC.StatusFlag == 'D', L"DDC: D.DDC.StatusFlag == 'D'");
          DECODE("IIDDC,,,,");
          Assert::IsTrue(E == ERR_OK, L"DDC with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.DDC.Preset == ' ', L"DDC empty fields: no value");
          Assert::IsTrue(D.DDC.Brightness == (uint8_t)NMEA0183_NO_VALUE, L"DDC empty fields: no value");
          Assert::IsTrue(D.DDC.Palette == ' ', L"DDC empty fields: no value");
          Assert::IsTrue(D.DDC.StatusFlag == ' ', L"DDC empty fields: no value");
          DECODE("IIDDC,A,4,C,D,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DDC with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIDDC,A,4,C,D"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"DDC: frame cut at any position"); }
        }

        // GFA: GNSS Fix Accuracy and Integrity
        TEST_METHOD(Test_MakerGFA)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIGFA,123519.25,7001.33,7002.63,7003.93,7005.23,70.0653,7007.83,7009.13,Q8");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_GFA && D.ParseIsValid, L"GFA decoded (error 0x?)");
          Assert::IsTrue((D.GFA.Time.Hour == 12) && (D.GFA.Time.Minute == 35) && (D.GFA.Time.Second == 19) && (D.GFA.Time.MilliS == 250), L"GFA: (D.GFA.Time.Hour == 12) && (D.GFA.Time.Minute == 35) && (D.GFA.Time.Second == 19) && (D.GFA.Time.MilliS == 250)");
          Assert::IsTrue(D.GFA.HorizontalProtectionLevel == 700133u, L"GFA: D.GFA.HorizontalProtectionLevel == 700133u");
          Assert::IsTrue(D.GFA.VerticalProtectionLevel == 700263u, L"GFA: D.GFA.VerticalProtectionLevel == 700263u");
          Assert::IsTrue(D.GFA.StdDevSemiMajor == 700393u, L"GFA: D.GFA.StdDevSemiMajor == 700393u");
          Assert::IsTrue(D.GFA.StdDevSemiMinor == 700523u, L"GFA: D.GFA.StdDevSemiMinor == 700523u");
          Assert::IsTrue(D.GFA.Orientation == 700653u, L"GFA: D.GFA.Orientation == 700653u");
          Assert::IsTrue(D.GFA.StdDevAltitude == 700783u, L"GFA: D.GFA.StdDevAltitude == 700783u");
          Assert::IsTrue(D.GFA.SelectedAccuracy == 700913u, L"GFA: D.GFA.SelectedAccuracy == 700913u");
          Assert::IsTrue(IsStr(D.GFA.Integrity, "Q8"), L"GFA: IsStr(D.GFA.Integrity, \"Q8\")");
          DECODE("IIGFA,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"GFA with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.GFA.Time.Hour == (uint8_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.HorizontalProtectionLevel == (uint32_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.VerticalProtectionLevel == (uint32_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.StdDevSemiMajor == (uint32_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.StdDevSemiMinor == (uint32_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.Orientation == (uint32_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.StdDevAltitude == (uint32_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.SelectedAccuracy == (uint32_t)NMEA0183_NO_VALUE, L"GFA empty fields: no value");
          Assert::IsTrue(D.GFA.Integrity[0] == '\0', L"GFA empty fields: no value");
          DECODE("IIGFA,123519.25,7001.33,7002.63,7003.93,7005.23,70.0653,7007.83,7009.13,Q8,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"GFA with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIGFA,123519.25,7001.33,7002.63,7003.93,7005.23,70.0653,7007.83,7009.13,Q8"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"GFA: frame cut at any position"); }
        }

        // HBT: Heartbeat Supervision
        TEST_METHOD(Test_MakerHBT)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIHBT,1000.3,B,5");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_HBT && D.ParseIsValid, L"HBT decoded (error 0x?)");
          Assert::IsTrue(D.HBT.Interval == 10003u, L"HBT: D.HBT.Interval == 10003u");
          Assert::IsTrue(D.HBT.Status == 'B', L"HBT: D.HBT.Status == 'B'");
          Assert::IsTrue(D.HBT.SequentialID == 5u, L"HBT: D.HBT.SequentialID == 5u");
          DECODE("IIHBT,,,");
          Assert::IsTrue(E == ERR_OK, L"HBT with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.HBT.Interval == (uint16_t)NMEA0183_NO_VALUE, L"HBT empty fields: no value");
          Assert::IsTrue(D.HBT.Status == ' ', L"HBT empty fields: no value");
          Assert::IsTrue(D.HBT.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"HBT empty fields: no value");
          DECODE("IIHBT,1000.3,B,5,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"HBT with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIHBT,1000.3,B,5"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"HBT: frame cut at any position"); }
        }

        // POS: Device Position and Ship Dimensions
        TEST_METHOD(Test_MakerPOS)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODE("IIPOS,SA,4,C,-3.58,-3.69,-3.80,G,7009.13,7010.43,A");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_POS && D.ParseIsValid, L"POS decoded (error 0x?)");
          Assert::IsTrue(IsStr(D.POS.EquipmentID, "SA"), L"POS: IsStr(D.POS.EquipmentID, \"SA\")");
          Assert::IsTrue(D.POS.EquipmentNumber == 4u, L"POS: D.POS.EquipmentNumber == 4u");
          Assert::IsTrue(D.POS.PositionValidity == 'C', L"POS: D.POS.PositionValidity == 'C'");
          Assert::IsTrue(D.POS.X == -358, L"POS: D.POS.X == -358");
          Assert::IsTrue(D.POS.Y == -369, L"POS: D.POS.Y == -369");
          Assert::IsTrue(D.POS.Z == -380, L"POS: D.POS.Z == -380");
          Assert::IsTrue(D.POS.SizeValidity == 'G', L"POS: D.POS.SizeValidity == 'G'");
          Assert::IsTrue(D.POS.Width == 700913u, L"POS: D.POS.Width == 700913u");
          Assert::IsTrue(D.POS.Length == 701043u, L"POS: D.POS.Length == 701043u");
          Assert::IsTrue(D.POS.StatusFlag == 'A', L"POS: D.POS.StatusFlag == 'A'");
          DECODE("IIPOS,,,,,,,,,,");
          Assert::IsTrue(E == ERR_OK, L"POS with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.POS.EquipmentID[0] == '\0', L"POS empty fields: no value");
          Assert::IsTrue(D.POS.EquipmentNumber == (uint8_t)NMEA0183_NO_VALUE, L"POS empty fields: no value");
          Assert::IsTrue(D.POS.PositionValidity == ' ', L"POS empty fields: no value");
          Assert::IsTrue(D.POS.X == NMEA0183_NO_VALUE_S32, L"POS empty fields: no value");
          Assert::IsTrue(D.POS.Y == NMEA0183_NO_VALUE_S32, L"POS empty fields: no value");
          Assert::IsTrue(D.POS.Z == NMEA0183_NO_VALUE_S32, L"POS empty fields: no value");
          Assert::IsTrue(D.POS.SizeValidity == ' ', L"POS empty fields: no value");
          Assert::IsTrue(D.POS.Width == (uint32_t)NMEA0183_NO_VALUE, L"POS empty fields: no value");
          Assert::IsTrue(D.POS.Length == (uint32_t)NMEA0183_NO_VALUE, L"POS empty fields: no value");
          Assert::IsTrue(D.POS.StatusFlag == ' ', L"POS empty fields: no value");
          DECODE("IIPOS,SA,4,C,-3.58,-3.69,-3.80,G,7009.13,7010.43,A,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"POS with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IIPOS,SA,4,C,-3.58,-3.69,-3.80,G,7009.13,7010.43,A"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODE(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"POS: frame cut at any position"); }
        }

        // TTD: Tracked Target Data
        TEST_METHOD(Test_MakerTTD)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          DECODEe("IITTD,A5,A4,5,Q3,7");
          Assert::IsTrue(E == ERR_OK && D.SentenceID == NMEA0183_TTD && D.ParseIsValid, L"TTD decoded (error 0x?)");
          Assert::IsTrue(D.TTD.TotalSentences == 0xA5u, L"TTD: D.TTD.TotalSentences == 0xA5u");
          Assert::IsTrue(D.TTD.SentenceNumber == 0xA4u, L"TTD: D.TTD.SentenceNumber == 0xA4u");
          Assert::IsTrue(D.TTD.SequentialID == 5u, L"TTD: D.TTD.SequentialID == 5u");
          Assert::IsTrue(IsStr(D.TTD.Data, "Q3"), L"TTD: IsStr(D.TTD.Data, \"Q3\")");
          Assert::IsTrue(D.TTD.FillBits == 7u, L"TTD: D.TTD.FillBits == 7u");
          DECODEe("IITTD,,,,,");
          Assert::IsTrue(E == ERR_OK, L"TTD with empty fields is decoded (error 0x?)");
          Assert::IsTrue(D.TTD.TotalSentences == (uint8_t)NMEA0183_NO_VALUE, L"TTD empty fields: no value");
          Assert::IsTrue(D.TTD.SentenceNumber == (uint8_t)NMEA0183_NO_VALUE, L"TTD empty fields: no value");
          Assert::IsTrue(D.TTD.SequentialID == (uint8_t)NMEA0183_NO_VALUE, L"TTD empty fields: no value");
          Assert::IsTrue(D.TTD.Data[0] == '\0', L"TTD empty fields: no value");
          Assert::IsTrue(D.TTD.FillBits == (uint8_t)NMEA0183_NO_VALUE, L"TTD empty fields: no value");
          DECODEe("IITTD,A5,A4,5,Q3,7,9");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"TTD with a field too many: ERR__PARSE_ERROR");
          // The frame is cut at any position: no crash, and the result of the parse is the error returned
          { const char* Full = "IITTD,A5,A4,5,Q3,7"; char Cut[200]; bool Ok = true;
            for (size_t Len = 0; Len < strlen(Full); ++Len) { memcpy(Cut, Full, Len); Cut[Len] = '\0'; DECODEe(Cut); if (D.ParseIsValid != (E == ERR_OK)) Ok = false; }
            Assert::IsTrue(Ok, L"TTD: frame cut at any position"); }
          DECODE("IITTD,A5,A4,5,Q3,7");
          Assert::IsTrue(D.SentenceID == NMEA0183_UNKNOWN && E == ERR__UNKNOWN_ELEMENT, L"TTD is an encapsulation sentence: with '$' it is unknown");
        }

        // Special cases
        TEST_METHOD(Test_MakerCases)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          // ALC: no entry, and more entries than the library keeps
          DECODE("BNALC,01,01,00,0");
          Assert::IsTrue(E == ERR_OK && D.ALC.EntryCount == 0 && D.ALC.AnnouncedEntries == 0, L"ALC without entry");
          DECODE("BNALC,01,01,00,12,,1,1,1,,2,1,1,,3,1,1,,4,1,1,,5,1,1,,6,1,1,,7,1,1,,8,1,1,,9,1,1,,10,1,1,,11,1,1,,12,1,1");
          Assert::IsTrue(E == ERR_OK && D.ALC.EntryCount == NMEA0183_ALC_ENTRY_MAX_COUNT && D.ALC.Entries[NMEA0183_ALC_ENTRY_MAX_COUNT - 1].AlertID == 10u, L"ALC: ? entries kept");
          // DLM: 4 reservations at most
          DECODE("ABDLM,1,A,L,1,1,1,1,R,2,2,2,2,C,3,3,3,3,L,4,4,4,4");
          Assert::IsTrue(E == ERR_OK && D.DLM.ReservationCount == 4 && D.DLM.Reservations[3].StartSlot == 4, L"DLM with 4 reservations");
          DECODE("ABDLM,1,A,L,1,1,1,1,R,2,2,2,2,C,3,3,3,3,L,4,4,4,4,L,5,5,5,5");
          Assert::IsTrue(E == ERR__PARSE_ERROR, L"DLM with 5 reservations: ERR__PARSE_ERROR");
          // CBR: -1 is a value, not an empty field
          DECODE("AICBR,993672000,21,0,0,0,-1,-1,0,,,,,C");
          Assert::IsTrue(E == ERR_OK && D.CBR.StartSlotA == -1 && D.CBR.SlotIntervalA == -1 && D.CBR.StartSlotB == NMEA0183_NO_VALUE_S16 && D.CBR.SlotIntervalB == NMEA0183_NO_VALUE_S32, L"CBR: -1 and empty fields");
          // NRM without and with the status flag
          LINE("$INNRM,2,1,00001E1F,00000023*57");
          Assert::IsTrue(E == ERR_OK && D.NRM.FunctionCode == 2 && D.NRM.FrequencyIndex == 1 && D.NRM.AreaMask == 0x1E1Fu && D.NRM.MessageTypeMask == 0x23u && D.NRM.StatusFlag == ' ', L"NRM of the Furuno NX-700 manual (error 0x?)");
          DECODE("CRNRM,1,2,03FFFFFF,00000001,C");
          Assert::IsTrue(E == ERR_OK && D.NRM.AreaMask == 0x03FFFFFFu && D.NRM.StatusFlag == 'C', L"NRM with the status flag");
        }

        TEST_METHOD(Test_MakerExamples)
        {
          NMEA0183_DecodedData D; eERRORRESULT E;
          for (size_t i = 0; i < sizeof(ManualExamples) / sizeof(ManualExamples[0]); ++i)
          {
            LINE(ManualExamples[i].Frame);
            Assert::IsTrue(E == ERR_OK && D.SentenceID == ManualExamples[i].ID && D.ParseIsValid, L"example ? (error 0x?)");
          }
          // NAVTEX message of the Samyung SNX-300 manual: first sentence, then a following one
          LINE("$CRNRX,007,001,00,IE69,1,135600,27,06,2001,241,3,A,==========================*09");
          Assert::IsTrue(D.NRX.TotalSentences == 7 && D.NRX.SentenceNumber == 1 && D.NRX.SequentialID == 0 && IsStr(D.NRX.MessageCode, "IE69") && D.NRX.FrequencyIndex == 1, L"NRX: message");
          Assert::IsTrue(D.NRX.Time.Hour == 13 && D.NRX.Time.Minute == 56 && D.NRX.Date.Day == 27 && D.NRX.Date.Month == 6 && D.NRX.Date.Year == 2001, L"NRX: date and time");
          Assert::IsTrue(D.NRX.CharacterCount == 241u && D.NRX.BadCharacterCount == 3u && D.NRX.Status == 'A' && IsStr(D.NRX.Body, "=========================="), L"NRX: counts, status and body '?'");
          LINE("$CRNRX,007,002,00,,,,,,,,,,========^0D^0AISSUED ON SATURDAY 06 JANUARY 2001.*29");
          Assert::IsTrue(D.NRX.SentenceNumber == 2 && D.NRX.MessageCode[0] == '\0' && D.NRX.Date.Year == (uint16_t)NMEA0183_NO_VALUE && D.NRX.Status == ' ', L"NRX: following sentence");
          Assert::IsTrue(IsStr(D.NRX.Body, "========^0D^0AISSUED ON SATURDAY 06 JANUARY 2001."), L"NRX: whole body '?'");
          // GFA example of the NavCom Sapphire manual
          LINE("$GNGFA,224229.00,0001.7,0002.9,000.43,000.22,014.4868,000.83,0010.0,SCC*0C");
          Assert::IsTrue(D.GFA.Time.Hour == 22 && D.GFA.HorizontalProtectionLevel == 170u && D.GFA.VerticalProtectionLevel == 290u && D.GFA.StdDevSemiMajor == 43u && D.GFA.StdDevSemiMinor == 22u, L"GFA: levels");
          Assert::IsTrue(D.GFA.Orientation == 144868u && D.GFA.StdDevAltitude == 83u && D.GFA.SelectedAccuracy == 1000u && IsStr(D.GFA.Integrity, "SCC"), L"GFA: orientation, accuracy and integrity");
          // Autronica examples
          LINE("$FRDOR,E,233042,FD,FP,000,010,O,C,Door Open (Ac: TEST FPA Name*4D");
          Assert::IsTrue(D.DOR.MessageType == 'E' && D.DOR.Time.Hour == 23 && IsStr(D.DOR.System, "FD") && IsStr(D.DOR.Division1, "FP") && D.DOR.Division2 == 0 && D.DOR.DoorNumber == 10, L"DOR: door");
          Assert::IsTrue(D.DOR.Status == 'O' && D.DOR.SwitchSetting == 'C' && IsStr(D.DOR.Text, "Door Open (Ac: TEST FPA Name"), L"DOR: status and text '?'");
          LINE("$FREVE,103002,DZ00002,Fire Alarm On: TEST DZ2 Name*0F");
          Assert::IsTrue(D.EVE.Time.Minute == 30 && IsStr(D.EVE.TagCode, "DZ00002") && IsStr(D.EVE.Text, "Fire Alarm On: TEST DZ2 Name"), L"EVE: '?' '?'");
          LINE("$FRFIR,F,112600,FD,PT,000,007,X,,Fire Fault : TEST PT7 Name 9;1; TEST Reaso*60");
          Assert::IsTrue(D.FIR.MessageType == 'F' && IsStr(D.FIR.System, "FD") && IsStr(D.FIR.Division1, "PT") && D.FIR.DetectorNumber == 7 && D.FIR.Condition == 'X' && D.FIR.AckState == ' ', L"FIR: fault without acknowledge state");
          LINE("$FRALA,143935,FR,OT,00,901,H,V,Syst Fault   : AutroSafe comm. OK*4F");
          Assert::IsTrue(IsStr(D.ALA.System, "FR") && IsStr(D.ALA.SubSystem, "OT") && D.ALA.Instance == 0 && D.ALA.AlarmNumber == 901 && D.ALA.Condition == 'H' && D.ALA.AckState == 'V', L"ALA: system fault");
        }

    };
}
