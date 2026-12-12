# NMEA0183
NMEA0183 is a library  that decodes NMEA0183 frames

# Presentation
This library can be used in C or C++ applications

## Feature

This driver has been designed to:
* Be fully configurable (each known sentences, by the library, can be specified to be decoded)
* A separated GPS class can be used to decode easily GPS frames received (only C++)
* By default, does not use float/double
* Can use multiples decoders to decode multiples sources
* Decode the frames sent without fix (empty fields give 'no value': `NMEA0183_NO_VALUE`, or `NMEA0183_NO_VALUE_S32`, `_S16`, `_S8` for the signed values) and the NMEA 4.10 fields (signal ID of GSV, system ID of GSA)
* Decode 197 sentences (list below): all the sentences of the version 3.01, with those of the obsolete navigation systems, the sentences not recommended for new designs (NMEA, 10/2008), RLM, and 23 later sentences known from the manuals of manufacturers
* Assemble and decode the AIS messages 1 to 28 of the sentences `!AIVDM` and `!AIVDO` (option `NMEA0183_USE_AIS`)

# Usage

## Installation

### Get the sources
Get and add the 5 following files to your project
```
NMEA0183.cpp (rename it NMEA0183.c in a C project: the same source is built in C or in C++)
NMEA0183.h
NMEA0183.hpp (in case of C++ use)
Conf_NMEA0183_Template.h
ErrorsDef.h
```
Copy or rename the file `Conf_NMEA0183_Template.h` to `Conf_NMEA0183.h`... Et voila!
If the project has no `Conf_NMEA0183.h`, the template is used (all the sentences are decoded).

To decode the AIS messages, define `NMEA0183_USE_AIS` in `Conf_NMEA0183.h` (it is in the template): the AIS part is in `NMEA0183.h` and `NMEA0183.cpp`, there is no other file. It needs the VDM or the VDO sentence (`#error` otherwise); without the option nothing of it is compiled.

For a C project, `NMEA0183_USE_INPUT_BUFFER` shall be defined in `Conf_NMEA0183.h` to have the decoder that receives characters (it is always defined in C++).

## Others directories

### Tests\ directory
_The **Tests** folder contains the unit tests of the bench (`test_NMEA0183_*.cpp` and `test_NMEA0183_C.c`, with `UnitTest.h`): `python run_test.py` builds and runs them with the host compiler, `Tests/Drivers/build_tests.py` on all the targets._
_The **Tests\UnitTest** folder contains the original unit tests for Visual Studio 2017 (the same tests are ported in the bench). They are not required._

# Decoded sentences
Each sentence is enabled in `Conf_NMEA0183.h` with `#define NMEA0183_DECODE_xxx`. The talker can be any (`GP`, `GN`, `GL`, `GA`, `GB`, `BD`, `II`, `WI`, `HC`, `SD`...): it is in `NMEA0183_DecodedData.TalkerID`.

| Family | Sentences |
|---|---|
| GNSS receivers | GGA GLL GNS GSA GSV RMC VTG ZDA GBS GRS GST DTM ALM TXT MSK MSS GMP MLA RLM GFA |
| Navigation, waypoints, route | AAM APB BEC BOD BWC BWR BWW HSC RMB RTE WCV WNC WPL XTE XTR ZDL ZFO ZTG |
| Heading, rate of turn, steering | HDG HDM HDT THS ROT HMR HMS HTC HTD |
| Depth, speed log, current | DBK DBS DBT DPT VBW VDR VHW VLW CUR OSD |
| Weather | MDA MTW MWD MWV VPW VWR |
| Engine, rudder | RPM RSA |
| Radar and targets | RSD TLB TLL TTM TTD |
| AIS ('!' sentences) | VDM VDO ABM BBM |
| AIS (sentences of the AIS units) | ABK ACA ACS AIR LR1 LR2 LR3 LRF LRI SSD VSD |
| Digital selective calling | DSC DSE DSI DSR |
| AIS base stations and aids to navigation | ACF ACG ACM AID ASN CBR DLM MEB |
| Alerts | ACN ALA ALC ALF ARC |
| NAVTEX | NRM NRX |
| Ship systems (doors, fire, events) | DOR EVE FIR |
| Displays, devices | DDC HBT POS |
| Alarms, transducers, radio, text | ACK ALR XDR FSI SFI STN TUT |
| Obsolete navigation systems (Loran-C, Decca, Omega, Transit) | DCN GLA GLC GLF GLP GOA GOF GOP GTD GXA GXF GXP LCD OLN OLW OMP ONZ RMA SBK SCD SCY SDB SGR SIU SLC SNU TEP TGA TIF TRF TRP TRS SPS TEC |
| Other sentences not recommended for new designs | APA BER BPI DRU GDA GDF GDP HCC HCD HVD HVM IMA MHU MMB MTA MWH MWS Rnn SGD SNC SSF STC STR SYS VCD VPE VTA VTI VWE VWT WDC WDR WFM WNR YWP YWS ZCD ZEV ZFI ZLZ ZPI ZTA ZTE ZTI ZWP ZZU |

