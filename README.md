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
* Decode 55 sentences (list below), with the AIS sentences `!AIVDM` and `!AIVDO` (`NMEA0183_VDMgetBits()` extracts the fields of the AIS message)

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

For a C project, `NMEA0183_USE_INPUT_BUFFER` shall be defined in `Conf_NMEA0183.h` to have the decoder that receives characters (it is always defined in C++).

## Others directories

### Tests\ directory
_The **Tests** folder contains the unit tests of the bench (`test_NMEA0183_*.cpp` and `test_NMEA0183_C.c`, with `UnitTest.h`): `python run_test.py` builds and runs them with the host compiler, `Tests/Drivers/build_tests.py` on all the targets._
_The **Tests\UnitTest** folder contains the original unit tests for Visual Studio 2017 (the same tests are ported in the bench). They are not required._

# Decoded sentences
Each sentence is enabled in `Conf_NMEA0183.h` with `#define NMEA0183_DECODE_xxx`. The talker can be any (`GP`, `GN`, `GL`, `GA`, `GB`, `BD`, `II`, `WI`, `HC`, `SD`...): it is in `NMEA0183_DecodedData.TalkerID`.

| Family | Sentences |
|---|---|
| GNSS receivers | GGA GLL GNS GSA GSV RMC VTG ZDA GBS GRS GST DTM ALM TXT |
| Navigation, waypoints, route | AAM APB BEC BOD BWC BWR BWW HSC RMB WPL XTE XTR ZFO ZTG |
| Heading, rate of turn | HDG HDM HDT THS ROT |
| Depth, speed log | DBK DBS DBT DPT VBW VDR VHW VLW |
| Weather | MDA MTW MWD MWV VPW VWR |
| Engine, rudder | RPM RSA |
| Alarms, transducers, radio | ACK ALR XDR FSI |
| AIS ('!' sentences) | VDM VDO |

The values are integers: the description of each field gives its scale (for example `Altitude` is in 1/100 m). A field that is empty in the frame is `NMEA0183_NO_VALUE` (cast to the type of the field) for the unsigned values, `NMEA0183_NO_VALUE_S32`, `NMEA0183_NO_VALUE_S16` or `NMEA0183_NO_VALUE_S8` for the signed values (so that a value of -1 is not mistaken for 'no value'), and `' '` for a character.
A sentence that is not decoded (not in the list, not enabled, or proprietary like `$PUBX` and `$PSRF`) gives `SentenceID = NMEA0183_UNKNOWN` and `ERR__UNKNOWN_ELEMENT`, the frame is in `NMEA0183_DecodedData.Frame` to be decoded by the application.

Sentences of NMEA 0183 v3.01 that are not decoded yet: ABK/ACA/ACS/AIR/LR1/LR2/LR3/LRF/LRI (AIS channel management and long range), CUR (water current layer), DCN (Decca), DSC/DSE/DSI/DSR (digital selective calling), GLC/LCD/RMA (Loran-C), GMP (map projection), HMR/HMS (heading monitor), HTC/HTD (heading/track control), MLA (GLONASS almanac), MSK/MSS (beacon receiver), OSD/RSD/TLL/TTM (radar and targets), RTE (routes), SFI (scanning frequencies), SSD/VSD (AIS static and voyage data), STN (multiple data ID), TLB (target labels), TUT (multi-language text), WCV/WNC (waypoint closure and distance), ZDL (time and distance to a variable point), and the sentences not recommended for new designs (APA, VWT...: `Docs/100108_nmea_0183_sentences_not_recommended_for_new_designs.pdf`).
The AIS messages are not decoded: the payload of the VDM and VDO sentences is given (the messages in several sentences are not assembled).

AIS example:
```c
NMEA0183_DecodedData FrameData;
NMEA0183_ProcessLine("!AIVDM,1,1,,A,13u?etPv2;0n:dDPwUM1U1Cb069D,0*24", &FrameData);
uint32_t Type = NMEA0183_VDMgetBits(&FrameData.VDM, 0, 6);  // 1 = position report
uint32_t MMSI = NMEA0183_VDMgetBits(&FrameData.VDM, 8, 30); // 265547250
```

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