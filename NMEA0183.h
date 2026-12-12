/*!*****************************************************************************
 * @file    NMEA0183.h
 * @author  Fabien 'Emandhal' MAILLY
 * @version 1.2.0
 * @date    15/11/2026
 * @brief   NMEA decoder library
 * @details Supports common GPS frames
 ******************************************************************************/
/* @page License
 *
 * Copyright (c) 2020-2022 Fabien MAILLY
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS,
 * IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO
 * EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES
 * OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
 * ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 *****************************************************************************/

/* Revision history:
 * 1.2.0    Add the sentences ACK, ALR, BWC, BWR, DTM, GBS, GNS, GRS, GST, HSC, MDA, MWD, RMB, ROT, RPM, RSA, THS, VBW, VDM, VDO, VDR, VLW, VPW, VWR, WPL, XDR, XTE, XTR, ZFO and ZTG
 *          The VDM and VDO sentences (AIS) start with '!': NMEA0183_VDMgetBits() extracts the fields of their payload
 *          A field of a signed value that is empty is NMEA0183_NO_VALUE_S32, NMEA0183_NO_VALUE_S16 or NMEA0183_NO_VALUE_S8 (the value -1 was also the 'no value': an altitude of -0.01 m, a water temperature of -0.01 degree or a time zone of -1 hour could not be told apart)
 *          Degree minute and degree minute seconds: the coordinates between -1 and 0 degree are signed (Degree = 0: the sign is on the Minute, or on the Seconds), the conversions are the reverse of each other for the south and the west. NMEA0183_DegreeMinuteSeconds.Minute is an int8_t
 *          Add NMEA0183_YearToFullYear(): the date of the GPS class has a 4 digits year (the RMC sentence gives 2 digits)
 *          Add the talker IDs of NMEA 4.11 (BD of the BeiDou receivers, II, HC, WI, SD, YX...). GPS class: add the GNS sentence
 * 1.1.0    Coordinates: the conversions give a negative value only for the south and the west (they were all negative), a minute without decimals is decoded
 *          Frames with no fix are decoded: GGA with empty altitude and units, GSV without satellite
 *          Add the signal ID (NMEA 4.10) in the GSV sentence and the system ID (NMEA 4.10) in the GSA sentence
 *          Correct the ID of the DBS sentence ('DBS' and not 'DKS'), VTG FAA mode, RMC navigation status and GGA reference station are always set
 *          Decoder: a frame too long is refused (ERR__BUFFER_FULL), the end of the frame is always set, the checksum shall be two hexadecimal digits, no more read after the end of a short frame
 *          C++ classes: IsFrameReadyToProcess() returns the state, ProcessLine() does not use the frame in progress, GPSdecoder gives the time and the date, TrackToCardinal() works
 *          Conf_NMEA0183.h can be absent (the template is used), NMEA0183_USE_INPUT_BUFFER is in the template for the C use
 * 1.0.2    Correct old RMC frames bad decoding (Thanks to Yaumen)
 * 1.0.1    Correct ZDA decoding in case of -00:30 local time zone (Thanks to Yaumen)
 * 1.0.0    Release version
 *****************************************************************************/
#ifndef NMEA0183_LIB_H_
#define NMEA0183_LIB_H_
//=============================================================================