The member of `NMEA0183_DecodedData` has the name of the sentence, except for BBM (`AISbroadcast`), DSI (`DSCinit`), LCD (`LoranLCD`) and SCD (`LoranSCD`): these names are macros of some microcontrollers. The sentences of the same format share a structure (GDA GDF GDP GLA GLF GLP GOA GOF GOP: `NMEA0183_WPPdata` ; GXA GXF GXP: `NMEA0183_GXxdata` ; SBK SCY SNU: `NMEA0183_SBxdata` ; BWC BWR BER BPI: `NMEA0183_BWxdata` ; ZFO ZTG ZFI ZPI ZTA ZTE ZTI ZWP: `NMEA0183_ZTxdata`...).
`Rnn` is the family of the route sentences `R00` to `R99`: it is enabled with `NMEA0183_DECODE_RNN`, gives `SentenceID = NMEA0183_RNN` and the number of the route in `RNN.RouteNumber`.
The formats of the sentences not recommended come from the NMEA document of `Docs/`, which gives no example frame: they are tested with frames written from these formats.

The values are integers: the description of each field gives its scale (for example `Altitude` is in 1/100 m). A field that is empty in the frame is `NMEA0183_NO_VALUE` (cast to the type of the field) for the unsigned values, `NMEA0183_NO_VALUE_S32`, `NMEA0183_NO_VALUE_S16` or `NMEA0183_NO_VALUE_S8` for the signed values (so that a value of -1 is not mistaken for 'no value'), and `' '` for a character.
A sentence that is not decoded (not in the list, not enabled, or proprietary like `$PUBX` and `$PSRF`) gives `SentenceID = NMEA0183_UNKNOWN` and `ERR__UNKNOWN_ELEMENT`, the frame is in `NMEA0183_DecodedData.Frame` to be decoded by the application.

Sentences of NMEA 0183 that are not decoded: most of the sentences added after the version 3.01 (all those of the NMEA list of the sentences not recommended for new designs are decoded). Listed by the version 4.11 and not decoded (no format found): ADS AFB AGA AKD BCG BCL CEK COP CPC CPD CPG CPN CPR CPS CPT DCR ECB ETL FSR GEN HSS NAK PRC ROR RST SID SPO TBR TBS TFR TPC TRC TRD TSA TSP TSR UID VER VSI WAT.

## Sentences known from the manuals of manufacturers

The standard is not free: these formats come from manuals of equipment (the comment of each structure gives its source). Check them against the equipment used.

