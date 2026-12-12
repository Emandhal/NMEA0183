// Unit tests of the NMEA0183 library for Visual Studio (CppUnitTest): AIS messages (NMEA0183_AIS)
// Tests of the AIS messages (NMEA0183_AIS): sample sentences and values of the file test/sample.aivdm of the gpsd project (BSD licence), checked there with other decoders
// Differences with the values of that file: type 5 hour of arrival is 14 in the bits of the sentence (16 written there) ; the third station of the type 7 sample is cut by the end of
// the message (124 bits) and is not given ; the radio status of the type 9 sample is not checked (written there as half the value of the bits 148 to 167 ; ITU-R M.1371: selector flag and 19 bits, checked in Ais_Standard)
// Same tests as the ones of the bench (Tests/test_NMEA0183_AIS.cpp)
#include "pch.h"
#include "CppUnitTest.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace NMEA0183test
{
    static NMEA0183_AISassembler Assembler;
    static NMEA0183_AISpayload Payload;
    static NMEA0183_AISmessage M;

    static eERRORRESULT Feed(const char* frame)
    {
      NMEA0183_DecodedData D;
      eERRORRESULT E = NMEA0183_ProcessLine(frame, &D);
      if (E != ERR_OK) return E;
      E = NMEA0183_AISaddSentence(&Assembler, &D.VDM, false, &Payload);
      if (E != ERR_OK) return E;
      return NMEA0183_AISdecode(&Payload, &M);
    }
    static bool Near(int32_t a, int32_t b) { return (a >= b - 1) && (a <= b + 1); }
    #define FEED(f, type, mmsi)  do { E = Feed(f); Assert::IsTrue(E == ERR_OK && M.Type == (type) && M.MMSI == (mmsi), L"type ? from ? (error 0x?, got ? ?)"); } while (0)

    // Messages built bit by bit from the tables of ITU-R M.1371: Begin(), Put() the fields, then Decode()
    static uint8_t Bits[1100];
    static void Put(unsigned offset, unsigned count, uint32_t value)
    {
      for (unsigned z = 0; z < count; ++z) Bits[offset + z] = (uint8_t)((value >> (count - 1u - z)) & 1u);
    }
    static void PutText(unsigned offset, const char* text) // 6-bit ASCII of M.1371
    {
      for (unsigned z = 0; text[z] != '\0'; ++z) Put(offset + (z * 6u), 6, (uint32_t)((text[z] >= '@') ? (text[z] - '@') : text[z]));
    }
    static void Begin(uint32_t type, uint32_t mmsi) { memset(Bits, 0, sizeof(Bits)); Put(0, 6, type); Put(8, 30, mmsi); }
    static eERRORRESULT Decode(unsigned bitCount)
    {
      const unsigned Chars = (bitCount + 5u) / 6u;
      memset(&Payload, 0, sizeof(Payload));
      for (unsigned z = 0; z < Chars; ++z)
      {
        unsigned Value = 0;
        for (unsigned b = 0; b < 6u; ++b) Value = (Value << 1) | Bits[(z * 6u) + b];
        Payload.Data[z] = (char)((Value < 40u) ? (Value + '0') : (Value + '0' + 8u));
      }
      Payload.BitCount = (uint16_t)bitCount;
      return NMEA0183_AISdecode(&Payload, &M);
    }


    TEST_CLASS(AIS_Messages)
    {
    public:

        TEST_METHOD(Test_AISPositions)
        {
          eERRORRESULT E; NMEA0183_AISinit(&Assembler);
          FEED("!AIVDM,1,1,,A,15RTgt0PAso;90TKcjM8h6g208CQ,0*4A", 1, 371798000u);
          Assert::IsTrue(M.PositionA.NavigationStatus == 0 && M.PositionA.RateOfTurn == -127 && M.PositionA.SpeedOverGround == 123 && M.PositionA.PositionAccuracy, L"type 1 status, turn, speed");
          Assert::IsTrue(Near(M.PositionA.Longitude, -74037230) && Near(M.PositionA.Latitude, 29028980) && M.PositionA.CourseOverGround == 2240 && M.PositionA.TrueHeading == 215 && M.PositionA.TimeStamp == 33 && !M.PositionA.RAIM && M.PositionA.RadioStatus == 34017u, L"type 1 position, course, time, radio");
          FEED("!AIVDM,1,1,,A,16SteH0P00Jt63hHaa6SagvJ087r,0*42", 1, 440348000u);
          Assert::IsTrue(M.PositionA.RateOfTurn == NMEA0183_NO_VALUE_S8 && M.PositionA.SpeedOverGround == 0 && M.PositionA.TrueHeading == (uint16_t)NMEA0183_NO_VALUE && Near(M.PositionA.Longitude, -42454920) && M.PositionA.CourseOverGround == 934, L"type 1 not available values");
          FEED("!AIVDM,1,1,,B,25Cjtd0Oj;Jp7ilG7=UkKBoB0<06,0*60", 2, 356302000u);
          Assert::IsTrue(M.PositionA.RateOfTurn == 127 && M.PositionA.SpeedOverGround == 139 && Near(M.PositionA.Longitude, -42975686) && Near(M.PositionA.Latitude, 24235415) && M.PositionA.CourseOverGround == 877 && M.PositionA.RadioStatus == 49158u, L"type 2 values");
          FEED("!AIVDM,1,1,,A,38Id705000rRVJhE7cl9n;160000,0*40", 3, 563808000u);
          Assert::IsTrue(M.PositionA.NavigationStatus == 5 && M.PositionA.CourseOverGround == 2520 && M.PositionA.TrueHeading == 352 && Near(M.PositionA.Latitude, 22146000), L"type 3 values");
          FEED("!AIVDM,1,1,,A,403OviQuMGCqWrRO9>E6fE700@GO,0*4D", 4, 3669702u);
          Assert::IsTrue(M.BaseStation.Year == 2007 && M.BaseStation.Month == 5 && M.BaseStation.Day == 14 && M.BaseStation.Hour == 19 && M.BaseStation.Minute == 57 && M.BaseStation.Second == 39 && Near(M.BaseStation.Longitude, -45811417) && Near(M.BaseStation.Latitude, 22130260) && M.BaseStation.EPFD == 7 && M.BaseStation.RadioStatus == 67039u, L"type 4 values");
          FEED("!AIVDM,1,1,,B,;4R33:1uUK2F`q?mOt@@GoQ00000,0*5D", 11, 304137000u);
          Assert::IsTrue(M.BaseStation.Year == 2009 && M.BaseStation.Hour == 2 && M.BaseStation.Second == 40 && Near(M.BaseStation.Longitude, -56644610) && Near(M.BaseStation.Latitude, 17045470), L"type 11 values");
          FEED("!AIVDM,1,1,,A,91b77=h3h00nHt0Q3r@@07000<0b,0*69", 9, 111265591u);
          Assert::IsTrue(M.Aircraft.Altitude == 15 && M.Aircraft.SpeedOverGround == 0 && M.Aircraft.Longitude == 7128960 && M.Aircraft.Latitude == 34667073 && M.Aircraft.TimeStamp == 28, L"type 9 values ? ? ? ? ? ? ?");
          FEED("!AIVDM,1,1,,B,B5O6hr00<veEKmUaMFdEow`UWP06,0*4F", 18, 368161000u);
          Assert::IsTrue(Near(M.PositionB.Longitude, -43340309) && Near(M.PositionB.Latitude, 23688555) && M.PositionB.TrueHeading == (uint16_t)NMEA0183_NO_VALUE && M.PositionB.TimeStamp == 17 && M.PositionB.CarrierSenseUnit && M.PositionB.DSC && M.PositionB.Band && M.PositionB.RAIM && !M.PositionB.Display, L"type 18 values");
          FEED("!AIVDM,1,1,,B,C5N3SRgPEnJGEBT>NhWAwwo862PaLELTBJ:V00000000S0D:R220,0*0B", 19, 367059850u);
          Assert::IsTrue(M.ExtendedB.SpeedOverGround == 87 && Near(M.ExtendedB.Longitude, -53286235) && M.ExtendedB.CourseOverGround == 3359 && M.ExtendedB.TimeStamp == 46, L"type 19 position");
          Assert::IsTrue(strcmp(M.ExtendedB.ShipName, "CAPT.J.RIMES") == 0 && M.ExtendedB.ShipType == 70 && M.ExtendedB.ToBow == 5 && M.ExtendedB.ToStern == 21 && M.ExtendedB.ToPort == 4 && M.ExtendedB.EPFD == 1, L"type 19 ship (name '?')");
          E = Feed("!AIVDM,1,1,,B,KC5E2b@U19PFdLbMuc5=ROv62<7m,0*16"); Assert::IsTrue(E == ERR_OK && M.Type == 27 && M.LongRange.CourseOverGround < 360, L"type 27 of 168 bits (error 0x?)");
          E = Feed("!AIVDM,1,1,,A,KCQ9r=hrFUnH7P00,0*41"); Assert::IsTrue(E == ERR_OK && M.Type == 27, L"type 27 of 96 bits (error 0x?)");
        }

        TEST_METHOD(Test_AISOthers)
        {
          eERRORRESULT E; NMEA0183_AISinit(&Assembler);
          E = Feed("!AIVDM,2,1,1,A,55?MbV02;H;s<HtKR20EHE:0@T4@Dn2222222216L961O5Gf0NSQEp6ClRp8,0*1C"); Assert::IsTrue(E == ERR__NOT_READY, L"type 5: first sentence waits for the second (0x?)");
          FEED("!AIVDM,2,2,1,A,88888888880,2*25", 5, 351759000u);
          Assert::IsTrue(M.Static.IMOnumber == 9134270u && strcmp(M.Static.CallSign, "3FOF8") == 0 && strcmp(M.Static.ShipName, "EVER DIADEM") == 0 && strcmp(M.Static.Destination, "NEW YORK") == 0, L"type 5 texts ('?' '?' '?')");
          Assert::IsTrue(M.Static.ShipType == 70 && M.Static.ToBow == 225 && M.Static.ToStern == 70 && M.Static.ToPort == 1 && M.Static.ToStarboard == 31 && M.Static.ETAmonth == 5 && M.Static.ETAday == 15 && M.Static.ETAhour == 14 && M.Static.ETAminute == 0 && M.Static.Draught == 122, L"type 5 values ? ? ? ? ? ? ? ? ? ?");
          E = Feed("!AIVDM,2,2,1,A,88888888880,2*25"); Assert::IsTrue(E == ERR__BAD_DATA, L"a second sentence without the first one is refused (0x?)");
          FEED("!AIVDM,1,1,4,B,6>jR0600V:C0>da4P106P00,2*02", 6, 992509976u);
          Assert::IsTrue(M.Binary.DestinationMMSI == 2500912u && M.Binary.AreaCode == 235 && M.Binary.FunctionID == 10 && M.Binary.DataBitOffset == 88, L"type 6 values");
          FEED("!AIVDM,1,1,,B,7`0Pv1L:Ac8rbgPKHA8`P,2*56", 7, 537411077u);
          Assert::IsTrue(M.Repeat == 2 && M.Acknowledge.Count == 2 && M.Acknowledge.MMSI[0] == 43101326u && M.Acknowledge.MMSI[1] == 717096664u, L"type 7 values ? ? ? ? ?");
          FEED("!AIVDM,1,1,,B,83aDChPj2d<dL<uM=hhhI?a@6HP0,0*40", 8, 244650946u);
          Assert::IsTrue(M.Binary.AreaCode == 200 && M.Binary.FunctionID == 10, L"type 8 application");
          FEED("!AIVDM,1,1,,B,:5MlU41GMK6@,0*6C", 10, 366814480u);
          Assert::IsTrue(M.Inquiry.DestinationMMSI == 366832740u, L"type 10");
          FEED("!AIVDM,1,1,,A,<5?SIj1;GbD07??4,0*38", 12, 351853000u);
          Assert::IsTrue(M.Safety.DestinationMMSI == 316123456u && strcmp(M.Safety.Text, "GOOD") == 0, L"type 12 text '?'");
          FEED("!AIVDM,1,1,,A,=39UOj0jFs9R,0*65", 13, 211378120u);
          Assert::IsTrue(M.Acknowledge.Count == 1 && M.Acknowledge.MMSI[0] == 211217560u, L"type 13");
          FEED("!AIVDM,1,1,,A,>5?Per18=HB1U:1@E=B0m<L,2*51", 14, 351809000u);
          Assert::IsTrue(strcmp(M.Safety.Text, "RCVD YR TEST MSG") == 0, L"type 14 text '?'");
          FEED("!AIVDM,1,1,,B,?h3Ovn1GP<K0<P@59a0,2*04", 15, 3669720u);
          Assert::IsTrue(M.Interrogation.MMSI1 == 367014320u && M.Interrogation.Type1_1 == 3 && M.Interrogation.Offset1_1 == 516 && M.Interrogation.Type1_2 == 5 && M.Interrogation.Offset1_2 == 617 && M.Interrogation.MMSI2 == (uint32_t)NMEA0183_NO_VALUE, L"type 15");
          FEED("!AIVDM,1,1,,A,@01uEO@mMk7P<P00,0*18", 16, 2053501u);
          Assert::IsTrue(M.Assignment.Count == 1 && M.Assignment.MMSI[0] == 224251000u && M.Assignment.Offset[0] == 200 && M.Assignment.Increment[0] == 0, L"type 16");
          E = Feed("!AIVDM,2,1,5,A,A02VqLPA4I6C07h5Ed1h<OrsuBTTwS?r:C?w`?la<gno1RTRwSP9:BcurA8a,0*3A"); Assert::IsTrue(E == ERR__NOT_READY, L"type 17 first sentence");
          FEED("!AIVDM,2,2,5,A,:Oko02TSwu8<:Jbb,0*11", 17, 2734450u);
          Assert::IsTrue(M.DGNSS.Longitude == 17478 && M.DGNSS.Latitude == 35992 && M.DGNSS.DataBitCount == 376, L"type 17 (? ? ?)");
          FEED("!AIVDM,1,1,,B,D030p8@2tN?b<`O6DmQO6D0,2*5D", 20, 3160097u);
          Assert::IsTrue(M.DataLink.Count == 3 && M.DataLink.Offset[0] == 47 && M.DataLink.Increment[0] == 250 && M.DataLink.Offset[1] == 2250 && M.DataLink.Offset[2] == 856 && M.DataLink.Slots[2] == 5 && M.DataLink.Timeout[2] == 7 && M.DataLink.Increment[2] == 1125, L"type 20");
          E = Feed("!AIVDM,2,1,5,B,E1mg=5J1T4W0h97aRh6ba84<h2d;W:Te=eLvH50```q,0*46"); Assert::IsTrue(E == ERR__NOT_READY, L"type 21 first sentence");
          FEED("!AIVDM,2,2,5,B,:D44QDlp0C1DU00,2*36", 21, 123456789u);
          Assert::IsTrue(M.AidToNavigation.AidType == 20 && strcmp(M.AidToNavigation.Name, "CHINA ROSE MURPHY EXPRESS ALERT") == 0 && Near(M.AidToNavigation.Longitude, -73619155) && Near(M.AidToNavigation.Latitude, 28752371) && M.AidToNavigation.ToStarboard == 5 && M.AidToNavigation.TimeStamp == 50, L"type 21 (name '?')");
          FEED("!AIVDM,1,1,,A,F030ot22N2P6aoQbhe4736L20000,0*1A", 22, 3160048u);
          Assert::IsTrue(M.ChannelManagement.ChannelA == 2087 && M.ChannelManagement.ChannelB == 2088 && !M.ChannelManagement.Addressed && M.ChannelManagement.NElongitude == -44100 && M.ChannelManagement.NElatitude == 27330 && M.ChannelManagement.SWlongitude == -48100 && M.ChannelManagement.SWlatitude == 25400 && M.ChannelManagement.ZoneSize == 4, L"type 22");
          FEED("!AIVDM,1,1,,B,G02:Kn01R`sn@291nj600000900,2*12", 23, 2268120u);
          Assert::IsTrue(M.GroupAssignment.NElongitude == 1578 && M.GroupAssignment.NElatitude == 30642 && M.GroupAssignment.SWlongitude == 1096 && M.GroupAssignment.SWlatitude == 30408 && M.GroupAssignment.StationType == 6 && M.GroupAssignment.ReportInterval == 9, L"type 23");
          FEED("!AIVDM,1,1,,A,H42O55i18tMET00000000000000,2*6D", 24, 271041815u);
          Assert::IsTrue(M.StaticReport.PartNumber == 0 && strcmp(M.StaticReport.ShipName, "PROGUY") == 0, L"type 24 part A '?'");
          FEED("!AIVDM,1,1,,A,H42O55lti4hhhilD3nink000?050,0*40", 24, 271041815u);
          Assert::IsTrue(M.StaticReport.PartNumber == 1 && M.StaticReport.ShipType == 60 && strcmp(M.StaticReport.VendorID, "1D0") == 0 && strcmp(M.StaticReport.CallSign, "TC6163") == 0 && M.StaticReport.ToStern == 15 && M.StaticReport.ToStarboard == 5, L"type 24 part B ('?' '?')");
          E = Feed("!AIVDM,1,1,,A,JB3R0GO7p>vQL8tjw0b5hqpd0706kh9d3lR2vbl0400,2*40"); Assert::IsTrue(E == ERR_OK && M.Type == 26 && M.SlotBinary.Addressed && M.SlotBinary.Structured, L"type 26 (error 0x?, type ?)");
        }

        TEST_METHOD(Test_AISStandard)
        {
          eERRORRESULT E;

          // Position report: special manoeuvre 143, transmit power 147 (M.1371-6), RAIM 148, communication state 149
          Begin(1, 227000000u); Put(143, 2, 2); Put(147, 1, 1); Put(149, 19, 0x5A5A5u);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.PositionA.Maneuver == 2 && M.PositionA.LowPower && !M.PositionA.RAIM && M.PositionA.RadioStatus == 0x5A5A5u, L"type 1 power and radio");
          // Base station: fix device 134, long range control 138, RAIM 148
          Begin(4, 2270000u); Put(134, 4, 12); Put(138, 1, 1);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.BaseStation.EPFD == 12 && M.BaseStation.LongRangeControl && !M.BaseStation.RAIM, L"type 4 long range control");
          // SAR aircraft: altitude sensor 134, DTE 142, assigned 146, RAIM 147, selector and communication state 148 to 167
          Begin(9, 111227000u); Put(38, 12, 303); Put(134, 1, 1); Put(142, 1, 1); Put(147, 1, 1); Put(148, 20, 0x9ABCDu);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.Aircraft.Altitude == 303 && M.Aircraft.AltitudeBarometric && M.Aircraft.DTE && !M.Aircraft.Assigned && M.Aircraft.RAIM && M.Aircraft.RadioStatus == 0x9ABCDu, L"type 9 flags and radio");
          // Class B: transmit power 139 (M.1371-6)
          Begin(18, 227000001u); Put(133, 6, 33); Put(139, 1, 1);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.PositionB.TimeStamp == 33 && M.PositionB.LowPower && !M.PositionB.CarrierSenseUnit, L"type 18 power");

          // Positions in 1/10 minute not available: 181 degrees = 108600 (1A838h), 91 degrees = 54600 (D548h)
          Begin(17, 2270000u); Put(40, 18, 108600u); Put(58, 17, 54600u);
          E = Decode(80);
          Assert::IsTrue(E == ERR_OK && M.DGNSS.Longitude == NMEA0183_NO_VALUE_S32 && M.DGNSS.Latitude == NMEA0183_NO_VALUE_S32 && M.DGNSS.DataBitCount == 0, L"type 17 position not available");
          Begin(22, 2270000u); Put(69, 18, 108600u); Put(87, 17, 54600u); Put(104, 18, 108600u); Put(122, 17, 54600u);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.ChannelManagement.NElongitude == NMEA0183_NO_VALUE_S32 && M.ChannelManagement.NElatitude == NMEA0183_NO_VALUE_S32
                && M.ChannelManagement.SWlongitude == NMEA0183_NO_VALUE_S32 && M.ChannelManagement.SWlatitude == NMEA0183_NO_VALUE_S32, L"type 22 area not available");
          Begin(23, 2270000u); Put(40, 18, 108600u); Put(58, 17, 54600u); Put(75, 18, 0x3FFFFu - 599u); Put(93, 17, 600);
          E = Decode(160);
          Assert::IsTrue(E == ERR_OK && M.GroupAssignment.NElongitude == NMEA0183_NO_VALUE_S32 && M.GroupAssignment.NElatitude == NMEA0183_NO_VALUE_S32 && M.GroupAssignment.SWlongitude == -600 && M.GroupAssignment.SWlatitude == 600, L"type 23 area");
          Begin(27, 227000002u); Put(44, 18, 108600u); Put(62, 17, 54600u); Put(79, 6, 63); Put(85, 9, 511); Put(94, 1, 1);
          E = Decode(96);
          Assert::IsTrue(E == ERR_OK && M.LongRange.Longitude == NMEA0183_NO_VALUE_S32 && M.LongRange.Latitude == NMEA0183_NO_VALUE_S32 && M.LongRange.SpeedOverGround == (uint8_t)NMEA0183_NO_VALUE
                && M.LongRange.CourseOverGround == (uint16_t)NMEA0183_NO_VALUE && M.LongRange.PositionLatency, L"type 27 not available values and latency");

          // Aid to navigation: status 260, name extension 272
          Begin(21, 992270000u); PutText(43, "ABCDEFGHIJKLMNOPQRST"); Put(260, 8, 0xA5); PutText(272, "UVWXYZ");
          E = Decode(312);
          Assert::IsTrue(E == ERR_OK && M.AidToNavigation.AtoNstatus == 0xA5 && strcmp(M.AidToNavigation.Name, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0 && M.AidToNavigation.Label[0] == '\0', L"type 21 long name '?'");
          Begin(21, 992270000u); PutText(43, "ABCDEFGHIJKLMNOPQRST"); PutText(272, "@@@LB1");
          E = Decode(312);
          Assert::IsTrue(E == ERR_OK && strcmp(M.AidToNavigation.Name, "ABCDEFGHIJKLMNOPQRST") == 0 && strcmp(M.AidToNavigation.Label, "LB1") == 0, L"type 21 label '?'");
          Begin(21, 992270000u); PutText(43, "NORTH BUOY"); PutText(272, "N2");
          E = Decode(288);
          Assert::IsTrue(E == ERR_OK && strcmp(M.AidToNavigation.Name, "NORTH BUOY") == 0 && strcmp(M.AidToNavigation.Label, "N2") == 0, L"type 21 designator '?' '?'");

          // Static report part B: dimensions 132, fix device 162, VDES capabilities 166 (M.1371-6)
          Begin(24, 227000003u); Put(38, 2, 1); Put(132, 9, 12); Put(141, 9, 3); Put(150, 6, 2); Put(156, 6, 1); Put(162, 4, 15); Put(166, 2, 2);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.StaticReport.ToBow == 12 && M.StaticReport.ToStern == 3 && M.StaticReport.ToPort == 2 && M.StaticReport.ToStarboard == 1 && M.StaticReport.EPFD == 15
                && M.StaticReport.VDEScapabilities == 2 && M.StaticReport.MothershipMMSI == (uint32_t)NMEA0183_NO_VALUE, L"type 24 part B");
          // Auxiliary craft: dimensions (M.1371-5 and 6) or MMSI of the mother ship (M.1371-4) in the same bits
          Begin(24, 982270001u); Put(38, 2, 1); Put(132, 30, 227000004u);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.StaticReport.MothershipMMSI == 227000004u && M.StaticReport.ToBow == (227000004u >> 21), L"type 24 auxiliary craft");

          // Multiple slot binary message: 4 spare bits, then selector and communication state (20 bits) at the end
          Begin(26, 227000005u); Put(40, 32, 0x12345678u); Put(76, 20, 0xFEDCBu);
          E = Decode(96);
          Assert::IsTrue(E == ERR_OK && !M.SlotBinary.Addressed && !M.SlotBinary.Structured && M.SlotBinary.DataBitOffset == 40 && M.SlotBinary.DataBitCount == 32 && M.SlotBinary.RadioStatus == 0xFEDCBu, L"type 26 data count (?)");

          // Aid to navigation in a single slot (M.1371-6 table 84)
          Begin(28, 992270000u); Put(38, 6, 45); Put(44, 28, 0xFFFFFFFu & (uint32_t)(-2712345)); Put(72, 27, 28512345u); Put(99, 2, 2); Put(101, 3, 5); Put(104, 7, 100); Put(111, 17, 131071u);
          Put(128, 4, 3); Put(132, 9, 364); Put(141, 11, 2047); Put(152, 1, 1); Put(154, 4, 10); Put(158, 8, 0x5A); Put(167, 1, 1);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.Type == 28 && M.MMSI == 992270000u && M.AidSingleSlot.TimeStamp == 45 && M.AidSingleSlot.Longitude == -2712345 && M.AidSingleSlot.Latitude == 28512345, L"type 28 position (error 0x?)");
          Assert::IsTrue(M.AidSingleSlot.RestrictedUse == 2 && M.AidSingleSlot.StationType == 5 && M.AidSingleSlot.AidType == 100 && M.AidSingleSlot.MRN == 131071u, L"type 28 identification");
          Assert::IsTrue(M.AidSingleSlot.DimensionType == 3 && M.AidSingleSlot.DimensionA == 364 && M.AidSingleSlot.DimensionB == 2047 && M.AidSingleSlot.MultipleDimensions && !M.AidSingleSlot.Charted, L"type 28 dimensions");
          Assert::IsTrue(M.AidSingleSlot.OnStationStatus == 10 && M.AidSingleSlot.AtoNstatus == 0x5A && M.AidSingleSlot.Authenticated, L"type 28 status");
          Begin(28, 992270000u); Put(44, 28, 108600000u); Put(72, 27, 54600000u); Put(153, 1, 1);
          E = Decode(168);
          Assert::IsTrue(E == ERR_OK && M.AidSingleSlot.Longitude == NMEA0183_NO_VALUE_S32 && M.AidSingleSlot.Latitude == NMEA0183_NO_VALUE_S32 && M.AidSingleSlot.MRN == (uint32_t)NMEA0183_NO_VALUE
                && M.AidSingleSlot.Charted && !M.AidSingleSlot.Authenticated, L"type 28 not available values");
          E = Decode(167);
          Assert::IsTrue(E == ERR__BAD_DATA_SIZE, L"type 28 too short");

          // A type after 28 is not known
          Begin(29, 992270000u);
          E = Decode(168);
          Assert::IsTrue(E == ERR__UNKNOWN_ELEMENT && M.Type == 29, L"type 29 unknown");
        }

    };
}