//-----------------------------------------------------------------------------
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
//-----------------------------------------------------------------------------
#if defined(__has_include)
#  if __has_include("Conf_NMEA0183.h")
#    include "Conf_NMEA0183.h"
#  else
#    include "Conf_NMEA0183_Template.h" // No configuration file in the project: the template is used
#  endif
#else
#  include "Conf_NMEA0183.h"
#endif
#include "ErrorsDef.h"
#ifdef NMEA0183_FLOAT_BASED_TOOLS
#  include <math.h>
#endif
//-----------------------------------------------------------------------------
// Packing of the structures and enums (macros of ErrorsDef.h: they handle MSVC, GCC, Clang, IAR... in C and C++)
#define __NMEA0183_PACKED__             __PACKED__
#define NMEA0183_PACKITEM               PACKITEM
#define NMEA0183_UNPACKITEM             UNPACKITEM
#define NMEA0183_PACKENUM(name,type)    PACKENUM(name,type)
#define NMEA0183_UNPACKENUM(name)       UNPACKENUM(name)
#ifdef __cplusplus
extern "C" {
#endif
//-----------------------------------------------------------------------------

//--- Reserved characters ---
#define NMEA0183_END_CR_DELIMITER               '\r' //! Carriage return - End of sentence delimiter
#define NMEA0183_END_LF_DELIMITER               '\n' //! Line feed - End of sentence delimiter
#define NMEA0183_START_DELIMITER                '$'  //! Start of Parametric sentence delimiter
#define NMEA0183_CHECKSUM_DELIMITER             '*'  //! Checksum field delimiter
#define NMEA0183_FIELD_DELIMITER                ','  //! Field delimiter
#define NMEA0183_START_ENCAPSULATION_DELIMITER  '!'  //! Start of Encapsulation sentence delimiter
#define NMEA0183_RESERVED_BACKSLASH_DELIMITER   '\\' //! Reserved for future use
#define NMEA0183_CHAR_HEX_DELIMITER             '^'  //! Code delimiter for HEX representation of ISO 8859-1 characters
#define NMEA0183_RESERVED_TILDE_DELIMITER       '~'  //! Reserved for future use
#define NMEA0183_RESERVED_DEL_DELIMITER         '\x7F' //! Reserved for future use

//-----------------------------------------------------------------------------

#define NMEA0183_FRAME_BUFFER_SIZE  ( 82+1 ) //! NMEA0183 frame buffer size (According to NMEA 3.01)
#define NMEA0183_NO_VALUE     ( 0xFFFFFFFF ) //! No value or value in error (unsigned values: it is cast to the type of the field, 0xFF, 0xFFFF...)
#define NMEA0183_NO_VALUE_S32 ( -2147483647L - 1 ) //! No value of a signed 32-bit value (int32_t)
#define NMEA0183_NO_VALUE_S16 ( -32767 - 1 )       //! No value of a signed 16-bit value (int16_t)
#define NMEA0183_NO_VALUE_S8  ( -127 - 1 )         //! No value of a signed 8-bit value (int8_t)

//-----------------------------------------------------------------------------

//! Sign extending from a variable 'bitwidth' at 'pos' without branching (will be simplified at compile time with 'pos' and 'bitwidth' fixed)
#define NMEA0183_DATA_EXTRACT_TO_SIGNED(out_type,data,pos,bitwidth)  (out_type)( ((((uint32_t)(data) >> (pos)) & ((1 << (bitwidth)) - 1)) ^ (1 << ((bitwidth) - 1))) - (1 << ((bitwidth) - 1)) )

//-----------------------------------------------------------------------------





//********************************************************************************************************************
// NMEA0183 frames data API
//********************************************************************************************************************

//! Talker ID builder of the frame
#define NMEA0183_TALKER_ID(char1, char2)  ( (uint16_t)(char1) | ((uint16_t)(char2) << 8u) )

//! Talker ID enumerator (NMEA 4.11 talkers: a talker that is not in this list is also decoded, the TalkerID is built with NMEA0183_TALKER_ID())
NMEA0183_PACKENUM(eNMEA0183_TalkerID, uint16_t)
{
  NMEA0183_AB = NMEA0183_TALKER_ID('A', 'B'), //!< Independent AIS Base Station
  NMEA0183_AD = NMEA0183_TALKER_ID('A', 'D'), //!< Dependent AIS Base Station
  NMEA0183_AG = NMEA0183_TALKER_ID('A', 'G'), //!< Heading Track Controller (Autopilot): General
  NMEA0183_AI = NMEA0183_TALKER_ID('A', 'I'), //!< Mobile Class A or B AIS Station
  NMEA0183_AN = NMEA0183_TALKER_ID('A', 'N'), //!< AIS Aids to Navigation Station
  NMEA0183_AP = NMEA0183_TALKER_ID('A', 'P'), //!< Heading Track Controller (Autopilot): Magnetic
  NMEA0183_AR = NMEA0183_TALKER_ID('A', 'R'), //!< AIS Receiving Station
  NMEA0183_AS = NMEA0183_TALKER_ID('A', 'S'), //!< AIS Station (ITU_R M1371, Limited Base Station)
  NMEA0183_AT = NMEA0183_TALKER_ID('A', 'T'), //!< AIS Transmitting Station
  NMEA0183_AX = NMEA0183_TALKER_ID('A', 'X'), //!< AIS Simplex Repeater Station
  NMEA0183_BD = NMEA0183_TALKER_ID('B', 'D'), //!< BeiDou (China), used by the receivers before NMEA 4.10 (the standard is GB)
  NMEA0183_BI = NMEA0183_TALKER_ID('B', 'I'), //!< Bilge Systems
  NMEA0183_BN = NMEA0183_TALKER_ID('B', 'N'), //!< Bridge Navigational Watch Alarm System
  NMEA0183_CA = NMEA0183_TALKER_ID('C', 'A'), //!< Central Alarm Management
  NMEA0183_CD = NMEA0183_TALKER_ID('C', 'D'), //!< Communications: Digital Selective Calling (DSC)
  NMEA0183_CR = NMEA0183_TALKER_ID('C', 'R'), //!< Communications: Data Receiver
  NMEA0183_CS = NMEA0183_TALKER_ID('C', 'S'), //!< Communications: Satellite
  NMEA0183_CT = NMEA0183_TALKER_ID('C', 'T'), //!< Communications: Radio-Telephone (MF/HF)
  NMEA0183_CV = NMEA0183_TALKER_ID('C', 'V'), //!< Communications: Radio-Telephone (VHF)
  NMEA0183_CX = NMEA0183_TALKER_ID('C', 'X'), //!< Communications: Scanning Receiver
  NMEA0183_DF = NMEA0183_TALKER_ID('D', 'F'), //!< Direction Finder
  NMEA0183_DU = NMEA0183_TALKER_ID('D', 'U'), //!< Duplex Repeater Station
  NMEA0183_DP = NMEA0183_TALKER_ID('D', 'P'), //!< Dynamic Position
  NMEA0183_EC = NMEA0183_TALKER_ID('E', 'C'), //!< Electronic Chart System (ECS)
  NMEA0183_EI = NMEA0183_TALKER_ID('E', 'I'), //!< Electronic Chart Display & Information System (ECDIS)
  NMEA0183_EP = NMEA0183_TALKER_ID('E', 'P'), //!< Emergency Position Indicating Beacon (EPIRB)
  NMEA0183_ER = NMEA0183_TALKER_ID('E', 'R'), //!< Engine Room Monitoring Systems
  NMEA0183_FD = NMEA0183_TALKER_ID('F', 'D'), //!< Fire Door Controller/Monitoring Point
  NMEA0183_FE = NMEA0183_TALKER_ID('F', 'E'), //!< Fire Extinguisher System
  NMEA0183_FR = NMEA0183_TALKER_ID('F', 'R'), //!< Fire Detection Point
  NMEA0183_FS = NMEA0183_TALKER_ID('F', 'S'), //!< Fire Sprinkler System
  NMEA0183_GA = NMEA0183_TALKER_ID('G', 'A'), //!< Galileo Positioning System
  NMEA0183_GB = NMEA0183_TALKER_ID('G', 'B'), //!< BeiDou (China)
  NMEA0183_GI = NMEA0183_TALKER_ID('G', 'I'), //!< NavIC, IRNSS (India)
  NMEA0183_GL = NMEA0183_TALKER_ID('G', 'L'), //!< GLONASS, according to IEIC 61162-1
  NMEA0183_GN = NMEA0183_TALKER_ID('G', 'N'), //!< Combination of multiple satellite systems (NMEA 1083)
  NMEA0183_GP = NMEA0183_TALKER_ID('G', 'P'), //!< Global Positioning System receiver
  NMEA0183_GQ = NMEA0183_TALKER_ID('G', 'Q'), //!< QZSS regional GPS augmentation system (Japan)
  NMEA0183_HC = NMEA0183_TALKER_ID('H', 'C'), //!< Heading Sensors: Compass, Magnetic
  NMEA0183_HE = NMEA0183_TALKER_ID('H', 'E'), //!< Heading Sensors: Gyro, North Seeking
  NMEA0183_HF = NMEA0183_TALKER_ID('H', 'F'), //!< Heading Sensors: Fluxgate
  NMEA0183_HN = NMEA0183_TALKER_ID('H', 'N'), //!< Heading Sensors: Gyro, Non-North Seeking
  NMEA0183_HD = NMEA0183_TALKER_ID('H', 'D'), //!< Hull Door Controller/Monitoring Panel
  NMEA0183_HS = NMEA0183_TALKER_ID('H', 'S'), //!< Hull Stress Monitoring
  NMEA0183_II = NMEA0183_TALKER_ID('I', 'I'), //!< Integrated Instrumentation
  NMEA0183_IN = NMEA0183_TALKER_ID('I', 'N'), //!< Integrated Navigation
  NMEA0183_LC = NMEA0183_TALKER_ID('L', 'C'), //!< Loran C
  NMEA0183_MX = NMEA0183_TALKER_ID('M', 'X'), //!< Multiplexer
  NMEA0183_NL = NMEA0183_TALKER_ID('N', 'L'), //!< Navigation Light Controller
  NMEA0183_RA = NMEA0183_TALKER_ID('R', 'A'), //!< Radar and/or Radar Plotting
  NMEA0183_SA = NMEA0183_TALKER_ID('S', 'A'), //!< Physical Shore AIS Station
  NMEA0183_SC = NMEA0183_TALKER_ID('S', 'C'), //!< Steering Control System/Device
  NMEA0183_SD = NMEA0183_TALKER_ID('S', 'D'), //!< Sounder, depth
  NMEA0183_SG = NMEA0183_TALKER_ID('S', 'G'), //!< Steering Gear/Steering Engine
  NMEA0183_SN = NMEA0183_TALKER_ID('S', 'N'), //!< Electronic Positioning System, other/general
  NMEA0183_SS = NMEA0183_TALKER_ID('S', 'S'), //!< Sounder, scanning
  NMEA0183_TC = NMEA0183_TALKER_ID('T', 'C'), //!< Track Control System
  NMEA0183_TI = NMEA0183_TALKER_ID('T', 'I'), //!< Turn Rate Indicator
  NMEA0183_UP = NMEA0183_TALKER_ID('U', 'P'), //!< Microprocessor Controller
  NMEA0183_VD = NMEA0183_TALKER_ID('V', 'D'), //!< Velocity Sensors: Doppler, other/general
  NMEA0183_VM = NMEA0183_TALKER_ID('V', 'M'), //!< Velocity Sensors: Speed Log, Water, Magnetic
  NMEA0183_VW = NMEA0183_TALKER_ID('V', 'W'), //!< Velocity Sensors: Speed Log, Water, Mechanical
  NMEA0183_VR = NMEA0183_TALKER_ID('V', 'R'), //!< Voyage Data Recorder
  NMEA0183_WD = NMEA0183_TALKER_ID('W', 'D'), //!< Watertight Door Controller/Monitoring Panel
  NMEA0183_WI = NMEA0183_TALKER_ID('W', 'I'), //!< Weather Instruments
  NMEA0183_WL = NMEA0183_TALKER_ID('W', 'L'), //!< Water Level Detection Systems
  NMEA0183_YX = NMEA0183_TALKER_ID('Y', 'X'), //!< Transducer
  NMEA0183_ZA = NMEA0183_TALKER_ID('Z', 'A'), //!< Timekeepers: Atomic Clock
  NMEA0183_ZC = NMEA0183_TALKER_ID('Z', 'C'), //!< Timekeepers: Chronometer
  NMEA0183_ZQ = NMEA0183_TALKER_ID('Z', 'Q'), //!< Timekeepers: Quartz
  NMEA0183_ZV = NMEA0183_TALKER_ID('Z', 'V'), //!< Timekeepers: Radio Update
} NMEA0183_UNPACKENUM(eNMEA0183_TalkerID);

//-----------------------------------------------------------------------------

//! Sentence ID builder of the frame
#define NMEA0183_SENTENCE_ID(char1, char2, char3)  ( (uint32_t)(char1) | ((uint32_t)(char2) << 8u) | ((uint32_t)(char3) << 16u) )

//! Sentence ID enumerator
NMEA0183_PACKENUM(eNMEA0183_SentencesID, uint32_t)
{
#ifdef NMEA0183_DECODE_AAM
  NMEA0183_AAM = NMEA0183_SENTENCE_ID('A', 'A', 'M'), //!< Waypoint Arrival Alarm
#endif
#ifdef NMEA0183_DECODE_ACK
  NMEA0183_ACK = NMEA0183_SENTENCE_ID('A', 'C', 'K'), //!< Alarm Acknowledgment
#endif
#ifdef NMEA0183_DECODE_ALM
  NMEA0183_ALM = NMEA0183_SENTENCE_ID('A', 'L', 'M'), //!< GPS Almanac Data
#endif
#ifdef NMEA0183_DECODE_ALR
  NMEA0183_ALR = NMEA0183_SENTENCE_ID('A', 'L', 'R'), //!< Set Alarm State
#endif
#ifdef NMEA0183_DECODE_APB
  NMEA0183_APB = NMEA0183_SENTENCE_ID('A', 'P', 'B'), //!< Heading/Track Controller (Autopilot) Sentence "B"
#endif
#ifdef NMEA0183_DECODE_BEC
  NMEA0183_BEC = NMEA0183_SENTENCE_ID('B', 'E', 'C'), //!< Bearing and distance to waypoint - dead reckoning
#endif
#ifdef NMEA0183_DECODE_BOD
  NMEA0183_BOD = NMEA0183_SENTENCE_ID('B', 'O', 'D'), //!< Bearing - Origin to Destination
#endif
#ifdef NMEA0183_DECODE_BWC
  NMEA0183_BWC = NMEA0183_SENTENCE_ID('B', 'W', 'C'), //!< Bearing and Distance to Waypoint - Great Circle
#endif
#ifdef NMEA0183_DECODE_BWR
  NMEA0183_BWR = NMEA0183_SENTENCE_ID('B', 'W', 'R'), //!< Bearing and Distance to Waypoint - Rhumb Line
#endif
#ifdef NMEA0183_DECODE_BWW
  NMEA0183_BWW = NMEA0183_SENTENCE_ID('B', 'W', 'W'), //!< Bearing - Waypoint to Waypoint
#endif
#ifdef NMEA0183_DECODE_DBK
  NMEA0183_DBK = NMEA0183_SENTENCE_ID('D', 'B', 'K'), //!< Depth Below Keel
#endif
#ifdef NMEA0183_DECODE_DBS
  NMEA0183_DBS = NMEA0183_SENTENCE_ID('D', 'B', 'S'), //!< Depth Below Surface
#endif
#ifdef NMEA0183_DECODE_DBT
  NMEA0183_DBT = NMEA0183_SENTENCE_ID('D', 'B', 'T'), //!< Depth Below Transducer
#endif
#ifdef NMEA0183_DECODE_DPT
  NMEA0183_DPT = NMEA0183_SENTENCE_ID('D', 'P', 'T'), //!< Depth
#endif
#ifdef NMEA0183_DECODE_DTM
  NMEA0183_DTM = NMEA0183_SENTENCE_ID('D', 'T', 'M'), //!< Datum Reference
#endif
#ifdef NMEA0183_DECODE_FSI
  NMEA0183_FSI = NMEA0183_SENTENCE_ID('F', 'S', 'I'), //!< Frequency Set Information
#endif
#ifdef NMEA0183_DECODE_GBS
  NMEA0183_GBS = NMEA0183_SENTENCE_ID('G', 'B', 'S'), //!< GNSS Satellite Fault Detection
#endif
#ifdef NMEA0183_DECODE_GGA
  NMEA0183_GGA = NMEA0183_SENTENCE_ID('G', 'G', 'A'), //!< Global positioning system fixed data
#endif
#ifdef NMEA0183_DECODE_GLL
  NMEA0183_GLL = NMEA0183_SENTENCE_ID('G', 'L', 'L'), //!< Geographic Position - Latitude/Longitude
#endif
#ifdef NMEA0183_DECODE_GNS
  NMEA0183_GNS = NMEA0183_SENTENCE_ID('G', 'N', 'S'), //!< GNSS Fix Data
#endif
#ifdef NMEA0183_DECODE_GRS
  NMEA0183_GRS = NMEA0183_SENTENCE_ID('G', 'R', 'S'), //!< GNSS Range Residuals
#endif
#ifdef NMEA0183_DECODE_GSA
  NMEA0183_GSA = NMEA0183_SENTENCE_ID('G', 'S', 'A'), //!< GNSS DOP and Active Satellites
#endif
#ifdef NMEA0183_DECODE_GST
  NMEA0183_GST = NMEA0183_SENTENCE_ID('G', 'S', 'T'), //!< GNSS Pseudorange Error Statistics
#endif
#ifdef NMEA0183_DECODE_GSV
  NMEA0183_GSV = NMEA0183_SENTENCE_ID('G', 'S', 'V'), //!< GNSS Satellites in View
#endif
#ifdef NMEA0183_DECODE_HDG
  NMEA0183_HDG = NMEA0183_SENTENCE_ID('H', 'D', 'G'), //!< Heading - Deviation and Variation
#endif
#ifdef NMEA0183_DECODE_HDM
  NMEA0183_HDM = NMEA0183_SENTENCE_ID('H', 'D', 'M'), //!< Heading - Magnetic
#endif
#ifdef NMEA0183_DECODE_HDT
  NMEA0183_HDT = NMEA0183_SENTENCE_ID('H', 'D', 'T'), //!< Heading - True
#endif
#ifdef NMEA0183_DECODE_HSC
  NMEA0183_HSC = NMEA0183_SENTENCE_ID('H', 'S', 'C'), //!< Heading Steering Command
#endif
#ifdef NMEA0183_DECODE_MDA
  NMEA0183_MDA = NMEA0183_SENTENCE_ID('M', 'D', 'A'), //!< Meteorological Composite
#endif
#ifdef NMEA0183_DECODE_MTW
  NMEA0183_MTW = NMEA0183_SENTENCE_ID('M', 'T', 'W'), //!< Water Temperature
#endif
#ifdef NMEA0183_DECODE_MWD
  NMEA0183_MWD = NMEA0183_SENTENCE_ID('M', 'W', 'D'), //!< Wind Direction & Speed
#endif
#ifdef NMEA0183_DECODE_MWV
  NMEA0183_MWV = NMEA0183_SENTENCE_ID('M', 'W', 'V'), //!< Wind Speed and Angle
#endif
#ifdef NMEA0183_DECODE_RMB
  NMEA0183_RMB = NMEA0183_SENTENCE_ID('R', 'M', 'B'), //!< Recommended Minimum Navigation Information
#endif
#ifdef NMEA0183_DECODE_RMC
  NMEA0183_RMC = NMEA0183_SENTENCE_ID('R', 'M', 'C'), //!< Recommended Minimum sentence C
#endif
#ifdef NMEA0183_DECODE_ROT
  NMEA0183_ROT = NMEA0183_SENTENCE_ID('R', 'O', 'T'), //!< Rate Of Turn
#endif
#ifdef NMEA0183_DECODE_RPM
  NMEA0183_RPM = NMEA0183_SENTENCE_ID('R', 'P', 'M'), //!< Revolutions
#endif
#ifdef NMEA0183_DECODE_RSA
  NMEA0183_RSA = NMEA0183_SENTENCE_ID('R', 'S', 'A'), //!< Rudder Sensor Angle
#endif
#ifdef NMEA0183_DECODE_THS
  NMEA0183_THS = NMEA0183_SENTENCE_ID('T', 'H', 'S'), //!< True Heading and Status
#endif
#ifdef NMEA0183_DECODE_TXT
  NMEA0183_TXT = NMEA0183_SENTENCE_ID('T', 'X', 'T'), //!< Text Transmission
#endif
#ifdef NMEA0183_DECODE_VBW
  NMEA0183_VBW = NMEA0183_SENTENCE_ID('V', 'B', 'W'), //!< Dual Ground/Water Speed
#endif
#ifdef NMEA0183_DECODE_VDM
  NMEA0183_VDM = NMEA0183_SENTENCE_ID('V', 'D', 'M'), //!< AIS VHF Data-Link Message (received from other vessels)
#endif
#ifdef NMEA0183_DECODE_VDO
  NMEA0183_VDO = NMEA0183_SENTENCE_ID('V', 'D', 'O'), //!< AIS VHF Data-Link Own-Vessel Report
#endif
#ifdef NMEA0183_DECODE_VDR
  NMEA0183_VDR = NMEA0183_SENTENCE_ID('V', 'D', 'R'), //!< Set and Drift
#endif
#ifdef NMEA0183_DECODE_VHW
  NMEA0183_VHW = NMEA0183_SENTENCE_ID('V', 'H', 'W'), //!< Water Speed and Heading
#endif
#ifdef NMEA0183_DECODE_VLW
  NMEA0183_VLW = NMEA0183_SENTENCE_ID('V', 'L', 'W'), //!< Distance Traveled through Water
#endif
#ifdef NMEA0183_DECODE_VPW
  NMEA0183_VPW = NMEA0183_SENTENCE_ID('V', 'P', 'W'), //!< Speed - Measured Parallel to Wind
#endif
#ifdef NMEA0183_DECODE_VTG
  NMEA0183_VTG = NMEA0183_SENTENCE_ID('V', 'T', 'G'), //!< Course Over Ground and Ground Speed
#endif
#ifdef NMEA0183_DECODE_VWR
  NMEA0183_VWR = NMEA0183_SENTENCE_ID('V', 'W', 'R'), //!< Relative Wind Speed and Angle
#endif
#ifdef NMEA0183_DECODE_WPL
  NMEA0183_WPL = NMEA0183_SENTENCE_ID('W', 'P', 'L'), //!< Waypoint Location
#endif
#ifdef NMEA0183_DECODE_XDR
  NMEA0183_XDR = NMEA0183_SENTENCE_ID('X', 'D', 'R'), //!< Transducer Measurements
#endif
#ifdef NMEA0183_DECODE_XTE
  NMEA0183_XTE = NMEA0183_SENTENCE_ID('X', 'T', 'E'), //!< Cross-Track Error, Measured
#endif
#ifdef NMEA0183_DECODE_XTR
  NMEA0183_XTR = NMEA0183_SENTENCE_ID('X', 'T', 'R'), //!< Cross-Track Error, Dead Reckoning
#endif
#ifdef NMEA0183_DECODE_ZDA
  NMEA0183_ZDA = NMEA0183_SENTENCE_ID('Z', 'D', 'A'), //!< Time & Date
#endif
#ifdef NMEA0183_DECODE_ZFO
  NMEA0183_ZFO = NMEA0183_SENTENCE_ID('Z', 'F', 'O'), //!< UTC & Time from Origin Waypoint
#endif
#ifdef NMEA0183_DECODE_ZTG
  NMEA0183_ZTG = NMEA0183_SENTENCE_ID('Z', 'T', 'G'), //!< UTC & Time to Destination Waypoint
#endif
  NMEA0183_UNKNOWN = 0xFFFFFFFF,                      //!< Unknown delimiter (>3 characters)
} NMEA0183_UNPACKENUM(eNMEA0183_SentencesID);

//*****************************************************************************

//! Time structure
NMEA0183_PACKITEM
typedef struct __NMEA0183_PACKED__ NMEA0183_Time
{
  uint8_t Hour;    //!< Hour extracted (0 to 23)
  uint8_t Minute;  //!< Minute extracted (0 to 59)
  uint8_t Second;  //!< Second extracted (0 to 59, 60 in case of leap second)
  uint16_t MilliS; //!< Millisecond extracted (0 to 999)
} NMEA0183_Time;
NMEA0183_UNPACKITEM;

//-----------------------------------------------------------------------------

//! Date structure
NMEA0183_PACKITEM
typedef struct __NMEA0183_PACKED__ NMEA0183_Date
{
  uint8_t Day;   //!< Day extracted (1 to 31 max)
  uint8_t Month; //!< Month extracted (1 to 12)
  uint16_t Year; //!< Second extracted (00 to 99 or 0000 to 9999)
} NMEA0183_Date;
NMEA0183_UNPACKITEM;

//-----------------------------------------------------------------------------

//! Latitude/Longitude coordinate structure
NMEA0183_PACKITEM
typedef struct __NMEA0183_PACKED__ NMEA0183_Coordinate
{
  char Direction;  //!< In case of latitude: 'N' or 'S'. In case of longitude: 'E' or 'W'
  uint8_t Degree;  //!< Degree extracted (Latitude: 0 to 90, Longitude: 0 to 180)
  uint32_t Minute; //!< Minute extracted (divide by 10^7 to get the real minute)
} NMEA0183_Coordinate;
NMEA0183_UNPACKITEM;

//-----------------------------------------------------------------------------

//! Magnetic sensor structure
NMEA0183_PACKITEM
typedef struct __NMEA0183_PACKED__ NMEA0183_Magnetic
{
    uint16_t Value; //!< Value of the sensor extracted (divide by 10^2 to get the real value)
    char Direction; //!< Direction: 'E' = East ; 'W' = West
} NMEA0183_Magnetic;
NMEA0183_UNPACKITEM;

//-----------------------------------------------------------------------------

//! Satellite View structure
typedef struct NMEA0183_SatelliteView
{
  uint8_t SatelliteID; //!< Satellite ID number (0xFF if no satellite)
  uint8_t Elevation;   //!< Elevation, degrees, 90 maximum
  uint16_t Azimuth;    //!< Azimuth, degrees True (000 to 359)
  uint8_t SNR;         //!< SNR (C/No) 00-99 dB-Hz, 0xFF when not tracking
} NMEA0183_SatelliteView;

//*****************************************************************************

#define NMEA0183_AAM_WAYPOINT_ID_MAX_SIZE  ( 25 ) //!< ASCII characters + 0 terminal

/*! @brief AAM (Waypoint Arrival Alarm) sentence fields extraction structure
 * Format: $--AAM,<Entered:A/V>,<Waypoint:A/V>,<Circle:r.rr[r][r]>,N,<WaypointID>*<CheckSum>
 * Status of arrival (entering the arrival circle, or pass the perpendicular of the course line) at waypoint
 */
typedef struct NMEA0183_AAMdata
{
  char ArrivalStatus;    //!< Status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  char PassedWaypoint;   //!< Status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  uint32_t CircleRadius; //!< Arrival circle radius in nautical miles (divide by 10^4 to get the circle radius in nautical miles)
  char WaypointID[NMEA0183_AAM_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
} NMEA0183_AAMdata;

//-----------------------------------------------------------------------------

/*! @brief ALM (GPS Almanac Data) sentence fields extraction structure
 * Format: $--ALM,<Total:t>,<Curr:c>,<SatPRN:ss>,<WeekNum:[w][w][w]w>,<SV:vv>,<e:eeee>,<toa:yy>,<Sigma_i:iiii>,<OMEGADOT:dddd>,<rootA:rrrrrr>,<OMEGA:oooooo>,<OMEGA0:aaaaaa>,<Mo:mmmmmm>,<af0:aaa>,<af1:bbb>*<CheckSum>
 * Contains GPS week number, satellite health and the complete almanac data for one satellite.
 * Multiple sentences may be transmitted, one for each satellite in the GPS constellation, up to a maximum of 32 sentences.
 */
typedef struct NMEA0183_ALMdata
{
  uint8_t TotalSentence;      //!< Total number of sentences extracted
  uint8_t SentenceNumber;     //!< Sentence number extracted
  uint8_t SatellitePRNnumber; //!< Satellite PRN number (01 to 32) extracted
  uint16_t GPSweekNumber;     //!< GPS week number (0 to 9999) extracted
  uint8_t SV_NAVhealth;       //!< NAV+SV health, bits 17-24 of each almanac page extracted
  uint16_t e;                 //!< e, eccentricity (Scale factor LSB: 2^-21) extracted
  uint8_t toa;                //!< toa, almanac reference time in seconds (Scale factor LSB: 2^12) extracted
  int16_t Sigma_i;            //!< Sigma i (Relative to i0 = 0.3 semi-circles), inclination angle in semi-circles (Scale factor LSB: 2^-19) extracted
  int16_t OMEGADOT;           //!< OMEGADOT, rate of right ascension in semi-circles/sec (Scale factor LSB: 2^-38) extracted
  uint32_t Root_A;            //!< A^(1/2), root of semi-major axis in meters^(1/2) (Scale factor LSB: 2^-11) extracted
  int32_t OMEGA;              //!< OMEGA, longitude of ascension node in semi-circles (Scale factor LSB: 2^-23) extracted
  int32_t OMEGA_0;            //!< OMEGA 0, argument of perigee in semi-circles (Scale factor LSB: 2^-23) extracted
  int32_t Mo;                 //!< Mo, mean anomaly in semi-circles (Scale factor LSB: 2^-23) extracted
  int16_t af0;                //!< af0, clock parameter in seconds (Scale factor LSB: 2^-20) extracted
  int16_t af1;                //!< af1, clock parameter in sec/sec (Scale factor LSB: 2^-38) extracted
} NMEA0183_ALMdata;

//! Codes for health of SV signal components enum
typedef enum
{
  NMEA0183_ALL_SIGNALS_OK        = 0b00000, //!< All signals OK
  NMEA0183_ALL_SIGNALS_WEAK      = 0b00001, //!< All Signals weak (3 to 6 dB below specified power level due to reduced power output, excess phase noise, SV attitude, etc.)
  NMEA0183_ALL_SIGNALS_DEAD      = 0b00010, //!< All signals dead
  NMEA0183_ALL_SIGNALS_NO_MOD    = 0b00011, //!< All signals have no data modulation
  NMEA0183_L1_P_SIGNALS_WEAK     = 0b00100, //!< L1 P signals weak
  NMEA0183_L1_P_SIGNALS_DEAD     = 0b00101, //!< L1 P signals dead
  NMEA0183_L1_P_SIGNALS_NO_MOD   = 0b00110, //!< L1 P signals have no data modulation
  NMEA0183_L2_P_SIGNALS_WEAK     = 0b00111, //!< L2 P signals weak
  NMEA0183_L2_P_SIGNALS_DEAD     = 0b01000, //!< L2 P signals dead
  NMEA0183_L2_P_SIGNALS_NO_MOD   = 0b01001, //!< L2 P signals have no data modulation
  NMEA0183_L1_C_SIGNALS_WEAK     = 0b01010, //!< L1 C signals weak
  NMEA0183_L1_C_SIGNALS_DEAD     = 0b01011, //!< L1 C signals dead
  NMEA0183_L1_C_SIGNALS_NO_MOD   = 0b01100, //!< L1 C signals have no data modulation
  NMEA0183_L2_C_SIGNALS_WEAK     = 0b01101, //!< L2 C signals weak
  NMEA0183_L2_C_SIGNALS_DEAD     = 0b01110, //!< L2 C signals dead
  NMEA0183_L2_C_SIGNALS_NO_MOD   = 0b01111, //!< L2 C signals have no data modulation
  NMEA0183_L1L2_P_SIGNALS_WEAK   = 0b10000, //!< L1 & L2 P signals weak
  NMEA0183_L1L2_P_SIGNALS_DEAD   = 0b10001, //!< L1 & L2 P signals dead
  NMEA0183_L1L2_P_SIGNALS_NO_MOD = 0b10010, //!< L1 & L2 P signals have no data modulation
  NMEA0183_L1L2_C_SIGNALS_WEAK   = 0b10011, //!< L1 & L2 C signals weak
  NMEA0183_L1L2_C_SIGNALS_DEAD   = 0b10100, //!< L1 & L2 C signals dead
  NMEA0183_L1L2_C_SIGNALS_NO_MOD = 0b10101, //!< L1 & L2 C signals have no data modulation
  NMEA0183_L1_SIGNALS_WEAK       = 0b10110, //!< L1 signals weak (3 to 6 dB below specified power level due to reduced power output, excess phase noise, SV attitude, etc.)
  NMEA0183_L1_SIGNALS_DEAD       = 0b10111, //!< L1 signals dead
  NMEA0183_L1_SIGNALS_NO_MOD     = 0b11000, //!< L1 signals have no data modulation
  NMEA0183_L2_SIGNALS_WEAK       = 0b11001, //!< L2 signals weak (3 to 6 dB below specified power level due to reduced power output, excess phase noise, SV attitude, etc.)
  NMEA0183_L2_SIGNALS_DEAD       = 0b11010, //!< L2 signals dead
  NMEA0183_L2_SIGNALS_NO_MOD     = 0b11011, //!< L2 signals have no data modulation
  NMEA0183_SV_OUT                = 0b11100, //!< SV is temporarily out (Do not use this SV during current pass)
  NMEA0183_SV_SOON_OUT           = 0b11101, //!< SV will be temporarily out (use with caution)
  NMEA0183_SPARE                 = 0b11110, //!< Spare
  NMEA0183_MULTIPLE_ANOMALIES    = 0b11111, //!< More than one combination would be required to describe anomalies (except NMEA0183_SV_OUT and NMEA0183_SV_SOON_OUT)
} eNMEA0183_SVhealth;

#define NMEA0183_ALM_SV_HEALTH_Pos         0
#define NMEA0183_ALM_SV_HEALTH_Mask        (0x1Fu << NMEA0183_ALM_SV_HEALTH_Pos)
#define NMEA0183_ALM_SV_HEALTH_GET(value)  (eNMEA0183_SVhealth)(((uint8_t)(value) & NMEA0183_ALM_SV_HEALTH_Mask) >> NMEA0183_ALM_SV_HEALTH_Pos) //!< Get SV health

//! Codes for NAV data health indications enum
typedef enum
{
  NMEA0183_ALL_DATA_OK            = 0b000, //!< All data OK
  NMEA0183_PARITY_FAILURE         = 0b100, //!< Parity failure - some or all parity bad
  NMEA0183_TLM_HOW_FORMAT_PROBLEM = 0b010, //!< TLM/HOW format problem - any departure from standard format (e.g., preamble misplaced and/or incorrect, etc.), except for incorrect Z-count, as reported in HOW
  NMEA0183_ZCOUNT_IN_HOW_BAD      = 0b110, //!< Z-count in HOW bad - any problem with Z-count value not reflecting actual code phase
  NMEA0183_SUBFRAMES_1_2_3        = 0b001, //!< Subframes 1, 2, 3 - one or more elements in words three through ten of one or more subframes are bad
  NMEA0183_SUBFRAMES_4_5          = 0b101, //!< Subframes 4, 5 - one or more elements in words three through ten of one or more subframes are bad
  NMEA0183_ALL_UPLOADED_DATA_BAD  = 0b011, //!< All uploaded data bad - one or more elements in words three through ten of any one (or more) subframes are bad
  NMEA0183_ALL_DATA_BAD           = 0b111, //!< All data bad - TLM word and/or HOW and one or more elements in any one (or more) subframes are bad
} eNMEA0183_NAVhealth;

#define NMEA0183_ALM_NAV_HEALTH_Pos         5
#define NMEA0183_ALM_NAV_HEALTH_Mask        (0x7u << NMEA0183_ALM_NAV_HEALTH_Pos)
#define NMEA0183_ALM_NAV_HEALTH_GET(value)  (eNMEA0183_NAVhealth)(((uint8_t)(value) & NMEA0183_ALM_NAV_HEALTH_Mask) >> NMEA0183_ALM_NAV_HEALTH_Pos) //!< Get NAV health

//-----------------------------------------------------------------------------

#define NMEA0183_APB_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief APB (Heading/Track Controller (Autopilot) Sentence "B") sentence fields extraction structure
 * Format: $--APB,<Status:A/V>,<Status:A/V>,<Magnitude:m.m[m][m][m]>,<L/R>,<N/K>,<A/V>,<A/V>,<BOtoD:b[.b][b]>,<M/T>,<WaypointID>,<BCPtoD:c[.c][c]>,<M/T>,<H2StoD:h[.h][h]>,<M/T>,<FAA:A/D/E/M/S/N>*<CheckSum>
 * Commonly used by autopilots, this sentence contains navigation receiver warning flag status, cross-trackerror, waypoint arrival status, initial bearing from origin waypoint to the destination,
 * continuous bearing from present position to destination and recommended heading-to-steer to destination waypoint for the active navigation leg of the journey.
 */
typedef struct NMEA0183_APBdata
{
  char Status1;                  //!< Status of the frame: 'A' = Data valid ; 'V' = Loran-C Blink or SNR warning ; 'V' = General warning flag for other navigation systems when a reliable fix is not available
  char Status2;                  //!< Status of the frame: 'A' = Data valid or not used ; 'V' = Loran-C Cycle Lock warning flag
  int32_t MagnitudeXTE;          //!< Magnitude of XTE (cross-track-error), see XTEunit for the unit (divide by 10^4 to get the real error magnitude)
  char DirectionSteer;           //!< Direction to steer: 'L' = Left ; 'R' = Right
  char XTEunit;                  //!< XTE units: 'N' = nautical miles ; 'K' = kilometers
  char ArrivalStatus;            //!< Status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  char PassedWaypoint;           //!< Status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  uint16_t BearingOriginToDest;  //!< Bearing origin to destination, see BearingOtoDunit for the unit (divide by 10^2 to get the real bearing origin to destination)
  char BearingOtoDunit;          //!< Bearing origin to destination unit: 'M' = magnetic ; 'T' = true
  char WaypointID[NMEA0183_APB_WAYPOINT_ID_MAX_SIZE]; //!< Destination waypoint ID
  uint16_t BearingCurPosToDest;  //!< Bearing present position to destination, see BearingCPtoDunit for the unit (divide by 10^2 to get the real Bearing, present position to destination)
  char BearingCPtoDunit;         //!< Bearing present position to destination unit: 'M' = magnetic ; 'T' = true
  uint16_t HeadingToSteerToDest; //!< Heading-to-steer to destination waypoint, see H2StoDunit for the unit (divide by 10^2 to get the real heading-to-steer to destination waypoint)
  char H2StoDunit;               //!< Heading-to-steer to destination waypoint unit: 'M' = magnetic ; 'T' = true
  char FAAmode;                  //!< FAA mode indicator (NMEA 3.0 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_APBdata;

//-----------------------------------------------------------------------------

#define NMEA0183_BEC_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief BEC (Bearing and distance to waypoint - dead reckoning) sentence fields extraction structure
 * Format: $--BEC,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>*<CheckSum>
 * Time (UTC) and distance & bearing to, and location of, a specified waypoint from the dead-reckoned present position
 */
typedef struct NMEA0183_BECdata
{
  NMEA0183_Time Time;               //!< Time extracted
  NMEA0183_Coordinate WaypointLat;  //!< Latitude extracted
  NMEA0183_Coordinate WaypointLong; //!< Longitude extracted
  uint16_t BearingTrue;             //!< Bearing, degrees True (divide by 10^2 to get the real bearing True)
  uint16_t BearingMagnetic;         //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing Magnetic)
  uint32_t Distance;                //!< Distance, nautical miles (divide by 10^4 to get the real distance)
  char WaypointID[NMEA0183_BEC_WAYPOINT_ID_MAX_SIZE]; //!< Destination waypoint ID
} NMEA0183_BECdata;

//-----------------------------------------------------------------------------

#define NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief BOD (Bearing - Origin to Destination) sentence fields extraction structure
 * Format: $--BOD,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<DestWaypointID>,<OriginWaypointID>*<CheckSum>
 * Bearing angle of the line, calculated at the origin waypoint, extending to the destination waypoint from theorigin waypoint for the active navigation leg of the journey
 */
typedef struct NMEA0183_BODdata
{
  uint16_t BearingTrue;     //!< Bearing, degrees True (divide by 10^2 to get the real bearing True)
  uint16_t BearingMagnetic; //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing Magnetic)
  char DestWaypointID[NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE];   //!< Destination waypoint ID
  char OriginWaypointID[NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE]; //!< Origin waypoint ID
} NMEA0183_BODdata;

//-----------------------------------------------------------------------------

#define NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief BWW (Bearing - Waypoint to Waypoint) sentence fields extraction structure
 * Format: $--BWW,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<DestWaypointID>,<OriginWaypointID>*<CheckSum>
 * Bearing angle of the line, between the "TO" and the "FROM" waypoints, calculated at the "FROM" waypoint for any two arbitrary waypoints
 */
typedef struct NMEA0183_BWWdata
{
  uint16_t BearingTrue;     //!< Bearing, degrees True (divide by 10^2 to get the real bearing True)
  uint16_t BearingMagnetic; //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing Magnetic)
  char FromWaypointID[NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE]; //!< FROM waypoint ID
  char ToWaypointID[NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE];   //!< TO waypoint ID
} NMEA0183_BWWdata;

//-----------------------------------------------------------------------------

/*! @brief DBK (Depth Below Keel), DBS (Depth Below Surface), or DBT (Depth Below Tranducer) sentence fields extraction structure
 * Format: $--DBK,<DepthFeet:d[.d][d][d]>,f,<DepthMeter:m[.m][m][m]>,M,<DepthMeter:f[.f][f][f]>,F*<CheckSum>
 * Format: $--DBS,<DepthFeet:d[.d][d][d]>,f,<DepthMeter:m[.m][m][m]>,M,<DepthMeter:f[.f][f][f]>,F*<CheckSum>
 * Format: $--DBT,<DepthFeet:d[.d][d][d]>,f,<DepthMeter:m[.m][m][m]>,M,<DepthMeter:f[.f][f][f]>,F*<CheckSum>
 * Water depth referenced to the keel, surface, or tranducer
 */
typedef struct NMEA0183_DBxdata
{
  uint32_t DepthFeet;   //!< Water depth, in feets (divide by 10^3 to get the real depth)
  uint32_t DepthMeter;  //!< Water depth, in meters (divide by 10^3 to get the real depth)
  uint32_t DepthFathom; //!< Water depth, in fathoms (divide by 10^3 to get the real depth)
} NMEA0183_DBxdata;

//-----------------------------------------------------------------------------

/*! @brief DPT (Depth) sentence fields extraction structure
 * Format: $--DPT,<WaterDepth:m[.m][m][m]>,<OffsetTrans:(-)o[.o][o]>,<RangeScale:r[.r][r]>*<CheckSum>
 * Water depth relative to the transducer and offset of the measuring transducer.
 * Positive offset numbers provide the distance from the transducer to the waterline. Negative offset numbers provide the distance from the transducer to the part of the keel of interest
 */
typedef struct NMEA0183_DPTdata
{
  uint32_t DepthMeter; //!< Water depth, in meters (divide by 10^3 to get the real depth)
  int16_t OffsetTrans; //!< Offset from transducer, in meters (divide by 10^2 to get the real offset). For IEC applications the offset shall always be applied so as to provide depth relative to the keel: "positive" = distance from transducer to water-line, "-" = distance from transducer to keel
  uint32_t RangeScale; //!< Maximum range scale in use (NMEA 3.0 and later)
} NMEA0183_DPTdata;

//-----------------------------------------------------------------------------

/*! @brief FSI (Frequency Set Information) sentence fields extraction structure
 * Format: $--FSI,<TxFreq:tttttt>,<RxFreq:rrrrrr>,<Mode:d/e/m/o/q/s/t/w/x/{/|>,<PowerLevel:0/1..9>*<CheckSum>
 * This sentence is used to set frequency, mode of operation and transmitter power level of a radiotelephone; to read out frequencies, mode and power and to acknowledge setting commands
 */
typedef struct NMEA0183_FSIdata
{
  uint32_t TxFrequency; //!< Transmitting frequency, in Hz
  uint32_t RxFrequency; //!< Receiving frequency, in Hz
  char Mode;            //!< Mode of operation: 'd' = F3E/G3E simplex, telephone ; 'e' = F3E/G3E duplex, telephone ; 'm' = J3E, telephone ; 'o' = H3E, telephone null for no information ; 'q' = F1B/J2B FEC NBDP, Telex/teleprinter ; 's' = F1B/J2B ARQ NBDP, Telex/teleprinter ; 't' = F1B/J2B receive only, teleprinter/DSC ; 'w' = F1B/J2B, teleprinter/DSC ; 'x' = A1A Morse, tape recorder ; '{' = A1A Morse, Morse key/head set ; '|' = F1C/F2C/F3C, FAX-machine
  char PowerLevel;      //!< Power level: '0' = Standby ; '1' = Lowest ; ... ; '9' = Highest
} NMEA0183_FSIdata;

//-----------------------------------------------------------------------------

/*! @brief GGA (Global positioning system fixed data) sentence fields extraction structure
 * Format: $--GGA,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<GPSquality:0/1/2/3/4/5/6/7/8>,<SatUsed:ss>,<HDOP:h.h(h)>,<Altitude:(-)aaa.a[a]>,M,<GeoidSep:(-)gg.g[g]>,M,<AgeDiff:cc.c[c]>,<DiffRef:rrrr>*<CheckSum>
 * Time, position and fix related data for a GPS receiver
 */
typedef struct NMEA0183_GGAdata
{
  NMEA0183_Time Time;            //!< Time extracted
  NMEA0183_Coordinate Latitude;  //!< Latitude extracted
  NMEA0183_Coordinate Longitude; //!< Longitude extracted
  char GPSquality;               //!< GPS Quality Indicator: '0' = Fix not available or invalid ; '1' = GPS SPS Mode, fix valid ; '2' = Differential GPS, SPS Mode, fix valid ; '3' = GPS PPS Mode, fix valid ; '4' = Real Time Kinematic. System used in RTK mode with fixed integers ; '5' = Float RTK. Satellite system used in RTK mode, floating integers ; '6' = Estimated (dead reckoning) Mode ; '7' = Manual Input Mode ; '8' = Simulator Mode
  uint8_t SatellitesUsed;        //!< Number of satellites in use (00 to 12), may be different from the number in view
  uint16_t HDOP;                 //!< Horizontal Dilution of Precision (divide by 100 to get the real HDOP)
  int32_t Altitude;              //!< Altitude re: mean-sea-level (geoid) in meters (divide by 10^2 to get the real altitude)
  int32_t GeoidSeparation;       //!< Geoidal separation in meters, '-' mean-sea-level surface below WGS-84 ellipsoid surface (divide by 10^2 to get the real geoid separation)
  uint16_t AgeOfDiffCorr;        //!< Age of Differential GPS data. Time in seconds since last SC104 Type 1 or 9 update, null field when DGPS is not used (divide by 10^2 to get the real age of differential correction)
  uint16_t DiffRefStationID;     //!< Differential reference station ID (0000 to 1023)
} NMEA0183_GGAdata;

//-----------------------------------------------------------------------------

/*! @brief GLL (Geographic Position - Latitude/Longitude) sentence fields extraction structure
 * Format: $--GLL,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<hhmmss.zzz>,<Status:A/V>,<FAA:A/D/E/M/S/N>*<CheckSum>
 * Latitude and Longitude of vessel position, time of position fix and status
 */
typedef struct NMEA0183_GLLdata
{
  NMEA0183_Coordinate Latitude;  //!< Latitude extracted
  NMEA0183_Coordinate Longitude; //!< Longitude extracted
  NMEA0183_Time Time;            //!< Time extracted
  char Status;                   //!< Status of the frame: 'A' = valid ; 'V' = void = warning
  char FAAmode;                  //!< FAA mode indicator (NMEA 3.0 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_GLLdata;

//-----------------------------------------------------------------------------

#define NMEA0183_SATELLITE_ID_COUNT  ( 12 )

/*! @brief GSA (GNSS DOP and Active Satellites) sentence fields extraction structure
 * Format: $--GSA,<Mode1:A/M>,<Mode2:1/2/3>,[<Sat1:xx>],[<Sat2:xx>],[<Sat3:xx>],[<Sat4:xx>],[<Sat5:xx>],[<Sat6:xx>],[<Sat7:xx>],[<Sat8:xx>],[<Sat9:xx>],[<Sat10:xx>],[<Sat11:xx>],[<Sat12:xx>],<PDOP:p.p>,<HDOP:h.h>,<VDOP:v.v>[,<SystemID:h>]*<CheckSum>
 * GNSS receiver operating mode, satellites used in the navigation solution reported by the GGA or GNS sentence, and DOP values
 */
typedef struct NMEA0183_GSAdata
{
  char Mode1;   //!< Mode: 'A' = Automatic, allowed to automatically switch 2D/3D ; 'M' = Manual, forced to operate in 2D or 3D mode
  char Mode2;   //!< Mode: '1' = Fix not available ; '2' = 2D (<4 SVs used) ; '3' = 3D (>3 SVs used)
  uint8_t SatelliteIDs[NMEA0183_SATELLITE_ID_COUNT]; //!< ID numbers of satellites used in solution
  uint16_t PDOP; //!< Position Dilution of Precision (divide by 100 to get the real PDOP)
  uint16_t HDOP; //!< Horizontal Dilution of Precision (divide by 100 to get the real HDOP)
  uint16_t VDOP; //!< Vertical Dilution of Precision (divide by 100 to get the real VDOP)
  uint8_t SystemID; //!< GNSS system ID (NMEA 4.10 and later): 1 = GPS ; 2 = GLONASS ; 3 = Galileo ; 4 = BeiDou ; 5 = QZSS ; 6 = NavIC ; 0xFF if the field is not in the frame
} NMEA0183_GSAdata;

//-----------------------------------------------------------------------------

#define NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES  ( 4 )

/*! @brief GSV (GNSS Satellites in View) sentence fields extraction structure
 * Format: $--GSV,<Total:t>,<Curr:c>,<SatCount:ss>,<SV1:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>[,<SV2:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SV3:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SV4:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SignalID:h>]*<CheckSum>
 * Number of satellites (SV) in view, satellite ID numbers, elevation, azimuth, and SNR value.
 * Four satellites maximum per transmission. Total number of sentences being transmitted and the number of the sentence being transmitted are indicated in the first two fields
 */
typedef struct NMEA0183_GSVdata
{
  uint8_t TotalSentence;  //!< Total number of sentences (1 to 9) extracted
  uint8_t SentenceNumber; //!< Sentence number (1 to 9) extracted
  uint8_t TotalSatellite; //!< Total number of satellites in view extracted
  NMEA0183_SatelliteView SatView[NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES]; //!< Satellite view description (the satellites not in the frame are set to 0xFF)
  uint8_t SignalID;       //!< GNSS signal ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
} NMEA0183_GSVdata;

//-----------------------------------------------------------------------------

/*! @brief HDG (Heading - Deviation and Variation) sentence fields extraction structure
 * Format: $--HDG,<Heading:hh.h[h]>,<MagDev:dd.d[d]>,<E/W>,<MagVar:vv.v[v]>,<E/W>*<CheckSum>
 * Heading (magnetic sensor reading), which if corrected for deviation, will produce Magnetic heading, which if offset by variation will provide True heading
 */
typedef struct NMEA0183_HDGdata
{
  uint16_t Heading;            //!< Heading, in degree (divide by 10^2 to get the real heading)
  NMEA0183_Magnetic Deviation; //!< Magnetic deviation in degrees extracted
  NMEA0183_Magnetic Variation; //!< Magnetic variation in degrees extracted
} NMEA0183_HDGdata;

//-----------------------------------------------------------------------------

/*! @brief HDM (Heading - Magnetic) sentence fields extraction structure
 * Format: $--HDM,<Heading:hh.h[h]>,M*<CheckSum>
 * Actual vessel heading in degrees Magnetic produced by any device or system producing magnetic heading.
 */
typedef struct NMEA0183_HDMdata
{
  uint16_t Heading; //!< Heading, in degree Magnetic (divide by 10^2 to get the real heading)
} NMEA0183_HDMdata;

//-----------------------------------------------------------------------------

/*! @brief HDT (Heading - True) sentence fields extraction structure
 * Format: $--HDT,<Heading:hh.h[h]>,T*<CheckSum>
 * Actual vessel heading in degrees True produced by any device or system producing true heading.
 */
typedef struct NMEA0183_HDTdata
{
  uint16_t Heading; //!< Heading, in degree True (divide by 10^2 to get the real heading)
} NMEA0183_HDTdata;

//-----------------------------------------------------------------------------

/*! @brief MTW (Water Temperature) sentence fields extraction structure
 * Format: $--MTW,<WaterTemp:t.t[t]>,C*<CheckSum>
 */
typedef struct NMEA0183_MTWdata
{
  int16_t WaterTemp; //!< Water temperature, in degree Celcius (divide by 10^2 to get the real temperature)
} NMEA0183_MTWdata;

//-----------------------------------------------------------------------------

/*! @brief MWV (Wind Speed and Angle) sentence fields extraction structure
 * Format: $--MWV,<WindAngle:www[.w][w]>,<T/R>,<WindSpeed:ss[.s][s]>,<K/M/N/S>,<A/V>*<CheckSum>
 * When the reference field is set to R (Relative), data is provided giving the wind angle in relation to the vessel's bow/centerline and the wind speed, both relative to the (moving) vessel. Also called apparent wind, this is the wind speed as felt when standing on the (moving) ship.
 * When the reference field is set to T (Theoretical, calculated actual wind), data is provided giving the wind angle in relation to the vessel's bow/centerline and the wind speed as if the vessel was stationary. On a moving ship these data can be calculated by combining the measured relative wind with the vessel's own speed.
 */
typedef struct NMEA0183_MWVdata
{
  uint16_t WindAngle; //!< Wind Angle, degrees (000.00 to 359.00) extracted (divide by 10^2 to get the real angle)
  char Reference;     //!< Reference: 'R' = Relative ; 'T' = Theoretical
  uint16_t WindSpeed; //!< WindSpeed extracted, see WindSpeedUnit for the unit (divide by 10^2 to get the real speed)
  char WindSpeedUnit; //!< Wind speed units: 'K' = Kilometres per hour ; 'M' = Meter per second ; 'N' = Knots ; 'S' = Statute miles per hour
  char Status;        //!< Status of the frame: 'A' = valid ; 'V' = void = warning
} NMEA0183_MWVdata;

//-----------------------------------------------------------------------------

/*! @brief RMC (Recommended Minimum sentence C) sentence fields extraction structure
 * Format: $--RMC,<hhmmss.zzz>,<Status:A/V>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<Speed:sss.ss[s][s]>,<Track:ttt.tt[t][t]>,<ddmmyy>,<MagVar:vv.v[v]>,<E/W>[,<FAA:A/D/E/M/S/N>][,<NavStatus:S/C/U/V>]*<CheckSum>
 * Time, date, position, course and speed data provided by a GNSS navigation receiver. This sentence is transmitted at intervals not exceeding 2-seconds and is always accompanied by RMB when a destination waypoint is active.
 * RMC and RMB are the recommended minimum data to be provided by a GNSS receiver. All data fields must be provided, null fields used only when data is temporarily unavailable
 */
typedef struct NMEA0183_RMCdata
{
  NMEA0183_Time Time;            //!< Time extracted
  char Status;                   //!< Status of the frame: 'A' = valid ; 'V' = void = warning
  NMEA0183_Coordinate Latitude;  //!< Latitude extracted
  NMEA0183_Coordinate Longitude; //!< Longitude extracted
  uint32_t Speed;                //!< Speed over the ground in knots extracted (divide by 10^4 to get the real speed)
  uint32_t Track;                //!< Track angle in degrees (True) extracted (divide by 10^4 to get the real track)
  NMEA0183_Date Date;            //!< Date extracted
  NMEA0183_Magnetic Variation;   //!< Magnetic variation in degrees extracted
  char FAAmode;                  //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
  char NavigationStatus;         //!< Navigational Status (NMEA 4.1 and later): ' ' = Not specified in the frame ; 'S' = Safe ; 'C' = Caution ; 'U' = Unsafe ; 'V' = Void
} NMEA0183_RMCdata;

//-----------------------------------------------------------------------------

#define NMEA0183_TXT_MESSAGE_MAX_SIZE  ( 61 ) //!< ASCII characters, and code delimiters if needed, up to the maximum permitted sentence length (i.e., up to 61 characters including any code delimiters)

/*! @brief TXT (Text Transmission) sentence fields extraction structure
 * Format: $--TXT,<Total:tt>,<Curr:cc>,<TextID:ii>,<Text>,*<CheckSum>
 * Text messages may consist of the transmission of multiple sentences all containing identical field formats when sending a complete message
 */
typedef struct NMEA0183_TXTdata
{
  uint8_t TotalSentence;  //!< Total number of sentences (01 to 99) extracted
  uint8_t SentenceNumber; //!< Sentence number (01 to 99) extracted
  uint8_t TextIdentifier; //!< Text identifier (01 to 99) extracted
  char TextMessage[NMEA0183_TXT_MESSAGE_MAX_SIZE+1]; //!< Text extracted (with a 0 terminal)
} NMEA0183_TXTdata;

//-----------------------------------------------------------------------------

/*! @brief VHW (Water Speed and Heading) sentence fields extraction structure
 * Format: $--VHW,<CourseTrue:t.t[t][t][t]>,T,<CourseMag:m.m[m][m][m]>,M,<SpeedKnots:k.k[k][k][k]>,N,<SpeedKmHr:h.h[h][h][h]>,K*<CheckSum>
 * The compass heading to which the vessel points and the speed of the vessel relative to the water
 */
typedef struct NMEA0183_VHWdata
{
    uint32_t HeadingTrue;     //!< Heading, degrees True (000.0000 to 359.0000) extracted (divide by 10^4 to get the real course)
    uint32_t HeadingMagnetic; //!< Heading, degrees Magnetic (000.0000 to 359.0000) extracted (divide by 10^4 to get the real course)
    uint32_t SpeedKnots;      //!< Speed over the ground in knots (000.0000 to 999.9999) extracted (divide by 10^4 to get the real speed)
    uint32_t SpeedKmHr;       //!< Speed over the ground in km/hr (000.0000 to 999.9999) extracted (divide by 10^4 to get the real speed)
} NMEA0183_VHWdata;

//-----------------------------------------------------------------------------

/*! @brief VTG (Course Over Ground and Ground Speed) sentence fields extraction structure
 * Format: $--VTG,<CourseTrue:t.t[t][t][t]>[,T],<CourseMag:m.m[m][m][m]>[,M],<SpeedKnots:k.k[k][k][k]>[,N],<SpeedKmHr:h.h[h][h][h]>[,K][,<FAA:A/D/E/M/S/N>]*<CheckSum>
 * The actual course and speed relative to the ground
 */
typedef struct NMEA0183_VTGdata
{
  uint32_t CourseTrue;     //!< Course over ground in degrees True (000.0000 to 359.0000) extracted (divide by 10^4 to get the real course)
  uint32_t CourseMagnetic; //!< Course over ground in degrees Magnetic (000.0000 to 359.0000) extracted (divide by 10^4 to get the real course)
  uint32_t SpeedKnots;     //!< Speed over the ground in knots (000.0000 to 999.9999) extracted (divide by 10^4 to get the real speed)
  uint32_t SpeedKmHr;      //!< Speed over the ground in km/hr (000.0000 to 999.9999) extracted (divide by 10^4 to get the real speed)
  char FAAmode;            //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_VTGdata;

//-----------------------------------------------------------------------------

/*! @brief ZDA (Time & Date) sentence fields extraction structure
 * Format: $--ZDA,<hhmmss.zzz>,<Day:dd>,<Month:mm>,<Year:yyyy>,<LocalHour:(-)hh>,<LocalMinute:mm>*<CheckSum>
 * UTC, day, month, year and local time zone
 */
typedef struct NMEA0183_ZDAdata
{
  NMEA0183_Time Time;     //!< Time extracted
  NMEA0183_Date Date;     //!< Date extracted
  int8_t LocalZoneHour;   //!< Local zone hours (00 to +/-13)
  int8_t LocalZoneMinute; //!< Local Zone Minutes (00 to 59). Will be negative in case of -00 of LocalHour
} NMEA0183_ZDAdata;

//-----------------------------------------------------------------------------





//*****************************************************************************
// Sentences added in the version 1.2.0
// Scale of the values: the number of decimals kept is given in the description of each field (divide by 10^n to get the real value).
// A field that is empty in the frame is set to NMEA0183_NO_VALUE (cast to the type of the field: 0xFF, 0xFFFF...) for the unsigned fields,
// to NMEA0183_NO_VALUE_S32, NMEA0183_NO_VALUE_S16 or NMEA0183_NO_VALUE_S8 for the signed fields, and to ' ' for the character fields
//*****************************************************************************

#define NMEA0183_WAYPOINT_ID_MAX_SIZE  ( 25 ) //!< Waypoint ID: ASCII characters + 0 terminal

//-----------------------------------------------------------------------------

/*! @brief ACK (Alarm Acknowledgment) sentence fields extraction structure
 * Format: $--ACK,<AlarmNumber:xxx>*<CheckSum>
 * Acknowledge of an alarm: the number is the one of the ALR sentence that is acknowledged
 */
typedef struct NMEA0183_ACKdata
{
  uint16_t AlarmNumber; //!< Alarm number (000 to 999) of the alarm acknowledged
} NMEA0183_ACKdata;

//-----------------------------------------------------------------------------

#define NMEA0183_ALR_TEXT_MAX_SIZE  ( 62 ) //!< ASCII characters + 0 terminal

/*! @brief ALR (Set Alarm State) sentence fields extraction structure
 * Format: $--ALR,<hhmmss.zzz>,<AlarmNumber:xxx>,<Condition:A/V>,<AckState:A/V>,<Text>*<CheckSum>
 * Local alarm condition and status
 */
typedef struct NMEA0183_ALRdata
{
  NMEA0183_Time Time;   //!< Time of the alarm condition change, UTC
  uint16_t AlarmNumber; //!< Alarm number (identifier) at the alarm source (000 to 999)
  char Condition;       //!< Alarm condition: 'A' = threshold exceeded ; 'V' = not exceeded
  char AckState;        //!< Alarm acknowledge state: 'A' = acknowledged ; 'V' = not acknowledged
  char Text[NMEA0183_ALR_TEXT_MAX_SIZE]; //!< Alarm description text
} NMEA0183_ALRdata;

//-----------------------------------------------------------------------------

/*! @brief BWC (Bearing and Distance to Waypoint - Great Circle) or BWR (Bearing and Distance to Waypoint - Rhumb Line) sentence fields extraction structure
 * Format: $--BWC,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>[,<FAA:A/D/E/M/S/N>]*<CheckSum>
 * Format: $--BWR,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>[,<FAA:A/D/E/M/S/N>]*<CheckSum>
 * Time (UTC), distance and bearing to a waypoint, and the location of the waypoint, from the present position
 */
typedef struct NMEA0183_BWxdata
{
  NMEA0183_Time Time;               //!< Time of the fix extracted
  NMEA0183_Coordinate WaypointLat;  //!< Waypoint latitude extracted
  NMEA0183_Coordinate WaypointLong; //!< Waypoint longitude extracted
  uint16_t BearingTrue;             //!< Bearing, degrees True (divide by 10^2 to get the real bearing)
  uint16_t BearingMagnetic;         //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing)
  uint32_t Distance;                //!< Distance to the waypoint, nautical miles (divide by 10^2 to get the real distance)
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
  char FAAmode;                     //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_BWxdata;

//-----------------------------------------------------------------------------

#define NMEA0183_DATUM_MAX_SIZE  ( 4 ) //!< ASCII characters + 0 terminal

/*! @brief DTM (Datum Reference) sentence fields extraction structure
 * Format: $--DTM,<LocalDatum:ccc>,<Subdivision:a>,<LatOffset:x.x>,<N/S>,<LonOffset:x.x>,<E/W>,<AltOffset:x.x>,<RefDatum:ccc>*<CheckSum>
 * Local geodetic datum and datum offsets from a reference datum. Datum codes: W84 = WGS84 ; W72 = WGS72 ; S85 = SGS85 ; P90 = PE90 ; 999 = user defined
 */
typedef struct NMEA0183_DTMdata
{
  char LocalDatum[NMEA0183_DATUM_MAX_SIZE];     //!< Local datum code (3 characters)
  char LocalDatumSubdivision;                   //!< Local datum subdivision code (' ' if none)
  uint32_t LatitudeOffset;                      //!< Latitude offset in minutes, see LatitudeDirection (divide by 10^7 to get the real offset)
  char LatitudeDirection;                       //!< Latitude offset direction: 'N' or 'S'
  uint32_t LongitudeOffset;                     //!< Longitude offset in minutes, see LongitudeDirection (divide by 10^7 to get the real offset)
  char LongitudeDirection;                      //!< Longitude offset direction: 'E' or 'W'
  int32_t AltitudeOffset;                       //!< Altitude offset in meters (divide by 10^2 to get the real offset)
  char ReferenceDatum[NMEA0183_DATUM_MAX_SIZE]; //!< Reference datum code (3 characters)
} NMEA0183_DTMdata;

//-----------------------------------------------------------------------------

/*! @brief GBS (GNSS Satellite Fault Detection) sentence fields extraction structure
 * Format: $--GBS,<hhmmss.zzz>,<ErrLat:x.x>,<ErrLon:x.x>,<ErrAlt:x.x>,<FailedSat:xx>,<Probability:x.x>,<Bias:x.x>,<BiasStdDev:x.x>[,<SystemID:h>,<SignalID:h>]*<CheckSum>
 * Satellite fault detection (RAIM) data: expected errors due to the satellite that is the most likely to be faulty
 */
typedef struct NMEA0183_GBSdata
{
  NMEA0183_Time Time;           //!< Time of the GGA or GNS fix associated to this sentence, UTC
  uint32_t ErrorLatitude;       //!< Expected error in latitude, in meters (divide by 10^3 to get the real error)
  uint32_t ErrorLongitude;      //!< Expected error in longitude, in meters (divide by 10^3 to get the real error)
  uint32_t ErrorAltitude;       //!< Expected error in altitude, in meters (divide by 10^3 to get the real error)
  uint8_t FailedSatelliteID;    //!< ID number of the most likely failed satellite (0xFF if none)
  uint32_t MissedProbability;   //!< Probability of missed detection for the most likely failed satellite (divide by 10^3 to get the real probability)
  int32_t EstimatedBias;        //!< Estimate of the bias on the most likely failed satellite, in meters (divide by 10^3 to get the real bias)
  uint32_t BiasStdDev;          //!< Standard deviation of the bias estimate, in meters (divide by 10^3 to get the real deviation)
  uint8_t SystemID;             //!< GNSS system ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
  uint8_t SignalID;             //!< GNSS signal ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
} NMEA0183_GBSdata;

//-----------------------------------------------------------------------------

#define NMEA0183_GNS_MODE_MAX_SIZE  ( 9 ) //!< ASCII characters + 0 terminal (one character per satellite system)

/*! @brief GNS (GNSS Fix Data) sentence fields extraction structure
 * Format: $--GNS,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<Mode:c--c>,<SatUsed:ss>,<HDOP:h.h>,<Altitude:(-)aaa.a>,<GeoidSep:(-)gg.g>,<AgeDiff:cc.c>,<DiffRef:rrrr>[,<NavStatus:S/C/U/V>]*<CheckSum>
 * Fix data for single or combined satellite navigation systems (the sentence of the multi-constellation receivers, with the GN talker)
 */
typedef struct NMEA0183_GNSdata
{
  NMEA0183_Time Time;            //!< Time extracted
  NMEA0183_Coordinate Latitude;  //!< Latitude extracted
  NMEA0183_Coordinate Longitude; //!< Longitude extracted
  char ModeIndicator[NMEA0183_GNS_MODE_MAX_SIZE]; //!< Mode indicators, one character per satellite system (GPS, GLONASS, Galileo, BeiDou, QZSS...): 'N' = No fix ; 'A' = Autonomous ; 'D' = Differential ; 'P' = Precise ; 'R' = Real Time Kinematic (fixed integers) ; 'F' = Float RTK ; 'E' = Estimated (dead reckoning) ; 'M' = Manual input ; 'S' = Simulator
  uint8_t SatellitesUsed;        //!< Number of satellites in use (00 to 99), may be different from the number in view
  uint16_t HDOP;                 //!< Horizontal Dilution of Precision (divide by 100 to get the real HDOP)
  int32_t Altitude;              //!< Antenna altitude re: mean-sea-level (geoid) in meters (divide by 10^2 to get the real altitude)
  int32_t GeoidSeparation;       //!< Geoidal separation in meters (divide by 10^2 to get the real geoid separation)
  uint16_t AgeOfDiffCorr;        //!< Age of the differential data in seconds (divide by 10^2 to get the real age), null when DGPS is not used
  uint16_t DiffRefStationID;     //!< Differential reference station ID (0000 to 1023)
  char NavigationStatus;         //!< Navigational Status (NMEA 4.1 and later): ' ' = Not specified in the frame ; 'S' = Safe ; 'C' = Caution ; 'U' = Unsafe ; 'V' = Void
} NMEA0183_GNSdata;

//-----------------------------------------------------------------------------

#define NMEA0183_GRS_RESIDUAL_COUNT  ( 12 )

/*! @brief GRS (GNSS Range Residuals) sentence fields extraction structure
 * Format: $--GRS,<hhmmss.zzz>,<Mode:0/1>,<Res1:x.x>,...,<Res12:x.x>[,<SystemID:h>,<SignalID:h>]*<CheckSum>
 * Range residuals of the satellites used in the GGA or GNS fix, in the order of the GSA sentence
 */
typedef struct NMEA0183_GRSdata
{
  NMEA0183_Time Time;    //!< Time of the GGA or GNS fix associated to this sentence, UTC
  uint8_t Mode;          //!< Mode: 0 = residuals were used to calculate the position given in the matching GGA or GNS sentence ; 1 = residuals were recomputed after the GGA or GNS position was computed
  int32_t Residual[NMEA0183_GRS_RESIDUAL_COUNT]; //!< Range residual of each satellite, in meters (divide by 10^2 to get the real residual), NMEA0183_NO_VALUE_S32 if empty
  uint8_t SystemID;      //!< GNSS system ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
  uint8_t SignalID;      //!< GNSS signal ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
} NMEA0183_GRSdata;

//-----------------------------------------------------------------------------

/*! @brief GST (GNSS Pseudorange Error Statistics) sentence fields extraction structure
 * Format: $--GST,<hhmmss.zzz>,<RMS:x.x>,<StdDevMajor:x.x>,<StdDevMinor:x.x>,<Orientation:x.x>,<StdDevLat:x.x>,<StdDevLon:x.x>,<StdDevAlt:x.x>*<CheckSum>
 * Standard deviations of the pseudorange measurements and of the position, from the receiver autonomous integrity monitoring (RAIM)
 */
typedef struct NMEA0183_GSTdata
{
  NMEA0183_Time Time;           //!< Time of the GGA or GNS fix associated to this sentence, UTC
  uint32_t TotalRMS;            //!< RMS value of the standard deviation of the range inputs, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevSemiMajor;     //!< Standard deviation of semi-major axis of error ellipse, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevSemiMinor;     //!< Standard deviation of semi-minor axis of error ellipse, in meters (divide by 10^3 to get the real value)
  uint16_t OrientationSemiMajor;//!< Orientation of semi-major axis of error ellipse, degrees from true north (divide by 10^2 to get the real value)
  uint32_t StdDevLatitude;      //!< Standard deviation of latitude error, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevLongitude;     //!< Standard deviation of longitude error, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevAltitude;      //!< Standard deviation of altitude error, in meters (divide by 10^3 to get the real value)
} NMEA0183_GSTdata;

//-----------------------------------------------------------------------------

/*! @brief HSC (Heading Steering Command) sentence fields extraction structure
 * Format: $--HSC,<HeadingTrue:h.h>,T,<HeadingMag:h.h>,M*<CheckSum>
 * Commanded heading to steer
 */
typedef struct NMEA0183_HSCdata
{
  uint16_t HeadingTrue;     //!< Heading to steer, degrees True (divide by 10^2 to get the real heading)
  uint16_t HeadingMagnetic; //!< Heading to steer, degrees Magnetic (divide by 10^2 to get the real heading)
} NMEA0183_HSCdata;

//-----------------------------------------------------------------------------

/*! @brief MDA (Meteorological Composite) sentence fields extraction structure
 * Format: $--MDA,<PressInch:x.x>,I,<PressBar:x.x>,B,<AirTemp:x.x>,C,<WaterTemp:x.x>,C,<RelHumidity:x.x>,<AbsHumidity:x.x>,<DewPoint:x.x>,C,<WindTrue:x.x>,T,<WindMag:x.x>,M,<WindKnots:x.x>,N,<WindMS:x.x>,M*<CheckSum>
 * Meteorological quantities, combining the data of the MTW and MWD sentences
 */
typedef struct NMEA0183_MDAdata
{
  uint32_t PressureInches;  //!< Barometric pressure, inches of mercury (divide by 10^4 to get the real pressure)
  uint32_t PressureBars;    //!< Barometric pressure, bars (divide by 10^4 to get the real pressure)
  int32_t AirTemperature;   //!< Air temperature, degrees Celsius (divide by 10^2 to get the real temperature)
  int32_t WaterTemperature; //!< Water temperature, degrees Celsius (divide by 10^2 to get the real temperature)
  uint32_t RelativeHumidity;//!< Relative humidity, percent (divide by 10^2 to get the real humidity)
  uint32_t AbsoluteHumidity;//!< Absolute humidity, percent (divide by 10^2 to get the real humidity)
  int32_t DewPoint;         //!< Dew point, degrees Celsius (divide by 10^2 to get the real temperature)
  uint16_t WindDirectionTrue;     //!< Wind direction, degrees True (divide by 10^2 to get the real direction)
  uint16_t WindDirectionMagnetic; //!< Wind direction, degrees Magnetic (divide by 10^2 to get the real direction)
  uint32_t WindSpeedKnots;  //!< Wind speed, knots (divide by 10^2 to get the real speed)
  uint32_t WindSpeedMS;     //!< Wind speed, meters per second (divide by 10^2 to get the real speed)
} NMEA0183_MDAdata;

//-----------------------------------------------------------------------------

/*! @brief MWD (Wind Direction & Speed) sentence fields extraction structure
 * Format: $--MWD,<DirTrue:x.x>,T,<DirMag:x.x>,M,<Knots:x.x>,N,<MS:x.x>,M*<CheckSum>
 * The direction from which the wind blows across the earth's surface, with respect to north, and the speed of the wind
 */
typedef struct NMEA0183_MWDdata
{
  uint16_t DirectionTrue;     //!< Wind direction, degrees True (divide by 10^2 to get the real direction)
  uint16_t DirectionMagnetic; //!< Wind direction, degrees Magnetic (divide by 10^2 to get the real direction)
  uint32_t SpeedKnots;        //!< Wind speed, knots (divide by 10^2 to get the real speed)
  uint32_t SpeedMS;           //!< Wind speed, meters per second (divide by 10^2 to get the real speed)
} NMEA0183_MWDdata;

//-----------------------------------------------------------------------------

/*! @brief RMB (Recommended Minimum Navigation Information) sentence fields extraction structure
 * Format: $--RMB,<Status:A/V>,<XTE:x.x>,<L/R>,<OriginID>,<DestID>,<Latitude:llll.ll>,<N/S>,<Longitude:yyyyy.yy>,<E/W>,<Range:x.x>,<Bearing:x.x>,<Closing:x.x>,<Arrival:A/V>[,<FAA:A/D/E/M/S/N>]*<CheckSum>
 * Navigation data from the present position to a destination waypoint. It is sent with the RMC sentence when a destination waypoint is active
 */
typedef struct NMEA0183_RMBdata
{
  char Status;                   //!< Data status: 'A' = Data valid ; 'V' = Navigation receiver warning
  uint32_t CrossTrackError;      //!< Cross track error, nautical miles (divide by 10^2 to get the real error), see DirectionToSteer
  char DirectionToSteer;         //!< Direction to steer to correct the error: 'L' = Left ; 'R' = Right
  char OriginWaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Origin waypoint ID
  char DestWaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE];   //!< Destination waypoint ID
  NMEA0183_Coordinate DestLatitude;  //!< Destination waypoint latitude extracted
  NMEA0183_Coordinate DestLongitude; //!< Destination waypoint longitude extracted
  uint32_t Range;                //!< Range to the destination, nautical miles (divide by 10^2 to get the real range)
  uint16_t BearingTrue;          //!< Bearing to the destination, degrees True (divide by 10^2 to get the real bearing)
  int32_t ClosingVelocity;       //!< Destination closing velocity, knots (divide by 10^2 to get the real velocity)
  char ArrivalStatus;            //!< Arrival status: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  char FAAmode;                  //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_RMBdata;

//-----------------------------------------------------------------------------

/*! @brief ROT (Rate Of Turn) sentence fields extraction structure
 * Format: $--ROT,<Rate:(-)x.x>,<Status:A/V>*<CheckSum>
 * Rate of turn and direction of turn
 */
typedef struct NMEA0183_ROTdata
{
  int32_t RateOfTurn; //!< Rate of turn, degrees per minute, negative when the bow turns to port (divide by 10^2 to get the real rate)
  char Status;        //!< Status: 'A' = data valid ; 'V' = data invalid
} NMEA0183_ROTdata;

//-----------------------------------------------------------------------------

/*! @brief RPM (Revolutions) sentence fields extraction structure
 * Format: $--RPM,<Source:S/E>,<Number:x>,<Speed:x.x>,<Pitch:(-)x.x>,<Status:A/V>*<CheckSum>
 * Revolutions of a shaft or an engine
 */
typedef struct NMEA0183_RPMdata
{
  char Source;          //!< Source: 'S' = Shaft ; 'E' = Engine
  uint8_t SourceNumber; //!< Engine or shaft number (0xFF if empty). Odd = starboard or single, even = port, 0 = single or on the centerline
  int32_t Speed;        //!< Speed, revolutions per minute (divide by 10^2 to get the real speed)
  int32_t Pitch;        //!< Propeller pitch, percent of maximum, negative = astern (divide by 10^2 to get the real pitch)
  char Status;          //!< Status: 'A' = data valid ; 'V' = data invalid
} NMEA0183_RPMdata;

//-----------------------------------------------------------------------------

/*! @brief RSA (Rudder Sensor Angle) sentence fields extraction structure
 * Format: $--RSA,<Starboard:(-)x.x>,<Status:A/V>,<Port:(-)x.x>,<Status:A/V>*<CheckSum>
 * Relative rudder angle of a single or twin rudder system
 */
typedef struct NMEA0183_RSAdata
{
  int32_t StarboardRudder; //!< Starboard (or single) rudder sensor angle, degrees, negative = rudder angle to port (divide by 10^2 to get the real angle)
  char StarboardStatus;    //!< Status of the starboard (or single) rudder sensor: 'A' = data valid ; 'V' = data invalid
  int32_t PortRudder;      //!< Port rudder sensor angle, degrees, negative = rudder angle to port (divide by 10^2 to get the real angle), NMEA0183_NO_VALUE_S32 if not in the frame
  char PortStatus;         //!< Status of the port rudder sensor: 'A' = data valid ; 'V' = data invalid ; ' ' if not in the frame
} NMEA0183_RSAdata;

//-----------------------------------------------------------------------------

/*! @brief THS (True Heading and Status) sentence fields extraction structure
 * Format: $--THS,<Heading:x.x>,<Mode:A/E/M/S/V>*<CheckSum>
 * Actual vessel heading in degrees True produced by any device or system producing true heading, with the status of the heading
 */
typedef struct NMEA0183_THSdata
{
  uint16_t HeadingTrue; //!< Heading, degrees True (divide by 10^2 to get the real heading)
  char Mode;            //!< Mode indicator: 'A' = Autonomous ; 'E' = Estimated (dead reckoning) ; 'M' = Manual input ; 'S' = Simulator ; 'V' = Data not valid
} NMEA0183_THSdata;

//-----------------------------------------------------------------------------

/*! @brief VBW (Dual Ground/Water Speed) sentence fields extraction structure
 * Format: $--VBW,<WaterLong:x.x>,<WaterTrans:x.x>,<Status:A/V>,<GroundLong:x.x>,<GroundTrans:x.x>,<Status:A/V>[,<SternWater:x.x>,<Status:A/V>,<SternGround:x.x>,<Status:A/V>]*<CheckSum>
 * Water referenced and ground referenced speed data. Longitudinal speed is positive forward, transverse speed is positive to starboard
 */
typedef struct NMEA0183_VBWdata
{
  int32_t WaterSpeedLongitudinal;  //!< Longitudinal water speed, knots (divide by 10^2 to get the real speed)
  int32_t WaterSpeedTransverse;    //!< Transverse water speed, knots (divide by 10^2 to get the real speed)
  char WaterSpeedStatus;           //!< Water speed status: 'A' = data valid ; 'V' = data invalid
  int32_t GroundSpeedLongitudinal; //!< Longitudinal ground speed, knots (divide by 10^2 to get the real speed)
  int32_t GroundSpeedTransverse;   //!< Transverse ground speed, knots (divide by 10^2 to get the real speed)
  char GroundSpeedStatus;          //!< Ground speed status: 'A' = data valid ; 'V' = data invalid
  int32_t SternWaterSpeed;         //!< Stern traverse water speed, knots (divide by 10^2 to get the real speed), NMEA0183_NO_VALUE_S32 if not in the frame
  char SternWaterSpeedStatus;      //!< Stern traverse water speed status: 'A' = data valid ; 'V' = data invalid ; ' ' if not in the frame
  int32_t SternGroundSpeed;        //!< Stern traverse ground speed, knots (divide by 10^2 to get the real speed), NMEA0183_NO_VALUE_S32 if not in the frame
  char SternGroundSpeedStatus;     //!< Stern traverse ground speed status: 'A' = data valid ; 'V' = data invalid ; ' ' if not in the frame
} NMEA0183_VBWdata;

//-----------------------------------------------------------------------------

#define NMEA0183_VDM_PAYLOAD_MAX_SIZE  ( 63 ) //!< ASCII characters + 0 terminal

/*! @brief VDM (AIS VHF Data-Link Message, received from other vessels) or VDO (AIS VHF Data-Link Own-Vessel Report) sentence fields extraction structure
 * Format: !--VDM,<Total:x>,<Number:x>,<SeqID:x>,<Channel:A/B>,<Payload:s--s>,<FillBits:x>*<CheckSum>
 * Format: !--VDO,<Total:x>,<Number:x>,<SeqID:x>,<Channel:A/B>,<Payload:s--s>,<FillBits:x>*<CheckSum>
 * These sentences start with '!' (encapsulation sentences). The payload is the AIS message in 6-bit ASCII armoring: NMEA0183_VDMgetBits() extracts its fields.
 * A message that needs more than one sentence is not assembled by the library: the payload of each fragment is given
 */
typedef struct NMEA0183_VDxdata
{
  uint8_t TotalFragments;  //!< Total number of sentences needed to transfer the message (1 to 9)
  uint8_t FragmentNumber;  //!< Sentence number (1 to 9)
  uint8_t SequentialID;    //!< Sequential message ID for multi-sentence messages (0 to 9), 0xFF if empty
  char Channel;            //!< AIS channel: 'A' (161.975 MHz) ; 'B' (162.025 MHz) ; '1' or '2' ; ' ' if empty
  char Payload[NMEA0183_VDM_PAYLOAD_MAX_SIZE]; //!< Encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  uint8_t FillBits;        //!< Number of fill bits at the end of the payload (0 to 5)
} NMEA0183_VDxdata;

//-----------------------------------------------------------------------------

/*! @brief VDR (Set and Drift) sentence fields extraction structure
 * Format: $--VDR,<SetTrue:x.x>,T,<SetMag:x.x>,M,<Drift:x.x>,N*<CheckSum>
 * The direction towards which a current flows (set) and speed (drift) of a current
 */
typedef struct NMEA0183_VDRdata
{
  uint16_t SetTrue;     //!< Direction of the current, degrees True (divide by 10^2 to get the real direction)
  uint16_t SetMagnetic; //!< Direction of the current, degrees Magnetic (divide by 10^2 to get the real direction)
  uint32_t DriftKnots;  //!< Speed of the current, knots (divide by 10^2 to get the real speed)
} NMEA0183_VDRdata;

//-----------------------------------------------------------------------------

/*! @brief VLW (Distance Traveled through Water) sentence fields extraction structure
 * Format: $--VLW,<TotalWater:x.x>,N,<TripWater:x.x>,N[,<TotalGround:x.x>,N,<TripGround:x.x>,N]*<CheckSum>
 * The distance traveled, relative to the water (and to the ground in the NMEA 3.0 and later frames)
 */
typedef struct NMEA0183_VLWdata
{
  uint32_t TotalWaterDistance;  //!< Total cumulative water distance, nautical miles (divide by 10^2 to get the real distance)
  uint32_t TripWaterDistance;   //!< Water distance since reset, nautical miles (divide by 10^2 to get the real distance)
  uint32_t TotalGroundDistance; //!< Total cumulative ground distance, nautical miles (divide by 10^2 to get the real distance), NMEA0183_NO_VALUE if not in the frame
  uint32_t TripGroundDistance;  //!< Ground distance since reset, nautical miles (divide by 10^2 to get the real distance), NMEA0183_NO_VALUE if not in the frame
} NMEA0183_VLWdata;

//-----------------------------------------------------------------------------

/*! @brief VPW (Speed - Measured Parallel to Wind) sentence fields extraction structure
 * Format: $--VPW,<Knots:(-)x.x>,N,<MS:(-)x.x>,M*<CheckSum>
 * The component of the vessel's velocity vector parallel to the direction of the true wind. The speed is negative when the vessel moves against the wind
 */
typedef struct NMEA0183_VPWdata
{
  int32_t SpeedKnots; //!< Speed, knots (divide by 10^2 to get the real speed)
  int32_t SpeedMS;    //!< Speed, meters per second (divide by 10^2 to get the real speed)
} NMEA0183_VPWdata;

//-----------------------------------------------------------------------------

/*! @brief VWR (Relative Wind Speed and Angle) sentence fields extraction structure
 * Format: $--VWR,<Angle:x.x>,<L/R>,<Knots:x.x>,N,<MS:x.x>,M,<KmHr:x.x>,K*<CheckSum>
 * Wind speed relative to the vessel (apparent wind) and its angle from the bow (0 to 180 degrees), on the left (port) or the right (starboard) side. This sentence is not recommended for new designs (see MWV)
 */
typedef struct NMEA0183_VWRdata
{
  uint16_t WindAngle; //!< Measured wind angle relative to the vessel, degrees (divide by 10^2 to get the real angle), see Side
  char Side;          //!< Side of the bow: 'L' = Left (port) ; 'R' = Right (starboard)
  uint32_t SpeedKnots;//!< Wind speed, knots (divide by 10^2 to get the real speed)
  uint32_t SpeedMS;   //!< Wind speed, meters per second (divide by 10^2 to get the real speed)
  uint32_t SpeedKmHr; //!< Wind speed, kilometers per hour (divide by 10^2 to get the real speed)
} NMEA0183_VWRdata;

//-----------------------------------------------------------------------------

/*! @brief WPL (Waypoint Location) sentence fields extraction structure
 * Format: $--WPL,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<WaypointID>*<CheckSum>
 * Latitude and longitude of a waypoint
 */
typedef struct NMEA0183_WPLdata
{
  NMEA0183_Coordinate Latitude;  //!< Waypoint latitude extracted
  NMEA0183_Coordinate Longitude; //!< Waypoint longitude extracted
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
} NMEA0183_WPLdata;

//-----------------------------------------------------------------------------

#define NMEA0183_XDR_MEASUREMENT_MAX_COUNT  ( 6 )  //!< Maximum count of measurements decoded in one sentence (the other are ignored)
#define NMEA0183_XDR_NAME_MAX_SIZE          ( 12 ) //!< Transducer ID: ASCII characters + 0 terminal

//! One measurement of the XDR sentence
typedef struct NMEA0183_XDRmeasurement
{
  char Type;                                //!< Transducer type: 'A' = Angular displacement ; 'C' = Temperature ; 'D' = Linear displacement ; 'F' = Frequency ; 'H' = Humidity ; 'I' = Current ; 'N' = Force ; 'P' = Pressure ; 'R' = Flow rate ; 'S' = Switch ; 'T' = Tachometer ; 'U' = Voltage ; 'V' = Volume ; 'G' = Generic
  int32_t Value;                            //!< Measurement value, with the unit given by Unit (divide by 10^3 to get the real value), NMEA0183_NO_VALUE_S32 if empty
  char Unit;                                //!< Unit of the measurement (e.g. 'C' = degree Celsius, 'B' = bar, 'P' = Pascal, 'D' = degree, 'M' = meter, 'V' = volt, 'H' = hertz, 'R' = RPM, 'N' = Newton, 'L' = liter...)
  char Name[NMEA0183_XDR_NAME_MAX_SIZE];    //!< Transducer ID (name)
} NMEA0183_XDRmeasurement;

/*! @brief XDR (Transducer Measurements) sentence fields extraction structure
 * Format: $--XDR,<Type:a>,<Value:x.x>,<Unit:a>,<ID:c--c>[,<Type:a>,<Value:x.x>,<Unit:a>,<ID:c--c>]...*<CheckSum>
 * Measurements from any kind of transducer, as quadruplets (type, value, unit, ID)
 */
typedef struct NMEA0183_XDRdata
{
  uint8_t Count; //!< Count of the measurements decoded (0 to NMEA0183_XDR_MEASUREMENT_MAX_COUNT)
  NMEA0183_XDRmeasurement Measurement[NMEA0183_XDR_MEASUREMENT_MAX_COUNT]; //!< Measurements
} NMEA0183_XDRdata;

//-----------------------------------------------------------------------------

/*! @brief XTE (Cross-Track Error, Measured) sentence fields extraction structure
 * Format: $--XTE,<Status:A/V>,<Status:A/V>,<Magnitude:x.x>,<L/R>,N[,<FAA:A/D/E/M/S/N>]*<CheckSum>
 * Magnitude of the position error perpendicular to the track line and direction to steer to correct it
 */
typedef struct NMEA0183_XTEdata
{
  char Status1;           //!< Status of the frame: 'A' = Data valid ; 'V' = Loran-C blink or SNR warning, or general warning flag for other navigation systems when a reliable fix is not available
  char Status2;           //!< Status of the frame: 'A' = Data valid or not used ; 'V' = Loran-C cycle lock warning flag
  uint32_t Magnitude;     //!< Magnitude of the cross-track error, nautical miles (divide by 10^2 to get the real error)
  char DirectionToSteer;  //!< Direction to steer: 'L' = Left ; 'R' = Right
  char FAAmode;           //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_XTEdata;

//-----------------------------------------------------------------------------

/*! @brief XTR (Cross-Track Error, Dead Reckoning) sentence fields extraction structure
 * Format: $--XTR,<Magnitude:x.x>,<L/R>,N*<CheckSum>
 * Magnitude of the dead reckoned position error perpendicular to the track line and direction to steer
 */
typedef struct NMEA0183_XTRdata
{
  uint32_t Magnitude;     //!< Magnitude of the cross-track error, nautical miles (divide by 10^2 to get the real error)
  char DirectionToSteer;  //!< Direction to steer: 'L' = Left ; 'R' = Right
} NMEA0183_XTRdata;

//-----------------------------------------------------------------------------

/*! @brief ZFO (UTC & Time from Origin Waypoint) or ZTG (UTC & Time to Destination Waypoint) sentence fields extraction structure
 * Format: $--ZFO,<hhmmss.zzz>,<hhmmss.zzz>,<OriginID>*<CheckSum>
 * Format: $--ZTG,<hhmmss.zzz>,<hhmmss.zzz>,<DestID>*<CheckSum>
 * UTC of the observation and the time elapsed since the origin waypoint (ZFO) or the time to go to the destination waypoint (ZTG)
 */
typedef struct NMEA0183_ZTxdata
{
  NMEA0183_Time Time;     //!< UTC time of the observation
  NMEA0183_Time Duration; //!< Elapsed time from the origin (ZFO) or time to go to the destination (ZTG)
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Origin waypoint ID (ZFO) or destination waypoint ID (ZTG)
} NMEA0183_ZTxdata;

//-----------------------------------------------------------------------------

//*****************************************************************************

//! NMEA0183 decoded values buffer
typedef struct NMEA0183_DecodedData
{
  eNMEA0183_TalkerID TalkerID;      //!< This is the talker ID of the last decoded frame
  eNMEA0183_SentencesID SentenceID; //!< This is the sentence ID of the last decoded frame
  bool ParseIsValid;                //!< 'true' to indicate that the parsing of the frame is valid else 'false'
  union
  {
#ifdef NMEA0183_DECODE_AAM
    NMEA0183_AAMdata AAM;                   //!< AAM (Waypoint Arrival Alarm) extracted. Use if 'SentenceID' = NMEA0183_AAM
#endif
#ifdef NMEA0183_DECODE_ACK
    NMEA0183_ACKdata ACK;                   //!< ACK (Alarm Acknowledgment) extracted. Use if 'SentenceID' = NMEA0183_ACK
#endif
#ifdef NMEA0183_DECODE_ALM
    NMEA0183_ALMdata ALM;                   //!< ALM (GPS Almanac Data) extracted. Use if 'SentenceID' = NMEA0183_ALM
#endif
#ifdef NMEA0183_DECODE_ALR
    NMEA0183_ALRdata ALR;                   //!< ALR (Set Alarm State) extracted. Use if 'SentenceID' = NMEA0183_ALR
#endif
#ifdef NMEA0183_DECODE_APB
    NMEA0183_APBdata APB;                   //!< APB (Heading/Track Controller (Autopilot) Sentence "B") extracted. Use if 'SentenceID' = NMEA0183_APB
#endif
#ifdef NMEA0183_DECODE_BEC
    NMEA0183_BECdata BEC;                   //!< BEC (Bearing and distance to waypoint - dead reckoning) extracted. Use if 'SentenceID' = NMEA0183_BEC
#endif
#ifdef NMEA0183_DECODE_BOD
    NMEA0183_BODdata BOD;                   //!< BOD (Bearing - Origin to Destination) extracted. Use if 'SentenceID' = NMEA0183_BOD
#endif
#ifdef NMEA0183_DECODE_BWC
    NMEA0183_BWxdata BWC;                   //!< BWC (Bearing and Distance to Waypoint - Great Circle) extracted. Use if 'SentenceID' = NMEA0183_BWC
#endif
#ifdef NMEA0183_DECODE_BWR
    NMEA0183_BWxdata BWR;                   //!< BWR (Bearing and Distance to Waypoint - Rhumb Line) extracted. Use if 'SentenceID' = NMEA0183_BWR
#endif
#ifdef NMEA0183_DECODE_BWW
    NMEA0183_BWWdata BWW;                   //!< BWW (Bearing - Waypoint to Waypoint) extracted. Use if 'SentenceID' = NMEA0183_BWW
#endif
#ifdef NMEA0183_DECODE_DBK
    NMEA0183_DBxdata DBK;                   //!< DBK (Depth Below Keel) extracted. Use if 'SentenceID' = NMEA0183_DBK
#endif
#ifdef NMEA0183_DECODE_DBS
    NMEA0183_DBxdata DBS;                   //!< DBS (Depth Below Surface) extracted. Use if 'SentenceID' = NMEA0183_DBS
#endif
#ifdef NMEA0183_DECODE_DBT
    NMEA0183_DBxdata DBT;                   //!< DBT (Depth Below Transducer) extracted. Use if 'SentenceID' = NMEA0183_DBT
#endif
#ifdef NMEA0183_DECODE_DPT
    NMEA0183_DPTdata DPT;                   //!< DPT (Depth) extracted. Use if 'SentenceID' = NMEA0183_DPT
#endif
#ifdef NMEA0183_DECODE_DTM
    NMEA0183_DTMdata DTM;                   //!< DTM (Datum Reference) extracted. Use if 'SentenceID' = NMEA0183_DTM
#endif
#ifdef NMEA0183_DECODE_FSI
    NMEA0183_FSIdata FSI;                   //!< FSI (Frequency Set Information) extracted. Use if 'SentenceID' = NMEA0183_FSI
#endif
#ifdef NMEA0183_DECODE_GBS
    NMEA0183_GBSdata GBS;                   //!< GBS (GNSS Satellite Fault Detection) extracted. Use if 'SentenceID' = NMEA0183_GBS
#endif
#ifdef NMEA0183_DECODE_GGA
    NMEA0183_GGAdata GGA;                   //!< GGA (Global positioning system fixed data) extracted. Use if 'SentenceID' = NMEA0183_GGA
#endif
#ifdef NMEA0183_DECODE_GLL
    NMEA0183_GLLdata GLL;                   //!< GLL (Geographic Position - Latitude/Longitude) extracted. Use if 'SentenceID' = NMEA0183_GLL
#endif
#ifdef NMEA0183_DECODE_GNS
    NMEA0183_GNSdata GNS;                   //!< GNS (GNSS Fix Data) extracted. Use if 'SentenceID' = NMEA0183_GNS
#endif
#ifdef NMEA0183_DECODE_GRS
    NMEA0183_GRSdata GRS;                   //!< GRS (GNSS Range Residuals) extracted. Use if 'SentenceID' = NMEA0183_GRS
#endif
#ifdef NMEA0183_DECODE_GSA
    NMEA0183_GSAdata GSA;                   //!< GSA (GNSS DOP and Active Satellites) extracted. Use if 'SentenceID' = NMEA0183_GSA
#endif
#ifdef NMEA0183_DECODE_GST
    NMEA0183_GSTdata GST;                   //!< GST (GNSS Pseudorange Error Statistics) extracted. Use if 'SentenceID' = NMEA0183_GST
#endif
#ifdef NMEA0183_DECODE_GSV
    NMEA0183_GSVdata GSV;                   //!< GSV (GNSS Satellites in View) extracted. Use if 'SentenceID' = NMEA0183_GSV
#endif
#ifdef NMEA0183_DECODE_HDG
    NMEA0183_HDGdata HDG;                   //!< HDG (Heading - Deviation and Variation) extracted. Use if 'SentenceID' = NMEA0183_HDG
#endif
#ifdef NMEA0183_DECODE_HDM
    NMEA0183_HDMdata HDM;                   //!< HDM (Heading - Magnetic) extracted. Use if 'SentenceID' = NMEA0183_HDM
#endif
#ifdef NMEA0183_DECODE_HDT
    NMEA0183_HDTdata HDT;                   //!< HDT (Heading - True) extracted. Use if 'SentenceID' = NMEA0183_HDT
#endif
#ifdef NMEA0183_DECODE_HSC
    NMEA0183_HSCdata HSC;                   //!< HSC (Heading Steering Command) extracted. Use if 'SentenceID' = NMEA0183_HSC
#endif
#ifdef NMEA0183_DECODE_MDA
    NMEA0183_MDAdata MDA;                   //!< MDA (Meteorological Composite) extracted. Use if 'SentenceID' = NMEA0183_MDA
#endif
#ifdef NMEA0183_DECODE_MTW
    NMEA0183_MTWdata MTW;                   //!< MTW (Water Temperature) extracted. Use if 'SentenceID' = NMEA0183_MTW
#endif
#ifdef NMEA0183_DECODE_MWD
    NMEA0183_MWDdata MWD;                   //!< MWD (Wind Direction & Speed) extracted. Use if 'SentenceID' = NMEA0183_MWD
#endif
#ifdef NMEA0183_DECODE_MWV
    NMEA0183_MWVdata MWV;                   //!< MWV (Wind Speed and Angle) extracted. Use if 'SentenceID' = NMEA0183_MWV
#endif
#ifdef NMEA0183_DECODE_RMB
    NMEA0183_RMBdata RMB;                   //!< RMB (Recommended Minimum Navigation Information) extracted. Use if 'SentenceID' = NMEA0183_RMB
#endif
#ifdef NMEA0183_DECODE_RMC
    NMEA0183_RMCdata RMC;                   //!< RMC (Recommended Minimum sentence C) extracted. Use if 'SentenceID' = NMEA0183_RMC
#endif
#ifdef NMEA0183_DECODE_ROT
    NMEA0183_ROTdata ROT;                   //!< ROT (Rate Of Turn) extracted. Use if 'SentenceID' = NMEA0183_ROT
#endif
#ifdef NMEA0183_DECODE_RPM
    NMEA0183_RPMdata RPM;                   //!< RPM (Revolutions) extracted. Use if 'SentenceID' = NMEA0183_RPM
#endif
#ifdef NMEA0183_DECODE_RSA
    NMEA0183_RSAdata RSA;                   //!< RSA (Rudder Sensor Angle) extracted. Use if 'SentenceID' = NMEA0183_RSA
#endif
#ifdef NMEA0183_DECODE_THS
    NMEA0183_THSdata THS;                   //!< THS (True Heading and Status) extracted. Use if 'SentenceID' = NMEA0183_THS
#endif
#ifdef NMEA0183_DECODE_TXT
    NMEA0183_TXTdata TXT;                   //!< TXT (Text Transmission) extracted. Use if 'SentenceID' = NMEA0183_TXT
#endif
#ifdef NMEA0183_DECODE_VBW
    NMEA0183_VBWdata VBW;                   //!< VBW (Dual Ground/Water Speed) extracted. Use if 'SentenceID' = NMEA0183_VBW
#endif
#ifdef NMEA0183_DECODE_VDM
    NMEA0183_VDxdata VDM;                   //!< VDM (AIS VHF Data-Link Message (received from other vessels)) extracted. Use if 'SentenceID' = NMEA0183_VDM
#endif
#ifdef NMEA0183_DECODE_VDO
    NMEA0183_VDxdata VDO;                   //!< VDO (AIS VHF Data-Link Own-Vessel Report) extracted. Use if 'SentenceID' = NMEA0183_VDO
#endif
#ifdef NMEA0183_DECODE_VDR
    NMEA0183_VDRdata VDR;                   //!< VDR (Set and Drift) extracted. Use if 'SentenceID' = NMEA0183_VDR
#endif
#ifdef NMEA0183_DECODE_VHW
    NMEA0183_VHWdata VHW;                   //!< VHW (Water Speed and Heading) extracted. Use if 'SentenceID' = NMEA0183_VHW
#endif
#ifdef NMEA0183_DECODE_VLW
    NMEA0183_VLWdata VLW;                   //!< VLW (Distance Traveled through Water) extracted. Use if 'SentenceID' = NMEA0183_VLW
#endif
#ifdef NMEA0183_DECODE_VPW
    NMEA0183_VPWdata VPW;                   //!< VPW (Speed - Measured Parallel to Wind) extracted. Use if 'SentenceID' = NMEA0183_VPW
#endif
#ifdef NMEA0183_DECODE_VTG
    NMEA0183_VTGdata VTG;                   //!< VTG (Course Over Ground and Ground Speed) extracted. Use if 'SentenceID' = NMEA0183_VTG
#endif
#ifdef NMEA0183_DECODE_VWR
    NMEA0183_VWRdata VWR;                   //!< VWR (Relative Wind Speed and Angle) extracted. Use if 'SentenceID' = NMEA0183_VWR
#endif
#ifdef NMEA0183_DECODE_WPL
    NMEA0183_WPLdata WPL;                   //!< WPL (Waypoint Location) extracted. Use if 'SentenceID' = NMEA0183_WPL
#endif
#ifdef NMEA0183_DECODE_XDR
    NMEA0183_XDRdata XDR;                   //!< XDR (Transducer Measurements) extracted. Use if 'SentenceID' = NMEA0183_XDR
#endif
#ifdef NMEA0183_DECODE_XTE
    NMEA0183_XTEdata XTE;                   //!< XTE (Cross-Track Error, Measured) extracted. Use if 'SentenceID' = NMEA0183_XTE
#endif
#ifdef NMEA0183_DECODE_XTR
    NMEA0183_XTRdata XTR;                   //!< XTR (Cross-Track Error, Dead Reckoning) extracted. Use if 'SentenceID' = NMEA0183_XTR
#endif
#ifdef NMEA0183_DECODE_ZDA
    NMEA0183_ZDAdata ZDA;                   //!< ZDA (Time & Date) extracted. Use if 'SentenceID' = NMEA0183_ZDA
#endif
#ifdef NMEA0183_DECODE_ZFO
    NMEA0183_ZTxdata ZFO;                   //!< ZFO (UTC & Time from Origin Waypoint) extracted. Use if 'SentenceID' = NMEA0183_ZFO
#endif
#ifdef NMEA0183_DECODE_ZTG
    NMEA0183_ZTxdata ZTG;                   //!< ZTG (UTC & Time to Destination Waypoint) extracted. Use if 'SentenceID' = NMEA0183_ZTG
#endif
    char Frame[NMEA0183_FRAME_BUFFER_SIZE]; //!< Raw of the frame. This is the default result of an unknown sentence
  };
} NMEA0183_DecodedData;

//-----------------------------------------------------------------------------





//********************************************************************************************************************
// NMEA0183 decoder API
//********************************************************************************************************************

//! Decoder state enumerator
typedef enum
{
  NMEA0183_WAIT_START, //!< Wait for a '$' character
  NMEA0183_ACCUMULATE, //!< The buffer is accumulating frame characters
  NMEA0183_TO_PROCESS, //!< The frame needs to be processed
  NMEA0183_IN_PROCESS, //!< The frame is currently processed
} eNMEA0183_State;

//-----------------------------------------------------------------------------


typedef struct NMEA0183_InputBuffer NMEA0183_DecodeInput; //!< Type definition of the NMEA0183 decoder

//! NMEA0183 Input buffer
struct NMEA0183_InputBuffer
{
  //--- Frame buffer ---
  size_t BufferPos;                          //!< Position in the buffer
  char RawFrame[NMEA0183_FRAME_BUFFER_SIZE]; //!< Raw buffer with the frame to be processed (with a '\0' terminal when the frame is ready to process)
  bool Overflow;                             //!< 'true' if the frame is longer than the buffer: it will not be decoded
  eNMEA0183_State State;                     //!< Indicate the state of the frame

  //--- CRC ---
  uint8_t CurrCalcCRC;                       //!< CRC currently calculated
  char CRC[2];                               //!< CRC from the frame
  size_t PosCRC;                             //!< If <2 then the frame character is for CRC else for frame buffer (2 at the end of a frame that has its two CRC characters)
};

//-----------------------------------------------------------------------------


#ifdef NMEA0183_USE_INPUT_BUFFER
/*! @brief Initialize GPS pins and port
 *
 * @param[in] *pDecoder Is the decode input to initialize
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT Init_NMEA0183(NMEA0183_DecodeInput* pDecoder);

//-----------------------------------------------------------------------------


/*! @brief Add NMEA0183 received frame character data
 *
 * @param[in] *pDecoder Is the decode input to use
 * @param[in] data Is the char to add to input data buffer
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_AddReceivedCharacter(NMEA0183_DecodeInput* pDecoder, char data);

/*! @brief Get decoder state
 *
 * @param[in] *pDecoder Is the decode input to use
 * @return Returns an #eNMEA0183_State value enum
 */
eNMEA0183_State NMEA0183_GetDecoderState(NMEA0183_DecodeInput* pDecoder);

/*! @brief Is a frame ready to process?
 *
 * @param[in] *pDecoder Is the decode input to use
 * @return Returns 'true' if a frame is ready to process else 'false'
 */
bool NMEA0183_IsFrameReadyToProcess(NMEA0183_DecodeInput* pDecoder);

/*! @brief Process the NMEA0183 frame (used with the decode structure)
 *
 * @param[in] *pDecoder Is the decode input to use
 * @param[out] *pData Is the decoded data
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_ProcessFrame(NMEA0183_DecodeInput* pDecoder, NMEA0183_DecodedData* pData);
#endif
//-----------------------------------------------------------------------------


/*! @brief Process the NMEA0183 frame string line
 *
 * This function can be used alone without using the NMEA0183_DecodeInput structure
 * This function process a whole NMEA0183 line at once (from '$' to the char before the \r or \n terminal, they are accepted at the end)
 * @param[in] *string Is the frame string (with '\0' terminal) to process
 * @param[out] *pData Is the decoded data
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_ProcessLine(const char* string, NMEA0183_DecodedData* pData);

//********************************************************************************************************************





//********************************************************************************************************************
// NMEA0183 tools API
//********************************************************************************************************************
/*! @brief Convert a year of 2 digits to a full year
 *
 * The year of the RMC sentence has 2 digits: the years 80 to 99 are 1980 to 1999 (the GPS time began in 1980) and 00 to 79 are 2000 to 2079
 * @param[in] year Is the year to convert. A year of 100 or more is returned as is (full year or NMEA0183_NO_VALUE)
 * @return Returns the full year
 */
uint16_t NMEA0183_YearToFullYear(uint16_t year);

#if defined(NMEA0183_DECODE_VDM) || defined(NMEA0183_DECODE_VDO)
/*! @brief Get bits of the payload of a VDM or VDO sentence (AIS message)
 *
 * The payload is in 6-bit ASCII armoring: the first bit of the AIS message is the bit 0. The bits after the end of the payload are read as 0
 * The type of the AIS message is NMEA0183_VDMgetBits(&VDM, 0, 6), and the MMSI of the source is NMEA0183_VDMgetBits(&VDM, 8, 30)
 * @param[in] *pVDx Is the VDM or VDO data decoded
 * @param[in] bitOffset Is the position of the first bit to extract in the message
 * @param[in] bitCount Is the count of bits to extract (1 to 32, the bits above are not extracted)
 * @return Returns the bits extracted (unsigned, the first bit is the most significant)
 */
uint32_t NMEA0183_VDMgetBits(const NMEA0183_VDxdata* pVDx, uint16_t bitOffset, uint8_t bitCount);
#endif

#ifdef NMEA0183_FLOAT_BASED_TOOLS

//! Latitude/Longitude in degree + minute coordinate structure
//! A coordinate south or west is negative: the Degree is negative and the Minute positive (-61 deg 7.788' = -61.1298 deg). A coordinate between -1 and 0 degree has a Degree of 0, the sign is then on the Minute (0 deg -30' = -0.5 deg)
typedef struct NMEA0183_DegreeMinute
{
    int16_t Degree; //!< Degree (Latitude: -90 (S) to 90 (N), Longitude: -180 (W) to 180 (E))
    double Minute;  //!< Minute with decimal (negative only if the Degree is 0 and the coordinate is negative)
} NMEA0183_DegreeMinute;

typedef NMEA0183_DegreeMinute NMEA0183_DMm; //! Alias definition

//-----------------------------------------------------------------------------

//! Latitude/Longitude in degree + minute + seconds coordinate structure
//! A coordinate south or west is negative: the Degree is negative, the Minute and the Seconds positive. When the Degree is 0 the sign is on the Minute, and when the Minute is also 0 it is on the Seconds
typedef struct NMEA0183_DegreeMinuteSeconds
{
    int16_t Degree; //!< Degree (Latitude: -90 (S) to 90 (N), Longitude: -180 (W) to 180 (E))
    int8_t Minute;  //!< Minute (0 to 59, negative only if the Degree is 0 and the coordinate is negative)
    double Seconds; //!< Seconds with decimal (negative only if the Degree and the Minute are 0 and the coordinate is negative)
} NMEA0183_DegreeMinuteSeconds;

typedef NMEA0183_DegreeMinuteSeconds NMEA0183_DMS; //! Alias definition

//********************************************************************************************************************



/*! @brief Convert coordinate to degree (D.d)
 *
 * The result is negative for the south ('S') and the west ('W')
 * @param[in] *pCoordinate Is the coordinate to convert
 * @param[out] *pDegree Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_CoordinateToDegree(NMEA0183_Coordinate* pCoordinate, double* pDegree);

/*! @brief Convert coordinate to degree minute (D M.m)
 *
 * The degree is negative for the south ('S') and the west ('W'); a coordinate between -1 and 0 degree has a degree of 0 and a negative minute
 * @param[in] *pCoordinate Is the coordinate to convert
 * @param[out] *pDegMinute Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_CoordinateToDegreeMinute(NMEA0183_Coordinate* pCoordinate, NMEA0183_DegreeMinute* pDegMinute);

/*! @brief Convert coordinate to degree minute seconds (D M S.s)
 *
 * The degree is negative for the south ('S') and the west ('W'); a coordinate between -1 and 0 degree has a degree of 0 and a negative minute (or a negative seconds if the minute is 0)
 * @param[in] *pCoordinate Is the coordinate to convert
 * @param[out] *pDegMinSec Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_CoordinateToDegreeMinuteSeconds(NMEA0183_Coordinate* pCoordinate, NMEA0183_DegreeMinuteSeconds* pDegMinSec);

//-----------------------------------------------------------------------------


/*! @brief Convert degree (D.d) to degree minute (D M.m)
 *
 * @param[in] degree Is the degree to convert
 * @param[out] *pDegMinute Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_DegreeToDegreeMinute(double degree, NMEA0183_DegreeMinute* pDegMinute);

/*! @brief Convert degree (D.d) to degree minute seconds (D M S.s)
 *
 * @param[in] degree Is the degree to convert
 * @param[out] *pDegMinSec Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_DegreeToDegreeMinuteSeconds(double degree, NMEA0183_DegreeMinuteSeconds* pDegMinSec);

/*! @brief Convert degree minute (D M.m) to degree (D.d)
 *
 * @param[in] *pDegMinute Is the degree minute to convert
 * @param[out] *pDegree Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_DegreeMinuteToDegree(NMEA0183_DegreeMinute* pDegMinute, double* pDegree);

/*! @brief Convert degree minute (D M.m) to degree minute seconds (D M S.s)
 *
 * @param[in] *pDegMinute Is the degree minute to convert
 * @param[out] *pDegMinSec Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_DegreeMinuteToDegreeMinuteSeconds(NMEA0183_DegreeMinute* pDegMinute, NMEA0183_DegreeMinuteSeconds* pDegMinSec);

/*! @brief Convert degree minute seconds (D M S.s) to degree (D.d)
 *
 * @param[in] *pDegMinSec Is the degree minute seconds to convert
 * @param[out] *pDegree Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_DegreeMinuteSecondsToDegree(NMEA0183_DegreeMinuteSeconds* pDegMinSec, double* pDegree);

/*! @brief Convert degree minute seconds (D M S.s) to degree minute (D M.m)
 *
 * @param[in] *pDegMinSec Is the degree minute seconds to convert
 * @param[out] *pDegMinute Is where the coordinate converted will be stored
 * @return Returns an #eERRORRESULT value enum
 */
eERRORRESULT NMEA0183_DegreeMinuteSecondsToDegreeMinute(NMEA0183_DegreeMinuteSeconds* pDegMinSec, NMEA0183_DegreeMinute* pDegMinute);
#endif

//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif
//-----------------------------------------------------------------------------
#endif /* NMEA0183_LIB_H_ */