| Sentences | Source | Remarks |
|---|---|---|
| ACF ACG AID CBR MEB | `Docs/easyAtoN Type3 and Type1 User Guide (V4.0 2026-06).pdf` ([easyAIS](https://www.easyais.com)) | |
| ALA DOR EVE FIR | `Docs/Autronica BSL-336 Interfacing VDR Systems AutroSafe 116-P-BSL336 (Rev A 2007-01-25).pdf` | Use made by one fire alarm system |
| HBT DDC | [JRC JFE-400](https://www.manualslib.com/manual/2135163/Jrc-Jfe-400.html) | |
| ACN ALC ALF ARC | JRC JFE-400, [Furuno SC-130](https://www.manualslib.com/manual/1404535/Furuno-Sc-130.html), [Furuno GS-100](https://www.manualslib.com/manual/951014/Furuno-Gs-100.html) | Alerts of IEC 61162-1, not in the list of 4.11 |
| POS | Furuno SC-130 and GS-100 | |
| NRM NRX | [SAILOR 6390](https://www.manualslib.com/manual/1281608/Sailor-6390.html), [Samyung SNX-300](https://www.manualslib.com/manual/1031912/Samyung-Snx-300.html) | |
| GFA | [NavCom Sapphire](https://www.manualsdir.com/manuals/781978/navcom-sapphire-revj.html) | The format line of the manual is wrong, its table and example are used |
| ACM ASN DLM | [Jotron TR-2600](https://www.manualslib.com/manual/819496/Jotron-Tr-2600.html) | Manual incomplete: fields of the channel B of ACM not described, 2nd and 3rd fields of ASN contradictory, 3 or 4 reservations in DLM |
| TTD | [go-nmea](https://github.com/adrianmo/go-nmea/blob/master/ttd.go) | Third party, not a manual ; the data of the targets are not decoded |

# AIS messages

The payload of the VDM and VDO sentences is an AIS message of ITU-R M.1371. `NMEA0183_AISaddSentence()` assembles the sentences of a message (`ERR__NOT_READY` while other sentences are waited), `NMEA0183_AISdecode()` decodes the messages 1 to 28 (28: aid to navigation in a single slot, added by ITU-R M.1371-6) in a `NMEA0183_AISmessage` structure: the member of its union depends on `Type`.

```c
static NMEA0183_AISassembler Assembler; // One for each source of sentences, initialized with NMEA0183_AISinit(&Assembler)

void ProcessAIS(const NMEA0183_DecodedData* const pFrame)
{
  if ((pFrame->SentenceID != NMEA0183_VDM) && (pFrame->SentenceID != NMEA0183_VDO)) return;
  const bool OwnVessel = (pFrame->SentenceID == NMEA0183_VDO);
  NMEA0183_AISpayload Payload;
  NMEA0183_AISmessage Message;
  if (NMEA0183_AISaddSentence(&Assembler, (OwnVessel ? &pFrame->VDO : &pFrame->VDM), OwnVessel, &Payload) != ERR_OK) return;
  if (NMEA0183_AISdecode(&Payload, &Message) != ERR_OK) return;
  switch (Message.Type)
  {
    case 1: case 2: case 3:
      // Message.PositionA.Longitude and .Latitude are in 1/10000 minute
      break;
    case 5:
      // Message.Static.ShipName, .CallSign, .Destination...
      break;
    default: break;
  }
}
```

* The values are the integers of the message, the description of each field in `NMEA0183.h` gives its scale. With `NMEA0183_FLOAT_BASED_TOOLS`, `NMEA0183_AISdegrees()`, `NMEA0183_AISdegreesFromTenthMinute()` and `NMEA0183_AISrateOfTurn()` convert them
* `NMEA0183_AIS_ASSEMBLY_COUNT` (3 by default) is the count of messages of several sentences that can be received at the same time
* The data of the binary messages (6, 8, 17, 25, 26) are not interpreted: their position in the payload is given, `NMEA0183_AISgetBits()` reads them
* The bit layouts are the ones of [ITU-R M.1371-6](https://www.itu.int/rec/R-REC-M.1371/en) (02/2026), compared also with M.1371-5 (`Docs/ITU-R M.1371 Recommendation (...).pdf`). The tests use sample sentences of the gpsd project and messages built from the tables of M.1371
* Fields that depend on the version of the station: `LowPower` (class A and B) is a spare bit before M.1371-6 ; `VDEScapabilities` too ; `PositionLatency` of the message 27 meant "not a current GNSS position" before M.1371-5 ; an auxiliary craft before M.1371-5 sends `MothershipMMSI` in the bits of its dimensions

# Versions of the standard

The comment of each sentence structure in `NMEA0183.h` gives the versions in which the sentence is listed and the changes of its format known from the documents.

The older formats are decoded: the fields that are not in the frame are given as 'no value'. The sentence status flag of HSC and FSI (IEC 61162-1 2010) is expected as the last field. The AIR sentence with the extra fields of IEC 61162-1 2010 is refused.

The NMEA 0183 standard is sold by NMEA, which states that other offerings are not authorized. The documents of `Docs/` about its versions (not part of the git repository):

| Document | Publisher | Content used |
|----------|-----------|--------------|
| `NMEA0183 v3.01.pdf` | NMEA | Sentences and formats of 3.01 |
| `NMEA 0183 V4.11 Sentence Talker Identifiers.pdf` | NMEA | List of the sentences of 4.11 (first 4 pages) and talker IDs |
| `100108_nmea_0183_sentences_not_recommended_for_new_designs.pdf` | NMEA | Sentences not recommended |
| `NMEA 0183 V4.30 press release (2024-01).pdf` | [NMEA](https://www.nmea.org/nmea-0183.html) | Version 4.30 |
| `IEC 61162-1 Ed*.pdf` (previews of 2000, 2007, 2010, 2016, 2024) | IEC, free previews of SIS, iTeh and VDE | Changes of each edition, lists of sentences from 2010 |
| `ITU-R M.1371 Recommendation (M.1371-6 2026-02).pdf`, `(M.1371-5 2014-02).pdf` | [ITU](https://www.itu.int/rec/R-REC-M.1371/en), free | AIS messages |
| `u-blox M8 Receiver Description (UBX-13003221).pdf` | u-blox | Fields of NMEA 2.1 to 4.10 |
| `u-blox M10 SPG 5.10 Interface Description (UBX-21035062).pdf` | u-blox | Fields of NMEA 4.10 and 4.11 |
| `NMEA Revealed (gpsd.io 2026-11-28).html` | [gpsd project](https://gpsd.io/NMEA.html) | Dates of the versions, older formats |
| `NMEA0183.pdf` | K. Betke | Older formats |

# Configuration

## C version
To set up one or more decoders in the project, you must:
* Configure the library (`Conf_NMEA0183.h`) which will be the same for all decoders
* Declare a NMEA0183_DecodeInput structure for each decoder you will use
* Initialize, with Init_NMEA0183(), the decoder with the NMEA0183_DecodeInput structure previously defined

## C++ version
To set up one or more decoders in the project, you must:
* Configure the library (`Conf_NMEA0183.h`) which will be the same for all decoders
* Declare a NMEA0183decoder class for each decoder you will use

## C++ GPS automated version
To set up one or more decoders in the project, you must:
* Configure the library (`Conf_NMEA0183.h`) which will be the same for all decoders
* Declare a GPSdecoder class for each decoder you will use

# Library usage

## C version
To set up one or more decoders in the project, you must:
* Add each character received by using NMEA0183_AddReceivedCharacter()
* Check if a frame is ready to decode with NMEA0183_IsFrameReadyToProcess()
* If a frame is ready to process, use the NMEA0183_ProcessFrame() function with a NMEA0183_DecodedData structure to receive the decoded data
* Check the NMEA0183_DecodedData.SentenceID to know which decoded data have been processed (if 'SentenceID' = NMEA0183_GGA then the data are in NMEA0183_DecodedData.GGA)

C example:
```c
NMEA0183_DecodeInput NMEA;
NMEA0183_DecodedData FrameData;

Init_NMEA0183(&NMEA);
while (Serial.CharAvailable()) // Use your own Serial function
{
  NMEA0183_AddReceivedCharacter(&NMEA, Serial.Read()); // Use your own Serial function
  if (NMEA0183_IsFrameReadyToProcess(&NMEA))
  {
    NMEA0183_ProcessFrame(&NMEA, &FrameData);
    // Do what you want with the decoded data in FrameData
  }
}
```

Whole frame string C example:
```cpp
NMEA0183_DecodedData FrameData;

NMEA0183_ProcessLine(NMEA_STRING_TO_PROCESS, &FrameData); // Use you own NMEA0183 string
// Do what you want with the decoded data in FrameData
```

## C++ version
To set up one or more decoders in the project, you must:
* Add each character received by using NMEA0183decoder.AddReceivedCharacter()
* Check if a frame is ready to decode with NMEA0183decoder.IsFrameReadyToProcess()
* If a frame is ready to process, use the NMEA0183decoder.ProcessFrame() function with a NMEA0183_DecodedData structure to receive the decoded data
* Check the NMEA0183_DecodedData.SentenceID to know which decoded data have been processed (if 'SentenceID' = NMEA0183_GGA then the data are in NMEA0183_DecodedData.GGA)

C++ example:
```cpp
NMEA0183decoder NMEA;
NMEA0183_DecodedData FrameData;

while (Serial.CharAvailable()) // Use your own Serial function
{
  NMEA.AddReceivedCharacter(Serial.Read()); // Use your own Serial function
  if (NMEA.IsFrameReadyToProcess())
  {
    NMEA.ProcessFrame(&FrameData);
    // Do what you want with the decoded data in FrameData
  }
}
```

Whole frame string C++ example:
```cpp
NMEA0183decoder NMEA;
NMEA0183_DecodedData FrameData;

NMEA.ProcessLine(NMEA_STRING_TO_PROCESS, &FrameData); // Use you own NMEA0183 string
// Do what you want with the decoded data in FrameData
```

## C++ GPS automated version
To set up one or more decoders in the project, you must:
* Add each character received by using GPSdecoder.ProcessCharacter()
* Check the if a new data have been decoded and get the new data (example if GPSdecoder.IsNewTimeAvailable() then get the data with GPSdecoder.GetTime())
* The "new data" flags are valid only after the character that ends the frame (they are cleared at each character): check them after each ProcessCharacter()
* The time and the date come from the GGA, GLL, GNS, RMC and ZDA sentences, the position from GGA, GLL, GNS and RMC. A value that is not in the frame is NaN (GetLatitudeInDegree()...)
* The year of the date has 4 digits (the 2 digits year of the RMC sentence is converted with `NMEA0183_YearToFullYear()`: 80 to 99 are 1980 to 1999, 00 to 79 are 2000 to 2079)
* A latitude or a longitude in degrees minutes (seconds) of the south or of the west has a negative degree and a positive minute (-61 deg 7.788'). Between -1 and 0 degree the degree is 0, so the sign is on the minute (or on the seconds if the minute is 0)

C++ example:
```cpp
GPSdecoder GPS;

while (Serial.CharAvailable()) // Use your own Serial function
{
  GPS.ProcessCharacter(Serial.Read()); // Use your own Serial function

  if (GPS.IsNewTimeAvailable())
  {
    // Do what you want with GPS.GetTime()
  }
  if (GPS.IsNewDateAvailable())
  {
    // Do what you want with GPS.GetDate()
  }
  if (GPS.IsNewLatitudeAvailable())
  {
    // Do what you want with GPS.GetLatitudeInDegree()
    // or GPS.GetLatitudeInDegreeMinute()
    // or GPS.GetLatitudeInDegreeMinuteSeconds()
  }
  if (GPS.IsNewLongitudeAvailable())
  {
    // Do what you want with GPS.GetLongitudeInDegree()
    // or GPS.GetLongitudeInDegreeMinute()
    // or GPS.GetLongitudeInDegreeMinuteSeconds()
  }
  if (GPS.IsNewAltitudeAvailable())
  {
    // Do what you want with GPS.GetAltitudeInMeter()
  }
  if (GPS.IsNewSpeedAvailable())
  {
    // Do what you want with GPS.GetSpeedInKnots()
  }
  if (GPS.IsNewTrackAvailable())
  {
    // Do what you want with GPS.GetTrackInDegree()
    // Can use GPS.TrackToCardinal() to convert to cardianl
  }
  if (GPS.IsNewHDOPAvailable())
  {
    // Do what you want with GPS.GetHDOP()
  }
}
```