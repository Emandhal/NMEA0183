/*!*****************************************************************************
 * @file    NMEA0183.h
 * @author  Fabien 'Emandhal' MAILLY
 * @version 1.4.0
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
 * 1.4.0    Add the other sentences not recommended for new designs (NMEA, 10/2008): APA, BER, BPI, DRU, GDA, GDF, GDP, HCC, HCD, HVD, HVM, IMA, MHU, MMB, MTA, MWH, MWS,
 *          Rnn, SGD, SNC, SPS, SSF, STC, STR, SYS, TEC, VCD, VPE, VTA, VTI, VWE, VWT, WDC, WDR, WFM, WNR, YWP, YWS, ZCD, ZEV, ZFI, ZLZ, ZPI, ZTA, ZTE, ZTI, ZWP and ZZU
 * 1.3.0    Add, from the manuals of manufacturers: ACF, ACG, ACM, ACN, AID, ALA, ALC, ALF, ARC, ASN, CBR, DDC, DLM, DOR, EVE, FIR, GFA, HBT, MEB, NRM, NRX, POS and TTD
 *          Add the sentences ABM, BBM, DCN, DSC, DSE, DSI, DSR, GLC, GMP, LCD, MLA and RMA of NMEA 0183 v3.01, RLM (NMEA 4.11), and the sentences of the obsolete
 *          navigation systems: GTD, GLA, GLF, GLP, SBK, SCD, SCY, SDB, SGR, SIU, SLC, SNU (Loran-C), GOA, GOF, GOP, OLN, OLW, OMP, ONZ (Omega), GXA, GXF, GXP, TEP, TGA,
 *          TIF, TRF, TRP and TRS (Transit). The AIS messages of the VDM and VDO sentences are assembled and decoded when NMEA0183_USE_AIS is defined
 *          Merge the files NMEA0183_AIS.h and NMEA0183_AIS.cpp (AIS messages 1 to 28) in NMEA0183.h and NMEA0183.cpp: option NMEA0183_USE_AIS in Conf_NMEA0183.h
 *          Add the standard sentences of NMEA 0183 v3.01: ABK, ACA, ACS, AIR, CUR, HMR, HMS, HTC, HTD, LR1, LR2, LR3, LRF, LRI, MSK, MSS, OSD, RSD, RTE, SFI, SSD, STN, TLB, TLL, TTM, TUT, VSD, WCV, WNC, ZDL
 *          Accept the WCV without mode, the TTM without time and acquisition, and add the sentence status flag of the HSC and FSI sentences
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
#define NMEA0183_END_CR_DELIMITER               '\r'   //!< Carriage return - End of sentence delimiter
#define NMEA0183_END_LF_DELIMITER               '\n'   //!< Line feed - End of sentence delimiter
#define NMEA0183_START_DELIMITER                '$'    //!< Start of Parametric sentence delimiter
#define NMEA0183_CHECKSUM_DELIMITER             '*'    //!< Checksum field delimiter
#define NMEA0183_FIELD_DELIMITER                ','    //!< Field delimiter
#define NMEA0183_START_ENCAPSULATION_DELIMITER  '!'    //!< Start of Encapsulation sentence delimiter
#define NMEA0183_RESERVED_BACKSLASH_DELIMITER   '\\'   //!< Reserved for future use
#define NMEA0183_CHAR_HEX_DELIMITER             '^'    //!< Code delimiter for HEX representation of ISO 8859-1 characters
#define NMEA0183_RESERVED_TILDE_DELIMITER       '~'    //!< Reserved for future use
#define NMEA0183_RESERVED_DEL_DELIMITER         '\x7F' //!< Reserved for future use

//-----------------------------------------------------------------------------

#define NMEA0183_FRAME_BUFFER_SIZE  ( 82+1 )       //!< NMEA0183 frame buffer size (According to NMEA 3.01)
#define NMEA0183_NO_VALUE     ( 0xFFFFFFFF )       //!< No value or value in error (unsigned values: it is cast to the type of the field, 0xFF, 0xFFFF...)
#define NMEA0183_NO_VALUE_S32 ( -2147483647L - 1 ) //!< No value of a signed 32-bit value (int32_t)
#define NMEA0183_NO_VALUE_S16 ( -32767 - 1 )       //!< No value of a signed 16-bit value (int16_t)
#define NMEA0183_NO_VALUE_S8  ( -127 - 1 )         //!< No value of a signed 8-bit value (int8_t)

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
#ifdef NMEA0183_DECODE_ABK
  NMEA0183_ABK = NMEA0183_SENTENCE_ID('A', 'B', 'K'), //!< UAIS Addressed and Binary Broadcast Acknowledgement
#endif
#ifdef NMEA0183_DECODE_ABM
  NMEA0183_ABM = NMEA0183_SENTENCE_ID('A', 'B', 'M'), //!< UAIS Addressed Binary and Safety Related Message
#endif
#ifdef NMEA0183_DECODE_ACA
  NMEA0183_ACA = NMEA0183_SENTENCE_ID('A', 'C', 'A'), //!< AIS Regional Channel Assignment Message
#endif
#ifdef NMEA0183_DECODE_ACF
  NMEA0183_ACF = NMEA0183_SENTENCE_ID('A', 'C', 'F'), //!< General AtoN Station Configuration Command
#endif
#ifdef NMEA0183_DECODE_ACG
  NMEA0183_ACG = NMEA0183_SENTENCE_ID('A', 'C', 'G'), //!< Extended General AtoN Station Configuration Command
#endif
#ifdef NMEA0183_DECODE_ACK
  NMEA0183_ACK = NMEA0183_SENTENCE_ID('A', 'C', 'K'), //!< Alarm Acknowledgment
#endif
#ifdef NMEA0183_DECODE_ACM
  NMEA0183_ACM = NMEA0183_SENTENCE_ID('A', 'C', 'M'), //!< AIS Base Station Addressed Channel Management Command
#endif
#ifdef NMEA0183_DECODE_ACN
  NMEA0183_ACN = NMEA0183_SENTENCE_ID('A', 'C', 'N'), //!< Alert Command
#endif
#ifdef NMEA0183_DECODE_ACS
  NMEA0183_ACS = NMEA0183_SENTENCE_ID('A', 'C', 'S'), //!< AIS Channel Management Information Source
#endif
#ifdef NMEA0183_DECODE_AID
  NMEA0183_AID = NMEA0183_SENTENCE_ID('A', 'I', 'D'), //!< AtoN Identification Configuration Command
#endif
#ifdef NMEA0183_DECODE_AIR
  NMEA0183_AIR = NMEA0183_SENTENCE_ID('A', 'I', 'R'), //!< AIS Interrogation Request
#endif
#ifdef NMEA0183_DECODE_ALA
  NMEA0183_ALA = NMEA0183_SENTENCE_ID('A', 'L', 'A'), //!< Set Detail Alarm Condition
#endif
#ifdef NMEA0183_DECODE_ALC
  NMEA0183_ALC = NMEA0183_SENTENCE_ID('A', 'L', 'C'), //!< Cyclic Alert List
#endif
#ifdef NMEA0183_DECODE_ALF
  NMEA0183_ALF = NMEA0183_SENTENCE_ID('A', 'L', 'F'), //!< Alert Sentence
#endif
#ifdef NMEA0183_DECODE_ALM
  NMEA0183_ALM = NMEA0183_SENTENCE_ID('A', 'L', 'M'), //!< GPS Almanac Data
#endif
#ifdef NMEA0183_DECODE_ALR
  NMEA0183_ALR = NMEA0183_SENTENCE_ID('A', 'L', 'R'), //!< Set Alarm State
#endif
#ifdef NMEA0183_DECODE_APA
  NMEA0183_APA = NMEA0183_SENTENCE_ID('A', 'P', 'A'), //!< Autopilot Sentence "A"
#endif
#ifdef NMEA0183_DECODE_APB
  NMEA0183_APB = NMEA0183_SENTENCE_ID('A', 'P', 'B'), //!< Heading/Track Controller (Autopilot) Sentence "B"
#endif
#ifdef NMEA0183_DECODE_ARC
  NMEA0183_ARC = NMEA0183_SENTENCE_ID('A', 'R', 'C'), //!< Alert Command Refused
#endif
#ifdef NMEA0183_DECODE_ASN
  NMEA0183_ASN = NMEA0183_SENTENCE_ID('A', 'S', 'N'), //!< AIS Base Station Broadcast of Assignment Command
#endif
#ifdef NMEA0183_DECODE_BBM
  NMEA0183_BBM = NMEA0183_SENTENCE_ID('B', 'B', 'M'), //!< UAIS Broadcast Binary Message
#endif
#ifdef NMEA0183_DECODE_BEC
  NMEA0183_BEC = NMEA0183_SENTENCE_ID('B', 'E', 'C'), //!< Bearing and distance to waypoint - dead reckoning
#endif
#ifdef NMEA0183_DECODE_BER
  NMEA0183_BER = NMEA0183_SENTENCE_ID('B', 'E', 'R'), //!< Bearing and Distance to Waypoint, Dead Reckoning, Rhumb Line
#endif
#ifdef NMEA0183_DECODE_BOD
  NMEA0183_BOD = NMEA0183_SENTENCE_ID('B', 'O', 'D'), //!< Bearing - Origin to Destination
#endif
#ifdef NMEA0183_DECODE_BPI
  NMEA0183_BPI = NMEA0183_SENTENCE_ID('B', 'P', 'I'), //!< Bearing and Distance to Point of Interest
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
#ifdef NMEA0183_DECODE_CBR
  NMEA0183_CBR = NMEA0183_SENTENCE_ID('C', 'B', 'R'), //!< Configure Broadcast Rates for AIS AtoN Station Message Command
#endif
#ifdef NMEA0183_DECODE_CUR
  NMEA0183_CUR = NMEA0183_SENTENCE_ID('C', 'U', 'R'), //!< Water Current Layer - Multi-layer Water Current Data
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
#ifdef NMEA0183_DECODE_DCN
  NMEA0183_DCN = NMEA0183_SENTENCE_ID('D', 'C', 'N'), //!< Decca Position
#endif
#ifdef NMEA0183_DECODE_DDC
  NMEA0183_DDC = NMEA0183_SENTENCE_ID('D', 'D', 'C'), //!< Display Dimming Control
#endif
#ifdef NMEA0183_DECODE_DLM
  NMEA0183_DLM = NMEA0183_SENTENCE_ID('D', 'L', 'M'), //!< Data Link Management Slot Allocations for Base Station Command
#endif
#ifdef NMEA0183_DECODE_DOR
  NMEA0183_DOR = NMEA0183_SENTENCE_ID('D', 'O', 'R'), //!< Door Status Detection
#endif
#ifdef NMEA0183_DECODE_DPT
  NMEA0183_DPT = NMEA0183_SENTENCE_ID('D', 'P', 'T'), //!< Depth
#endif
#ifdef NMEA0183_DECODE_DRU
  NMEA0183_DRU = NMEA0183_SENTENCE_ID('D', 'R', 'U'), //!< Dual Doppler Auxiliary Data
#endif
#ifdef NMEA0183_DECODE_DSC
  NMEA0183_DSC = NMEA0183_SENTENCE_ID('D', 'S', 'C'), //!< Digital Selective Calling Information
#endif
#ifdef NMEA0183_DECODE_DSE
  NMEA0183_DSE = NMEA0183_SENTENCE_ID('D', 'S', 'E'), //!< Expanded Digital Selective Calling
#endif
#ifdef NMEA0183_DECODE_DSI
  NMEA0183_DSI = NMEA0183_SENTENCE_ID('D', 'S', 'I'), //!< DSC Transponder Initialize
#endif
#ifdef NMEA0183_DECODE_DSR
  NMEA0183_DSR = NMEA0183_SENTENCE_ID('D', 'S', 'R'), //!< DSC Transponder Response
#endif
#ifdef NMEA0183_DECODE_DTM
  NMEA0183_DTM = NMEA0183_SENTENCE_ID('D', 'T', 'M'), //!< Datum Reference
#endif
#ifdef NMEA0183_DECODE_EVE
  NMEA0183_EVE = NMEA0183_SENTENCE_ID('E', 'V', 'E'), //!< General Event Message
#endif
#ifdef NMEA0183_DECODE_FIR
  NMEA0183_FIR = NMEA0183_SENTENCE_ID('F', 'I', 'R'), //!< Fire Detection
#endif
#ifdef NMEA0183_DECODE_FSI
  NMEA0183_FSI = NMEA0183_SENTENCE_ID('F', 'S', 'I'), //!< Frequency Set Information
#endif
#ifdef NMEA0183_DECODE_GBS
  NMEA0183_GBS = NMEA0183_SENTENCE_ID('G', 'B', 'S'), //!< GNSS Satellite Fault Detection
#endif
#ifdef NMEA0183_DECODE_GDA
  NMEA0183_GDA = NMEA0183_SENTENCE_ID('G', 'D', 'A'), //!< Dead Reckoning, Past Position and Time at Waypoint
#endif
#ifdef NMEA0183_DECODE_GDF
  NMEA0183_GDF = NMEA0183_SENTENCE_ID('G', 'D', 'F'), //!< Dead Reckoning, Predicted Position and Time at Waypoint
#endif
#ifdef NMEA0183_DECODE_GDP
  NMEA0183_GDP = NMEA0183_SENTENCE_ID('G', 'D', 'P'), //!< Dead Reckoning, Present Position and Time at Waypoint
#endif
#ifdef NMEA0183_DECODE_GFA
  NMEA0183_GFA = NMEA0183_SENTENCE_ID('G', 'F', 'A'), //!< GNSS Fix Accuracy and Integrity
#endif
#ifdef NMEA0183_DECODE_GGA
  NMEA0183_GGA = NMEA0183_SENTENCE_ID('G', 'G', 'A'), //!< Global positioning system fixed data
#endif
#ifdef NMEA0183_DECODE_GLA
  NMEA0183_GLA = NMEA0183_SENTENCE_ID('G', 'L', 'A'), //!< Position Fix of a Loran-C or Omega Receiver (GLA)
#endif
#ifdef NMEA0183_DECODE_GLC
  NMEA0183_GLC = NMEA0183_SENTENCE_ID('G', 'L', 'C'), //!< Geographic Position, Loran-C
#endif
#ifdef NMEA0183_DECODE_GLF
  NMEA0183_GLF = NMEA0183_SENTENCE_ID('G', 'L', 'F'), //!< Position Fix of a Loran-C or Omega Receiver (GLF)
#endif
#ifdef NMEA0183_DECODE_GLL
  NMEA0183_GLL = NMEA0183_SENTENCE_ID('G', 'L', 'L'), //!< Geographic Position - Latitude/Longitude
#endif
#ifdef NMEA0183_DECODE_GLP
  NMEA0183_GLP = NMEA0183_SENTENCE_ID('G', 'L', 'P'), //!< Position Fix of a Loran-C or Omega Receiver (GLP)
#endif
#ifdef NMEA0183_DECODE_GMP
  NMEA0183_GMP = NMEA0183_SENTENCE_ID('G', 'M', 'P'), //!< GNSS Map Projection Fix Data
#endif
#ifdef NMEA0183_DECODE_GNS
  NMEA0183_GNS = NMEA0183_SENTENCE_ID('G', 'N', 'S'), //!< GNSS Fix Data
#endif
#ifdef NMEA0183_DECODE_GOA
  NMEA0183_GOA = NMEA0183_SENTENCE_ID('G', 'O', 'A'), //!< Position Fix of a Loran-C or Omega Receiver (GOA)
#endif
#ifdef NMEA0183_DECODE_GOF
  NMEA0183_GOF = NMEA0183_SENTENCE_ID('G', 'O', 'F'), //!< Position Fix of a Loran-C or Omega Receiver (GOF)
#endif
#ifdef NMEA0183_DECODE_GOP
  NMEA0183_GOP = NMEA0183_SENTENCE_ID('G', 'O', 'P'), //!< Position Fix of a Loran-C or Omega Receiver (GOP)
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
#ifdef NMEA0183_DECODE_GTD
  NMEA0183_GTD = NMEA0183_SENTENCE_ID('G', 'T', 'D'), //!< Geographic Position in Loran-C Time Differences
#endif
#ifdef NMEA0183_DECODE_GXA
  NMEA0183_GXA = NMEA0183_SENTENCE_ID('G', 'X', 'A'), //!< Position Fix of a Transit Receiver (GXA)
#endif
#ifdef NMEA0183_DECODE_GXF
  NMEA0183_GXF = NMEA0183_SENTENCE_ID('G', 'X', 'F'), //!< Position Fix of a Transit Receiver (GXF)
#endif
#ifdef NMEA0183_DECODE_GXP
  NMEA0183_GXP = NMEA0183_SENTENCE_ID('G', 'X', 'P'), //!< Position Fix of a Transit Receiver (GXP)
#endif
#ifdef NMEA0183_DECODE_HBT
  NMEA0183_HBT = NMEA0183_SENTENCE_ID('H', 'B', 'T'), //!< Heartbeat Supervision
#endif
#ifdef NMEA0183_DECODE_HCC
  NMEA0183_HCC = NMEA0183_SENTENCE_ID('H', 'C', 'C'), //!< Compass Heading
#endif
#ifdef NMEA0183_DECODE_HCD
  NMEA0183_HCD = NMEA0183_SENTENCE_ID('H', 'C', 'D'), //!< Heading and Deviation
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
#ifdef NMEA0183_DECODE_HMR
  NMEA0183_HMR = NMEA0183_SENTENCE_ID('H', 'M', 'R'), //!< Heading - Monitor Receive
#endif
#ifdef NMEA0183_DECODE_HMS
  NMEA0183_HMS = NMEA0183_SENTENCE_ID('H', 'M', 'S'), //!< Heading - Monitor Set
#endif
#ifdef NMEA0183_DECODE_HSC
  NMEA0183_HSC = NMEA0183_SENTENCE_ID('H', 'S', 'C'), //!< Heading Steering Command
#endif
#ifdef NMEA0183_DECODE_HTC
  NMEA0183_HTC = NMEA0183_SENTENCE_ID('H', 'T', 'C'), //!< Heading/Track Control Command
#endif
#ifdef NMEA0183_DECODE_HTD
  NMEA0183_HTD = NMEA0183_SENTENCE_ID('H', 'T', 'D'), //!< Heading/Track Control Data
#endif
#ifdef NMEA0183_DECODE_HVD
  NMEA0183_HVD = NMEA0183_SENTENCE_ID('H', 'V', 'D'), //!< Magnetic Variation
#endif
#ifdef NMEA0183_DECODE_HVM
  NMEA0183_HVM = NMEA0183_SENTENCE_ID('H', 'V', 'M'), //!< Magnetic Variation
#endif
#ifdef NMEA0183_DECODE_IMA
  NMEA0183_IMA = NMEA0183_SENTENCE_ID('I', 'M', 'A'), //!< Vessel Identification
#endif
#ifdef NMEA0183_DECODE_LCD
  NMEA0183_LCD = NMEA0183_SENTENCE_ID('L', 'C', 'D'), //!< Loran-C Signal Data
#endif
#ifdef NMEA0183_DECODE_LR1
  NMEA0183_LR1 = NMEA0183_SENTENCE_ID('L', 'R', '1'), //!< Long-Range Reply with destination for function request "A"
#endif
#ifdef NMEA0183_DECODE_LR2
  NMEA0183_LR2 = NMEA0183_SENTENCE_ID('L', 'R', '2'), //!< Long-Range Reply for function requests "B", "C", "E" and "F"
#endif
#ifdef NMEA0183_DECODE_LR3
  NMEA0183_LR3 = NMEA0183_SENTENCE_ID('L', 'R', '3'), //!< Long-Range Reply for function request "I", "O", "P", "U" and "W"
#endif
#ifdef NMEA0183_DECODE_LRF
  NMEA0183_LRF = NMEA0183_SENTENCE_ID('L', 'R', 'F'), //!< Long-Range Function
#endif
#ifdef NMEA0183_DECODE_LRI
  NMEA0183_LRI = NMEA0183_SENTENCE_ID('L', 'R', 'I'), //!< Long-Range Interrogation
#endif
#ifdef NMEA0183_DECODE_MDA
  NMEA0183_MDA = NMEA0183_SENTENCE_ID('M', 'D', 'A'), //!< Meteorological Composite
#endif
#ifdef NMEA0183_DECODE_MEB
  NMEA0183_MEB = NMEA0183_SENTENCE_ID('M', 'E', 'B'), //!< Message Input for Broadcast, Command
#endif
#ifdef NMEA0183_DECODE_MHU
  NMEA0183_MHU = NMEA0183_SENTENCE_ID('M', 'H', 'U'), //!< Humidity
#endif
#ifdef NMEA0183_DECODE_MLA
  NMEA0183_MLA = NMEA0183_SENTENCE_ID('M', 'L', 'A'), //!< GLONASS Almanac Data
#endif
#ifdef NMEA0183_DECODE_MMB
  NMEA0183_MMB = NMEA0183_SENTENCE_ID('M', 'M', 'B'), //!< Barometer
#endif
#ifdef NMEA0183_DECODE_MSK
  NMEA0183_MSK = NMEA0183_SENTENCE_ID('M', 'S', 'K'), //!< Control for a Beacon Receiver
#endif
#ifdef NMEA0183_DECODE_MSS
  NMEA0183_MSS = NMEA0183_SENTENCE_ID('M', 'S', 'S'), //!< MSK Receiver Signal Status
#endif
#ifdef NMEA0183_DECODE_MTA
  NMEA0183_MTA = NMEA0183_SENTENCE_ID('M', 'T', 'A'), //!< Air Temperature
#endif
#ifdef NMEA0183_DECODE_MTW
  NMEA0183_MTW = NMEA0183_SENTENCE_ID('M', 'T', 'W'), //!< Water Temperature
#endif
#ifdef NMEA0183_DECODE_MWD
  NMEA0183_MWD = NMEA0183_SENTENCE_ID('M', 'W', 'D'), //!< Wind Direction & Speed
#endif
#ifdef NMEA0183_DECODE_MWH
  NMEA0183_MWH = NMEA0183_SENTENCE_ID('M', 'W', 'H'), //!< Wave Height
#endif
#ifdef NMEA0183_DECODE_MWS
  NMEA0183_MWS = NMEA0183_SENTENCE_ID('M', 'W', 'S'), //!< Wind and Sea State
#endif
#ifdef NMEA0183_DECODE_MWV
  NMEA0183_MWV = NMEA0183_SENTENCE_ID('M', 'W', 'V'), //!< Wind Speed and Angle
#endif
#ifdef NMEA0183_DECODE_NRM
  NMEA0183_NRM = NMEA0183_SENTENCE_ID('N', 'R', 'M'), //!< NAVTEX Receiver Mask Command
#endif
#ifdef NMEA0183_DECODE_NRX
  NMEA0183_NRX = NMEA0183_SENTENCE_ID('N', 'R', 'X'), //!< NAVTEX Received Message
#endif
#ifdef NMEA0183_DECODE_OLN
  NMEA0183_OLN = NMEA0183_SENTENCE_ID('O', 'L', 'N'), //!< Omega Lane Numbers
#endif
#ifdef NMEA0183_DECODE_OLW
  NMEA0183_OLW = NMEA0183_SENTENCE_ID('O', 'L', 'W'), //!< Omega Lane Width
#endif
#ifdef NMEA0183_DECODE_OMP
  NMEA0183_OMP = NMEA0183_SENTENCE_ID('O', 'M', 'P'), //!< Omega Station Pairs
#endif
#ifdef NMEA0183_DECODE_ONZ
  NMEA0183_ONZ = NMEA0183_SENTENCE_ID('O', 'N', 'Z'), //!< Omega Zone Number
#endif
#ifdef NMEA0183_DECODE_OSD
  NMEA0183_OSD = NMEA0183_SENTENCE_ID('O', 'S', 'D'), //!< Own Ship Data
#endif
#ifdef NMEA0183_DECODE_POS
  NMEA0183_POS = NMEA0183_SENTENCE_ID('P', 'O', 'S'), //!< Device Position and Ship Dimensions
#endif
#ifdef NMEA0183_DECODE_RLM
  NMEA0183_RLM = NMEA0183_SENTENCE_ID('R', 'L', 'M'), //!< Return Link Message
#endif
#ifdef NMEA0183_DECODE_RMA
  NMEA0183_RMA = NMEA0183_SENTENCE_ID('R', 'M', 'A'), //!< Recommended Minimum Specific Loran-C Data
#endif
#ifdef NMEA0183_DECODE_RMB
  NMEA0183_RMB = NMEA0183_SENTENCE_ID('R', 'M', 'B'), //!< Recommended Minimum Navigation Information
#endif
#ifdef NMEA0183_DECODE_RMC
  NMEA0183_RMC = NMEA0183_SENTENCE_ID('R', 'M', 'C'), //!< Recommended Minimum sentence C
#endif
#ifdef NMEA0183_DECODE_RNN
  NMEA0183_RNN = NMEA0183_SENTENCE_ID('R', 'n', 'n'), //!< Routes: R00 to R99, the number is in RNN.RouteNumber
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
#ifdef NMEA0183_DECODE_RSD
  NMEA0183_RSD = NMEA0183_SENTENCE_ID('R', 'S', 'D'), //!< RADAR System Data
#endif
#ifdef NMEA0183_DECODE_RTE
  NMEA0183_RTE = NMEA0183_SENTENCE_ID('R', 'T', 'E'), //!< Routes
#endif
#ifdef NMEA0183_DECODE_SBK
  NMEA0183_SBK = NMEA0183_SENTENCE_ID('S', 'B', 'K'), //!< Loran-C Warning Status (SBK)
#endif
#ifdef NMEA0183_DECODE_SCD
  NMEA0183_SCD = NMEA0183_SENTENCE_ID('S', 'C', 'D'), //!< Loran-C ECDs
#endif
#ifdef NMEA0183_DECODE_SCY
  NMEA0183_SCY = NMEA0183_SENTENCE_ID('S', 'C', 'Y'), //!< Loran-C Warning Status (SCY)
#endif
#ifdef NMEA0183_DECODE_SDB
  NMEA0183_SDB = NMEA0183_SENTENCE_ID('S', 'D', 'B'), //!< Loran-C Signal Strength
#endif
#ifdef NMEA0183_DECODE_SFI
  NMEA0183_SFI = NMEA0183_SENTENCE_ID('S', 'F', 'I'), //!< Scanning Frequency Information
#endif
#ifdef NMEA0183_DECODE_SGD
  NMEA0183_SGD = NMEA0183_SENTENCE_ID('S', 'G', 'D'), //!< Position Accuracy Estimate
#endif
#ifdef NMEA0183_DECODE_SGR
  NMEA0183_SGR = NMEA0183_SENTENCE_ID('S', 'G', 'R'), //!< Loran-C Chain Identifier
#endif
#ifdef NMEA0183_DECODE_SIU
  NMEA0183_SIU = NMEA0183_SENTENCE_ID('S', 'I', 'U'), //!< Loran-C Stations in Use
#endif
#ifdef NMEA0183_DECODE_SLC
  NMEA0183_SLC = NMEA0183_SENTENCE_ID('S', 'L', 'C'), //!< Loran-C Status
#endif
#ifdef NMEA0183_DECODE_SNC
  NMEA0183_SNC = NMEA0183_SENTENCE_ID('S', 'N', 'C'), //!< Navigation Calculation Basis
#endif
#ifdef NMEA0183_DECODE_SNU
  NMEA0183_SNU = NMEA0183_SENTENCE_ID('S', 'N', 'U'), //!< Loran-C Warning Status (SNU)
#endif
#ifdef NMEA0183_DECODE_SPS
  NMEA0183_SPS = NMEA0183_SENTENCE_ID('S', 'P', 'S'), //!< Loran-C Predicted Signal Strength
#endif
#ifdef NMEA0183_DECODE_SSD
  NMEA0183_SSD = NMEA0183_SENTENCE_ID('S', 'S', 'D'), //!< Ship Static Data
#endif
#ifdef NMEA0183_DECODE_SSF
  NMEA0183_SSF = NMEA0183_SENTENCE_ID('S', 'S', 'F'), //!< Position Correction Offset
#endif
#ifdef NMEA0183_DECODE_STC
  NMEA0183_STC = NMEA0183_SENTENCE_ID('S', 'T', 'C'), //!< Time Constant
#endif
#ifdef NMEA0183_DECODE_STN
  NMEA0183_STN = NMEA0183_SENTENCE_ID('S', 'T', 'N'), //!< Multiple Data ID
#endif
#ifdef NMEA0183_DECODE_STR
  NMEA0183_STR = NMEA0183_SENTENCE_ID('S', 'T', 'R'), //!< Tracking Reference
#endif
#ifdef NMEA0183_DECODE_SYS
  NMEA0183_SYS = NMEA0183_SENTENCE_ID('S', 'Y', 'S'), //!< Hybrid System Configuration
#endif
#ifdef NMEA0183_DECODE_TEC
  NMEA0183_TEC = NMEA0183_SENTENCE_ID('T', 'E', 'C'), //!< TRANSIT Satellite Error Code and Doppler Count
#endif
#ifdef NMEA0183_DECODE_TEP
  NMEA0183_TEP = NMEA0183_SENTENCE_ID('T', 'E', 'P'), //!< Transit Satellite Predicted Elevation
#endif
#ifdef NMEA0183_DECODE_TGA
  NMEA0183_TGA = NMEA0183_SENTENCE_ID('T', 'G', 'A'), //!< Transit Satellite Antenna and Geoidal Heights
#endif
#ifdef NMEA0183_DECODE_THS
  NMEA0183_THS = NMEA0183_SENTENCE_ID('T', 'H', 'S'), //!< True Heading and Status
#endif
#ifdef NMEA0183_DECODE_TIF
  NMEA0183_TIF = NMEA0183_SENTENCE_ID('T', 'I', 'F'), //!< Transit Satellite Initial Flag
#endif
#ifdef NMEA0183_DECODE_TLB
  NMEA0183_TLB = NMEA0183_SENTENCE_ID('T', 'L', 'B'), //!< Target Label
#endif
#ifdef NMEA0183_DECODE_TLL
  NMEA0183_TLL = NMEA0183_SENTENCE_ID('T', 'L', 'L'), //!< Target Latitude and Longitude
#endif
#ifdef NMEA0183_DECODE_TRF
  NMEA0183_TRF = NMEA0183_SENTENCE_ID('T', 'R', 'F'), //!< Transit Fix Data
#endif
#ifdef NMEA0183_DECODE_TRP
  NMEA0183_TRP = NMEA0183_SENTENCE_ID('T', 'R', 'P'), //!< Transit Satellite Predicted Direction of Rise
#endif
#ifdef NMEA0183_DECODE_TRS
  NMEA0183_TRS = NMEA0183_SENTENCE_ID('T', 'R', 'S'), //!< Transit Satellite Operating Status
#endif
#ifdef NMEA0183_DECODE_TTD
  NMEA0183_TTD = NMEA0183_SENTENCE_ID('T', 'T', 'D'), //!< Tracked Target Data
#endif
#ifdef NMEA0183_DECODE_TTM
  NMEA0183_TTM = NMEA0183_SENTENCE_ID('T', 'T', 'M'), //!< Tracked Target Message
#endif
#ifdef NMEA0183_DECODE_TUT
  NMEA0183_TUT = NMEA0183_SENTENCE_ID('T', 'U', 'T'), //!< Transmission of Multi-language Text
#endif
#ifdef NMEA0183_DECODE_TXT
  NMEA0183_TXT = NMEA0183_SENTENCE_ID('T', 'X', 'T'), //!< Text Transmission
#endif
#ifdef NMEA0183_DECODE_VBW
  NMEA0183_VBW = NMEA0183_SENTENCE_ID('V', 'B', 'W'), //!< Dual Ground/Water Speed
#endif
#ifdef NMEA0183_DECODE_VCD
  NMEA0183_VCD = NMEA0183_SENTENCE_ID('V', 'C', 'D'), //!< Current at Selected Depth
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
#ifdef NMEA0183_DECODE_VPE
  NMEA0183_VPE = NMEA0183_SENTENCE_ID('V', 'P', 'E'), //!< Speed, Dead Reckoned Parallel to True Wind
#endif
#ifdef NMEA0183_DECODE_VPW
  NMEA0183_VPW = NMEA0183_SENTENCE_ID('V', 'P', 'W'), //!< Speed - Measured Parallel to Wind
#endif
#ifdef NMEA0183_DECODE_VSD
  NMEA0183_VSD = NMEA0183_SENTENCE_ID('V', 'S', 'D'), //!< UAIS Voyage Static Data
#endif
#ifdef NMEA0183_DECODE_VTA
  NMEA0183_VTA = NMEA0183_SENTENCE_ID('V', 'T', 'A'), //!< Actual Track or Intended Track
#endif
#ifdef NMEA0183_DECODE_VTG
  NMEA0183_VTG = NMEA0183_SENTENCE_ID('V', 'T', 'G'), //!< Course Over Ground and Ground Speed
#endif
#ifdef NMEA0183_DECODE_VTI
  NMEA0183_VTI = NMEA0183_SENTENCE_ID('V', 'T', 'I'), //!< Actual Track or Intended Track
#endif
#ifdef NMEA0183_DECODE_VWE
  NMEA0183_VWE = NMEA0183_SENTENCE_ID('V', 'W', 'E'), //!< Wind Track Efficiency
#endif
#ifdef NMEA0183_DECODE_VWR
  NMEA0183_VWR = NMEA0183_SENTENCE_ID('V', 'W', 'R'), //!< Relative Wind Speed and Angle
#endif
#ifdef NMEA0183_DECODE_VWT
  NMEA0183_VWT = NMEA0183_SENTENCE_ID('V', 'W', 'T'), //!< True Wind Speed and Angle
#endif
#ifdef NMEA0183_DECODE_WCV
  NMEA0183_WCV = NMEA0183_SENTENCE_ID('W', 'C', 'V'), //!< Waypoint Closure Velocity
#endif
#ifdef NMEA0183_DECODE_WDC
  NMEA0183_WDC = NMEA0183_SENTENCE_ID('W', 'D', 'C'), //!< Distance to Waypoint
#endif
#ifdef NMEA0183_DECODE_WDR
  NMEA0183_WDR = NMEA0183_SENTENCE_ID('W', 'D', 'R'), //!< Distance to Waypoint
#endif
#ifdef NMEA0183_DECODE_WFM
  NMEA0183_WFM = NMEA0183_SENTENCE_ID('W', 'F', 'M'), //!< Route Following Mode
#endif
#ifdef NMEA0183_DECODE_WNC
  NMEA0183_WNC = NMEA0183_SENTENCE_ID('W', 'N', 'C'), //!< Distance - Waypoint to Waypoint
#endif
#ifdef NMEA0183_DECODE_WNR
  NMEA0183_WNR = NMEA0183_SENTENCE_ID('W', 'N', 'R'), //!< Waypoint to Waypoint Distance, Rhumb Line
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
#ifdef NMEA0183_DECODE_YWP
  NMEA0183_YWP = NMEA0183_SENTENCE_ID('Y', 'W', 'P'), //!< Water Propagation Speed
#endif
#ifdef NMEA0183_DECODE_YWS
  NMEA0183_YWS = NMEA0183_SENTENCE_ID('Y', 'W', 'S'), //!< Water Profile
#endif
#ifdef NMEA0183_DECODE_ZCD
  NMEA0183_ZCD = NMEA0183_SENTENCE_ID('Z', 'C', 'D'), //!< Timer
#endif
#ifdef NMEA0183_DECODE_ZDA
  NMEA0183_ZDA = NMEA0183_SENTENCE_ID('Z', 'D', 'A'), //!< Time & Date
#endif
#ifdef NMEA0183_DECODE_ZDL
  NMEA0183_ZDL = NMEA0183_SENTENCE_ID('Z', 'D', 'L'), //!< Time and Distance to Variable Point
#endif
#ifdef NMEA0183_DECODE_ZEV
  NMEA0183_ZEV = NMEA0183_SENTENCE_ID('Z', 'E', 'V'), //!< Event Timer
#endif
#ifdef NMEA0183_DECODE_ZFI
  NMEA0183_ZFI = NMEA0183_SENTENCE_ID('Z', 'F', 'I'), //!< Elapsed Time from Point of Interest
#endif
#ifdef NMEA0183_DECODE_ZFO
  NMEA0183_ZFO = NMEA0183_SENTENCE_ID('Z', 'F', 'O'), //!< UTC & Time from Origin Waypoint
#endif
#ifdef NMEA0183_DECODE_ZLZ
  NMEA0183_ZLZ = NMEA0183_SENTENCE_ID('Z', 'L', 'Z'), //!< Time of Day
#endif
#ifdef NMEA0183_DECODE_ZPI
  NMEA0183_ZPI = NMEA0183_SENTENCE_ID('Z', 'P', 'I'), //!< Arrival Time at Point of Interest
#endif
#ifdef NMEA0183_DECODE_ZTA
  NMEA0183_ZTA = NMEA0183_SENTENCE_ID('Z', 'T', 'A'), //!< Estimated Time of Arrival at Waypoint
#endif
#ifdef NMEA0183_DECODE_ZTE
  NMEA0183_ZTE = NMEA0183_SENTENCE_ID('Z', 'T', 'E'), //!< Estimated Time to Event
#endif
#ifdef NMEA0183_DECODE_ZTG
  NMEA0183_ZTG = NMEA0183_SENTENCE_ID('Z', 'T', 'G'), //!< UTC & Time to Destination Waypoint
#endif
#ifdef NMEA0183_DECODE_ZTI
  NMEA0183_ZTI = NMEA0183_SENTENCE_ID('Z', 'T', 'I'), //!< Estimated Time to Point of Interest
#endif
#ifdef NMEA0183_DECODE_ZWP
  NMEA0183_ZWP = NMEA0183_SENTENCE_ID('Z', 'W', 'P'), //!< Arrival Time at Waypoint
#endif
#ifdef NMEA0183_DECODE_ZZU
  NMEA0183_ZZU = NMEA0183_SENTENCE_ID('Z', 'Z', 'U'), //!< Time, UTC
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

// Scale of the values: the number of decimals kept is given in the description of each field (divide by 10^n to get the real value).
// A field that is empty in the frame is set to NMEA0183_NO_VALUE (cast to the type of the field: 0xFF, 0xFFFF...) for the unsigned fields,
// to NMEA0183_NO_VALUE_S32, NMEA0183_NO_VALUE_S16 or NMEA0183_NO_VALUE_S8 for the signed fields, and to ' ' for the character fields
//-----------------------------------------------------------------------------
// Versions given in the comment of each sentence structure:
//   NMEA 0183  : 2.00 (01/1992), 2.01 (08/1994), 2.10 (10/1995), 2.20 (01/1997), 2.30 (03/1998), 3.00 (07/2000), 3.01 (01/2002), 4.00 (11/2008), 4.10 (2012), 4.11 (11/2018), 4.30 (12/2023)
//   IEC 61162-1: 2000 (aligned with NMEA 0183 2.30), 2007, 2010, 2016, 2024 (aligned where possible with NMEA 0183 4.10)
// Sources (see Docs/): the presence in 3.01 and 4.11 comes from their lists of sentences, the formats of 3.01 from its document, the changes of IEC 61162-1 from the previews of its editions (they name the sentences
// changed, not always the change), the fields of NMEA 4.10 and 4.11 from the u-blox manuals, and the older formats from 'NMEA Revealed' (gpsd project) and 'The NMEA 0183 Protocol' (NMEA0183.pdf).
// The text of the versions other than 3.01 is not available: a sentence can have changed in a version without a note here. The sentences added in 4.30 are not decoded
// FAA mode indicator (NMEA 2.30 and later): 'A', 'D', 'E', 'M', 'S', 'N' ; 'P' (precise) from 4.00 ; 'F' and 'R' (RTK) from 4.10 according to u-blox

#define NMEA0183_WAYPOINT_ID_MAX_SIZE  ( 25 ) //!< Waypoint ID: ASCII characters + 0 terminal
#define NMEA0183_VDM_PAYLOAD_MAX_SIZE  ( 63 ) //!< ASCII characters + 0 terminal

//-----------------------------------------------------------------------------

#define NMEA0183_AAM_WAYPOINT_ID_MAX_SIZE  ( 25 ) //!< ASCII characters + 0 terminal

/*! @brief AAM (Waypoint Arrival Alarm) sentence fields extraction structure
 * Format: `$--AAM,<Entered:A/V>,<Waypoint:A/V>,<Circle:r.rr[r][r]>,N,<WaypointID>*<CheckSum>`
 * Status of arrival (entering the arrival circle, or pass the perpendicular of the course line) at waypoint
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_AAMdata
{
  char ArrivalStatus;                                 //!< Status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  char PassedWaypoint;                                //!< Status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  uint32_t CircleRadius;                              //!< Arrival circle radius in nautical miles (divide by 10^4 to get the circle radius in nautical miles)
  char WaypointID[NMEA0183_AAM_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
} NMEA0183_AAMdata;

//-----------------------------------------------------------------------------

/*! @brief ABK (UAIS Addressed and Binary Broadcast Acknowledgement) sentence fields extraction structure
 * Format: `$--ABK,<MMSI>,<Channel>,<MessageID>,<SequenceNumber>,<AckType>*<CheckSum>`
 * Acknowledgement of the reception of an addressed or binary message by a distant AIS unit
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Corrected in IEC 61162-1 2010, revised in 2016 and 2024
 */
typedef struct NMEA0183_ABKdata
{
  uint32_t MMSI;          //!< MMSI of the addressed AIS unit
  char Channel;           //!< AIS channel of reception: A, B, or 1, 2
  uint16_t MessageID;     //!< ITU-R M.1371 message ID and sub-section (divide by 10 to get the real value)
  uint8_t SequenceNumber; //!< Message sequence number (0 to 3)
  uint8_t AckType;        //!< Type of acknowledgement: 0 = message received, 1 = message not received, 2 = no acknowledgement, 3 = could not be broadcast, 4 = not addressed to this unit
} NMEA0183_ABKdata;

//-----------------------------------------------------------------------------

/*! @brief ABM (UAIS Addressed Binary and Safety Related Message) sentence fields extraction structure
 * Format: `!--ABM,<Total:x>,<Number:x>,<SeqID:x>,<DestMMSI:xxxxxxxxx>,<Channel:x>,<MessageID:xx>,<Data:s--s>,<FillBits:x>*<CheckSum>`
 * Data given to the AIS unit to be sent in an addressed message 6 or 12. The data are in AIS 6-bit ASCII armoring; the sentences after the first one can have empty fields 4 to 6
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_ABMdata
{
  uint8_t TotalSentences;                   //!< Total number of sentences needed to transfer the message (1 to 9)
  uint8_t SentenceNumber;                   //!< Sentence number (1 to 9)
  uint8_t SequentialID;                     //!< Sequential message identifier (0 to 3), sequence number of the messages 6 and 12
  uint32_t MMSI;                            //!< MMSI of the destination AIS unit
  uint8_t Channel;                          //!< AIS channel for the broadcast: 0 = no preference, 1 = channel A, 2 = channel B, 3 = both
  uint8_t MessageID;                        //!< ITU-R M.1371 message ID: 6 or 12
  char Data[NMEA0183_VDM_PAYLOAD_MAX_SIZE]; //!< Encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  uint8_t FillBits;                         //!< Count of fill bits at the end of the data (0 to 5)
} NMEA0183_ABMdata;

//-----------------------------------------------------------------------------

/*! @brief ACA (AIS Regional Channel Assignment Message) sentence fields extraction structure
 * Format: `$--ACA,<SequenceNumber>,<NorthEastLatitude>,<N/S>,<NorthEastLongitude>,<E/W>,<SouthWestLatitude>,<N/S>,<SouthWestLongitude>,<E/W>,<TransitionZoneSize>,<ChannelA>,<ChannelABandwidth>,<ChannelB>,<ChannelBBandwidth>,<TxRxMode>,<PowerLevel>,<InformationSource>,<InUseFlag>,<TimeOfInUseChange>*<CheckSum>`
 * Regional channel management information received by an AIS unit (ITU-R M.1371 message 22): the area is given by the north-east and south-west corners
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_ACAdata
{
  uint8_t SequenceNumber;                 //!< Sequence number (0 to 9), binds the ACA and ACS sentences
  NMEA0183_Coordinate NorthEastLatitude;  //!< Latitude of the north-east corner
  NMEA0183_Coordinate NorthEastLongitude; //!< Longitude of the north-east corner
  NMEA0183_Coordinate SouthWestLatitude;  //!< Latitude of the south-west corner
  NMEA0183_Coordinate SouthWestLongitude; //!< Longitude of the south-west corner
  uint8_t TransitionZoneSize;             //!< Transition zone size in nautical miles (1 to 8)
  uint16_t ChannelA;                      //!< Channel A (AIS channel number)
  uint8_t ChannelABandwidth;              //!< Channel A bandwidth: 0 = specified by the channel number, 1 = 12.5 kHz
  uint16_t ChannelB;                      //!< Channel B (AIS channel number)
  uint8_t ChannelBBandwidth;              //!< Channel B bandwidth: 0 = specified by the channel number, 1 = 12.5 kHz
  uint8_t TxRxMode;                       //!< Tx/Rx mode control (0 to 2)
  uint8_t PowerLevel;                     //!< Power level control: 0 = high, 1 = low
  char InformationSource;                 //!< Information source: A = ITU-R M.1371 message 22, B = addressed message 22, C = ACA sentence, D = DSC, M = operator
  uint8_t InUseFlag;                      //!< In-use flag: 0 = not in use, 1 = in use, 2 = in use (time change)
  NMEA0183_Time TimeOfInUseChange;        //!< UTC time of the in-use change
} NMEA0183_ACAdata;

//-----------------------------------------------------------------------------

/*! @brief ACF (General AtoN Station Configuration Command) sentence fields extraction structure
 * Format: `$--ACF,<MMSI:xxxxxxxxx>,<EPFS:x>,<Latitude>,<N/S>,<Longitude>,<E/W>,<Accuracy:x>,<Rx1:xxxx>,<Rx2:xxxx>,<Tx1:xxxx>,<Tx2:xxxx>,<Power:x>,<AtoNtype:xx>,<Virtual:x>,<Flag:R/C>*<CheckSum>`
 * Configuration of an AIS aid to navigation station: nominal position, radio channels and content of the message 21
 *
 * @version Listed by NMEA 0183 4.11 ; format from the easyAtoN user guide V4.0 (Weatherdock)
 */
typedef struct NMEA0183_ACFdata
{
  uint32_t MMSI;                 //!< MMSI of the station
  uint8_t EPFS;                  //!< Type of electronic position fixing device (message 21 of ITU-R M.1371)
  NMEA0183_Coordinate Latitude;  //!< Latitude
  NMEA0183_Coordinate Longitude; //!< Longitude
  uint8_t PositionAccuracy;      //!< Position accuracy: 0 = more than 10 m, 1 = less than 10 m
  uint16_t RxChannel1;           //!< Rx channel 1: VHF channel number (ITU-R M.1084)
  uint16_t RxChannel2;           //!< Rx channel 2
  uint16_t TxChannel1;           //!< Tx channel 1
  uint16_t TxChannel2;           //!< Tx channel 2
  uint8_t PowerLevel;            //!< Power level: 0 = default of the manufacturer, 1 to 9
  uint8_t AtoNtype;              //!< Type of aid to navigation
  uint8_t Virtual;               //!< Virtual flag: 0 = real, 1 = virtual, 2 = synthetic
  char StatusFlag;               //!< 'R' = report of the current settings, 'C' = command to change them
} NMEA0183_ACFdata;

//-----------------------------------------------------------------------------

#define NMEA0183_ACG_NAME_SIZE  ( 35 ) //!< Name of an aid to navigation (34 characters) + 0 terminal

/*! @brief ACG (Extended General AtoN Station Configuration Command) sentence fields extraction structure
 * Format: `$--ACG,<MMSI:xxxxxxxxx>,<StatusBits:hh>,<Threshold:xxxx>,<AckProcedure:x>,<OffPosition:x>,<SyncLost:x>,<Name:c--c>,<Dimensions:aaabbbccdd>,<Flag:R/C>*<CheckSum>`
 * Extended configuration of an AIS aid to navigation station
 *
 * @version Listed by NMEA 0183 4.11 ; format from the easyAtoN user guide V4.0 (Weatherdock)
 */
typedef struct NMEA0183_ACGdata
{
  uint32_t MMSI;                     //!< MMSI of the station, previously given by AID
  uint8_t StatusBits;                //!< AtoN status bits (IEC 62320-2), the 3 most significant bits are the page ID
  uint16_t OffPositionThreshold;     //!< Off position threshold, meters
  uint8_t AckProcedure;              //!< Acknowledgement (messages 7 and 13): 0 = as defined by the manufacturer, 1 = none
  uint8_t OffPositionBehaviour;      //!< Off position: 0 = keep the transmission schedule, 1 = use the schedule of CBR index 1
  uint8_t SyncLostBehaviour;         //!< UTC source lost: 0 = silent, 1 = continue
  char Name[NMEA0183_ACG_NAME_SIZE]; //!< Name of the aid to navigation
  uint16_t ToBow;                    //!< Reference point of the position: distance to the bow, meters (A)
  uint16_t ToStern;                  //!< Distance to the stern (B)
  uint16_t ToPort;                   //!< Distance to port (C)
  uint16_t ToStarboard;              //!< Distance to starboard (D)
  char StatusFlag;                   //!< 'R' = report of the current settings, 'C' = command to change them
} NMEA0183_ACGdata;

//-----------------------------------------------------------------------------

/*! @brief ACK (Alarm Acknowledgment) sentence fields extraction structure
 * Format: `$--ACK,<AlarmNumber:xxx>*<CheckSum>`
 * Acknowledge of an alarm: the number is the one of the ALR sentence that is acknowledged
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_ACKdata
{
  uint16_t AlarmNumber; //!< Alarm number (000 to 999) of the alarm acknowledged
} NMEA0183_ACKdata;

//-----------------------------------------------------------------------------

/*! @brief ACM (AIS Base Station Addressed Channel Management Command) sentence fields extraction structure
 * Format: `$--ACM,<MMSI1:xxxxxxxxx>,<MMSI2:xxxxxxxxx>,<ChannelA:xxxx>,<BandwidthA:x>,<ChannelB:xxxx>,<BandwidthB:x>,<TxRxMode:x>,<Power:x>,<Broadcast:x>*<CheckSum>`
 * Data given to a base station to broadcast an addressed channel management (message 22)
 * @note The manual does not describe the fields of the channel B (5th and 6th fields): they are named here as the ones of the message 22
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Jotron TR-2600 base station manual
 */
typedef struct NMEA0183_ACMdata
{
  uint32_t MMSI1;           //!< MMSI of the first addressed unit
  uint32_t MMSI2;           //!< MMSI of the second addressed unit
  uint16_t ChannelA;        //!< Channel A: VHF channel number (ITU-R M.1084)
  uint8_t BandwidthA;       //!< Bandwidth of the channel A: 0 = given by the channel number, 1 = 12.5 kHz
  uint16_t ChannelB;        //!< Channel B
  uint8_t BandwidthB;       //!< Bandwidth of the channel B
  uint8_t TxRxMode;         //!< 0 = Tx A and B, Rx A and B ; 1 = Tx A, Rx A and B ; 2 = Tx B, Rx A and B
  uint8_t PowerLevel;       //!< Power level: 0 = high, 1 = low
  uint8_t BroadcastChannel; //!< Channel for the broadcast of the message: 0 = no preference, 1 = A, 2 = B, 3 = both
} NMEA0183_ACMdata;

//-----------------------------------------------------------------------------

#define NMEA0183_ALERT_MANUFACTURER_SIZE  ( 4 ) //!< Manufacturer mnemonic of an alert (3 characters) + 0 terminal

/*! @brief ACN (Alert Command) sentence fields extraction structure
 * Format: `$--ACN,<hhmmss.ss>,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Command:c>,<Flag:C>*<CheckSum>`
 * Command on an alert
 *
 * @version Alert management of IEC 61162-1 (not in the NMEA 0183 4.11 list) ; format from the JRC JFE-400 manual, same as the Furuno SC-130 and GS-100 manuals
 */
typedef struct NMEA0183_ACNdata
{
  NMEA0183_Time Time;                                  //!< UTC of the release of the command (optional)
  char Manufacturer[NMEA0183_ALERT_MANUFACTURER_SIZE]; //!< Manufacturer mnemonic of a proprietary alert, empty for a standardized one
  uint32_t AlertID;                                    //!< Alert identifier (10000 to 9999999 for the proprietary alerts, 0 = all the alerts)
  uint32_t AlertInstance;                              //!< Alert instance (1 to 999999, 0 = all)
  char Command;                                        //!< 'A' = acknowledge, 'Q' = request or repeat information, 'O' = responsibility transfer, 'S' = silence
  char StatusFlag;                                     //!< 'C' = command
} NMEA0183_ACNdata;

//-----------------------------------------------------------------------------

/*! @brief ACS (AIS Channel Management Information Source) sentence fields extraction structure
 * Format: `$--ACS,<SequenceNumber>,<MMSI>,<Time>,<Day>,<Month>,<Year>*<CheckSum>`
 * Source of the channel management information sent in the preceding ACA sentence
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_ACSdata
{
  uint8_t SequenceNumber; //!< Sequence number (0 to 9), the same as the ACA sentence
  uint32_t MMSI;          //!< MMSI of the originator
  NMEA0183_Time Time;     //!< UTC of the receipt of the channel management information
  uint8_t Day;            //!< Day (01 to 31)
  uint8_t Month;          //!< Month (01 to 12)
  uint16_t Year;          //!< Year
} NMEA0183_ACSdata;

//-----------------------------------------------------------------------------

/*! @brief AID (AtoN Identification Configuration Command) sentence fields extraction structure
 * Format: `$--AID,<MMSI:xxxxxxxxx>,<Create:x>,<NewMMSI:xxxxxxxxx>,<Type:R/V/P/C>,<Flag:R/C>*<CheckSum>`
 * Creation, change or deletion of the MMSI of an AIS aid to navigation station
 *
 * @version Listed by NMEA 0183 4.11 ; format from the easyAtoN user guide V4.0 (Weatherdock)
 */
typedef struct NMEA0183_AIDdata
{
  uint32_t CurrentMMSI; //!< Current MMSI of the station addressed
  uint8_t Create;       //!< 1 = the MMSI is created or changed, 0 = deleted
  uint32_t MMSI;        //!< MMSI created, changed or deleted
  char AtoNkind;        //!< 'R' = real, 'V' = virtual or synthetic, 'P' = parent in a chain, 'C' = child in a chain
  char StatusFlag;      //!< 'R' = report of the current settings, 'C' = command to change them
} NMEA0183_AIDdata;

//-----------------------------------------------------------------------------

/*! @brief AIR (AIS Interrogation Request) sentence fields extraction structure
 * Format: `$--AIR,<MMSI1>,<Message1>,<SubSection1>,<Message1b>,<SubSection1b>,<MMSI2>,<Message2>,<SubSection2>*<CheckSum>`
 * Request of AIS messages to one or two distant AIS units
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - IEC 61162-1 2010: extra fields for more ITU messages. Their format is not in the documents: the decoder refuses a sentence with more fields than the ones of 3.01
 */
typedef struct NMEA0183_AIRdata
{
  uint32_t MMSI1;       //!< MMSI of the first interrogated station
  uint16_t Message1;    //!< First message requested from the first station (ITU-R M.1371 message, divide by 10)
  uint8_t SubSection1;  //!< Message sub-section of the first message
  uint16_t Message1b;   //!< Second message requested from the first station (divide by 10)
  uint8_t SubSection1b; //!< Message sub-section of the second message
  uint32_t MMSI2;       //!< MMSI of the second interrogated station
  uint16_t Message2;    //!< Message requested from the second station (divide by 10)
  uint8_t SubSection2;  //!< Message sub-section of the message of the second station
} NMEA0183_AIRdata;

//-----------------------------------------------------------------------------

#define NMEA0183_SYSTEM_CODE_SIZE  ( 3 ) //!< Code of a system or of a division (2 characters) + 0 terminal
#define NMEA0183_ALA_TEXT_SIZE    ( 62 ) //!< Description of an alarm + 0 terminal

/*! @brief ALA (Set Detail Alarm Condition) sentence fields extraction structure
 * Format: `$--ALA,<hhmmss.ss>,<System:aa>,<SubSystem:aa>,<Equipment:xx>,<Alarm:xxx>,<Condition:a>,<AckState:a>,<Text:c--c>*<CheckSum>`
 * Fault or alarm of a system
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Autronica BSL-336 document 116-P-BSL336 Rev A, which describes the use of its AutroSafe system
 */
typedef struct NMEA0183_ALAdata
{
  NMEA0183_Time Time;                        //!< UTC of the event
  char System[NMEA0183_SYSTEM_CODE_SIZE];    //!< System indicator
  char SubSystem[NMEA0183_SYSTEM_CODE_SIZE]; //!< Sub-system
  uint16_t Instance;                         //!< Number of the equipment
  uint16_t AlarmNumber;                      //!< Number of the alarm source
  char Condition;                            //!< 'N' = normal, 'H' = alarm
  char AckState;                             //!< 'A' = acknowledged, 'V' = not acknowledged
  char Text[NMEA0183_ALA_TEXT_SIZE];         //!< Description of the alarm
} NMEA0183_ALAdata;

//-----------------------------------------------------------------------------

#define NMEA0183_ALC_ENTRY_MAX_COUNT  ( 10 ) //!< Maximum count of alert entries of an ALC sentence kept

//! Alert entry of an ALC sentence
typedef struct NMEA0183_AlertEntry
{
  char Manufacturer[NMEA0183_ALERT_MANUFACTURER_SIZE]; //!< Manufacturer mnemonic of a proprietary alert, empty else
  uint32_t AlertID;                                    //!< Alert identifier
  uint32_t AlertInstance;                              //!< Alert instance
  uint8_t RevisionCounter;                             //!< Revision counter
} NMEA0183_AlertEntry;

/*! @brief ALC (Cyclic Alert List) sentence fields extraction structure
 * Format: `$--ALC,<Total:xx>,<Number:xx>,<SeqID:xx>,<Entries:x.x>[,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Revision:x.x>]...*<CheckSum>`
 * List of the alerts of a source
 *
 * @version Alert management of IEC 61162-1 (not in the NMEA 0183 4.11 list) ; format from the JRC JFE-400 manual, same as the Furuno SC-130 and GS-100 manuals
 */
typedef struct NMEA0183_ALCdata
{
  uint8_t TotalSentences;                                    //!< Total number of sentences of the message (1 to 99)
  uint8_t SentenceNumber;                                    //!< Sentence number (1 to 99)
  uint8_t SequentialID;                                      //!< Sequential message identifier (0 to 99)
  uint8_t AnnouncedEntries;                                  //!< Number of alert entries given by the sentence
  NMEA0183_AlertEntry Entries[NMEA0183_ALC_ENTRY_MAX_COUNT]; //!< Alert entries, in the order of the sentence
  uint8_t EntryCount;                                        //!< Count of alert entries kept
} NMEA0183_ALCdata;

//-----------------------------------------------------------------------------

#define NMEA0183_ALF_TEXT_SIZE  ( 62 ) //!< Text of an ALF sentence + 0 terminal

/*! @brief ALF (Alert Sentence) sentence fields extraction structure
 * Format: `$--ALF,<Total:x>,<Number:x>,<SeqID:x>,<hhmmss.ss>,<Category:a>,<Priority:a>,<State:a>,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Revision:x.x>,<Escalation:x>,<Text:c--c>*<CheckSum>`
 * State of an alert. A second sentence can give the long text, with the time, category, priority and state empty
 *
 * @version Alert management of IEC 61162-1 (not in the NMEA 0183 4.11 list) ; format from the JRC JFE-400 manual, same as the Furuno SC-130 and GS-100 manuals
 */
typedef struct NMEA0183_ALFdata
{
  uint8_t TotalSentences;                              //!< Total number of sentences of the message (1 or 2)
  uint8_t SentenceNumber;                              //!< Sentence number (1 or 2)
  uint8_t SequentialID;                                //!< Sequential message identifier (0 to 9)
  NMEA0183_Time Time;                                  //!< UTC of the last change (optional)
  char Category;                                       //!< 'A', 'B' or 'C' (IMO MSC.302(87))
  char Priority;                                       //!< 'E' = emergency alarm, 'A' = alarm, 'W' = warning, 'C' = caution
  char State;                                          //!< 'V' = active unacknowledged, 'S' = silenced, 'A' = acknowledged, 'O' = responsibility transferred, 'U' = rectified unacknowledged, 'N' = normal
  char Manufacturer[NMEA0183_ALERT_MANUFACTURER_SIZE]; //!< Manufacturer mnemonic of a proprietary alert, empty for a standardized one
  uint32_t AlertID;                                    //!< Alert identifier (10000 to 9999999 for the proprietary alerts, 0 = all the alerts)
  uint32_t AlertInstance;                              //!< Alert instance (1 to 999999, 0 = all)
  uint8_t RevisionCounter;                             //!< Revision counter (1 to 99)
  uint8_t EscalationCounter;                           //!< Escalation counter (0 to 9)
  char Text[NMEA0183_ALF_TEXT_SIZE];                   //!< Alert title or description
} NMEA0183_ALFdata;

//-----------------------------------------------------------------------------

/*! @brief ALM (GPS Almanac Data) sentence fields extraction structure
 * Format: `$--ALM,<Total:t>,<Curr:c>,<SatPRN:ss>,<WeekNum:[w][w][w]w>,<SV:vv>,<e:eeee>,<toa:yy>,<Sigma_i:iiii>,<OMEGADOT:dddd>,<rootA:rrrrrr>,<OMEGA:oooooo>,<OMEGA0:aaaaaa>,<Mo:mmmmmm>,<af0:aaa>,<af1:bbb>*<CheckSum>`
 * Contains GPS week number, satellite health and the complete almanac data for one satellite.
 * Multiple sentences may be transmitted, one for each satellite in the GPS constellation, up to a maximum of 32 sentences.
 *
 * @version NMEA 0183 3.01 and 4.11 ; removed from IEC 61162-1 in 2010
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

#define NMEA0183_ALR_TEXT_MAX_SIZE  ( 62 ) //!< ASCII characters + 0 terminal

/*! @brief ALR (Set Alarm State) sentence fields extraction structure
 * Format: `$--ALR,<hhmmss.zzz>,<AlarmNumber:xxx>,<Condition:A/V>,<AckState:A/V>,<Text>*<CheckSum>`
 * Local alarm condition and status
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_ALRdata
{
  NMEA0183_Time Time;                    //!< Time of the alarm condition change, UTC
  uint16_t AlarmNumber;                  //!< Alarm number (identifier) at the alarm source (000 to 999)
  char Condition;                        //!< Alarm condition: 'A' = threshold exceeded ; 'V' = not exceeded
  char AckState;                         //!< Alarm acknowledge state: 'A' = acknowledged ; 'V' = not acknowledged
  char Text[NMEA0183_ALR_TEXT_MAX_SIZE]; //!< Alarm description text
} NMEA0183_ALRdata;

//-----------------------------------------------------------------------------

/*! @brief APA (Autopilot Sentence "A") sentence fields extraction structure
 * Format: `$--APA,<Status:A/V>,<CycleLock:A/V>,<XTE:x.x>,<L/R>,N,<Arrival:A/V>,<Perpendicular:A/V>,<Bearing:x.x>,M,<DestID:c--c>*<CheckSum>`
 * Warning flags, cross-track error, waypoint arrival status and bearing from the origin to the destination of the active leg
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use APB
 */
typedef struct NMEA0183_APAdata
{
  char Status;                                    //!< Loran-C blink and SNR warning flags: 'A' = data valid ; 'V' = warning
  char CycleLockStatus;                           //!< Loran-C cycle lock warning flag: 'A' = data valid ; 'V' = warning
  uint32_t MagnitudeXTE;                          //!< Magnitude of the cross-track error, nautical miles (divide by 10^3)
  char DirectionSteer;                            //!< Direction to steer: 'L' = left ; 'R' = right
  char ArrivalStatus;                             //!< 'A' = arrival circle entered
  char PerpendicularStatus;                       //!< 'A' = perpendicular passed at the waypoint
  uint16_t BearingMagnetic;                       //!< Bearing from the origin to the destination, degrees Magnetic (divide by 10^2)
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Destination waypoint ID
} NMEA0183_APAdata;

//-----------------------------------------------------------------------------

#define NMEA0183_APB_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief APB (Heading/Track Controller (Autopilot) Sentence "B") sentence fields extraction structure
 * Format: `$--APB,<Status:A/V>,<Status:A/V>,<Magnitude:m.m[m][m][m]>,<L/R>,<N/K>,<A/V>,<A/V>,<BOtoD:b[.b][b]>,<M/T>,<WaypointID>,<BCPtoD:c[.c][c]>,<M/T>,<H2StoD:h[.h][h]>,<M/T>,<FAA:A/D/E/M/S/N>*<CheckSum>`
 * Commonly used by autopilots, this sentence contains navigation receiver warning flag status, cross-trackerror, waypoint arrival status, initial bearing from origin waypoint to the destination,
 * continuous bearing from present position to destination and recommended heading-to-steer to destination waypoint for the active navigation leg of the journey.
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Before NMEA 2.30: `$--APB,A,A,x.x,a,N,A,A,x.x,a,c--c,x.x,a,x.x,a*hh`
 * - NMEA 2.30 to 3.01: `$--APB,A,A,x.x,a,N,A,A,x.x,a,c--c,x.x,a,x.x,a,a*hh` (FAA mode indicator)
 */
typedef struct NMEA0183_APBdata
{
  char Status1;                                       //!< Status of the frame: 'A' = Data valid ; 'V' = Loran-C Blink or SNR warning ; 'V' = General warning flag for other navigation systems when a reliable fix is not available
  char Status2;                                       //!< Status of the frame: 'A' = Data valid or not used ; 'V' = Loran-C Cycle Lock warning flag
  int32_t MagnitudeXTE;                               //!< Magnitude of XTE (cross-track-error), see XTEunit for the unit (divide by 10^4 to get the real error magnitude)
  char DirectionSteer;                                //!< Direction to steer: 'L' = Left ; 'R' = Right
  char XTEunit;                                       //!< XTE units: 'N' = nautical miles ; 'K' = kilometers
  char ArrivalStatus;                                 //!< Status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  char PassedWaypoint;                                //!< Status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  uint16_t BearingOriginToDest;                       //!< Bearing origin to destination, see BearingOtoDunit for the unit (divide by 10^2 to get the real bearing origin to destination)
  char BearingOtoDunit;                               //!< Bearing origin to destination unit: 'M' = magnetic ; 'T' = true
  char WaypointID[NMEA0183_APB_WAYPOINT_ID_MAX_SIZE]; //!< Destination waypoint ID
  uint16_t BearingCurPosToDest;                       //!< Bearing present position to destination, see BearingCPtoDunit for the unit (divide by 10^2 to get the real Bearing, present position to destination)
  char BearingCPtoDunit;                              //!< Bearing present position to destination unit: 'M' = magnetic ; 'T' = true
  uint16_t HeadingToSteerToDest;                      //!< Heading-to-steer to destination waypoint, see H2StoDunit for the unit (divide by 10^2 to get the real heading-to-steer to destination waypoint)
  char H2StoDunit;                                    //!< Heading-to-steer to destination waypoint unit: 'M' = magnetic ; 'T' = true
  char FAAmode;                                       //!< FAA mode indicator (NMEA 2.30 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_APBdata;

//-----------------------------------------------------------------------------

/*! @brief ARC (Alert Command Refused) sentence fields extraction structure
 * Format: `$--ARC,<hhmmss.ss>,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Command:c>*<CheckSum>`
 * Command on an alert that is refused
 *
 * @version Alert management of IEC 61162-1 (not in the NMEA 0183 4.11 list) ; format from the JRC JFE-400 manual, same as the Furuno SC-130 and GS-100 manuals
 */
typedef struct NMEA0183_ARCdata
{
  NMEA0183_Time Time;                                  //!< UTC of the release (optional)
  char Manufacturer[NMEA0183_ALERT_MANUFACTURER_SIZE]; //!< Manufacturer mnemonic of a proprietary alert, empty for a standardized one
  uint32_t AlertID;                                    //!< Alert identifier (10000 to 9999999 for the proprietary alerts, 0 = all the alerts)
  uint32_t AlertInstance;                              //!< Alert instance (1 to 999999, 0 = all)
  char Command;                                        //!< Refused command: 'A' = acknowledge, 'Q' = request or repeat information, 'O' = responsibility transfer, 'S' = silence
} NMEA0183_ARCdata;

//-----------------------------------------------------------------------------

/*! @brief ASN (AIS Base Station Broadcast of Assignment Command) sentence fields extraction structure
 * Format: `$--ASN,<MMSI1:xxxxxxxxx>,<Rate1:x.x>,<Offset1:x.x>,<Increment1:x>,<MMSI2:xxxxxxxxx>,<Rate2:x.x>,<Offset2:x.x>,<Increment2:x>,<Channel:x>*<CheckSum>`
 * Data given to a base station to broadcast an assignment (message 16) for one or two units
 * @note The manual describes the 2nd and 3rd fields in a contradictory way: they are named here as the ones of the message 16
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Jotron TR-2600 base station manual
 */
typedef struct NMEA0183_ASNdata
{
  uint32_t MMSI1;           //!< MMSI of the first addressed unit
  uint16_t ReportRate1;     //!< Reports per 10 minutes assigned to the unit 1 (increment 0)
  uint16_t SlotOffset1;     //!< Slot offset of the unit 1 (increment not 0)
  uint8_t Increment1;       //!< Slot increment: 0 = rate used, 1 = 1125, 2 = 375, 3 = 225, 4 = 125, 5 = 75, 6 = 45 slots
  uint32_t MMSI2;           //!< MMSI of the second unit
  uint16_t ReportRate2;     //!< Reports per 10 minutes of the unit 2
  uint16_t SlotOffset2;     //!< Slot offset of the unit 2
  uint8_t Increment2;       //!< Slot increment of the unit 2
  uint8_t BroadcastChannel; //!< 0 = no preference, 1 = A, 2 = B
} NMEA0183_ASNdata;

//-----------------------------------------------------------------------------

/*! @brief BBM (UAIS Broadcast Binary Message) sentence fields extraction structure
 * Format: `!--BBM,<Total:x>,<Number:x>,<SeqID:x>,<Channel:x>,<MessageID:xx>,<Data:s--s>,<FillBits:x>*<CheckSum>`
 * Data given to the AIS unit to be sent in a broadcast message 8 or 14. The data are in AIS 6-bit ASCII armoring; the sentences after the first one can have empty fields 4 and 5
 * @note The member of #NMEA0183_DecodedData is AISbroadcast: BBM is a macro of some microcontrollers
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_BBMdata
{
  uint8_t TotalSentences;                   //!< Total number of sentences needed to transfer the message (1 to 9)
  uint8_t SentenceNumber;                   //!< Sentence number (1 to 9)
  uint8_t SequentialID;                     //!< Sequential message identifier (0 to 9)
  uint8_t Channel;                          //!< AIS channel for the broadcast: 0 = no preference, 1 = channel A, 2 = channel B, 3 = both
  uint8_t MessageID;                        //!< ITU-R M.1371 message ID: 8 or 14
  char Data[NMEA0183_VDM_PAYLOAD_MAX_SIZE]; //!< Encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  uint8_t FillBits;                         //!< Count of fill bits at the end of the data (0 to 5)
} NMEA0183_BBMdata;

//-----------------------------------------------------------------------------

#define NMEA0183_BEC_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief BEC (Bearing and distance to waypoint - dead reckoning) sentence fields extraction structure
 * Format: `$--BEC,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>*<CheckSum>`
 * Time (UTC) and distance & bearing to, and location of, a specified waypoint from the dead-reckoned present position
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_BECdata
{
  NMEA0183_Time Time;                                 //!< Time extracted
  NMEA0183_Coordinate WaypointLat;                    //!< Latitude extracted
  NMEA0183_Coordinate WaypointLong;                   //!< Longitude extracted
  uint16_t BearingTrue;                               //!< Bearing, degrees True (divide by 10^2 to get the real bearing True)
  uint16_t BearingMagnetic;                           //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing Magnetic)
  uint32_t Distance;                                  //!< Distance, nautical miles (divide by 10^4 to get the real distance)
  char WaypointID[NMEA0183_BEC_WAYPOINT_ID_MAX_SIZE]; //!< Destination waypoint ID
} NMEA0183_BECdata;

//-----------------------------------------------------------------------------

#define NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief BOD (Bearing - Origin to Destination) sentence fields extraction structure
 * Format: `$--BOD,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<DestWaypointID>,<OriginWaypointID>*<CheckSum>`
 * Bearing angle of the line, calculated at the origin waypoint, extending to the destination waypoint from theorigin waypoint for the active navigation leg of the journey
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_BODdata
{
  uint16_t BearingTrue;                                     //!< Bearing, degrees True (divide by 10^2 to get the real bearing True)
  uint16_t BearingMagnetic;                                 //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing Magnetic)
  char DestWaypointID[NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE];   //!< Destination waypoint ID
  char OriginWaypointID[NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE]; //!< Origin waypoint ID
} NMEA0183_BODdata;

//-----------------------------------------------------------------------------

/*! @brief BWC (Bearing and Distance to Waypoint - Great Circle) or BWR (Bearing and Distance to Waypoint - Rhumb Line) sentence fields extraction structure
 * Format: `$--BWC,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>[,<FAA:A/D/E/M/S/N>]*<CheckSum>`
 * Format: `$--BWR,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>[,<FAA:A/D/E/M/S/N>]*<CheckSum>`
 * Time (UTC), distance and bearing to a waypoint, and the location of the waypoint, from the present position
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Before NMEA 2.30: `$--BWx,hhmmss.ss,llll.ll,a,yyyyy.yy,a,x.x,T,x.x,M,x.x,N,c--c*hh`
 * - NMEA 2.30 to 3.01: `$--BWx,hhmmss.ss,llll.ll,a,yyyyy.yy,a,x.x,T,x.x,M,x.x,N,c--c,a*hh` (FAA mode indicator)
 * - BER (dead reckoned position, rhumb line) and BPI (point of interest) have the same format: not recommended for new designs (NMEA, 10/2008), use BEC and BWC. Their format has no FAA mode: the member is ' ' (a mode field is accepted)
 */
typedef struct NMEA0183_BWxdata
{
  NMEA0183_Time Time;                             //!< Time of the fix extracted
  NMEA0183_Coordinate WaypointLat;                //!< Waypoint latitude extracted
  NMEA0183_Coordinate WaypointLong;               //!< Waypoint longitude extracted
  uint16_t BearingTrue;                           //!< Bearing, degrees True (divide by 10^2 to get the real bearing)
  uint16_t BearingMagnetic;                       //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing)
  uint32_t Distance;                              //!< Distance to the waypoint, nautical miles (divide by 10^2 to get the real distance)
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
  char FAAmode;                                   //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_BWxdata;

//-----------------------------------------------------------------------------

#define NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE  ( 10 ) //!< ASCII characters + 0 terminal

/*! @brief BWW (Bearing - Waypoint to Waypoint) sentence fields extraction structure
 * Format: `$--BWW,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<DestWaypointID>,<OriginWaypointID>*<CheckSum>`
 * Bearing angle of the line, between the "TO" and the "FROM" waypoints, calculated at the "FROM" waypoint for any two arbitrary waypoints
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_BWWdata
{
  uint16_t BearingTrue;                                   //!< Bearing, degrees True (divide by 10^2 to get the real bearing True)
  uint16_t BearingMagnetic;                               //!< Bearing, degrees Magnetic (divide by 10^2 to get the real bearing Magnetic)
  char FromWaypointID[NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE]; //!< FROM waypoint ID
  char ToWaypointID[NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE];   //!< TO waypoint ID
} NMEA0183_BWWdata;

//-----------------------------------------------------------------------------

/*! @brief CBR (Configure Broadcast Rates for AIS AtoN Station Message Command) sentence fields extraction structure
 * Format: `$--CBR,<MMSI:xxxxxxxxx>,<MessageID:xx>,<Index:x>,<HourA:xx>,<MinuteA:xx>,<SlotA:xxxx>,<IntervalA:x.x>,<Setup:x>,<HourB:xx>,<MinuteB:xx>,<SlotB:xxxx>,<IntervalB:x.x>,<Flag:R/C>*<CheckSum>`
 * Transmission schedule of a message of an AIS aid to navigation station
 *
 * @version Listed by NMEA 0183 4.11 ; format from the easyAtoN user guide V4.0 (Weatherdock)
 */
typedef struct NMEA0183_CBRdata
{
  uint32_t MMSI;          //!< MMSI defined for the station (AID)
  uint8_t MessageID;      //!< ITU-R M.1371 message scheduled, 0 = slots for chaining or MEB
  uint8_t MessageIDindex; //!< Index of the same MMSI and message (0 to 7)
  uint8_t StartHourA;     //!< Start UTC hour, channel A
  uint8_t StartMinuteA;   //!< Start UTC minute, channel A
  int16_t StartSlotA;     //!< Start slot, channel A (-1 to 2249, -1 = not scheduled)
  int32_t SlotIntervalA;  //!< Slot interval, channel A (-1 to 3240000, -1 = not set)
  uint8_t Setup;          //!< 0 = FATDMA, 1 = RATDMA, 2 = CSTDMA
  uint8_t StartHourB;     //!< Start UTC hour, channel B
  uint8_t StartMinuteB;   //!< Start UTC minute, channel B
  int16_t StartSlotB;     //!< Start slot, channel B
  int32_t SlotIntervalB;  //!< Slot interval, channel B
  char StatusFlag;        //!< 'R' = report of the current settings, 'C' = command to change them
} NMEA0183_CBRdata;

//-----------------------------------------------------------------------------

/*! @brief CUR (Water Current Layer - Multi-layer Water Current Data) sentence fields extraction structure
 * Format: `$--CUR,<Validity>,<DataSetNumber>,<LayerNumber>,<Depth>,<Direction>,<DirectionReference>,<Speed>,<ReferenceLayerDepth>,<Heading>,<HeadingReference>,<SpeedReference>,*<CheckSum>`
 * Water current speed and direction of a layer, from a Doppler or an acoustic current profiler
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_CURdata
{
  char Validity;                //!< Validity of the data: A = valid, V = not valid
  uint8_t DataSetNumber;        //!< Data set number (0 to 9)
  uint8_t LayerNumber;          //!< Layer number
  uint16_t Depth;               //!< Current depth in meters (divide by 10^2)
  uint16_t Direction;           //!< Current direction in degrees (divide by 10^2)
  char DirectionReference;      //!< Direction reference in use: T = True, R = Relative
  uint16_t Speed;               //!< Current speed in knots (divide by 10^2)
  uint16_t ReferenceLayerDepth; //!< Reference layer depth in meters (divide by 10^2)
  uint16_t Heading;             //!< Heading in degrees (divide by 10^2)
  char HeadingReference;        //!< Heading reference in use: T = True, M = Magnetic
  char SpeedReference;          //!< Speed reference: B = bottom track, W = water track, P = positioning system
} NMEA0183_CURdata;

//-----------------------------------------------------------------------------

/*! @brief DBK (Depth Below Keel), DBS (Depth Below Surface), or DBT (Depth Below Tranducer) sentence fields extraction structure
 * Format: `$--DBK,<DepthFeet:d[.d][d][d]>,f,<DepthMeter:m[.m][m][m]>,M,<DepthMeter:f[.f][f][f]>,F*<CheckSum>`
 * Format: `$--DBS,<DepthFeet:d[.d][d][d]>,f,<DepthMeter:m[.m][m][m]>,M,<DepthMeter:f[.f][f][f]>,F*<CheckSum>`
 * Format: `$--DBT,<DepthFeet:d[.d][d][d]>,f,<DepthMeter:m[.m][m][m]>,M,<DepthMeter:f[.f][f][f]>,F*<CheckSum>`
 * Water depth referenced to the keel, surface, or tranducer
 *
 * @version DBT: NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - DBK and DBS: not in the lists of NMEA 0183 3.01 and 4.11, nor in IEC 61162-1 2010 to 2024. Not recommended for new designs (NMEA, 10/2008): use DPT
 */
typedef struct NMEA0183_DBxdata
{
  uint32_t DepthFeet;   //!< Water depth, in feets (divide by 10^3 to get the real depth)
  uint32_t DepthMeter;  //!< Water depth, in meters (divide by 10^3 to get the real depth)
  uint32_t DepthFathom; //!< Water depth, in fathoms (divide by 10^3 to get the real depth)
} NMEA0183_DBxdata;

//-----------------------------------------------------------------------------

/*! @brief DCN (Decca Position) sentence fields extraction structure
 * Format: `$--DCN,<ChainID:xx>,<RedZone:cc>,<RedLOP:x.x>,<RedStatus:A/V>,<GreenZone:cc>,<GreenLOP:x.x>,<GreenStatus:A/V>,<PurpleZone:cc>,<PurpleLOP:x.x>,<PurpleStatus:A/V>,<RedNav:A/V>,<GreenNav:A/V>,<PurpleNav:A/V>,<Uncertainty:x.x>,N,<FixBasis:x>*<CheckSum>`
 * Status and lines of position of a Decca chain
 *
 * @version NMEA 0183 3.01 and 4.11 (listed) ; the Decca system is not operational
 */
typedef struct NMEA0183_DCNdata
{
  char ChainID[4];          //!< Decca chain identifier
  char RedZone[4];          //!< Red zone identifier, number-letter
  uint32_t RedLOP;          //!< Red line of position (divide by 10^3)
  char RedStatus;           //!< Status of the red master line: 'A' = valid
  char GreenZone[4];        //!< Green zone identifier
  uint32_t GreenLOP;        //!< Green line of position (divide by 10^3)
  char GreenStatus;         //!< Status of the green line: 'A' = valid
  char PurpleZone[4];       //!< Purple zone identifier
  uint32_t PurpleLOP;       //!< Purple line of position (divide by 10^3)
  char PurpleStatus;        //!< Status of the purple line: 'A' = valid
  char RedNavigationUse;    //!< Red line navigation use: 'A' = valid
  char GreenNavigationUse;  //!< Green line navigation use: 'A' = valid
  char PurpleNavigationUse; //!< Purple line navigation use: 'A' = valid
  uint32_t Uncertainty;     //!< Position uncertainty in nautical miles (divide by 10^3)
  uint8_t FixDataBasis;     //!< Fix data basis: 1 = normal pattern, 2 = lane identification pattern, 3 = lane identification transmissions
} NMEA0183_DCNdata;

//-----------------------------------------------------------------------------

/*! @brief DDC (Display Dimming Control) sentence fields extraction structure
 * Format: `$--DDC,<Preset:a>,<Brightness:xx>,<Palette:a>,<Flag:R/C>*<CheckSum>`
 * Dimming of a display
 *
 * @version Listed by NMEA 0183 4.11 ; format from the JRC JFE-400 manual
 */
typedef struct NMEA0183_DDCdata
{
  char Preset;        //!< 'D' = day, 'K' = dusk, 'N' = night, 'O' = backlight off
  uint8_t Brightness; //!< Brightness percentage (0 to 99)
  char Palette;       //!< Color palette: same letters as the preset
  char StatusFlag;    //!< 'R' = report of the current settings, 'C' = command to change them
} NMEA0183_DDCdata;

//-----------------------------------------------------------------------------

#define NMEA0183_DLM_RESERVATION_MAX_COUNT  ( 4 ) //!< Slot reservations of a DLM sentence

//! Slot reservation of a DLM sentence
typedef struct NMEA0183_DLMreservation
{
  char Ownership;     //!< 'L' = local, 'R' = remote, 'C' = clear
  uint16_t StartSlot; //!< Start slot (0 to 2249)
  uint8_t SlotCount;  //!< Count of consecutive slots (1 to 5)
  uint8_t Timeout;    //!< Time out (0 to 7)
  uint16_t Increment; //!< Increment (0 to 1125)
} NMEA0183_DLMreservation;

/*! @brief DLM (Data Link Management Slot Allocations for Base Station Command) sentence fields extraction structure
 * Format: `$--DLM,<Record:x>,<Channel:A/B>[,<Ownership:L/R/C>,<StartSlot:x.x>,<Slots:x>,<Timeout:x>,<Increment:x.x>]x4*<CheckSum>`
 * FATDMA slot reservations given to a base station to broadcast the message 20
 * @note The format line of the manual has 3 reservations and its description 4: 0 to 4 are accepted
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Jotron TR-2600 base station manual
 */
typedef struct NMEA0183_DLMdata
{
  uint8_t RecordNumber;                                                     //!< Sequence number (0 to 9)
  char Channel;                                                             //!< AIS channel: 'A' or 'B'
  NMEA0183_DLMreservation Reservations[NMEA0183_DLM_RESERVATION_MAX_COUNT]; //!< Slot reservations, in the order of the sentence
  uint8_t ReservationCount;                                                 //!< Count of reservations
} NMEA0183_DLMdata;

//-----------------------------------------------------------------------------

#define NMEA0183_EVENT_TEXT_SIZE  ( 62 ) //!< Text of a DOR, EVE or FIR sentence + 0 terminal

/*! @brief DOR (Door Status Detection) sentence fields extraction structure
 * Format: `$--DOR,<Type:a>,<hhmmss>,<System:aa>,<Division1:aa>,<Division2:xxx>,<Door:xxx>,<Status:a>,<Switch:a>,<Text:c--c>*<CheckSum>`
 * Status of a door or of a section of doors
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Autronica BSL-336 document 116-P-BSL336 Rev A, which describes the use of its AutroSafe system
 */
typedef struct NMEA0183_DORdata
{
  char MessageType;                          //!< 'E' = single door, 'F' = fault, 'S' = section of doors
  NMEA0183_Time Time;                        //!< UTC of the event
  char System[NMEA0183_SYSTEM_CODE_SIZE];    //!< System indicator
  char Division1[NMEA0183_SYSTEM_CODE_SIZE]; //!< Division indicator 1
  uint16_t Division2;                        //!< Division indicator 2
  uint16_t DoorNumber;                       //!< Door number, or count of activated doors
  char Status;                               //!< 'O' = open, 'C' = closed, 'X' = fault
  char SwitchSetting;                        //!< 'O' = harbour mode (allowed open), 'C' = sea mode (ordered closed)
  char Text[NMEA0183_EVENT_TEXT_SIZE];       //!< Description
} NMEA0183_DORdata;

//-----------------------------------------------------------------------------

/*! @brief DPT (Depth) sentence fields extraction structure
 * Format: `$--DPT,<WaterDepth:m[.m][m][m]>,<OffsetTrans:(-)o[.o][o]>,<RangeScale:r[.r][r]>*<CheckSum>`
 * Water depth relative to the transducer and offset of the measuring transducer.
 * Positive offset numbers provide the distance from the transducer to the waterline. Negative offset numbers provide the distance from the transducer to the part of the keel of interest
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Before NMEA 3.00: `$--DPT,x.x,x.x*hh`
 * - NMEA 3.00 and later: `$--DPT,x.x,x.x,x.x*hh` (maximum range scale)
 */
typedef struct NMEA0183_DPTdata
{
  uint32_t DepthMeter; //!< Water depth, in meters (divide by 10^3 to get the real depth)
  int16_t OffsetTrans; //!< Offset from transducer, in meters (divide by 10^2 to get the real offset). For IEC applications the offset shall always be applied so as to provide depth relative to the keel: "positive" = distance from transducer to water-line, "-" = distance from transducer to keel
  uint32_t RangeScale; //!< Maximum range scale in use (NMEA 3.0 and later)
} NMEA0183_DPTdata;

//-----------------------------------------------------------------------------

/*! @brief DRU (Dual Doppler Auxiliary Data) sentence fields extraction structure
 * Format: `$--DRU,<Depth:x.x>,<DepthStatus:A/V>,<TurnRate:x.x>,<TurnStatus:A/V>,<Shaft:x.x>*<CheckSum>`
 * Depth, rate of turn and shaft rotation in support of Doppler velocity systems
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use DPT, RPM and ROT
 */
typedef struct NMEA0183_DRUdata
{
  uint32_t Depth;        //!< Depth, meters (divide by 10^2)
  char DepthStatus;      //!< Status of the depth
  int32_t TurnRate;      //!< Rate of turn, degrees per minute, negative = port (divide by 10^2)
  char TurnStatus;       //!< Status of the rate of turn
  int32_t ShaftRotation; //!< Propeller shaft rotation, percent of the maximum, negative = astern (divide by 10^2)
} NMEA0183_DRUdata;

//-----------------------------------------------------------------------------

#define NMEA0183_DSC_MMSI_SIZE      ( 11 ) //!< MMSI of DSC (10 digits) + 0 terminal
#define NMEA0183_DSC_POSITION_SIZE  ( 13 ) //!< Position, channel or frequency (12 digits) + 0 terminal
#define NMEA0183_DSC_PHONE_SIZE     ( 17 ) //!< Time or telephone number (16 digits) + 0 terminal

/*! @brief DSC (Digital Selective Calling Information) sentence fields extraction structure
 * Format: `$--DSC,<FormatSpecifier:xx>,<Address:xxxxxxxxxx>,<Category:xx>,<Nature:xx>,<CommType:xx>,<Position:x.x>,<Time:x.x>,<DistressMMSI:xxxxxxxxxx>,<DistressNature:xx>,<Ack:R/B/S>,<Expansion:E>*<CheckSum>`
 * Call received from, or data provided to, a radiotelephone using Digital Selective Calling (ITU-R M.493). The codes are the two least significant digits of the symbol codes of M.493
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_DSCdata
{
  uint8_t FormatSpecifier;                   //!< Format specifier
  char Address[NMEA0183_DSC_MMSI_SIZE];      //!< MMSI of the station (a 0 is added after the 9 digits) or coded geographic area
  uint8_t Category;                          //!< Category
  uint8_t Nature;                            //!< Nature of distress (distress calls) or first telecommand
  uint8_t CommunicationType;                 //!< Type of communication (distress calls) or second telecommand
  char Position[NMEA0183_DSC_POSITION_SIZE]; //!< Latitude and longitude (10 digits, M.493 8.1.2) or channel / frequency (6 or 12 digits)
  char TimeOrPhone[NMEA0183_DSC_PHONE_SIZE]; //!< UTC of the position (hhmm) or telephone number (16 digits maximum)
  char DistressMMSI[NMEA0183_DSC_MMSI_SIZE]; //!< MMSI of the ship in distress (distress acknowledgements and relays)
  uint8_t DistressNature;                    //!< Nature of the distress (distress acknowledgements and relays)
  char Acknowledgement;                      //!< 'R' = acknowledge request, 'B' = acknowledgement, 'S' = end of sequence
  char Expansion;                            //!< 'E' if a DSE sentence follows, ' ' else
} NMEA0183_DSCdata;

//-----------------------------------------------------------------------------

#define NMEA0183_DSC_CODE_SIZE      (  4 ) //!< Code of a DSC data set ('C' + 2 digits for the commands) + 0 terminal
#define NMEA0183_DSC_DATA_SIZE      ( 25 ) //!< Data of a DSC data set + 0 terminal
#define NMEA0183_DSC_SET_MAX_COUNT  (  8 ) //!< Maximum count of DSC data sets of a sentence kept

//! Data set of the DSC sentences (DSE, DSI and DSR)
typedef struct NMEA0183_DSCdataSet
{
  char Code[NMEA0183_DSC_CODE_SIZE]; //!< Code: two digits of ITU-R M.821 or M.825, preceded by 'C' for a command of a DSE
  char Data[NMEA0183_DSC_DATA_SIZE]; //!< Data of the set, empty if none
} NMEA0183_DSCdataSet;

/*! @brief DSE (Expanded Digital Selective Calling) sentence fields extraction structure
 * Format: `$--DSE,<Total:x>,<Number:x>,<Flag:Q/R/A>,<MMSI:xxxxxxxxxx>[,<Code:xx>,<Data:c--c>][...]*<CheckSum>`
 * Expansion of the data of a DSC, DSI or DSR sentence (ITU-R M.821), it follows it without an other sentence between them
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_DSEdata
{
  uint8_t TotalSentences;                                   //!< Total number of sentences of the message (1 and more)
  uint8_t SentenceNumber;                                   //!< Sentence number (1 and more)
  char Flag;                                                //!< 'Q' = query, 'R' = reply, 'A' = automatic
  char MMSI[NMEA0183_DSC_MMSI_SIZE];                        //!< Vessel MMSI, as in the associated sentence
  NMEA0183_DSCdataSet DataSets[NMEA0183_DSC_SET_MAX_COUNT]; //!< Data sets: code and data, in the order of the sentence
  uint8_t DataSetsCount;                                    //!< Count of data sets
} NMEA0183_DSEdata;

//-----------------------------------------------------------------------------

#define NMEA0183_DSC_AREA_SIZE  ( 23 ) //!< Geographic area (22 characters) + 0 terminal

/*! @brief DSI (DSC Transponder Initialize) sentence fields extraction structure
 * Format: `$--DSI,<Total:x>,<Number:x>,<MMSI:xxxxxxxxxx>,<Course:xxx>,<VesselType:xx>,<Area:x--x>[,<Code:xx>,<Data:c--c>][...],<Expansion:E>*<CheckSum>`
 * Data provided to a radiotelephone to make calls using Digital Selective Calling (ITU-R M.825)
 * @note The member of #NMEA0183_DecodedData is DSCinit: DSI is a macro of the STM32H7 (Display Serial Interface)
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_DSIdata
{
  uint8_t TotalSentences;                                   //!< Total number of sentences of the message
  uint8_t SentenceNumber;                                   //!< Sentence number
  char MMSI[NMEA0183_DSC_MMSI_SIZE];                        //!< MMSI of the station to call, empty for a call by area
  uint16_t Course;                                          //!< Course of the vessels addressed, degrees True
  uint8_t VesselType;                                       //!< Type of the vessels addressed
  char Area[NMEA0183_DSC_AREA_SIZE];                        //!< Geographic area addressed, coded as ITU-R M.825
  NMEA0183_DSCdataSet DataSets[NMEA0183_DSC_SET_MAX_COUNT]; //!< Data sets: code and data, in the order of the sentence
  uint8_t DataSetsCount;                                    //!< Count of data sets
  char Expansion;                                           //!< 'E' if a DSE sentence follows, ' ' else
} NMEA0183_DSIdata;

//-----------------------------------------------------------------------------

/*! @brief DSR (DSC Transponder Response) sentence fields extraction structure
 * Format: `$--DSR,<Total:x>,<Number:x>,<MMSI:xxxxxxxxxx>[,<Code:xx>,<Data:c--c>][...],<Expansion:E>*<CheckSum>`
 * Data received from a radiotelephone using Digital Selective Calling (ITU-R M.825)
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_DSRdata
{
  uint8_t TotalSentences;                                   //!< Total number of sentences of the message
  uint8_t SentenceNumber;                                   //!< Sentence number
  char MMSI[NMEA0183_DSC_MMSI_SIZE];                        //!< MMSI of the station responding
  NMEA0183_DSCdataSet DataSets[NMEA0183_DSC_SET_MAX_COUNT]; //!< Data sets: code and data, in the order of the sentence
  uint8_t DataSetsCount;                                    //!< Count of data sets
  char Expansion;                                           //!< 'E' if a DSE sentence follows, ' ' else
} NMEA0183_DSRdata;

//-----------------------------------------------------------------------------

#define NMEA0183_DATUM_MAX_SIZE  ( 4 ) //!< ASCII characters + 0 terminal

/*! @brief DTM (Datum Reference) sentence fields extraction structure
 * Format: `$--DTM,<LocalDatum:ccc>,<Subdivision:a>,<LatOffset:x.x>,<N/S>,<LonOffset:x.x>,<E/W>,<AltOffset:x.x>,<RefDatum:ccc>*<CheckSum>`
 * Local geodetic datum and datum offsets from a reference datum. Datum codes: W84 = WGS84 ; W72 = WGS72 ; S85 = SGS85 ; P90 = PE90 ; 999 = user defined
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Revised in IEC 61162-1 2024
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

#define NMEA0183_EVE_TAG_SIZE  ( 17 ) //!< Tag code of an EVE sentence + 0 terminal

/*! @brief EVE (General Event Message) sentence fields extraction structure
 * Format: `$--EVE,<hhmmss>,<Tag:c--c>,<Text:c--c>*<CheckSum>`
 * Event that the DOR and FIR sentences cannot describe
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Autronica BSL-336 document 116-P-BSL336 Rev A, which describes the use of its AutroSafe system
 */
typedef struct NMEA0183_EVEdata
{
  NMEA0183_Time Time;                  //!< UTC of the event
  char TagCode[NMEA0183_EVE_TAG_SIZE]; //!< Tag code of the source
  char Text[NMEA0183_EVENT_TEXT_SIZE]; //!< Event text
} NMEA0183_EVEdata;

//-----------------------------------------------------------------------------

/*! @brief FIR (Fire Detection) sentence fields extraction structure
 * Format: `$--FIR,<Type:a>,<hhmmss>,<System:aa>,<Division1:aa>,<Division2:xxx>,<Detector:xxx>,<Condition:a>,<AckState:a>,<Text:c--c>*<CheckSum>`
 * Fire alarm, fault or disablement of a detector
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Autronica BSL-336 document 116-P-BSL336 Rev A, which describes the use of its AutroSafe system
 */
typedef struct NMEA0183_FIRdata
{
  char MessageType;                          //!< 'E' = event (fire alarm), 'F' = fault, 'D' = disablement
  NMEA0183_Time Time;                        //!< UTC of the event
  char System[NMEA0183_SYSTEM_CODE_SIZE];    //!< Type of detector
  char Division1[NMEA0183_SYSTEM_CODE_SIZE]; //!< Division indicator 1
  uint16_t Division2;                        //!< Division indicator 2
  uint16_t DetectorNumber;                   //!< Detector number, or count of activated detectors
  char Condition;                            //!< 'A' = activation, 'V' = non-activation, 'X' = unknown
  char AckState;                             //!< 'A' = acknowledged, 'V' = not acknowledged
  char Text[NMEA0183_EVENT_TEXT_SIZE];       //!< Description
} NMEA0183_FIRdata;

//-----------------------------------------------------------------------------

/*! @brief FSI (Frequency Set Information) sentence fields extraction structure
 * Format: `$--FSI,<TxFreq:tttttt>,<RxFreq:rrrrrr>,<Mode:d/e/m/o/q/s/t/w/x/{/|>,<PowerLevel:0/1..9>[,<Status:R/C>]*<CheckSum>`
 * This sentence is used to set frequency, mode of operation and transmitter power level of a radiotelephone; to read out frequencies, mode and power and to acknowledge setting commands
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 * - NMEA 0183 3.01: `$--FSI,xxxxxx,xxxxxx,c,x*hh`
 * - IEC 61162-1 2010 and later: `$--FSI,xxxxxx,xxxxxx,c,x,a*hh` (sentence status flag, assumed to be the last field, like in the sentences of the amendment AT 0183 20150115)
 */
typedef struct NMEA0183_FSIdata
{
  uint32_t TxFrequency; //!< Transmitting frequency, in Hz
  uint32_t RxFrequency; //!< Receiving frequency, in Hz
  char Mode;            //!< Mode of operation: 'd' = F3E/G3E simplex, telephone ; 'e' = F3E/G3E duplex, telephone ; 'm' = J3E, telephone ; 'o' = H3E, telephone null for no information ; 'q' = F1B/J2B FEC NBDP, Telex/teleprinter ; 's' = F1B/J2B ARQ NBDP, Telex/teleprinter ; 't' = F1B/J2B receive only, teleprinter/DSC ; 'w' = F1B/J2B, teleprinter/DSC ; 'x' = A1A Morse, tape recorder ; '{' = A1A Morse, Morse key/head set ; '|' = F1C/F2C/F3C, FAX-machine
  char PowerLevel;      //!< Power level: '0' = Standby ; '1' = Lowest ; ... ; '9' = Highest
  char Status;          //!< Sentence status flag (IEC 61162-1 2010 and later): ' ' = Not specified in the frame ; 'R' = report of the settings ; 'C' = command to change the settings
} NMEA0183_FSIdata;

//-----------------------------------------------------------------------------

/*! @brief GBS (GNSS Satellite Fault Detection) sentence fields extraction structure
 * Format: `$--GBS,<hhmmss.zzz>,<ErrLat:x.x>,<ErrLon:x.x>,<ErrAlt:x.x>,<FailedSat:xx>,<Probability:x.x>,<Bias:x.x>,<BiasStdDev:x.x>[,<SystemID:h>,<SignalID:h>]*<CheckSum>`
 * Satellite fault detection (RAIM) data: expected errors due to the satellite that is the most likely to be faulty
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000, new fields in 2010, revised in 2024
 * - NMEA 3.00 and 3.01: `$--GBS,hhmmss.ss,x.x,x.x,x.x,xx,x.x,x.x,x.x*hh`
 * - NMEA 4.10 and later: `$--GBS,hhmmss.ss,x.x,x.x,x.x,xx,x.x,x.x,x.x,h,h*hh` (system ID, signal ID)
 * - NMEA 4.11: new values of the IDs for BeiDou and QZSS
 */
typedef struct NMEA0183_GBSdata
{
  NMEA0183_Time Time;         //!< Time of the GGA or GNS fix associated to this sentence, UTC
  uint32_t ErrorLatitude;     //!< Expected error in latitude, in meters (divide by 10^3 to get the real error)
  uint32_t ErrorLongitude;    //!< Expected error in longitude, in meters (divide by 10^3 to get the real error)
  uint32_t ErrorAltitude;     //!< Expected error in altitude, in meters (divide by 10^3 to get the real error)
  uint8_t FailedSatelliteID;  //!< ID number of the most likely failed satellite (0xFF if none)
  uint32_t MissedProbability; //!< Probability of missed detection for the most likely failed satellite (divide by 10^3 to get the real probability)
  int32_t EstimatedBias;      //!< Estimate of the bias on the most likely failed satellite, in meters (divide by 10^3 to get the real bias)
  uint32_t BiasStdDev;        //!< Standard deviation of the bias estimate, in meters (divide by 10^3 to get the real deviation)
  uint8_t SystemID;           //!< GNSS system ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
  uint8_t SignalID;           //!< GNSS signal ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
} NMEA0183_GBSdata;

//-----------------------------------------------------------------------------

#define NMEA0183_GFA_INTEGRITY_SIZE  ( 8 ) //!< Integrity status of a GFA sentence + 0 terminal

/*! @brief GFA (GNSS Fix Accuracy and Integrity) sentence fields extraction structure
 * Format: `$--GFA,<hhmmss.ss>,<HPL:x.x>,<VPL:x.x>,<StdMajor:x.x>,<StdMinor:x.x>,<Orientation:x.x>,<StdAltitude:x.x>,<SAL:x.x>,<Integrity:c--c>*<CheckSum>`
 * Protection levels and integrity of a GNSS fix
 *
 * @version Listed by NMEA 0183 4.11 ; format from the NavCom Sapphire manual
 */
typedef struct NMEA0183_GFAdata
{
  NMEA0183_Time Time;                          //!< UTC of the GGA or GNS fix
  uint32_t HorizontalProtectionLevel;          //!< HPL, meters (divide by 10^2)
  uint32_t VerticalProtectionLevel;            //!< VPL, meters (divide by 10^2)
  uint32_t StdDevSemiMajor;                    //!< Standard deviation of the semi-major axis of the error ellipse, meters (divide by 10^2)
  uint32_t StdDevSemiMinor;                    //!< Standard deviation of the semi-minor axis, meters (divide by 10^2)
  uint32_t Orientation;                        //!< Orientation of the semi-major axis, degrees True (divide by 10^4)
  uint32_t StdDevAltitude;                     //!< Standard deviation of the altitude, meters (divide by 10^2)
  uint32_t SelectedAccuracy;                   //!< Selected accuracy level, meters (divide by 10^2)
  char Integrity[NMEA0183_GFA_INTEGRITY_SIZE]; //!< One character by integrity source (RAIM, SBAS, Galileo): 'V' = not in use, 'S' = safe, 'C' = caution, 'U' = unsafe
} NMEA0183_GFAdata;

//-----------------------------------------------------------------------------

/*! @brief GGA (Global positioning system fixed data) sentence fields extraction structure
 * Format: `$--GGA,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<GPSquality:0/1/2/3/4/5/6/7/8>,<SatUsed:ss>,<HDOP:h.h(h)>,<Altitude:(-)aaa.a[a]>,M,<GeoidSep:(-)gg.g[g]>,M,<AgeDiff:cc.c[c]>,<DiffRef:rrrr>*<CheckSum>`
 * Time, position and fix related data for a GPS receiver
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 * - NMEA 0183 3.01: `$--GGA,hhmmss.ss,llll.ll,a,yyyyy.yy,a,x,xx,x.x,x.x,M,x.x,M,x.x,xxxx*hh`
 * - Dead reckoning: u-blox receivers set to NMEA 2.1 give the quality 1 instead of 6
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

/*! @brief GLC (Geographic Position, Loran-C) sentence fields extraction structure
 * Format: `$--GLC,<GRI:xxxx>,<MasterTOA:x.x>,<Status:A/B/C/S>[,<TD:x.x>,<Status:A/B/C/S>]x5*<CheckSum>`
 * Loran-C chain, status and time differences of the lines of position. The status is: A = valid, B = blink warning, C = cycle warning, S = SNR warning
 *
 * @version NMEA 0183 3.01 and 4.11 (listed)
 */
typedef struct NMEA0183_GLCdata
{
  uint16_t GRI;       //!< Group repetition interval, tens of microseconds
  uint32_t MasterTOA; //!< Time of arrival of the master, microseconds (divide by 10^3)
  char MasterStatus;  //!< Status of the master
  uint32_t TD1;       //!< Time difference 1, microseconds (divide by 10^3)
  char TD1status;     //!< Status of TD1
  uint32_t TD2;       //!< Time difference 2 (divide by 10^3)
  char TD2status;     //!< Status of TD2
  uint32_t TD3;       //!< Time difference 3 (divide by 10^3)
  char TD3status;     //!< Status of TD3
  uint32_t TD4;       //!< Time difference 4 (divide by 10^3)
  char TD4status;     //!< Status of TD4
  uint32_t TD5;       //!< Time difference 5 (divide by 10^3)
  char TD5status;     //!< Status of TD5
} NMEA0183_GLCdata;

//-----------------------------------------------------------------------------

/*! @brief GLL (Geographic Position - Latitude/Longitude) sentence fields extraction structure
 * Format: `$--GLL,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<hhmmss.zzz>,<Status:A/V>,<FAA:A/D/E/M/S/N>*<CheckSum>`
 * Latitude and Longitude of vessel position, time of position fix and status
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Before NMEA 2.30: `$--GLL,llll.ll,a,yyyyy.yy,a,hhmmss.ss,A*hh`
 * - NMEA 2.30 and later: `$--GLL,llll.ll,a,yyyyy.yy,a,hhmmss.ss,A,a*hh` (FAA mode indicator)
 * - Revised in IEC 61162-1 2024
 */
typedef struct NMEA0183_GLLdata
{
  NMEA0183_Coordinate Latitude;  //!< Latitude extracted
  NMEA0183_Coordinate Longitude; //!< Longitude extracted
  NMEA0183_Time Time;            //!< Time extracted
  char Status;                   //!< Status of the frame: 'A' = valid ; 'V' = void = warning
  char FAAmode;                  //!< FAA mode indicator (NMEA 2.30 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_GLLdata;

//-----------------------------------------------------------------------------

/*! @brief GMP (GNSS Map Projection Fix Data) sentence fields extraction structure
 * Format: `$--GMP,<hhmmss.zzz>,<Projection:c--c>,<Zone:c--c>,<X:x.x>,<Y:x.x>,<Mode:c--c>,<Satellites:xx>,<HDOP:x.x>,<Altitude:x.x>,<Separation:x.x>,<DiffAge:x.x>,<DiffStation:x.x>*<CheckSum>`
 * Fix of one or several GNSS in the coordinates of a map projection
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_GMPdata
{
  NMEA0183_Time Time;        //!< UTC of the position
  char Projection[4];        //!< Map projection: 'UTM' or 'LOC' (local)
  char MapZone[8];           //!< Map projection zone
  int32_t X;                 //!< X (northern) component of the grid coordinates (divide by 10^2)
  int32_t Y;                 //!< Y (eastern) component of the grid coordinates (divide by 10^2)
  char Mode[8];              //!< Mode indicator, one character by system (GPS, GLONASS, others)
  uint8_t SatellitesInUse;   //!< Total number of satellites in use
  uint16_t HDOP;             //!< HDOP (divide by 10^2)
  int32_t Altitude;          //!< Antenna altitude above mean sea level, meters (divide by 10^2)
  int32_t GeoidalSeparation; //!< Geoidal separation, meters (divide by 10^2)
  uint32_t DiffAge;          //!< Age of the differential data, seconds (divide by 10^2)
  uint16_t DiffStation;      //!< Differential reference station ID
} NMEA0183_GMPdata;

//-----------------------------------------------------------------------------

#define NMEA0183_GNS_MODE_MAX_SIZE  ( 9 ) //!< ASCII characters + 0 terminal (one character per satellite system)

/*! @brief GNS (GNSS Fix Data) sentence fields extraction structure
 * Format: `$--GNS,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<Mode:c--c>,<SatUsed:ss>,<HDOP:h.h>,<Altitude:(-)aaa.a>,<GeoidSep:(-)gg.g>,<AgeDiff:cc.c>,<DiffRef:rrrr>[,<NavStatus:S/C/U/V>]*<CheckSum>`
 * Fix data for single or combined satellite navigation systems (the sentence of the multi-constellation receivers, with the GN talker)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000, navigational status in 2010, revised in 2016 and 2024
 * - NMEA 0183 3.01: `$--GNS,hhmmss.ss,llll.ll,a,yyyyy.yy,a,c--c,xx,x.x,x.x,x.x,x.x,x.x*hh`
 * - NMEA 4.10 and later: `$--GNS,hhmmss.ss,llll.ll,a,yyyyy.yy,a,c--c,xx,x.x,x.x,x.x,x.x,x.x,a*hh` (navigational status)
 */
typedef struct NMEA0183_GNSdata
{
  NMEA0183_Time Time;                             //!< Time extracted
  NMEA0183_Coordinate Latitude;                   //!< Latitude extracted
  NMEA0183_Coordinate Longitude;                  //!< Longitude extracted
  char ModeIndicator[NMEA0183_GNS_MODE_MAX_SIZE]; //!< Mode indicators, one character per satellite system (GPS, GLONASS, Galileo, BeiDou, QZSS...): 'N' = No fix ; 'A' = Autonomous ; 'D' = Differential ; 'P' = Precise ; 'R' = Real Time Kinematic (fixed integers) ; 'F' = Float RTK ; 'E' = Estimated (dead reckoning) ; 'M' = Manual input ; 'S' = Simulator
  uint8_t SatellitesUsed;                         //!< Number of satellites in use (00 to 99), may be different from the number in view
  uint16_t HDOP;                                  //!< Horizontal Dilution of Precision (divide by 100 to get the real HDOP)
  int32_t Altitude;                               //!< Antenna altitude re: mean-sea-level (geoid) in meters (divide by 10^2 to get the real altitude)
  int32_t GeoidSeparation;                        //!< Geoidal separation in meters (divide by 10^2 to get the real geoid separation)
  uint16_t AgeOfDiffCorr;                         //!< Age of the differential data in seconds (divide by 10^2 to get the real age), null when DGPS is not used
  uint16_t DiffRefStationID;                      //!< Differential reference station ID (0000 to 1023)
  char NavigationStatus;                          //!< Navigational Status (NMEA 4.1 and later): ' ' = Not specified in the frame ; 'S' = Safe ; 'C' = Caution ; 'U' = Unsafe ; 'V' = Void
} NMEA0183_GNSdata;

//-----------------------------------------------------------------------------

#define NMEA0183_GRS_RESIDUAL_COUNT  ( 12 )

/*! @brief GRS (GNSS Range Residuals) sentence fields extraction structure
 * Format: `$--GRS,<hhmmss.zzz>,<Mode:0/1>,<Res1:x.x>,...,<Res12:x.x>[,<SystemID:h>,<SignalID:h>]*<CheckSum>`
 * Range residuals of the satellites used in the GGA or GNS fix, in the order of the GSA sentence
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000, new fields in 2010, revised in 2024
 * - NMEA 0183 3.01: `$--GRS,hhmmss.ss,x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x*hh`
 * - NMEA 4.10 and later: `$--GRS,hhmmss.ss,x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,x.x,h,h*hh` (system ID, signal ID)
 * - NMEA 4.11: new values of the IDs for BeiDou and QZSS
 */
typedef struct NMEA0183_GRSdata
{
  NMEA0183_Time Time;                            //!< Time of the GGA or GNS fix associated to this sentence, UTC
  uint8_t Mode;                                  //!< Mode: 0 = residuals were used to calculate the position given in the matching GGA or GNS sentence ; 1 = residuals were recomputed after the GGA or GNS position was computed
  int32_t Residual[NMEA0183_GRS_RESIDUAL_COUNT]; //!< Range residual of each satellite, in meters (divide by 10^2 to get the real residual), NMEA0183_NO_VALUE_S32 if empty
  uint8_t SystemID;                              //!< GNSS system ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
  uint8_t SignalID;                              //!< GNSS signal ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
} NMEA0183_GRSdata;

//-----------------------------------------------------------------------------

#define NMEA0183_SATELLITE_ID_COUNT  ( 12 )

/*! @brief GSA (GNSS DOP and Active Satellites) sentence fields extraction structure
 * Format: `$--GSA,<Mode1:A/M>,<Mode2:1/2/3>,[<Sat1:xx>],[<Sat2:xx>],[<Sat3:xx>],[<Sat4:xx>],[<Sat5:xx>],[<Sat6:xx>],[<Sat7:xx>],[<Sat8:xx>],[<Sat9:xx>],[<Sat10:xx>],[<Sat11:xx>],[<Sat12:xx>],<PDOP:p.p>,<HDOP:h.h>,<VDOP:v.v>[,<SystemID:h>]*<CheckSum>`
 * GNSS receiver operating mode, satellites used in the navigation solution reported by the GGA or GNS sentence, and DOP values
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New fields in IEC 61162-1 2010, revised in 2024
 * - NMEA 0183 3.01: `$--GSA,a,x,xx,xx,xx,xx,xx,xx,xx,xx,xx,xx,xx,xx,x.x,x.x,x.x*hh`
 * - NMEA 4.10 and later: `$--GSA,a,x,xx,xx,xx,xx,xx,xx,xx,xx,xx,xx,xx,xx,x.x,x.x,x.x,h*hh` (system ID)
 * - NMEA 4.11: new values of the IDs for BeiDou and QZSS
 */
typedef struct NMEA0183_GSAdata
{
  char Mode1;                                        //!< Mode: 'A' = Automatic, allowed to automatically switch 2D/3D ; 'M' = Manual, forced to operate in 2D or 3D mode
  char Mode2;                                        //!< Mode: '1' = Fix not available ; '2' = 2D (<4 SVs used) ; '3' = 3D (>3 SVs used)
  uint8_t SatelliteIDs[NMEA0183_SATELLITE_ID_COUNT]; //!< ID numbers of satellites used in solution
  uint16_t PDOP;                                     //!< Position Dilution of Precision (divide by 100 to get the real PDOP)
  uint16_t HDOP;                                     //!< Horizontal Dilution of Precision (divide by 100 to get the real HDOP)
  uint16_t VDOP;                                     //!< Vertical Dilution of Precision (divide by 100 to get the real VDOP)
  uint8_t SystemID;                                  //!< GNSS system ID (NMEA 4.10 and later): 1 = GPS ; 2 = GLONASS ; 3 = Galileo ; 4 = BeiDou ; 5 = QZSS ; 6 = NavIC ; 0xFF if the field is not in the frame
} NMEA0183_GSAdata;

//-----------------------------------------------------------------------------

/*! @brief GST (GNSS Pseudorange Error Statistics) sentence fields extraction structure
 * Format: `$--GST,<hhmmss.zzz>,<RMS:x.x>,<StdDevMajor:x.x>,<StdDevMinor:x.x>,<Orientation:x.x>,<StdDevLat:x.x>,<StdDevLon:x.x>,<StdDevAlt:x.x>*<CheckSum>`
 * Standard deviations of the pseudorange measurements and of the position, from the receiver autonomous integrity monitoring (RAIM)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Revised in IEC 61162-1 2024
 */
typedef struct NMEA0183_GSTdata
{
  NMEA0183_Time Time;            //!< Time of the GGA or GNS fix associated to this sentence, UTC
  uint32_t TotalRMS;             //!< RMS value of the standard deviation of the range inputs, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevSemiMajor;      //!< Standard deviation of semi-major axis of error ellipse, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevSemiMinor;      //!< Standard deviation of semi-minor axis of error ellipse, in meters (divide by 10^3 to get the real value)
  uint16_t OrientationSemiMajor; //!< Orientation of semi-major axis of error ellipse, degrees from true north (divide by 10^2 to get the real value)
  uint32_t StdDevLatitude;       //!< Standard deviation of latitude error, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevLongitude;      //!< Standard deviation of longitude error, in meters (divide by 10^3 to get the real value)
  uint32_t StdDevAltitude;       //!< Standard deviation of altitude error, in meters (divide by 10^3 to get the real value)
} NMEA0183_GSTdata;

//-----------------------------------------------------------------------------

#define NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES  ( 4 )

/*! @brief GSV (GNSS Satellites in View) sentence fields extraction structure
 * Format: `$--GSV,<Total:t>,<Curr:c>,<SatCount:ss>,<SV1:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>[,<SV2:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SV3:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SV4:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SignalID:h>]*<CheckSum>`
 * Number of satellites (SV) in view, satellite ID numbers, elevation, azimuth, and SNR value.
 * Four satellites maximum per transmission. Total number of sentences being transmitted and the number of the sentence being transmitted are indicated in the first two fields
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New fields in IEC 61162-1 2010, revised in 2024
 * - NMEA 0183 3.01: `$--GSV,x,x,xx,xx,xx,xxx,xx,...,xx,xx,xxx,xx*hh`
 * - NMEA 4.10 and later: `$--GSV,x,x,xx,xx,xx,xxx,xx,...,xx,xx,xxx,xx,h*hh` (signal ID)
 * - NMEA 4.11: new values of the IDs for BeiDou and QZSS
 */
typedef struct NMEA0183_GSVdata
{
  uint8_t TotalSentence;                                                //!< Total number of sentences (1 to 9) extracted
  uint8_t SentenceNumber;                                               //!< Sentence number (1 to 9) extracted
  uint8_t TotalSatellite;                                               //!< Total number of satellites in view extracted
  NMEA0183_SatelliteView SatView[NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES]; //!< Satellite view description (the satellites not in the frame are set to 0xFF)
  uint8_t SignalID;                                                     //!< GNSS signal ID (NMEA 4.10 and later), 0xFF if the field is not in the frame
} NMEA0183_GSVdata;

//-----------------------------------------------------------------------------

/*! @brief GTD (Geographic Position in Loran-C Time Differences) sentence fields extraction structure
 * Format: `$--GTD,<TD1:x.x>,<TD2:x.x>,<TD3:x.x>,<TD4:x.x>,<TD5:x.x>*<CheckSum>`
 * Time differences of the lines of position of the vessel
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_GTDdata
{
  uint32_t TD1; //!< Time difference 1, microseconds (divide by 10^3)
  uint32_t TD2; //!< Time difference 2 (divide by 10^3)
  uint32_t TD3; //!< Time difference 3 (divide by 10^3)
  uint32_t TD4; //!< Time difference 4 (divide by 10^3)
  uint32_t TD5; //!< Time difference 5 (divide by 10^3)
} NMEA0183_GTDdata;

//-----------------------------------------------------------------------------

/*! @brief GXA or GXF or GXP (Position Fix of a Transit Receiver) sentence fields extraction structure
 * Format: `$--GXA,<hhmmss.zzz>,<Latitude>,<N/S>,<Longitude>,<E/W>,<WaypointID>,<Satellite:x>*<CheckSum>`
 * Location and time of a Transit fix at a waypoint ; A = past position, F = predicted (estimated), P = present position
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_GXxdata
{
  NMEA0183_Time Time;                             //!< UTC of the position fix
  NMEA0183_Coordinate Latitude;                   //!< Latitude
  NMEA0183_Coordinate Longitude;                  //!< Longitude
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
  uint8_t SatelliteNumber;                        //!< Transit satellite number
} NMEA0183_GXxdata;

//-----------------------------------------------------------------------------

/*! @brief HBT (Heartbeat Supervision) sentence fields extraction structure
 * Format: `$--HBT,<Interval:x.x>,<Status:A/V>,<SeqID:x>*<CheckSum>`
 * Periodic sentence that shows that a device works
 *
 * @version Listed by NMEA 0183 4.11 ; format from the JRC JFE-400 manual
 */
typedef struct NMEA0183_HBTdata
{
  uint16_t Interval;    //!< Configured repeat interval, seconds (divide by 10^1)
  char Status;          //!< 'A' = normal operation, 'V' = not
  uint8_t SequentialID; //!< Sequential sentence identifier (0 to 9)
} NMEA0183_HBTdata;

//-----------------------------------------------------------------------------

/*! @brief HCC (Compass Heading) sentence fields extraction structure
 * Format: `$--HCC,<Heading:x.x>*<CheckSum>`
 * Vessel compass heading: it differs from the magnetic heading by the uncorrected magnetic deviation
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use HDG
 */
typedef struct NMEA0183_HCCdata
{
  uint16_t Heading; //!< Compass heading, degrees (divide by 10^2)
} NMEA0183_HCCdata;

//-----------------------------------------------------------------------------

/*! @brief HCD (Heading and Deviation) sentence fields extraction structure
 * Format: `$--HCD,<Magnetic:x.x>,M,<Compass:x.x>,H,<Deviation:x.x>,<E/W>*<CheckSum>`
 * Magnetic heading, compass heading and the deviation between them (an easterly deviation is subtracted from the compass heading)
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use HDG
 */
typedef struct NMEA0183_HCDdata
{
  uint16_t HeadingMagnetic;    //!< Magnetic heading, degrees (divide by 10^2)
  uint16_t HeadingCompass;     //!< Compass heading, degrees (divide by 10^2)
  NMEA0183_Magnetic Deviation; //!< Magnetic deviation, degrees (divide by 10^2) and direction
} NMEA0183_HCDdata;

//-----------------------------------------------------------------------------

/*! @brief HDG (Heading - Deviation and Variation) sentence fields extraction structure
 * Format: `$--HDG,<Heading:hh.h[h]>,<MagDev:dd.d[d]>,<E/W>,<MagVar:vv.v[v]>,<E/W>*<CheckSum>`
 * Heading (magnetic sensor reading), which if corrected for deviation, will produce Magnetic heading, which if offset by variation will provide True heading
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_HDGdata
{
  uint16_t Heading;            //!< Heading, in degree (divide by 10^2 to get the real heading)
  NMEA0183_Magnetic Deviation; //!< Magnetic deviation in degrees extracted
  NMEA0183_Magnetic Variation; //!< Magnetic variation in degrees extracted
} NMEA0183_HDGdata;

//-----------------------------------------------------------------------------

/*! @brief HDM (Heading - Magnetic) sentence fields extraction structure
 * Format: `$--HDM,<Heading:hh.h[h]>,M*<CheckSum>`
 * Actual vessel heading in degrees Magnetic produced by any device or system producing magnetic heading.
 *
 * @version HDM is not in the lists of NMEA 0183 3.01 and 4.11, nor in IEC 61162-1 2010 to 2024. Not recommended for new designs (NMEA, 10/2008): use HDG
 */
typedef struct NMEA0183_HDMdata
{
  uint16_t Heading; //!< Heading, in degree Magnetic (divide by 10^2 to get the real heading)
} NMEA0183_HDMdata;

//-----------------------------------------------------------------------------

/*! @brief HDT (Heading - True) sentence fields extraction structure
 * Format: `$--HDT,<Heading:hh.h[h]>,T*<CheckSum>`
 * Actual vessel heading in degrees True produced by any device or system producing true heading.
 *
 * @version NMEA 0183 3.01 ; deprecated in 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Not recommended for new designs (NMEA, 10/2008)
 */
typedef struct NMEA0183_HDTdata
{
  uint16_t Heading; //!< Heading, in degree True (divide by 10^2 to get the real heading)
} NMEA0183_HDTdata;

//-----------------------------------------------------------------------------

/*! @brief HMR (Heading - Monitor Receive) sentence fields extraction structure
 * Format: `$--HMR,<Sensor1ID>,<Sensor2ID>,<DifferenceLimit>,<ActualDifference>,<WarningFlag>,<Reading1>,<Status1>,<Type1>,<Deviation1>,<DeviationDirection1>,<Reading2>,<Status2>,<Type2>,<Deviation2>,<DeviationDirection2>,<Variation>,<VariationDirection>*<CheckSum>`
 * Heading data of two sensors, their difference and the monitoring status
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_HMRdata
{
  char Sensor1ID[12];        //!< Heading sensor 1 ID
  char Sensor2ID[12];        //!< Heading sensor 2 ID
  uint16_t DifferenceLimit;  //!< Difference limit setting in degrees (divide by 10^2)
  uint16_t ActualDifference; //!< Actual heading sensor difference in degrees (divide by 10^2)
  char WarningFlag;          //!< Warning flag: A = difference within the set limit, V = difference exceeds the set limit
  uint16_t Reading1;         //!< Heading reading of the sensor 1 in degrees (divide by 10^2)
  char Status1;              //!< Status of the sensor 1: A = data valid
  char Type1;                //!< Sensor 1 type: T = True, M = Magnetic
  uint16_t Deviation1;       //!< Deviation of the sensor 1 in degrees (divide by 10^2)
  char DeviationDirection1;  //!< Deviation direction of the sensor 1: E or W
  uint16_t Reading2;         //!< Heading reading of the sensor 2 in degrees (divide by 10^2)
  char Status2;              //!< Status of the sensor 2: A = data valid
  char Type2;                //!< Sensor 2 type: T = True, M = Magnetic
  uint16_t Deviation2;       //!< Deviation of the sensor 2 in degrees (divide by 10^2)
  char DeviationDirection2;  //!< Deviation direction of the sensor 2: E or W
  uint16_t Variation;        //!< Variation in degrees (divide by 10^2)
  char VariationDirection;   //!< Variation direction: E or W
} NMEA0183_HMRdata;

//-----------------------------------------------------------------------------

/*! @brief HMS (Heading - Monitor Set) sentence fields extraction structure
 * Format: `$--HMS,<Sensor1ID>,<Sensor2ID>,<MaximumDifference>*<CheckSum>`
 * Selection of the two heading sensors to monitor and the maximum difference allowed
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_HMSdata
{
  char Sensor1ID[12];         //!< Heading sensor 1 ID
  char Sensor2ID[12];         //!< Heading sensor 2 ID
  uint16_t MaximumDifference; //!< Maximum difference allowed between the sensors in degrees (divide by 10^2)
} NMEA0183_HMSdata;

//-----------------------------------------------------------------------------

/*! @brief HSC (Heading Steering Command) sentence fields extraction structure
 * Format: `$--HSC,<HeadingTrue:h.h>,T,<HeadingMag:h.h>,M[,<Status:R/C>]*<CheckSum>`
 * Commanded heading to steer
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - NMEA 0183 3.01: `$--HSC,x.x,T,x.x,M*hh`
 * - IEC 61162-1 2010 and later: `$--HSC,x.x,T,x.x,M,a*hh` (sentence status flag, assumed to be the last field, like in the sentences of the amendment AT 0183 20150115)
 */
typedef struct NMEA0183_HSCdata
{
  uint16_t HeadingTrue;     //!< Heading to steer, degrees True (divide by 10^2 to get the real heading)
  uint16_t HeadingMagnetic; //!< Heading to steer, degrees Magnetic (divide by 10^2 to get the real heading)
  char Status;              //!< Sentence status flag (IEC 61162-1 2010 and later): ' ' = Not specified in the frame ; 'R' = report of the settings ; 'C' = command to change the settings
} NMEA0183_HSCdata;

//-----------------------------------------------------------------------------

/*! @brief HTC (Heading/Track Control Command) sentence fields extraction structure
 * Format: `$--HTC,<Override>,<RudderAngle>,<RudderDirection>,<SteeringMode>,<TurnMode>,<RudderLimit>,<OffHeadingLimit>,<TurnRadius>,<TurnRate>,<HeadingToSteer>,<OffTrackLimit>,<Track>,<HeadingReference>*<CheckSum>`
 * Command to a heading controller: values, modes and references to set
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_HTCdata
{
  char Override;            //!< Override: A = in use, V = not in use
  int32_t RudderAngle;      //!< Commanded rudder angle in degrees (divide by 10^2)
  char RudderDirection;     //!< Commanded rudder direction: L = port, R = starboard
  char SteeringMode;        //!< Selected steering mode: M = manual, S = stand-alone, H = heading control, T = track control, R = rudder control
  char TurnMode;            //!< Turn mode: R = radius controlled, T = turn rate controlled, N = turn is not controlled
  uint16_t RudderLimit;     //!< Commanded rudder limit in degrees (divide by 10^2)
  uint16_t OffHeadingLimit; //!< Commanded off-heading limit in degrees (divide by 10^2)
  uint16_t TurnRadius;      //!< Commanded radius of turn for heading changes in nautical miles (divide by 10^2)
  int32_t TurnRate;         //!< Commanded rate of turn for heading changes in degrees per minute (divide by 10^2)
  uint16_t HeadingToSteer;  //!< Commanded heading-to-steer in degrees (divide by 10^2)
  uint16_t OffTrackLimit;   //!< Commanded off-track limit in nautical miles (divide by 10^2)
  uint16_t Track;           //!< Commanded track in degrees (divide by 10^2)
  char HeadingReference;    //!< Heading reference in use: T = True, M = Magnetic
} NMEA0183_HTCdata;

//-----------------------------------------------------------------------------

/*! @brief HTD (Heading/Track Control Data) sentence fields extraction structure
 * Format: `$--HTD,<Override>,<RudderAngle>,<RudderDirection>,<SteeringMode>,<TurnMode>,<RudderLimit>,<OffHeadingLimit>,<TurnRadius>,<TurnRate>,<HeadingToSteer>,<OffTrackLimit>,<Track>,<HeadingReference>,<RudderStatus>,<OffHeadingStatus>,<OffTrackStatus>,<VesselHeading>*<CheckSum>`
 * Data from a heading controller: values, modes and references in use
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_HTDdata
{
  char Override;            //!< Override: A = in use, V = not in use
  int32_t RudderAngle;      //!< Commanded rudder angle in degrees (divide by 10^2)
  char RudderDirection;     //!< Commanded rudder direction: L = port, R = starboard
  char SteeringMode;        //!< Selected steering mode: M = manual, S = stand-alone, H = heading control, T = track control, R = rudder control
  char TurnMode;            //!< Turn mode: R = radius controlled, T = turn rate controlled, N = turn is not controlled
  uint16_t RudderLimit;     //!< Commanded rudder limit in degrees (divide by 10^2)
  uint16_t OffHeadingLimit; //!< Commanded off-heading limit in degrees (divide by 10^2)
  uint16_t TurnRadius;      //!< Commanded radius of turn for heading changes in nautical miles (divide by 10^2)
  int32_t TurnRate;         //!< Commanded rate of turn for heading changes in degrees per minute (divide by 10^2)
  uint16_t HeadingToSteer;  //!< Commanded heading-to-steer in degrees (divide by 10^2)
  uint16_t OffTrackLimit;   //!< Commanded off-track limit in nautical miles (divide by 10^2)
  uint16_t Track;           //!< Commanded track in degrees (divide by 10^2)
  char HeadingReference;    //!< Heading reference in use: T = True, M = Magnetic
  char RudderStatus;        //!< Rudder status: A = within limits, V = limit reached or exceeded
  char OffHeadingStatus;    //!< Off-heading status: A = within limits, V = limit reached or exceeded
  char OffTrackStatus;      //!< Off-track status: A = within limits, V = limit reached or exceeded
  uint16_t VesselHeading;   //!< Vessel heading in degrees (divide by 10^2)
} NMEA0183_HTDdata;

//-----------------------------------------------------------------------------

/*! @brief HVD or HVM (Magnetic Variation) sentence fields extraction structure
 * Format: `$--HVx,<Variation:x.x>,<E/W>*<CheckSum>`
 * Magnetic variation, automatically derived (HVD) or manually entered (HVM). An easterly variation is subtracted from the true heading
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use HDG
 */
typedef struct NMEA0183_HVxdata
{
  NMEA0183_Magnetic Variation; //!< Magnetic variation, degrees (divide by 10^2) and direction
} NMEA0183_HVxdata;

//-----------------------------------------------------------------------------

#define NMEA0183_IMA_NAME_SIZE     ( 13 ) //!< Vessel name of IMA (12 characters) + 0 terminal
#define NMEA0183_IMA_CALLSIGN_SIZE  ( 8 ) //!< Radio call sign of IMA (7 characters) + 0 terminal

/*! @brief IMA (Vessel Identification) sentence fields extraction structure
 * Format: `$--IMA,<Name:c--c>,<CallSign:c--c>,<Latitude:llll.ll>,<N/S>,<Longitude:yyyyy.yy>,<E/W>,<HeadingTrue:x.x>,T,<HeadingMag:x.x>,M,<Speed:x.x>,N*<CheckSum>`
 * Name, call sign, position, heading and speed of the vessel
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_IMAdata
{
  char VesselName[NMEA0183_IMA_NAME_SIZE];   //!< Vessel name (12 characters)
  char CallSign[NMEA0183_IMA_CALLSIGN_SIZE]; //!< Radio call sign
  NMEA0183_Coordinate Latitude;              //!< Latitude
  NMEA0183_Coordinate Longitude;             //!< Longitude
  uint16_t HeadingTrue;                      //!< Heading, degrees True (divide by 10^2)
  uint16_t HeadingMagnetic;                  //!< Heading, degrees Magnetic (divide by 10^2)
  uint32_t Speed;                            //!< Speed, knots (divide by 10^2)
} NMEA0183_IMAdata;

//-----------------------------------------------------------------------------

#define NMEA0183_LORAN_STATIONS  ( 6 ) //!< Loran-C stations of a sentence: master and 5 secondaries

/*! @brief LCD (Loran-C Signal Data) sentence fields extraction structure
 * Format: `$--LCD,<GRI:xxxx>[,<SNR:xxx>,<ECD:xxx>]x6*<CheckSum>`
 * Signal to noise ratio and pulse shape (ECD) of the Loran-C master and 5 secondaries
 * @note The member of #NMEA0183_DecodedData is LoranLCD: LCD is a macro of some microcontrollers
 *
 * @version NMEA 0183 3.01 and 4.11 (listed)
 */
typedef struct NMEA0183_LCDdata
{
  uint16_t GRI;                          //!< Group repetition interval, tens of microseconds
  uint16_t SNR[NMEA0183_LORAN_STATIONS]; //!< Signal to noise ratio (0 to 999): master then secondaries 1 to 5
  int16_t ECD[NMEA0183_LORAN_STATIONS];  //!< Relative envelope to cycle difference (-999 to 999): master then secondaries 1 to 5
} NMEA0183_LCDdata;

//-----------------------------------------------------------------------------

/*! @brief LR1 (Long-Range Reply with destination for function request "A") sentence fields extraction structure
 * Format: `$--LR1,<SequenceNumber>,<MMSIResponder>,<MMSIRequestor>,<ShipName>,<CallSign>,<IMOnumber>*<CheckSum>`
 * Reply with the identification of the responder (ship name, call sign and IMO number) to a long-range interrogation
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_LR1data
{
  uint8_t SequenceNumber; //!< Sequence number (0 to 9), the same as the LRI and LRF sentences
  uint32_t MMSIResponder; //!< MMSI of the responder
  uint32_t MMSIRequestor; //!< MMSI of the requestor (reply destination)
  char ShipName[21];      //!< Ship name (1 to 20 characters)
  char CallSign[8];       //!< Call sign (1 to 7 characters)
  uint32_t IMOnumber;     //!< IMO number (9 digits)
} NMEA0183_LR1data;

//-----------------------------------------------------------------------------

/*! @brief LR2 (Long-Range Reply for function requests "B", "C", "E" and "F") sentence fields extraction structure
 * Format: `$--LR2,<SequenceNumber>,<MMSIResponder>,<Date>,<Time>,<Latitude>,<N/S>,<Longitude>,<E/W>,<CourseTrue>,T,<SpeedKnots>,N*<CheckSum>`
 * Reply with the position, the course and the speed of the responder
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_LR2data
{
  uint8_t SequenceNumber;        //!< Sequence number (0 to 9)
  uint32_t MMSIResponder;        //!< MMSI of the responder
  uint32_t Date;                 //!< Date of the position (ddmmyyyy)
  NMEA0183_Time Time;            //!< UTC of the position
  NMEA0183_Coordinate Latitude;  //!< Latitude of the responder
  NMEA0183_Coordinate Longitude; //!< Longitude of the responder
  uint16_t CourseTrue;           //!< Course over ground in degrees True (divide by 10^2)
  uint16_t SpeedKnots;           //!< Speed over ground in knots (divide by 10^2)
} NMEA0183_LR2data;

//-----------------------------------------------------------------------------

/*! @brief LR3 (Long-Range Reply for function request "I", "O", "P", "U" and "W") sentence fields extraction structure
 * Format: `$--LR3,<SequenceNumber>,<MMSIResponder>,<Destination>,<ETAdate>,<ETAtime>,<Draught>,<ShipCargo>,<ShipLength>,<ShipBreadth>,<ShipType>,<PersonsOnBoard>*<CheckSum>`
 * Reply with the voyage data of the responder
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_LR3data
{
  uint8_t SequenceNumber;  //!< Sequence number (0 to 9)
  uint32_t MMSIResponder;  //!< MMSI of the responder
  char Destination[21];    //!< Voyage destination (1 to 20 characters)
  uint32_t ETAdate;        //!< ETA date (ddmmyy)
  NMEA0183_Time ETAtime;   //!< ETA time (UTC)
  uint16_t Draught;        //!< Draught in meters (divide by 10^2)
  uint16_t ShipCargo;      //!< Ship and cargo (divide by 10^2)
  uint16_t ShipLength;     //!< Ship length in meters (divide by 10^2)
  uint16_t ShipBreadth;    //!< Ship breadth in meters (divide by 10^2)
  uint16_t ShipType;       //!< Ship type (divide by 10^2)
  uint16_t PersonsOnBoard; //!< Persons on board (divide by 10^2)
} NMEA0183_LR3data;

//-----------------------------------------------------------------------------

/*! @brief LRF (Long-Range Function) sentence fields extraction structure
 * Format: `$--LRF,<SequenceNumber>,<MMSIRequestor>,<NameOfRequestor>,<FunctionRequest>,<FunctionReplyStatus>*<CheckSum>`
 * Function request and reply status of a long-range interrogation (follows the LRI sentence)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_LRFdata
{
  uint8_t SequenceNumber;       //!< Sequence number (0 to 9), the same as the LRI sentence
  uint32_t MMSIRequestor;       //!< MMSI of the requestor
  char NameOfRequestor[21];     //!< Name of the requestor (1 to 20 characters)
  char FunctionRequest[27];     //!< Function request (1 to 26 characters)
  char FunctionReplyStatus[27]; //!< Function reply status (1 to 26 characters)
} NMEA0183_LRFdata;

//-----------------------------------------------------------------------------

/*! @brief LRI (Long-Range Interrogation) sentence fields extraction structure
 * Format: `$--LRI,<SequenceNumber>,<ControlFlag>,<MMSIRequestor>,<MMSIDestination>,<NorthEastLatitude>,<N/S>,<NorthEastLongitude>,<E/W>,<SouthWestLatitude>,<N/S>,<SouthWestLongitude>,<E/W>*<CheckSum>`
 * Long-range interrogation of an AIS unit (follows by the LRF sentence)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_LRIdata
{
  uint8_t SequenceNumber;                 //!< Sequence number (0 to 9)
  char ControlFlag;                       //!< Control flag
  uint32_t MMSIRequestor;                 //!< MMSI of the requestor
  uint32_t MMSIDestination;               //!< MMSI of the destination
  NMEA0183_Coordinate NorthEastLatitude;  //!< Latitude of the north-east corner
  NMEA0183_Coordinate NorthEastLongitude; //!< Longitude of the north-east corner
  NMEA0183_Coordinate SouthWestLatitude;  //!< Latitude of the south-west corner
  NMEA0183_Coordinate SouthWestLongitude; //!< Longitude of the south-west corner
} NMEA0183_LRIdata;

//-----------------------------------------------------------------------------

/*! @brief MDA (Meteorological Composite) sentence fields extraction structure
 * Format: `$--MDA,<PressInch:x.x>,I,<PressBar:x.x>,B,<AirTemp:x.x>,C,<WaterTemp:x.x>,C,<RelHumidity:x.x>,<AbsHumidity:x.x>,<DewPoint:x.x>,C,<WindTrue:x.x>,T,<WindMag:x.x>,M,<WindKnots:x.x>,N,<WindMS:x.x>,M*<CheckSum>`
 * Meteorological quantities, combining the data of the MTW and MWD sentences
 *
 * @version MDA is not in the lists of NMEA 0183 3.01 and 4.11, nor in IEC 61162-1 2010 to 2024. Not recommended for new designs (NMEA, 10/2008): use MTW, MWV and XDR
 */
typedef struct NMEA0183_MDAdata
{
  uint32_t PressureInches;        //!< Barometric pressure, inches of mercury (divide by 10^4 to get the real pressure)
  uint32_t PressureBars;          //!< Barometric pressure, bars (divide by 10^4 to get the real pressure)
  int32_t AirTemperature;         //!< Air temperature, degrees Celsius (divide by 10^2 to get the real temperature)
  int32_t WaterTemperature;       //!< Water temperature, degrees Celsius (divide by 10^2 to get the real temperature)
  uint32_t RelativeHumidity;      //!< Relative humidity, percent (divide by 10^2 to get the real humidity)
  uint32_t AbsoluteHumidity;      //!< Absolute humidity, percent (divide by 10^2 to get the real humidity)
  int32_t DewPoint;               //!< Dew point, degrees Celsius (divide by 10^2 to get the real temperature)
  uint16_t WindDirectionTrue;     //!< Wind direction, degrees True (divide by 10^2 to get the real direction)
  uint16_t WindDirectionMagnetic; //!< Wind direction, degrees Magnetic (divide by 10^2 to get the real direction)
  uint32_t WindSpeedKnots;        //!< Wind speed, knots (divide by 10^2 to get the real speed)
  uint32_t WindSpeedMS;           //!< Wind speed, meters per second (divide by 10^2 to get the real speed)
} NMEA0183_MDAdata;

//-----------------------------------------------------------------------------

/*! @brief MEB (Message Input for Broadcast, Command) sentence fields extraction structure
 * Format: `!--MEB,<Total:x>,<Number:x>,<SeqID:x>,<Channel:x>,<MMSI:xxxxxxxxx>,<MessageID:xx>,<Index:x>,<Behaviour:x>,<DestMMSI:xxxxxxxxx>,<BinaryFlag:x>,<Flag:R/C>,<Data:s--s>,<FillBits:x>*<CheckSum>`
 * Message given to an AIS aid to navigation station to be stored or broadcast. The data are in AIS 6-bit ASCII armoring
 *
 * @version Listed by NMEA 0183 4.11 ; format from the easyAtoN user guide V4.0 (Weatherdock)
 */
typedef struct NMEA0183_MEBdata
{
  uint8_t TotalSentences;                   //!< Total number of sentences needed to transfer the message (1 to 9)
  uint8_t SentenceNumber;                   //!< Sentence number (1 to 9)
  uint8_t SequentialID;                     //!< Sequential message identifier (0 to 3)
  uint8_t Channel;                          //!< Channel for the broadcast: 0 = no preference, 1 = A, 2 = B, 3 = both
  uint32_t MMSI;                            //!< MMSI of the station (AID and CBR)
  uint8_t MessageID;                        //!< ITU-R M.1371 message: 6, 8, 12, 14, 25 or 26
  uint8_t MessageIDindex;                   //!< Index of the message
  uint8_t Behaviour;                        //!< Broadcast behaviour: 0 = stored and scheduled by CBR, 1 = single transmission
  uint32_t DestinationMMSI;                 //!< Destination of an addressed message
  uint8_t BinaryDataFlag;                   //!< 0 = unstructured binary data, 1 = application identifier used
  char StatusFlag;                          //!< 'R' = report of the current settings, 'C' = command to change them
  char Data[NMEA0183_VDM_PAYLOAD_MAX_SIZE]; //!< Encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  uint8_t FillBits;                         //!< Count of fill bits at the end of the data
} NMEA0183_MEBdata;

//-----------------------------------------------------------------------------

/*! @brief MHU (Humidity) sentence fields extraction structure
 * Format: `$--MHU,<Relative:x.x>,<Absolute:x.x>,<DewPoint:x.x>,C*<CheckSum>`
 * Humidity and dew point
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use XDR
 */
typedef struct NMEA0183_MHUdata
{
  uint32_t RelativeHumidity; //!< Relative humidity, percent (divide by 10^2)
  uint32_t AbsoluteHumidity; //!< Absolute humidity, percent (divide by 10^2)
  int32_t DewPoint;          //!< Dew point, degrees Celsius (divide by 10^2)
} NMEA0183_MHUdata;

//-----------------------------------------------------------------------------

/*! @brief MLA (GLONASS Almanac Data) sentence fields extraction structure
 * Format: `$--MLA,<Total:x.x>,<Number:x.x>,<SatID:xx>,<Day:x.x>,<Health:hh>,<e:hhhh>,<dT:hh>,<w:hhhh>,<tcMSB:hhhh>,<dTn:hhhhhh>,<tn:hhhhhh>,<Lambda:hhhhhh>,<di:hhhhhh>,<tcLSB:hhh>,<tn:hhh>*<CheckSum>`
 * Complete almanac of one GLONASS satellite, one sentence by satellite. The values are the fields of the GLONASS Interface Control Document (table 4.3)
 *
 * @version NMEA 0183 3.01 and 4.11
 */
typedef struct NMEA0183_MLAdata
{
  uint8_t TotalSentences;          //!< Total number of sentences
  uint8_t SentenceNumber;          //!< Sentence number
  uint8_t SatelliteID;             //!< Satellite ID (slot number + 64)
  uint16_t CalendarDay;            //!< NA, calendar day count within the four years period
  uint8_t HealthAndFrequency;      //!< CnA health (bits 7:6) and HnA carrier frequency number (bits 4:0)
  uint16_t Eccentricity;           //!< Eccentricity
  uint8_t DeltaTdot;               //!< Rate of change of the draconitic circling time
  uint16_t ArgumentOfPerigee;      //!< Argument of perigee
  uint16_t TimeScaleCorrectionMSB; //!< 16 MSB of the system time scale correction
  uint32_t DeltaT;                 //!< Correction of the draconitic circling time
  uint32_t AscendingNodeTime;      //!< Time of the ascending node (almanac reference time)
  uint32_t AscendingNodeLongitude; //!< Greenwich longitude of the ascending node
  uint32_t InclinationCorrection;  //!< Correction of the average inclination angle
  uint16_t TimeScaleCorrectionLSB; //!< 12 LSB of the system time scale correction
  uint16_t TimeScaleShift;         //!< Course value of the time scale shift
} NMEA0183_MLAdata;

//-----------------------------------------------------------------------------

/*! @brief MMB (Barometer) sentence fields extraction structure
 * Format: `$--MMB,<Inches:x.x>,I,<Bars:x.x>,B*<CheckSum>`
 * Barometric pressure
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use XDR
 */
typedef struct NMEA0183_MMBdata
{
  uint32_t PressureInches; //!< Barometric pressure, inches of mercury (divide by 10^4)
  uint32_t PressureBars;   //!< Barometric pressure, bars (divide by 10^4)
} NMEA0183_MMBdata;

//-----------------------------------------------------------------------------

/*! @brief MSK (Control for a Beacon Receiver) sentence fields extraction structure
 * Format: `$--MSK,<Frequency>,<FrequencyMode>,<BitRate>,<BitRateMode>,<StatusInterval>,<Channel>*<CheckSum>`
 * Control of a MSK (beacon) receiver
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 */
typedef struct NMEA0183_MSKdata
{
  uint16_t Frequency;     //!< Beacon frequency in kHz (283.5 to 325.0, divide by 10)
  char FrequencyMode;     //!< Frequency mode: A = auto, M = manual
  uint16_t BitRate;       //!< Beacon bit rate in bits per second (25, 50, 100, 200)
  char BitRateMode;       //!< Bit rate mode: A = auto, M = manual
  uint8_t StatusInterval; //!< Interval for sending the MSS sentence in seconds, null if not sent
  uint8_t Channel;        //!< Channel number (1 for single channel receivers)
} NMEA0183_MSKdata;

//-----------------------------------------------------------------------------

/*! @brief MSS (MSK Receiver Signal Status) sentence fields extraction structure
 * Format: `$--MSS,<SignalStrength>,<SNR>,<Frequency>,<BitRate>,<Channel>*<CheckSum>`
 * Signal-to-noise ratio, signal strength, frequency and bit rate of a MSK (beacon) receiver
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 */
typedef struct NMEA0183_MSSdata
{
  uint16_t SignalStrength; //!< Signal strength in dB re: 1 uV/m
  uint16_t SNR;            //!< Signal-to-noise ratio in dB
  uint16_t Frequency;      //!< Beacon frequency in kHz (divide by 10)
  uint16_t BitRate;        //!< Beacon bit rate in bits per second
  uint8_t Channel;         //!< Channel number
} NMEA0183_MSSdata;

//-----------------------------------------------------------------------------

/*! @brief MTA (Air Temperature) sentence fields extraction structure
 * Format: `$--MTA,<Temperature:x.x>,C*<CheckSum>`
 * Air temperature
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use XDR
 */
typedef struct NMEA0183_MTAdata
{
  int32_t AirTemperature; //!< Air temperature, degrees Celsius (divide by 10^2)
} NMEA0183_MTAdata;

//-----------------------------------------------------------------------------

/*! @brief MTW (Water Temperature) sentence fields extraction structure
 * Format: `$--MTW,<WaterTemp:t.t[t]>,C*<CheckSum>`
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_MTWdata
{
  int16_t WaterTemp; //!< Water temperature, in degree Celcius (divide by 10^2 to get the real temperature)
} NMEA0183_MTWdata;

//-----------------------------------------------------------------------------

/*! @brief MWD (Wind Direction & Speed) sentence fields extraction structure
 * Format: `$--MWD,<DirTrue:x.x>,T,<DirMag:x.x>,M,<Knots:x.x>,N,<MS:x.x>,M*<CheckSum>`
 * The direction from which the wind blows across the earth's surface, with respect to north, and the speed of the wind
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_MWDdata
{
  uint16_t DirectionTrue;     //!< Wind direction, degrees True (divide by 10^2 to get the real direction)
  uint16_t DirectionMagnetic; //!< Wind direction, degrees Magnetic (divide by 10^2 to get the real direction)
  uint32_t SpeedKnots;        //!< Wind speed, knots (divide by 10^2 to get the real speed)
  uint32_t SpeedMS;           //!< Wind speed, meters per second (divide by 10^2 to get the real speed)
} NMEA0183_MWDdata;

//-----------------------------------------------------------------------------

/*! @brief MWH (Wave Height) sentence fields extraction structure
 * Format: `$--MWH,<Feet:x.x>,f,<Meters:x.x>,M*<CheckSum>`
 * Height of the waves
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_MWHdata
{
  uint32_t HeightFeet;   //!< Wave height, feet (divide by 10^2)
  uint32_t HeightMeters; //!< Wave height, meters (divide by 10^2)
} NMEA0183_MWHdata;

//-----------------------------------------------------------------------------

/*! @brief MWS (Wind and Sea State) sentence fields extraction structure
 * Format: `$--MWS,<WindForce:xx>,<SeaState:xx>*<CheckSum>`
 * Beaufort codes of the wind and of the sea
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_MWSdata
{
  uint8_t WindForce; //!< Beaufort wind force code
  uint8_t SeaState;  //!< Beaufort sea state code
} NMEA0183_MWSdata;

//-----------------------------------------------------------------------------

/*! @brief MWV (Wind Speed and Angle) sentence fields extraction structure
 * Format: `$--MWV,<WindAngle:www[.w][w]>,<T/R>,<WindSpeed:ss[.s][s]>,<K/M/N/S>,<A/V>*<CheckSum>`
 * When the reference field is set to R (Relative), data is provided giving the wind angle in relation to the vessel's bow/centerline and the wind speed, both relative to the (moving) vessel. Also called apparent wind, this is the wind speed as felt when standing on the (moving) ship.
 * When the reference field is set to T (Theoretical, calculated actual wind), data is provided giving the wind angle in relation to the vessel's bow/centerline and the wind speed as if the vessel was stationary. On a moving ship these data can be calculated by combining the measured relative wind with the vessel's own speed.
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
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

/*! @brief NRM (NAVTEX Receiver Mask Command) sentence fields extraction structure
 * Format: `$--NRM,<Function:x>,<Frequency:x>,<AreaMask:hhhhhhhh>,<TypeMask:hhhhhhhh>[,<Flag:R/C>]*<CheckSum>`
 * Masks of the messages of a NAVTEX receiver
 *
 * @version Listed by NMEA 0183 4.11 ; format from the SAILOR 6390 and Samyung SNX-300 manuals (the status flag is only in the SAILOR one)
 */
typedef struct NMEA0183_NRMdata
{
  uint8_t FunctionCode;     //!< 0 = request, 1 = storage mask, 2 = printer mask, 3 = INS mask
  uint8_t FrequencyIndex;   //!< 1 = 490 kHz, 2 = 518 kHz, 3 = 4209.5 kHz
  uint32_t AreaMask;        //!< Transmitter coverage areas: bit 0 = 'A' to bit 25 = 'Z'
  uint32_t MessageTypeMask; //!< Message types: bit 0 = 'A' to bit 25 = 'Z'
  char StatusFlag;          //!< 'R' or 'C' (' ' if not in the frame)
} NMEA0183_NRMdata;

//-----------------------------------------------------------------------------

#define NMEA0183_NRX_CODE_SIZE  (  5 ) //!< NAVTEX message code (4 characters) + 0 terminal
#define NMEA0183_NRX_BODY_SIZE  ( 65 ) //!< Body of a NRX sentence + 0 terminal

/*! @brief NRX (NAVTEX Received Message) sentence fields extraction structure
 * Format: `$--NRX,<Total:xxx>,<Number:xxx>,<SeqID:xx>,<Code:aaxx>,<Frequency:x>,<hhmmss.ss>,<Day:xx>,<Month:xx>,<Year:xxxx>,<Characters:x.x>,<BadCharacters:x.x>,<Status:A/V>,<Body:c--c>*<CheckSum>`
 * Message received by a NAVTEX receiver. The sentences after the first one can have the fields from the code to the status empty. The reserved characters of the body are given as ^hh
 *
 * @version Listed by NMEA 0183 4.11 ; format from the SAILOR 6390 and Samyung SNX-300 manuals
 */
typedef struct NMEA0183_NRXdata
{
  uint16_t TotalSentences;                  //!< Total number of sentences of the message (1 to 999)
  uint16_t SentenceNumber;                  //!< Sentence number (1 to 999)
  uint8_t SequentialID;                     //!< Sequential message identifier (0 to 99)
  char MessageCode[NMEA0183_NRX_CODE_SIZE]; //!< NAVTEX code: area, type and serial number
  uint8_t FrequencyIndex;                   //!< 0 = not received on air, 1 = 490 kHz, 2 = 518 kHz, 3 = 4209.5 kHz
  NMEA0183_Time Time;                       //!< UTC of the reception
  NMEA0183_Date Date;                       //!< Date of the reception
  uint32_t CharacterCount;                  //!< Count of characters of the body of the message
  uint32_t BadCharacterCount;               //!< Count of bad characters
  char Status;                              //!< 'A' = correct reception, 'V' = incorrect
  char Body[NMEA0183_NRX_BODY_SIZE];        //!< Message body of this sentence
} NMEA0183_NRXdata;

//-----------------------------------------------------------------------------

/*! @brief OLN (Omega Lane Numbers) sentence fields extraction structure
 * Format: `$--OLN,<Pair1:aa>,<Lane:xxx>,<Centilane:xxx>,<Pair2:aa>,<Lane:xxx>,<Centilane:xxx>,<Pair3:aa>,<Lane:xxx>,<Centilane:xxx>*<CheckSum>`
 * Omega lines of position
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_OLNdata
{
  char Pair1[3];       //!< Station pair 1
  uint16_t Lane1;      //!< Lane number of the pair 1
  uint16_t Centilane1; //!< Centilane number of the pair 1
  char Pair2[3];       //!< Station pair 2
  uint16_t Lane2;      //!< Lane number of the pair 2
  uint16_t Centilane2; //!< Centilane number of the pair 2
  char Pair3[3];       //!< Station pair 3
  uint16_t Lane3;      //!< Lane number of the pair 3
  uint16_t Centilane3; //!< Centilane number of the pair 3
} NMEA0183_OLNdata;

//-----------------------------------------------------------------------------

/*! @brief OLW (Omega Lane Width) sentence fields extraction structure
 * Format: `$--OLW,<Width:x.x>,N,<Width:xxxx>,M*<CheckSum>`
 * Width of an Omega lane
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_OLWdata
{
  uint32_t WidthNM;     //!< Lane width, nautical miles (divide by 10^3)
  uint32_t WidthMeters; //!< Lane width, meters
} NMEA0183_OLWdata;

//-----------------------------------------------------------------------------

/*! @brief OMP (Omega Station Pairs) sentence fields extraction structure
 * Format: `$--OMP,1,<Pair1:aa>,2,<Pair2:aa>,3,<Pair3:aa>*<CheckSum>`
 * Omega station pairs used
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_OMPdata
{
  char Pair1[3]; //!< Station pair 1
  char Pair2[3]; //!< Station pair 2
  char Pair3[3]; //!< Station pair 3
} NMEA0183_OMPdata;

//-----------------------------------------------------------------------------

/*! @brief ONZ (Omega Zone Number) sentence fields extraction structure
 * Format: `$--ONZ,<Zone:a>*<CheckSum>`
 * Omega zone
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_ONZdata
{
  char Zone; //!< Zone
} NMEA0183_ONZdata;

//-----------------------------------------------------------------------------

/*! @brief OSD (Own Ship Data) sentence fields extraction structure
 * Format: `$--OSD,<Heading>,<HeadingStatus>,<Course>,<CourseReference>,<Speed>,<SpeedReference>,<Set>,<Drift>,<SpeedUnits>*<CheckSum>`
 * Heading, course, speed, set and drift of the own ship
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 */
typedef struct NMEA0183_OSDdata
{
  uint16_t Heading;     //!< Heading in degrees True (divide by 10^2)
  char HeadingStatus;   //!< Heading status: A = data valid, V = data invalid
  uint16_t Course;      //!< Vessel course in degrees True (divide by 10^2)
  char CourseReference; //!< Course reference: B = bottom tracking, M = manual, W = water referenced, R = radar tracking, P = positioning system
  uint16_t Speed;       //!< Vessel speed (divide by 10^2)
  char SpeedReference;  //!< Speed reference: B, M, W, R, P (see the course reference)
  uint16_t Set;         //!< Vessel set in degrees True (divide by 10^2)
  uint16_t Drift;       //!< Vessel drift (speed, divide by 10^2)
  char SpeedUnits;      //!< Speed units: K = km/h, N = knots, S = statute miles per hour
} NMEA0183_OSDdata;

//-----------------------------------------------------------------------------

#define NMEA0183_POS_EQUIPMENT_SIZE  ( 3 ) //!< Equipment identifier (2 characters) + 0 terminal

/*! @brief POS (Device Position and Ship Dimensions) sentence fields extraction structure
 * Format: `$--POS,<Equipment:cc>,<Number:xx>,<Validity:A/V>,<X:x.x>,<Y:x.x>,<Z:x.x>,<SizeValidity:A/V>,<Width:x.x>,<Length:x.x>,<Flag:R/C>*<CheckSum>`
 * Position of a device (antenna...) on the ship, and dimensions of the ship
 *
 * @version Listed by NMEA 0183 4.11 ; format from the Furuno SC-130 and GS-100 manuals
 */
typedef struct NMEA0183_POSdata
{
  char EquipmentID[NMEA0183_POS_EQUIPMENT_SIZE]; //!< Talker identifier of the equipment
  uint8_t EquipmentNumber;                       //!< Number of the equipment (1 to 99)
  char PositionValidity;                         //!< 'A' = valid, 'V' = invalid
  int32_t X;                                     //!< X position of the device, meters (divide by 10^2)
  int32_t Y;                                     //!< Y position, meters (divide by 10^2)
  int32_t Z;                                     //!< Z position, meters (divide by 10^2)
  char SizeValidity;                             //!< 'A' = width and length valid
  uint32_t Width;                                //!< Width of the ship, meters (divide by 10^2)
  uint32_t Length;                               //!< Length of the ship, meters (divide by 10^2)
  char StatusFlag;                               //!< 'R' = report of the current settings, 'C' = command to change them
} NMEA0183_POSdata;

//-----------------------------------------------------------------------------

#define NMEA0183_RLM_BODY_SIZE  ( 41 ) //!< Body of a RLM sentence (40 hexadecimal characters, long message) + 0 terminal

/*! @brief RLM (Return Link Message) sentence fields extraction structure
 * Format: `$--RLM,<Beacon:hhhhhhhhhhhhhhh>,<hhmmss.zzz>,<Code:h>,<Body:h--h>*<CheckSum>`
 * Message of a Cospas-Sarsat return link service provider to an emitting beacon (Galileo)
 *
 * @version NMEA 0183 4.11 (u-blox M10 interface description)
 */
typedef struct NMEA0183_RLMdata
{
  char Beacon[16];                   //!< Beacon identification, 15 hexadecimal characters
  NMEA0183_Time Time;                //!< UTC of the reception
  char MessageCode;                  //!< Type of service: '1' = acknowledgement, '2' = command, '3' = message, 'F' = test
  char Body[NMEA0183_RLM_BODY_SIZE]; //!< Message body, hexadecimal characters
} NMEA0183_RLMdata;

//-----------------------------------------------------------------------------

/*! @brief RMA (Recommended Minimum Specific Loran-C Data) sentence fields extraction structure
 * Format: `$--RMA,<Status:A/V>,<Latitude>,<N/S>,<Longitude>,<E/W>,<TDA:x.x>,<TDB:x.x>,<Speed:x.x>,<Track:x.x>,<MagVar:x.x>,<E/W>[,<Mode:A/D/E/M/S/N>]*<CheckSum>`
 * Position, course and speed of a Loran-C receiver
 *
 * @version NMEA 0183 3.01 and 4.11 (listed) ; the mode is added by NMEA 2.30
 */
typedef struct NMEA0183_RMAdata
{
  char Status;                   //!< 'A' = valid, 'V' = blink, cycle or SNR warning
  NMEA0183_Coordinate Latitude;  //!< Latitude
  NMEA0183_Coordinate Longitude; //!< Longitude
  uint32_t TDA;                  //!< Time difference A, microseconds (divide by 10^3)
  uint32_t TDB;                  //!< Time difference B, microseconds (divide by 10^3)
  uint32_t Speed;                //!< Speed over ground, knots (divide by 10^4)
  uint32_t Track;                //!< Course over ground, degrees True (divide by 10^4)
  NMEA0183_Magnetic Variation;   //!< Magnetic variation
  char Mode;                     //!< Positioning system mode (' ' if not in the frame)
} NMEA0183_RMAdata;

//-----------------------------------------------------------------------------

/*! @brief RMB (Recommended Minimum Navigation Information) sentence fields extraction structure
 * Format: `$--RMB,<Status:A/V>,<XTE:x.x>,<L/R>,<OriginID>,<DestID>,<Latitude:llll.ll>,<N/S>,<Longitude:yyyyy.yy>,<E/W>,<Range:x.x>,<Bearing:x.x>,<Closing:x.x>,<Arrival:A/V>[,<FAA:A/D/E/M/S/N>]*<CheckSum>`
 * Navigation data from the present position to a destination waypoint. It is sent with the RMC sentence when a destination waypoint is active
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 * - Before NMEA 2.30: `$--RMB,A,x.x,a,c--c,c--c,llll.ll,a,yyyyy.yy,a,x.x,x.x,x.x,A*hh`
 * - NMEA 2.30 to 3.01: `$--RMB,A,x.x,a,c--c,c--c,llll.ll,a,yyyyy.yy,a,x.x,x.x,x.x,A,a*hh` (FAA mode indicator)
 */
typedef struct NMEA0183_RMBdata
{
  char Status;                                          //!< Data status: 'A' = Data valid ; 'V' = Navigation receiver warning
  uint32_t CrossTrackError;                             //!< Cross track error, nautical miles (divide by 10^2 to get the real error), see DirectionToSteer
  char DirectionToSteer;                                //!< Direction to steer to correct the error: 'L' = Left ; 'R' = Right
  char OriginWaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Origin waypoint ID
  char DestWaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE];   //!< Destination waypoint ID
  NMEA0183_Coordinate DestLatitude;                     //!< Destination waypoint latitude extracted
  NMEA0183_Coordinate DestLongitude;                    //!< Destination waypoint longitude extracted
  uint32_t Range;                                       //!< Range to the destination, nautical miles (divide by 10^2 to get the real range)
  uint16_t BearingTrue;                                 //!< Bearing to the destination, degrees True (divide by 10^2 to get the real bearing)
  int32_t ClosingVelocity;                              //!< Destination closing velocity, knots (divide by 10^2 to get the real velocity)
  char ArrivalStatus;                                   //!< Arrival status: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  char FAAmode;                                         //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_RMBdata;

//-----------------------------------------------------------------------------

/*! @brief RMC (Recommended Minimum sentence C) sentence fields extraction structure
 * Format: `$--RMC,<hhmmss.zzz>,<Status:A/V>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<Speed:sss.ss[s][s]>,<Track:ttt.tt[t][t]>,<ddmmyy>,<MagVar:vv.v[v]>,<E/W>[,<FAA:A/D/E/M/S/N>][,<NavStatus:S/C/U/V>]*<CheckSum>`
 * Time, date, position, course and speed data provided by a GNSS navigation receiver. This sentence is transmitted at intervals not exceeding 2-seconds and is always accompanied by RMB when a destination waypoint is active.
 * RMC and RMB are the recommended minimum data to be provided by a GNSS receiver. All data fields must be provided, null fields used only when data is temporarily unavailable
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000, navigational status in 2010, revised in 2016
 * - Before NMEA 2.30: `$--RMC,hhmmss.ss,A,llll.ll,a,yyyyy.yy,a,x.x,x.x,xxxxxx,x.x,a*hh`
 * - NMEA 2.30 to 3.01: `$--RMC,hhmmss.ss,A,llll.ll,a,yyyyy.yy,a,x.x,x.x,xxxxxx,x.x,a,a*hh` (FAA mode indicator)
 * - NMEA 4.10 and later: `$--RMC,hhmmss.ss,A,llll.ll,a,yyyyy.yy,a,x.x,x.x,xxxxxx,x.x,a,a,a*hh` (FAA mode indicator, navigational status)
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

#define NMEA0183_RNN_WAYPOINT_COUNT  ( 14 ) //!< Waypoint fields of a Rnn sentence
#define NMEA0183_RNN_WAYPOINT_SIZE   ( 16 ) //!< Waypoint ID of a Rnn sentence + 0 terminal

/*! @brief RNN (Routes) sentence fields extraction structure
 * Format: `$--Rnn,<ID:c--c>,...,<ID:c--c>*<CheckSum>`
 * Waypoints of the route number nn, the starting waypoint first. The two last characters of the address are the number of the route
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use RTE
 */
typedef struct NMEA0183_RNNdata
{
  uint8_t RouteNumber;                                                     //!< Number of the route: the two last characters of the address (0 to 99)
  char Waypoints[NMEA0183_RNN_WAYPOINT_COUNT][NMEA0183_RNN_WAYPOINT_SIZE]; //!< Waypoint identifiers, the starting waypoint first, empty for an unused field
  uint8_t WaypointsCount;                                                  //!< Count of waypoint fields in the sentence (the empty ones included)
} NMEA0183_RNNdata;

//-----------------------------------------------------------------------------

/*! @brief ROT (Rate Of Turn) sentence fields extraction structure
 * Format: `$--ROT,<Rate:(-)x.x>,<Status:A/V>*<CheckSum>`
 * Rate of turn and direction of turn
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_ROTdata
{
  int32_t RateOfTurn; //!< Rate of turn, degrees per minute, negative when the bow turns to port (divide by 10^2 to get the real rate)
  char Status;        //!< Status: 'A' = data valid ; 'V' = data invalid
} NMEA0183_ROTdata;

//-----------------------------------------------------------------------------

/*! @brief RPM (Revolutions) sentence fields extraction structure
 * Format: `$--RPM,<Source:S/E>,<Number:x>,<Speed:x.x>,<Pitch:(-)x.x>,<Status:A/V>*<CheckSum>`
 * Revolutions of a shaft or an engine
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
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
 * Format: `$--RSA,<Starboard:(-)x.x>,<Status:A/V>,<Port:(-)x.x>,<Status:A/V>*<CheckSum>`
 * Relative rudder angle of a single or twin rudder system
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Revised in IEC 61162-1 2024
 */
typedef struct NMEA0183_RSAdata
{
  int32_t StarboardRudder; //!< Starboard (or single) rudder sensor angle, degrees, negative = rudder angle to port (divide by 10^2 to get the real angle)
  char StarboardStatus;    //!< Status of the starboard (or single) rudder sensor: 'A' = data valid ; 'V' = data invalid
  int32_t PortRudder;      //!< Port rudder sensor angle, degrees, negative = rudder angle to port (divide by 10^2 to get the real angle), NMEA0183_NO_VALUE_S32 if not in the frame
  char PortStatus;         //!< Status of the port rudder sensor: 'A' = data valid ; 'V' = data invalid ; ' ' if not in the frame
} NMEA0183_RSAdata;

//-----------------------------------------------------------------------------

/*! @brief RSD (RADAR System Data) sentence fields extraction structure
 * Format: `$--RSD,<Origin1Range>,<Origin1Bearing>,<VRM1>,<EBL1>,<Origin2Range>,<Origin2Bearing>,<VRM2>,<EBL2>,<CursorRange>,<CursorBearing>,<RangeScale>,<RangeUnits>,<DisplayRotation>*<CheckSum>`
 * Radar display setting: markers, cursor, range scale
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_RSDdata
{
  uint16_t Origin1Range;   //!< Origin 1 range from the own ship (divide by 10^2)
  uint16_t Origin1Bearing; //!< Origin 1 bearing in degrees (divide by 10^2)
  uint16_t VRM1;           //!< Variable range marker 1 (divide by 10^2)
  uint16_t EBL1;           //!< Electronic bearing line 1 in degrees (divide by 10^2)
  uint16_t Origin2Range;   //!< Origin 2 range from the own ship (divide by 10^2)
  uint16_t Origin2Bearing; //!< Origin 2 bearing in degrees (divide by 10^2)
  uint16_t VRM2;           //!< Variable range marker 2 (divide by 10^2)
  uint16_t EBL2;           //!< Electronic bearing line 2 in degrees (divide by 10^2)
  uint16_t CursorRange;    //!< Cursor range from the own ship (divide by 10^2)
  uint16_t CursorBearing;  //!< Cursor bearing in degrees clockwise from 0 (divide by 10^2)
  uint16_t RangeScale;     //!< Range scale in use (divide by 10^2)
  char RangeUnits;         //!< Range units: K = km, N = nautical miles, S = statute miles
  char DisplayRotation;    //!< Display rotation: C = course-up, H = head-up, N = north-up
} NMEA0183_RSDdata;

//-----------------------------------------------------------------------------

#define NMEA0183_RTE_WAYPOINT_MAX_COUNT  ( 8 ) //!< Maximum count of waypoints decoded in a RTE sentence (the others are ignored)
/*! @brief RTE (Routes) sentence fields extraction structure
 * Format: `$--RTE,<TotalSentences>,<SentenceNumber>,<Mode>,<RouteID>,<ID>[,...]*<CheckSum>`
 * Waypoints of a route: a route can need several sentences
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_RTEdata
{
  uint8_t TotalSentences;                              //!< Total number of sentences being transmitted
  uint8_t SentenceNumber;                              //!< Sentence number
  char Mode;                                           //!< Sentence mode: c = complete route, all waypoints; w = working route, the first waypoint is FROM, the second is TO, then the rest of the route
  char RouteID[16];                                    //!< Route identifier
  uint8_t WaypointsCount;                              //!< Count of waypoints decoded (0 to NMEA0183_RTE_WAYPOINT_MAX_COUNT)
  char Waypoints[NMEA0183_RTE_WAYPOINT_MAX_COUNT][16]; //!< Waypoint identifiers of this sentence
} NMEA0183_RTEdata;

//-----------------------------------------------------------------------------

/*! @brief SBK or SCY or SNU (Loran-C Warning Status) sentence fields extraction structure
 * Format: `$--SBK,<Flag:A>*<CheckSum>`
 * Warning flag of Blink (SBK), Cycle lock (SCY) or Signal to noise ratio (SNU) of the Loran-C stations used
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_SBxdata
{
  char WarningFlag; //!< Warning flag
} NMEA0183_SBxdata;

//-----------------------------------------------------------------------------

/*! @brief SCD (Loran-C ECDs) sentence fields extraction structure
 * Format: `$--SCD,0,<ECD:xxx>,1,<ECD:xxx>,2,<ECD:xxx>,3,<ECD:xxx>,4,<ECD:xxx>,5,<ECD:xxx>*<CheckSum>`
 * Envelope to cycle difference of the master (0) and of the secondaries 1 to 5
 * @note The member of #NMEA0183_DecodedData is LoranSCD: SCD is a macro of some microcontrollers
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_SCDdata
{
  int16_t ECD[NMEA0183_LORAN_STATIONS]; //!< Envelope to cycle difference: master (0) then secondaries 1 to 5
} NMEA0183_SCDdata;

//-----------------------------------------------------------------------------

/*! @brief SDB (Loran-C Signal Strength) sentence fields extraction structure
 * Format: `$--SDB,<Strength:x.x>*<CheckSum>`
 * Signal strength
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 * - SPS (predicted signal strength) has the same format: not recommended for new designs (NMEA, 10/2008)
 */
typedef struct NMEA0183_SDBdata
{
  int32_t Strength; //!< Signal strength, dB (divide by 10^2)
} NMEA0183_SDBdata;

//-----------------------------------------------------------------------------

#define NMEA0183_SFI_FREQUENCY_MAX_COUNT  ( 6 ) //!< Maximum count of frequencies decoded in a SFI sentence (the others are ignored)
typedef struct NMEA0183_SFI_Frequencies
{
  uint32_t Frequency;       //!< Frequency or ITU channel
  char Mode;                //!< Mode of operation: d = F3E/G3E simplex telephone, e = F3E/G3E duplex telephone, m = J3E telephone, o = H3E telephone, q, s, t, w = telex/teleprinter, x, { = A1A Morse, | = F1C/F2C/F3C FAX, null if no information
} NMEA0183_SFI_Frequencies; //!< One item of the frequencies of the SFI sentence

/*! @brief SFI (Scanning Frequency Information) sentence fields extraction structure
 * Format: `$--SFI,<TotalSentences>,<SentenceNumber>,<Frequency:Mode>[,...]*<CheckSum>`
 * Frequencies and modes of operation of a scanning receiver
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 */
typedef struct NMEA0183_SFIdata
{
  uint8_t TotalSentences;                                                 //!< Total number of sentences being transmitted
  uint8_t SentenceNumber;                                                 //!< Sentence number
  uint8_t FrequenciesCount;                                               //!< Count of frequencies decoded (0 to NMEA0183_SFI_FREQUENCY_MAX_COUNT)
  NMEA0183_SFI_Frequencies Frequencies[NMEA0183_SFI_FREQUENCY_MAX_COUNT]; //!< Frequency and mode of operation
} NMEA0183_SFIdata;

//-----------------------------------------------------------------------------

/*! @brief SGD (Position Accuracy Estimate) sentence fields extraction structure
 * Format: `$--SGD,<NM:x.x>,N,<Feet:x.x>,f*<CheckSum>`
 * Position accuracy estimated from the geometric dilution of precision and the noise of the system
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_SGDdata
{
  uint32_t AccuracyNM;   //!< Accuracy, nautical miles (divide by 10^4)
  uint32_t AccuracyFeet; //!< Accuracy, feet (divide by 10^2)
} NMEA0183_SGDdata;

//-----------------------------------------------------------------------------

/*! @brief SGR (Loran-C Chain Identifier) sentence fields extraction structure
 * Format: `$--SGR,<GRI:xxxx>*<CheckSum>`
 * Loran-C chain
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_SGRdata
{
  uint16_t GRI; //!< Group repetition interval, tens of microseconds
} NMEA0183_SGRdata;

//-----------------------------------------------------------------------------

#define NMEA0183_SIU_STATIONS  ( 8 ) //!< Stations of the SIU sentence

/*! @brief SIU (Loran-C Stations in Use) sentence fields extraction structure
 * Format: `$--SIU,<S1>,<S2>,<S3>,<S4>,<S5>,<S6>,<S7>,<S8>*<CheckSum>`
 * Stations in use, an empty field for a station not in use
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_SIUdata
{
  uint8_t Stations[NMEA0183_SIU_STATIONS]; //!< Station numbers in use, 0xFF for a station not in use
} NMEA0183_SIUdata;

//-----------------------------------------------------------------------------


//! Status of a Loran-C station (SLC)
typedef struct NMEA0183_SLCstation
{
  char Used;        //!< Used in the latitude and longitude calculation (' ' for the master)
  char Blink;       //!< Blink warning flag
  char CycleLock;   //!< Cycle lock warning flag
  char SNRwarning;  //!< Signal to noise ratio warning flag
  uint16_t SNR;     //!< Signal to noise ratio (0 to 999)
} NMEA0183_SLCstation;

/*! @brief SLC (Loran-C Status) sentence fields extraction structure
 * Format: `$--SLC,<M blink:A>,<M cycle:A>,<M SNR:A>,<M SNR value:xxx>[,<Used:A>,<Blink:A>,<Cycle:A>,<SNR:A>,<SNR value:xxx>]x5*<CheckSum>`
 * Warning status and signal to noise ratio of the Loran-C stations
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_SLCdata
{
  NMEA0183_SLCstation Stations[NMEA0183_LORAN_STATIONS]; //!< Status of the master (0, Used is a space) then of the secondaries 1 to 5
} NMEA0183_SLCdata;

//-----------------------------------------------------------------------------

/*! @brief SNC (Navigation Calculation Basis) sentence fields extraction structure
 * Format: `$--SNC,<Basis:G/R>*<CheckSum>`
 * Basis of the navigation calculations
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_SNCdata
{
  char Basis; //!< 'G' = great circle ; 'R' = rhumb line
} NMEA0183_SNCdata;

//-----------------------------------------------------------------------------

/*! @brief SSD (Ship Static Data) sentence fields extraction structure
 * Format: `$--SSD,<CallSign>,<Name>,<RefPointFromBow>,<RefPointFromStern>,<RefPointFromPort>,<RefPointFromStarboard>,<DTEflag>,<SourceID>*<CheckSum>`
 * Static data of the ship: call sign, name and position of the reference point of the position reports
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Corrected in IEC 61162-1 2010
 */
typedef struct NMEA0183_SSDdata
{
  char CallSign[8];              //!< Ship call sign (1 to 7 characters)
  char Name[21];                 //!< Ship name (1 to 20 characters)
  uint16_t RefPointFromBow;      //!< Position reference point distance A from the bow in meters (0 to 511)
  uint16_t RefPointFromStern;    //!< Position reference point distance B from the stern in meters (0 to 511)
  uint8_t RefPointFromPort;      //!< Position reference point distance C from the port beam in meters (0 to 63)
  uint8_t RefPointFromStarboard; //!< Position reference point distance D from the starboard beam in meters (0 to 63)
  char DTEflag;                  //!< DTE indicator flag: 0 = available, 1 = not available
  char SourceID[3];              //!< Source identifier (2 characters)
} NMEA0183_SSDdata;

//-----------------------------------------------------------------------------

/*! @brief SSF (Position Correction Offset) sentence fields extraction structure
 * Format: `$--SSF,<LatOffset:x.x>,<N/S>,<LonOffset:x.x>,<E/W>*<CheckSum>`
 * Offset applied to the measured position to give the displayed position
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_SSFdata
{
  uint32_t LatitudeOffset;  //!< Latitude offset, minutes (divide by 10^4)
  char LatitudeDirection;   //!< 'N' or 'S'
  uint32_t LongitudeOffset; //!< Longitude offset, minutes (divide by 10^4)
  char LongitudeDirection;  //!< 'E' or 'W'
} NMEA0183_SSFdata;

//-----------------------------------------------------------------------------

/*! @brief STC (Time Constant) sentence fields extraction structure
 * Format: `$--STC,<Seconds:xxx>*<CheckSum>`
 * Time constant entered manually for the navigation calculations
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_STCdata
{
  uint16_t TimeConstant; //!< Time constant, seconds (0 to 999)
} NMEA0183_STCdata;

//-----------------------------------------------------------------------------

/*! @brief STN (Multiple Data ID) sentence fields extraction structure
 * Format: `$--STN,<TalkerNumber>*<CheckSum>`
 * Talker ID number of the data of the next sentence
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_STNdata
{
  uint8_t TalkerNumber; //!< Talker ID number (00 to 99)
} NMEA0183_STNdata;

//-----------------------------------------------------------------------------

/*! @brief STR (Tracking Reference) sentence fields extraction structure
 * Format: `$--STR,<Reference:A/V>*<CheckSum>`
 * Sent before a velocity sentence: reference of the velocity
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use a sentence referenced to the ground or the water: VBW, VHW or VTG
 */
typedef struct NMEA0183_STRdata
{
  char Reference; //!< 'A' = ground reference ; 'V' = water reference
} NMEA0183_STRdata;

//-----------------------------------------------------------------------------

/*! @brief SYS (Hybrid System Configuration) sentence fields extraction structure
 * Format: `$--SYS,<L>,<O>,<T>,<G>,<D>*<CheckSum>`
 * Systems used by a hybrid receiver, a field is empty for a system not in use
 * @note The member names follow the order of the fields of the sentence
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_SYSdata
{
  char LoranC;  //!< 'L' if Loran-C is in use, ' ' else
  char Omega;   //!< 'O' if Omega is in use, ' ' else
  char Transit; //!< 'T' if Transit is in use, ' ' else
  char GPS;     //!< 'G' if GPS is in use, ' ' else
  char Decca;   //!< 'D' if Decca is in use, ' ' else
} NMEA0183_SYSdata;

//-----------------------------------------------------------------------------

/*! @brief TEC (TRANSIT Satellite Error Code and Doppler Count) sentence fields extraction structure
 * Format: `$--TEC,<MaxAngle:A/V>,<DopplerCount:A/V>,<Iterations:A/V>*<CheckSum>`
 * Status of a TRANSIT fix
 *
 * @version Not recommended for new designs (NMEA, 10/2008): the TRANSIT system is not operational
 */
typedef struct NMEA0183_TECdata
{
  char MaximumAngleStatus; //!< Status of the maximum angle
  char DopplerCountStatus; //!< Status of the Doppler count
  char IterationStatus;    //!< Status of the iteration number
} NMEA0183_TECdata;

//-----------------------------------------------------------------------------

/*! @brief TEP (Transit Satellite Predicted Elevation) sentence fields extraction structure
 * Format: `$--TEP,<Elevation:x.x>,D*<CheckSum>`
 * Predicted elevation of the satellite
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_TEPdata
{
  uint16_t Elevation; //!< Elevation, degrees (divide by 10^2)
} NMEA0183_TEPdata;

//-----------------------------------------------------------------------------

/*! @brief TGA (Transit Satellite Antenna and Geoidal Heights) sentence fields extraction structure
 * Format: `$--TGA,<Antenna:x.x>,M,<Geoidal:x.x>,M,<AntennaGeoidal:x.x>,M*<CheckSum>`
 * Heights of the antenna
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_TGAdata
{
  int32_t AntennaHeight;        //!< Antenna height, meters (divide by 10^2)
  int32_t GeoidalHeight;        //!< Geoidal height, meters (divide by 10^2)
  int32_t AntennaGeoidalHeight; //!< Antenna geoidal height, meters (divide by 10^2)
} NMEA0183_TGAdata;

//-----------------------------------------------------------------------------

/*! @brief THS (True Heading and Status) sentence fields extraction structure
 * Format: `$--THS,<Heading:x.x>,<Mode:A/E/M/S/V>*<CheckSum>`
 * Actual vessel heading in degrees True produced by any device or system producing true heading, with the status of the heading
 *
 * @version NMEA 0183 4.11 (not in 3.01) ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_THSdata
{
  uint16_t HeadingTrue; //!< Heading, degrees True (divide by 10^2 to get the real heading)
  char Mode;            //!< Mode indicator: 'A' = Autonomous ; 'E' = Estimated (dead reckoning) ; 'M' = Manual input ; 'S' = Simulator ; 'V' = Data not valid
} NMEA0183_THSdata;

//-----------------------------------------------------------------------------

/*! @brief TIF (Transit Satellite Initial Flag) sentence fields extraction structure
 * Format: `$--TIF,<Flag:A/V/J>*<CheckSum>`
 * Initialization of the receiver
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_TIFdata
{
  char Flag; //!< 'A' = normal operation, 'V' = set initialization data, 'J' = initialization complete
} NMEA0183_TIFdata;

//-----------------------------------------------------------------------------

#define NMEA0183_TLB_LABEL_MAX_COUNT  ( 6 ) //!< Maximum count of labels decoded in a TLB sentence (the others are ignored)
typedef struct NMEA0183_TLB_Labels
{
  uint16_t TargetNumber; //!< Target number reported by the device
  char Label[12];        //!< Label assigned to the target (empty: no common label)
} NMEA0183_TLB_Labels;   //!< One item of the labels of the TLB sentence

/*! @brief TLB (Target Label) sentence fields extraction structure
 * Format: `$--TLB,<TargetNumber:Label>[,...]*<CheckSum>`
 * Common labels of tracked targets (see TTM)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000, revised in 2024
 */
typedef struct NMEA0183_TLBdata
{
  uint8_t LabelsCount;                                      //!< Count of labels decoded (0 to NMEA0183_TLB_LABEL_MAX_COUNT)
  NMEA0183_TLB_Labels Labels[NMEA0183_TLB_LABEL_MAX_COUNT]; //!< Target number and label
} NMEA0183_TLBdata;

//-----------------------------------------------------------------------------

/*! @brief TLL (Target Latitude and Longitude) sentence fields extraction structure
 * Format: `$--TLL,<TargetNumber>,<Latitude>,<N/S>,<Longitude>,<E/W>,<Name>,<Time>,<Status>,<Reference>*<CheckSum>`
 * Position of a tracked target
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 */
typedef struct NMEA0183_TLLdata
{
  uint8_t TargetNumber;          //!< Target number (00 to 99)
  NMEA0183_Coordinate Latitude;  //!< Target latitude
  NMEA0183_Coordinate Longitude; //!< Target longitude
  char Name[12];                 //!< Target name
  NMEA0183_Time Time;            //!< UTC of the data
  char Status;                   //!< Target status: L = lost, Q = query (acquisition in progress), T = tracking
  char Reference;                //!< R = reference target, null otherwise
} NMEA0183_TLLdata;

//-----------------------------------------------------------------------------

/*! @brief TRF (Transit Fix Data) sentence fields extraction structure
 * Format: `$--TRF,<hhmmss.zzz>,<ddmmyy>,<Latitude>,<N/S>,<Longitude>,<E/W>,<Elevation:x.x>,<Iterations:x.x>,<Doppler:x.x>,<Distance:x.x>,<SatID:xxx>,<Status:A/V>*<CheckSum>`
 * Time, date and position of a Transit fix
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_TRFdata
{
  NMEA0183_Time Time;            //!< UTC of the fix
  NMEA0183_Date Date;            //!< Date of the fix
  NMEA0183_Coordinate Latitude;  //!< Latitude
  NMEA0183_Coordinate Longitude; //!< Longitude
  uint16_t Elevation;            //!< Elevation angle, degrees (divide by 10^2)
  uint16_t Iterations;           //!< Number of iterations
  uint16_t DopplerIntervals;     //!< Number of Doppler intervals
  uint32_t UpdateDistance;       //!< Update distance, nautical miles (divide by 10^2)
  uint16_t SatelliteID;          //!< Satellite ID
  char Status;                   //!< 'A' = valid, 'V' = invalid
} NMEA0183_TRFdata;

//-----------------------------------------------------------------------------

/*! @brief TRP (Transit Satellite Predicted Direction of Rise) sentence fields extraction structure
 * Format: `$--TRP,<Direction:aa>*<CheckSum>`
 * Direction of rise of the satellite
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_TRPdata
{
  char Direction[3]; //!< 'SE' = southeasterly, 'SW' = southwesterly
} NMEA0183_TRPdata;

//-----------------------------------------------------------------------------

/*! @brief TRS (Transit Satellite Operating Status) sentence fields extraction structure
 * Format: `$--TRS,<Status:a>*<CheckSum>`
 * Status of the receiver
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 */
typedef struct NMEA0183_TRSdata
{
  char Status; //!< 'A' = acquiring, 'c' = calculating, 'e' = error, 'm' = message, 'T' = test, 'U' = dead reckoning
} NMEA0183_TRSdata;

//-----------------------------------------------------------------------------

/*! @brief TTD (Tracked Target Data) sentence fields extraction structure
 * Format: `!--TTD,<Total:hh>,<Number:hh>,<SeqID:x>,<Data:s--s>,<FillBits:x>*<CheckSum>`
 * Targets tracked by a radar, in 6-bit ASCII armoring. The content of the data is not decoded
 *
 * @version Listed by NMEA 0183 4.11 ; format from the go-nmea project, which cites the Furuno FAR-15XX radar manual (not read)
 */
typedef struct NMEA0183_TTDdata
{
  uint8_t TotalSentences;                   //!< Total number of sentences of the message (1 to 255)
  uint8_t SentenceNumber;                   //!< Sentence number
  uint8_t SequentialID;                     //!< Sequential message identifier (0 to 9)
  char Data[NMEA0183_VDM_PAYLOAD_MAX_SIZE]; //!< Encapsulated data (6-bit ASCII armoring), 0 terminal
  uint8_t FillBits;                         //!< Count of fill bits at the end of the data (0 to 5)
} NMEA0183_TTDdata;

//-----------------------------------------------------------------------------

/*! @brief TTM (Tracked Target Message) sentence fields extraction structure
 * Format: `$--TTM,<TargetNumber>,<Distance>,<Bearing>,<BearingReference>,<Speed>,<Course>,<CourseReference>,<CPAdistance>,<TimeToCPA>,<Units>,<Name>,<Status>,<Reference>[,<Time>,<Acquisition>]*<CheckSum>`
 * Data of a tracked target (radar or ARPA)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 * - Older talkers: `$--TTM,xx,x.x,x.x,a,x.x,x.x,a,x.x,x.x,a,c--c,a,a*hh` (no time of the data, no type of acquisition)
 * - NMEA 0183 3.01: `$--TTM,xx,x.x,x.x,a,x.x,x.x,a,x.x,x.x,a,c--c,a,a,hhmmss.ss,a*hh` (time of the data, type of acquisition)
 */
typedef struct NMEA0183_TTMdata
{
  uint8_t TargetNumber;  //!< Target number (00 to 99)
  uint16_t Distance;     //!< Target distance from the own ship (divide by 10^2)
  uint16_t Bearing;      //!< Bearing from the own ship in degrees (divide by 10^2)
  char BearingReference; //!< Bearing reference: T = true, R = relative
  uint16_t Speed;        //!< Target speed (divide by 10^2)
  uint16_t Course;       //!< Target course in degrees (divide by 10^2)
  char CourseReference;  //!< Course reference: T = true, R = relative
  uint16_t CPAdistance;  //!< Distance of the closest point of approach (divide by 10^2)
  int32_t TimeToCPA;     //!< Time to CPA in minutes, negative if the CPA is increasing (divide by 10^2)
  char Units;            //!< Speed and distance units: K = km, N = nautical miles, S = statute miles
  char Name[12];         //!< Target name
  char Status;           //!< Target status: L = lost, Q = query, T = tracking
  char Reference;        //!< R = reference target, null otherwise
  NMEA0183_Time Time;    //!< UTC of the data (no value if the field is not in the frame)
  char Acquisition;      //!< Type of acquisition: A = automatic, M = manual, R = reported, ' ' = Not specified in the frame
} NMEA0183_TTMdata;

//-----------------------------------------------------------------------------

/*! @brief TUT (Transmission of Multi-language Text) sentence fields extraction structure
 * Format: `$--TUT,<SourceID>,<TotalSentences>,<SentenceNumber>,<SequentialID>,<TranslationCode>,<TextBody>*<CheckSum>`
 * Text in several languages (Unicode in hexadecimal): a text can need several sentences
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Corrected in IEC 61162-1 2010
 */
typedef struct NMEA0183_TUTdata
{
  char SourceID[3];        //!< Source identifier (talker ID of the equipment that originated the sentence)
  uint8_t TotalSentences;  //!< Total number of sentences (00 to FF)
  uint8_t SentenceNumber;  //!< Sentence number (00 to FF)
  uint8_t SequentialID;    //!< Sequential message identifier (0 to 9)
  char TranslationCode[8]; //!< Translation code of the text body
  char TextBody[63];       //!< Text body (hexadecimal characters of the Unicode text)
} NMEA0183_TUTdata;

//-----------------------------------------------------------------------------

#define NMEA0183_TXT_MESSAGE_MAX_SIZE  ( 61 ) //!< ASCII characters, and code delimiters if needed, up to the maximum permitted sentence length (i.e., up to 61 characters including any code delimiters)

/*! @brief TXT (Text Transmission) sentence fields extraction structure
 * Format: `$--TXT,<Total:tt>,<Curr:cc>,<TextID:ii>,<Text>,*<CheckSum>`
 * Text messages may consist of the transmission of multiple sentences all containing identical field formats when sending a complete message
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - New in IEC 61162-1 2000
 */
typedef struct NMEA0183_TXTdata
{
  uint8_t TotalSentence;                             //!< Total number of sentences (01 to 99) extracted
  uint8_t SentenceNumber;                            //!< Sentence number (01 to 99) extracted
  uint8_t TextIdentifier;                            //!< Text identifier (01 to 99) extracted
  char TextMessage[NMEA0183_TXT_MESSAGE_MAX_SIZE+1]; //!< Text extracted (with a 0 terminal)
} NMEA0183_TXTdata;

//-----------------------------------------------------------------------------

/*! @brief VBW (Dual Ground/Water Speed) sentence fields extraction structure
 * Format: `$--VBW,<WaterLong:x.x>,<WaterTrans:x.x>,<Status:A/V>,<GroundLong:x.x>,<GroundTrans:x.x>,<Status:A/V>[,<SternWater:x.x>,<Status:A/V>,<SternGround:x.x>,<Status:A/V>]*<CheckSum>`
 * Water referenced and ground referenced speed data. Longitudinal speed is positive forward, transverse speed is positive to starboard
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 * - Older talkers: `$--VBW,x.x,x.x,A,x.x,x.x,A*hh`
 * - NMEA 0183 3.01: `$--VBW,x.x,x.x,A,x.x,x.x,A,x.x,A,x.x,A*hh` (stern speeds)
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

/*! @brief VCD (Current at Selected Depth) sentence fields extraction structure
 * Format: `$--VCD,<Feet:x.x>,f,<Meters:x.x>,M,<Knots:x.x>,N,<MS:x.x>,M*<CheckSum>`
 * Current at a depth
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_VCDdata
{
  uint32_t DepthFeet;    //!< Depth, feet (divide by 10^2)
  uint32_t DepthMeters;  //!< Depth, meters (divide by 10^2)
  uint32_t CurrentKnots; //!< Current, knots (divide by 10^2)
  uint32_t CurrentMS;    //!< Current, meters per second (divide by 10^2)
} NMEA0183_VCDdata;

//-----------------------------------------------------------------------------

/*! @brief VDM (AIS VHF Data-Link Message, received from other vessels) or VDO (AIS VHF Data-Link Own-Vessel Report) sentence fields extraction structure
 * Format: `!--VDM,<Total:x>,<Number:x>,<SeqID:x>,<Channel:A/B>,<Payload:s--s>,<FillBits:x>*<CheckSum>`
 * Format: `!--VDO,<Total:x>,<Number:x>,<SeqID:x>,<Channel:A/B>,<Payload:s--s>,<FillBits:x>*<CheckSum>`
 * These sentences start with '!' (encapsulation sentences). The payload is the AIS message in 6-bit ASCII armoring: NMEA0183_VDMgetBits() extracts its fields.
 * A message that needs more than one sentence is given fragment by fragment: NMEA0183_AISaddSentence() assembles and NMEA0183_AISdecode() decodes the AIS messages (option NMEA0183_USE_AIS)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_VDxdata
{
  uint8_t TotalFragments;                      //!< Total number of sentences needed to transfer the message (1 to 9)
  uint8_t FragmentNumber;                      //!< Sentence number (1 to 9)
  uint8_t SequentialID;                        //!< Sequential message ID for multi-sentence messages (0 to 9), 0xFF if empty
  char Channel;                                //!< AIS channel: 'A' (161.975 MHz) ; 'B' (162.025 MHz) ; '1' or '2' ; ' ' if empty
  char Payload[NMEA0183_VDM_PAYLOAD_MAX_SIZE]; //!< Encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  uint8_t FillBits;                            //!< Number of fill bits at the end of the payload (0 to 5)
} NMEA0183_VDxdata;

//-----------------------------------------------------------------------------

/*! @brief VDR (Set and Drift) sentence fields extraction structure
 * Format: `$--VDR,<SetTrue:x.x>,T,<SetMag:x.x>,M,<Drift:x.x>,N*<CheckSum>`
 * The direction towards which a current flows (set) and speed (drift) of a current
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_VDRdata
{
  uint16_t SetTrue;     //!< Direction of the current, degrees True (divide by 10^2 to get the real direction)
  uint16_t SetMagnetic; //!< Direction of the current, degrees Magnetic (divide by 10^2 to get the real direction)
  uint32_t DriftKnots;  //!< Speed of the current, knots (divide by 10^2 to get the real speed)
} NMEA0183_VDRdata;

//-----------------------------------------------------------------------------

/*! @brief VHW (Water Speed and Heading) sentence fields extraction structure
 * Format: `$--VHW,<CourseTrue:t.t[t][t][t]>,T,<CourseMag:m.m[m][m][m]>,M,<SpeedKnots:k.k[k][k][k]>,N,<SpeedKmHr:h.h[h][h][h]>,K*<CheckSum>`
 * The compass heading to which the vessel points and the speed of the vessel relative to the water
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_VHWdata
{
    uint32_t HeadingTrue;     //!< Heading, degrees True (000.0000 to 359.0000) extracted (divide by 10^4 to get the real course)
    uint32_t HeadingMagnetic; //!< Heading, degrees Magnetic (000.0000 to 359.0000) extracted (divide by 10^4 to get the real course)
    uint32_t SpeedKnots;      //!< Speed over the ground in knots (000.0000 to 999.9999) extracted (divide by 10^4 to get the real speed)
    uint32_t SpeedKmHr;       //!< Speed over the ground in km/hr (000.0000 to 999.9999) extracted (divide by 10^4 to get the real speed)
} NMEA0183_VHWdata;

//-----------------------------------------------------------------------------

/*! @brief VLW (Distance Traveled through Water) sentence fields extraction structure
 * Format: `$--VLW,<TotalWater:x.x>,N,<TripWater:x.x>,N[,<TotalGround:x.x>,N,<TripGround:x.x>,N]*<CheckSum>`
 * The distance traveled, relative to the water (and to the ground in the NMEA 3.01 frames and later)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Older talkers: `$--VLW,x.x,N,x.x,N*hh`
 * - NMEA 0183 3.01: `$--VLW,x.x,N,x.x,N,x.x,N,x.x,N*hh` (ground distances)
 */
typedef struct NMEA0183_VLWdata
{
  uint32_t TotalWaterDistance;  //!< Total cumulative water distance, nautical miles (divide by 10^2 to get the real distance)
  uint32_t TripWaterDistance;   //!< Water distance since reset, nautical miles (divide by 10^2 to get the real distance)
  uint32_t TotalGroundDistance; //!< Total cumulative ground distance, nautical miles (divide by 10^2 to get the real distance), NMEA0183_NO_VALUE if not in the frame
  uint32_t TripGroundDistance;  //!< Ground distance since reset, nautical miles (divide by 10^2 to get the real distance), NMEA0183_NO_VALUE if not in the frame
} NMEA0183_VLWdata;

//-----------------------------------------------------------------------------

/*! @brief VPE (Speed, Dead Reckoned Parallel to True Wind) sentence fields extraction structure
 * Format: `$--VPE,<Knots:x.x>,N,<MS:x.x>,M*<CheckSum>`
 * Speed parallel to the true wind, negative = downwind
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_VPEdata
{
  int32_t SpeedKnots; //!< Speed, knots (divide by 10^2)
  int32_t SpeedMS;    //!< Speed, meters per second (divide by 10^2)
} NMEA0183_VPEdata;

//-----------------------------------------------------------------------------

/*! @brief VPW (Speed - Measured Parallel to Wind) sentence fields extraction structure
 * Format: `$--VPW,<Knots:(-)x.x>,N,<MS:(-)x.x>,M*<CheckSum>`
 * The component of the vessel's velocity vector parallel to the direction of the true wind. The speed is negative when the vessel moves against the wind
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_VPWdata
{
  int32_t SpeedKnots; //!< Speed, knots (divide by 10^2 to get the real speed)
  int32_t SpeedMS;    //!< Speed, meters per second (divide by 10^2 to get the real speed)
} NMEA0183_VPWdata;

//-----------------------------------------------------------------------------

/*! @brief VSD (UAIS Voyage Static Data) sentence fields extraction structure
 * Format: `$--VSD,<ShipType>,<Draught>,<PersonsOnBoard>,<Destination>,<ETA>,<ETAday>,<ETAmonth>,<NavigationalStatus>,<RegionalFlags>*<CheckSum>`
 * Voyage data of the ship (ITU-R M.1371 message 5)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Revised in IEC 61162-1 2024
 */
typedef struct NMEA0183_VSDdata
{
  uint8_t ShipType;           //!< Type of ship and cargo category (0 to 255)
  uint8_t Draught;            //!< Maximum present static draught in meters (divide by 10, 0 to 25.5)
  uint16_t PersonsOnBoard;    //!< Persons on board (0 to 8191)
  char Destination[21];       //!< Destination (1 to 20 characters)
  NMEA0183_Time ETA;          //!< Estimated UTC of arrival at the destination
  uint8_t ETAday;             //!< Estimated day of arrival (00 to 31)
  uint8_t ETAmonth;           //!< Estimated month of arrival (00 to 12)
  uint8_t NavigationalStatus; //!< Navigational status (0 to 15)
  uint8_t RegionalFlags;      //!< Regional application flags (0 to 15)
} NMEA0183_VSDdata;

//-----------------------------------------------------------------------------

/*! @brief VTG (Course Over Ground and Ground Speed) sentence fields extraction structure
 * Format: `$--VTG,<CourseTrue:t.t[t][t][t]>[,T],<CourseMag:m.m[m][m][m]>[,M],<SpeedKnots:k.k[k][k][k]>[,N],<SpeedKmHr:h.h[h][h][h]>[,K][,<FAA:A/D/E/M/S/N>]*<CheckSum>`
 * The actual course and speed relative to the ground
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Older talkers: `$--VTG,x.x,x.x,x.x,x.x*hh` (without the unit letters)
 * - Before NMEA 2.30: `$--VTG,x.x,T,x.x,M,x.x,N,x.x,K*hh`
 * - NMEA 2.30 and later: `$--VTG,x.x,T,x.x,M,x.x,N,x.x,K,a*hh` (FAA mode indicator)
 * - Corrected in IEC 61162-1 2010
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

/*! @brief VTA or VTI (Actual Track or Intended Track) sentence fields extraction structure
 * Format: `$--VTx,<TrackTrue:x.x>,T,<TrackMag:x.x>,M,<Knots:x.x>,N,<Distance:x.x>,N*<CheckSum>`
 * Actual track (VTA) or intended track (VTI), speed and distance made good
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_VTxdata
{
  uint16_t TrackTrue;     //!< Track, degrees True (divide by 10^2)
  uint16_t TrackMagnetic; //!< Track, degrees Magnetic (divide by 10^2)
  uint32_t SpeedKnots;    //!< Speed made good, knots (divide by 10^2)
  uint32_t Distance;      //!< Distance made good, nautical miles (divide by 10^2)
} NMEA0183_VTxdata;

//-----------------------------------------------------------------------------

/*! @brief VWE (Wind Track Efficiency) sentence fields extraction structure
 * Format: `$--VWE,<Efficiency:x.x>*<CheckSum>`
 * Efficiency of the track relative to the wind
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_VWEdata
{
  uint32_t Efficiency; //!< Efficiency, percent (divide by 10^2)
} NMEA0183_VWEdata;

//-----------------------------------------------------------------------------

/*! @brief VWR (Relative Wind Speed and Angle) sentence fields extraction structure
 * Format: `$--VWR,<Angle:x.x>,<L/R>,<Knots:x.x>,N,<MS:x.x>,M,<KmHr:x.x>,K*<CheckSum>`
 * Wind speed relative to the vessel (apparent wind) and its angle from the bow (0 to 180 degrees), on the left (port) or the right (starboard) side. This sentence is not recommended for new designs (see MWV)
 *
 * @version VWR is not in the lists of NMEA 0183 3.01 and 4.11, nor in IEC 61162-1 2010 to 2024. Not recommended for new designs (NMEA, 10/2008): use MWV
 * - VWT (true wind, calculated and referenced to the water) has the same format: not recommended for new designs (NMEA, 10/2008), use MWV
 */
typedef struct NMEA0183_VWRdata
{
  uint16_t WindAngle;  //!< Measured wind angle relative to the vessel, degrees (divide by 10^2 to get the real angle), see Side
  char Side;           //!< Side of the bow: 'L' = Left (port) ; 'R' = Right (starboard)
  uint32_t SpeedKnots; //!< Wind speed, knots (divide by 10^2 to get the real speed)
  uint32_t SpeedMS;    //!< Wind speed, meters per second (divide by 10^2 to get the real speed)
  uint32_t SpeedKmHr;  //!< Wind speed, kilometers per hour (divide by 10^2 to get the real speed)
} NMEA0183_VWRdata;

//-----------------------------------------------------------------------------

/*! @brief WCV (Waypoint Closure Velocity) sentence fields extraction structure
 * Format: `$--WCV,<Velocity>,N,<WaypointID>[,<ModeIndicator>]*<CheckSum>`
 * Velocity component of the vessel towards the waypoint
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Before NMEA 2.30: `$--WCV,x.x,N,c--c*hh`
 * - NMEA 2.30 to 3.01: `$--WCV,x.x,N,c--c,a*hh` (FAA mode indicator)
 */
typedef struct NMEA0183_WCVdata
{
  int32_t Velocity;    //!< Velocity component in knots (divide by 10^2)
  char WaypointID[16]; //!< Waypoint identifier
  char ModeIndicator;  //!< Mode indicator: ' ' = Not specified in the frame, A = autonomous, D = differential, E = estimated, M = manual, S = simulator, N = data not valid
} NMEA0183_WCVdata;

//-----------------------------------------------------------------------------

/*! @brief WDC or WDR (Distance to Waypoint) sentence fields extraction structure
 * Format: `$--WDx,<Distance:x.x>,N,<WaypointID:c--c>*<CheckSum>`
 * Distance from the present position to a waypoint, great circle (WDC) or rhumb line (WDR)
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use BWC (instead of WDC) or WDC (instead of WDR)
 */
typedef struct NMEA0183_WDxdata
{
  uint32_t Distance;                              //!< Distance, nautical miles (divide by 10^2)
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
} NMEA0183_WDxdata;

//-----------------------------------------------------------------------------

/*! @brief WFM (Route Following Mode) sentence fields extraction structure
 * Format: `$--WFM,<Mode:A/V>*<CheckSum>`
 * Mode of the route following
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_WFMdata
{
  char Mode; //!< 'A' = automatic ; 'V' = manual
} NMEA0183_WFMdata;

//-----------------------------------------------------------------------------

/*! @brief WNC (Distance - Waypoint to Waypoint) sentence fields extraction structure
 * Format: `$--WNC,<DistanceNM>,N,<DistanceKm>,K,<ToWaypointID>,<FromWaypointID>*<CheckSum>`
 * Distance between two specified waypoints
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - WNR (rhumb line) has the same format: not recommended for new designs (NMEA, 10/2008), use WNC
 */
typedef struct NMEA0183_WNCdata
{
  uint32_t DistanceNM;     //!< Distance in nautical miles (divide by 10^2)
  uint32_t DistanceKm;     //!< Distance in kilometers (divide by 10^2)
  char ToWaypointID[16];   //!< TO waypoint identifier
  char FromWaypointID[16]; //!< FROM waypoint identifier
} NMEA0183_WNCdata;

//-----------------------------------------------------------------------------

/*! @brief WPL (Waypoint Location) sentence fields extraction structure
 * Format: `$--WPL,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<WaypointID>*<CheckSum>`
 * Latitude and longitude of a waypoint
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_WPLdata
{
  NMEA0183_Coordinate Latitude;                   //!< Waypoint latitude extracted
  NMEA0183_Coordinate Longitude;                  //!< Waypoint longitude extracted
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
} NMEA0183_WPLdata;

//-----------------------------------------------------------------------------

/*! @brief GLA, GLF, GLP, GOA, GOF, GOP (Position Fix of a Loran-C or Omega Receiver) sentence fields extraction structure
 * Format: `$--GLA,<hhmmss.zzz>,<Latitude>,<N/S>,<Longitude>,<E/W>,<WaypointID>*<CheckSum>`
 * Location and time at a waypoint. GL = Loran-C, GO = Omega ; A = past position, F = predicted (estimated), P = present position
 *
 * @version Not recommended for new designs (NMEA list of 2008): the system is not operational or the sentence was replaced
 * - GDA, GDF and GDP (dead reckoned positions) have the same format: not recommended for new designs (NMEA, 10/2008), use WPL or GLL with ZDA, or WPL with ZTG
 */
typedef struct NMEA0183_WPPdata
{
  NMEA0183_Time Time;                             //!< UTC of the position fix
  NMEA0183_Coordinate Latitude;                   //!< Latitude
  NMEA0183_Coordinate Longitude;                  //!< Longitude
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
} NMEA0183_WPPdata;

//-----------------------------------------------------------------------------

#define NMEA0183_XDR_MEASUREMENT_MAX_COUNT  ( 6 )  //!< Maximum count of measurements decoded in one sentence (the other are ignored)
#define NMEA0183_XDR_NAME_MAX_SIZE          ( 12 ) //!< Transducer ID: ASCII characters + 0 terminal

//! One measurement of the XDR sentence
typedef struct NMEA0183_XDRmeasurement
{
  char Type;                             //!< Transducer type: 'A' = Angular displacement ; 'C' = Temperature ; 'D' = Linear displacement ; 'F' = Frequency ; 'H' = Humidity ; 'I' = Current ; 'N' = Force ; 'P' = Pressure ; 'R' = Flow rate ; 'S' = Switch ; 'T' = Tachometer ; 'U' = Voltage ; 'V' = Volume ; 'G' = Generic
  int32_t Value;                         //!< Measurement value, with the unit given by Unit (divide by 10^3 to get the real value), NMEA0183_NO_VALUE_S32 if empty
  char Unit;                             //!< Unit of the measurement (e.g. 'C' = degree Celsius, 'B' = bar, 'P' = Pascal, 'D' = degree, 'M' = meter, 'V' = volt, 'H' = hertz, 'R' = RPM, 'N' = Newton, 'L' = liter...)
  char Name[NMEA0183_XDR_NAME_MAX_SIZE]; //!< Transducer ID (name)
} NMEA0183_XDRmeasurement;

/*! @brief XDR (Transducer Measurements) sentence fields extraction structure
 * Format: `$--XDR,<Type:a>,<Value:x.x>,<Unit:a>,<ID:c--c>[,<Type:a>,<Value:x.x>,<Unit:a>,<ID:c--c>]...*<CheckSum>`
 * Measurements from any kind of transducer, as quadruplets (type, value, unit, ID)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000, revised in 2024
 */
typedef struct NMEA0183_XDRdata
{
  uint8_t Count;                                                           //!< Count of the measurements decoded (0 to NMEA0183_XDR_MEASUREMENT_MAX_COUNT)
  NMEA0183_XDRmeasurement Measurement[NMEA0183_XDR_MEASUREMENT_MAX_COUNT]; //!< Measurements
} NMEA0183_XDRdata;

//-----------------------------------------------------------------------------

/*! @brief XTE (Cross-Track Error, Measured) sentence fields extraction structure
 * Format: `$--XTE,<Status:A/V>,<Status:A/V>,<Magnitude:x.x>,<L/R>,N[,<FAA:A/D/E/M/S/N>]*<CheckSum>`
 * Magnitude of the position error perpendicular to the track line and direction to steer to correct it
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Before NMEA 2.30: `$--XTE,A,A,x.x,a,N*hh`
 * - NMEA 2.30 to 3.01: `$--XTE,A,A,x.x,a,N,a*hh` (FAA mode indicator)
 */
typedef struct NMEA0183_XTEdata
{
  char Status1;          //!< Status of the frame: 'A' = Data valid ; 'V' = Loran-C blink or SNR warning, or general warning flag for other navigation systems when a reliable fix is not available
  char Status2;          //!< Status of the frame: 'A' = Data valid or not used ; 'V' = Loran-C cycle lock warning flag
  uint32_t Magnitude;    //!< Magnitude of the cross-track error, nautical miles (divide by 10^2 to get the real error)
  char DirectionToSteer; //!< Direction to steer: 'L' = Left ; 'R' = Right
  char FAAmode;          //!< FAA mode indicator (NMEA 2.3 and later): ' ' = Not specified in the frame ; 'A' = Autonomous mode ; 'D' = Differential Mode ; 'E' = Estimated (dead-reckoning) mode ; 'M' = Manual Input Mode ; 'S' = Simulated Mode ; 'N' = Data Not Valid
} NMEA0183_XTEdata;

//-----------------------------------------------------------------------------

/*! @brief XTR (Cross-Track Error, Dead Reckoning) sentence fields extraction structure
 * Format: `$--XTR,<Magnitude:x.x>,<L/R>,N*<CheckSum>`
 * Magnitude of the dead reckoned position error perpendicular to the track line and direction to steer
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_XTRdata
{
  uint32_t Magnitude;    //!< Magnitude of the cross-track error, nautical miles (divide by 10^2 to get the real error)
  char DirectionToSteer; //!< Direction to steer: 'L' = Left ; 'R' = Right
} NMEA0183_XTRdata;

//-----------------------------------------------------------------------------

/*! @brief YWP (Water Propagation Speed) sentence fields extraction structure
 * Format: `$--YWP,<Feet:x.x>,f,<Meters:x.x>,M*<CheckSum>`
 * Propagation speed in the water
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_YWPdata
{
  uint32_t SpeedFeet;   //!< Speed, feet per second (divide by 10^2)
  uint32_t SpeedMeters; //!< Speed, meters per second (divide by 10^2)
} NMEA0183_YWPdata;

//-----------------------------------------------------------------------------

/*! @brief YWS (Water Profile) sentence fields extraction structure
 * Format: `$--YWS,<Salinity:x.x>,<Chlorinity:x.x>,<Temperature:x.x>,C,<Feet:x.x>,f,<Meters:x.x>,M*<CheckSum>`
 * Salinity, chlorinity and temperature of the water at a depth
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_YWSdata
{
  uint32_t Salinity;    //!< Salinity, parts per thousand (divide by 10^2)
  uint32_t Chlorinity;  //!< Chlorinity, parts per thousand (divide by 10^2)
  int32_t Temperature;  //!< Temperature at the depth, degrees Celsius (divide by 10^2)
  uint32_t DepthFeet;   //!< Depth, feet (divide by 10^2)
  uint32_t DepthMeters; //!< Depth, meters (divide by 10^2)
} NMEA0183_YWSdata;

//-----------------------------------------------------------------------------

/*! @brief ZCD (Timer) sentence fields extraction structure
 * Format: `$--ZCD,<InitialValue:xxxxxx>,<Control:+/-/V>*<CheckSum>`
 * Initial value and control of a timer
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_ZCDdata
{
  uint32_t InitialValue; //!< Initial value of the timer, seconds
  char Control;          //!< '+' = count up ; '-' = count down ; 'V' = stop count
} NMEA0183_ZCDdata;

//-----------------------------------------------------------------------------

/*! @brief ZDA (Time & Date) sentence fields extraction structure
 * Format: `$--ZDA,<hhmmss.zzz>,<Day:dd>,<Month:mm>,<Year:yyyy>,<LocalHour:(-)hh>,<LocalMinute:mm>*<CheckSum>`
 * UTC, day, month, year and local time zone
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - Modified in IEC 61162-1 2000
 */
typedef struct NMEA0183_ZDAdata
{
  NMEA0183_Time Time;     //!< Time extracted
  NMEA0183_Date Date;     //!< Date extracted
  int8_t LocalZoneHour;   //!< Local zone hours (00 to +/-13)
  int8_t LocalZoneMinute; //!< Local Zone Minutes (00 to 59). Will be negative in case of -00 of LocalHour
} NMEA0183_ZDAdata;

//-----------------------------------------------------------------------------

/*! @brief ZDL (Time and Distance to Variable Point) sentence fields extraction structure
 * Format: `$--ZDL,<TimeToPoint>,<DistanceNM>,<PointType>*<CheckSum>`
 * Time and distance to a point on the route
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 */
typedef struct NMEA0183_ZDLdata
{
  NMEA0183_Time TimeToPoint; //!< Time to the point (hours from 00 to 99)
  uint32_t DistanceNM;       //!< Distance to the point in nautical miles (divide by 10^2)
  char PointType;            //!< Type of point: C = collision, T = turning point, R = reference, W = wheel-over
} NMEA0183_ZDLdata;

//-----------------------------------------------------------------------------

/*! @brief ZEV (Event Timer) sentence fields extraction structure
 * Format: `$--ZEV,<hhmmss.ss>,<InitialValue:hhmmss.ss>,<Control:+/-/V>,<WaypointID:c--c>*<CheckSum>`
 * Timer of an event
 *
 * @version Not recommended for new designs (NMEA, 10/2008): limited utility, no recommended replacement
 */
typedef struct NMEA0183_ZEVdata
{
  NMEA0183_Time Time;                             //!< UTC of the observation
  NMEA0183_Time InitialValue;                     //!< Initial value of the timer
  char Control;                                   //!< '+' = count up ; '-' = count down ; 'V' = stop count
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Waypoint ID
} NMEA0183_ZEVdata;

//-----------------------------------------------------------------------------

/*! @brief ZLZ (Time of Day) sentence fields extraction structure
 * Format: `$--ZLZ,<UTC:hhmmss.ss>,<LocalTime:hhmmss.ss>,<Zone:xx>*<CheckSum>`
 * UTC, local time and zone description
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use ZDA
 */
typedef struct NMEA0183_ZLZdata
{
  NMEA0183_Time Time;      //!< UTC
  NMEA0183_Time LocalTime; //!< Local time
  int8_t ZoneDescription;  //!< Whole hours added to the local time to give GMT (negative for East longitudes), NMEA0183_NO_VALUE_S8 if empty
} NMEA0183_ZLZdata;

//-----------------------------------------------------------------------------

/*! @brief ZFO (UTC & Time from Origin Waypoint) or ZTG (UTC & Time to Destination Waypoint) sentence fields extraction structure
 * Format: `$--ZFO,<hhmmss.zzz>,<hhmmss.zzz>,<OriginID>*<CheckSum>`
 * Format: `$--ZTG,<hhmmss.zzz>,<hhmmss.zzz>,<DestID>*<CheckSum>`
 * UTC of the observation and the time elapsed since the origin waypoint (ZFO) or the time to go to the destination waypoint (ZTG)
 *
 * @version NMEA 0183 3.01 and 4.11 ; IEC 61162-1 2010, 2016 and 2024
 * - ZFI, ZPI, ZTA, ZTE, ZTI and ZWP have the same format (UTC, time, waypoint): not recommended for new designs (NMEA, 10/2008), use ZFO (instead of ZFI) or ZTG
 */
typedef struct NMEA0183_ZTxdata
{
  NMEA0183_Time Time;                             //!< UTC time of the observation
  NMEA0183_Time Duration;                         //!< Elapsed time from the origin (ZFO) or time to go to the destination (ZTG)
  char WaypointID[NMEA0183_WAYPOINT_ID_MAX_SIZE]; //!< Origin waypoint ID (ZFO) or destination waypoint ID (ZTG)
} NMEA0183_ZTxdata;

//-----------------------------------------------------------------------------

/*! @brief ZZU (Time, UTC) sentence fields extraction structure
 * Format: `$--ZZU,<hhmmss.ss>*<CheckSum>`
 * Time of day
 *
 * @version Not recommended for new designs (NMEA, 10/2008): use ZDA
 */
typedef struct NMEA0183_ZZUdata
{
  NMEA0183_Time Time; //!< UTC
} NMEA0183_ZZUdata;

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
#ifdef NMEA0183_DECODE_ABK
    NMEA0183_ABKdata ABK;                   //!< ABK (UAIS Addressed and Binary Broadcast Acknowledgement) extracted. Use if 'SentenceID' = NMEA0183_ABK
#endif
#ifdef NMEA0183_DECODE_ABM
    NMEA0183_ABMdata ABM;                   //!< ABM (UAIS Addressed Binary and Safety Related Message) extracted. Use if 'SentenceID' = NMEA0183_ABM
#endif
#ifdef NMEA0183_DECODE_ACA
    NMEA0183_ACAdata ACA;                   //!< ACA (AIS Regional Channel Assignment Message) extracted. Use if 'SentenceID' = NMEA0183_ACA
#endif
#ifdef NMEA0183_DECODE_ACF
    NMEA0183_ACFdata ACF;                   //!< ACF (General AtoN Station Configuration Command) extracted. Use if 'SentenceID' = NMEA0183_ACF
#endif
#ifdef NMEA0183_DECODE_ACG
    NMEA0183_ACGdata ACG;                   //!< ACG (Extended General AtoN Station Configuration Command) extracted. Use if 'SentenceID' = NMEA0183_ACG
#endif
#ifdef NMEA0183_DECODE_ACK
    NMEA0183_ACKdata ACK;                   //!< ACK (Alarm Acknowledgment) extracted. Use if 'SentenceID' = NMEA0183_ACK
#endif
#ifdef NMEA0183_DECODE_ACM
    NMEA0183_ACMdata ACM;                   //!< ACM (AIS Base Station Addressed Channel Management Command) extracted. Use if 'SentenceID' = NMEA0183_ACM
#endif
#ifdef NMEA0183_DECODE_ACN
    NMEA0183_ACNdata ACN;                   //!< ACN (Alert Command) extracted. Use if 'SentenceID' = NMEA0183_ACN
#endif
#ifdef NMEA0183_DECODE_ACS
    NMEA0183_ACSdata ACS;                   //!< ACS (AIS Channel Management Information Source) extracted. Use if 'SentenceID' = NMEA0183_ACS
#endif
#ifdef NMEA0183_DECODE_AID
    NMEA0183_AIDdata AID;                   //!< AID (AtoN Identification Configuration Command) extracted. Use if 'SentenceID' = NMEA0183_AID
#endif
#ifdef NMEA0183_DECODE_AIR
    NMEA0183_AIRdata AIR;                   //!< AIR (AIS Interrogation Request) extracted. Use if 'SentenceID' = NMEA0183_AIR
#endif
#ifdef NMEA0183_DECODE_ALA
    NMEA0183_ALAdata ALA;                   //!< ALA (Set Detail Alarm Condition) extracted. Use if 'SentenceID' = NMEA0183_ALA
#endif
#ifdef NMEA0183_DECODE_ALC
    NMEA0183_ALCdata ALC;                   //!< ALC (Cyclic Alert List) extracted. Use if 'SentenceID' = NMEA0183_ALC
#endif
#ifdef NMEA0183_DECODE_ALF
    NMEA0183_ALFdata ALF;                   //!< ALF (Alert Sentence) extracted. Use if 'SentenceID' = NMEA0183_ALF
#endif
#ifdef NMEA0183_DECODE_ALM
    NMEA0183_ALMdata ALM;                   //!< ALM (GPS Almanac Data) extracted. Use if 'SentenceID' = NMEA0183_ALM
#endif
#ifdef NMEA0183_DECODE_ALR
    NMEA0183_ALRdata ALR;                   //!< ALR (Set Alarm State) extracted. Use if 'SentenceID' = NMEA0183_ALR
#endif
#ifdef NMEA0183_DECODE_APA
    NMEA0183_APAdata APA;                   //!< APA (Autopilot Sentence "A") extracted. Use if 'SentenceID' = NMEA0183_APA
#endif
#ifdef NMEA0183_DECODE_APB
    NMEA0183_APBdata APB;                   //!< APB (Heading/Track Controller (Autopilot) Sentence "B") extracted. Use if 'SentenceID' = NMEA0183_APB
#endif
#ifdef NMEA0183_DECODE_ARC
    NMEA0183_ARCdata ARC;                   //!< ARC (Alert Command Refused) extracted. Use if 'SentenceID' = NMEA0183_ARC
#endif
#ifdef NMEA0183_DECODE_ASN
    NMEA0183_ASNdata ASN;                   //!< ASN (AIS Base Station Broadcast of Assignment Command) extracted. Use if 'SentenceID' = NMEA0183_ASN
#endif
#ifdef NMEA0183_DECODE_BBM
    NMEA0183_BBMdata AISbroadcast;          //!< BBM (UAIS Broadcast Binary Message) extracted. Use if 'SentenceID' = NMEA0183_BBM
#endif
#ifdef NMEA0183_DECODE_BEC
    NMEA0183_BECdata BEC;                   //!< BEC (Bearing and distance to waypoint - dead reckoning) extracted. Use if 'SentenceID' = NMEA0183_BEC
#endif
#ifdef NMEA0183_DECODE_BER
    NMEA0183_BWxdata BER;                   //!< BER (Bearing and Distance to Waypoint, Dead Reckoning, Rhumb Line) extracted. Use if 'SentenceID' = NMEA0183_BER
#endif
#ifdef NMEA0183_DECODE_BOD
    NMEA0183_BODdata BOD;                   //!< BOD (Bearing - Origin to Destination) extracted. Use if 'SentenceID' = NMEA0183_BOD
#endif
#ifdef NMEA0183_DECODE_BPI
    NMEA0183_BWxdata BPI;                   //!< BPI (Bearing and Distance to Point of Interest) extracted. Use if 'SentenceID' = NMEA0183_BPI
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
#ifdef NMEA0183_DECODE_CBR
    NMEA0183_CBRdata CBR;                   //!< CBR (Configure Broadcast Rates for AIS AtoN Station Message Command) extracted. Use if 'SentenceID' = NMEA0183_CBR
#endif
#ifdef NMEA0183_DECODE_CUR
    NMEA0183_CURdata CUR;                   //!< CUR (Water Current Layer - Multi-layer Water Current Data) extracted. Use if 'SentenceID' = NMEA0183_CUR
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
#ifdef NMEA0183_DECODE_DCN
    NMEA0183_DCNdata DCN;                   //!< DCN (Decca Position) extracted. Use if 'SentenceID' = NMEA0183_DCN
#endif
#ifdef NMEA0183_DECODE_DDC
    NMEA0183_DDCdata DDC;                   //!< DDC (Display Dimming Control) extracted. Use if 'SentenceID' = NMEA0183_DDC
#endif
#ifdef NMEA0183_DECODE_DLM
    NMEA0183_DLMdata DLM;                   //!< DLM (Data Link Management Slot Allocations for Base Station Command) extracted. Use if 'SentenceID' = NMEA0183_DLM
#endif
#ifdef NMEA0183_DECODE_DOR
    NMEA0183_DORdata DOR;                   //!< DOR (Door Status Detection) extracted. Use if 'SentenceID' = NMEA0183_DOR
#endif
#ifdef NMEA0183_DECODE_DPT
    NMEA0183_DPTdata DPT;                   //!< DPT (Depth) extracted. Use if 'SentenceID' = NMEA0183_DPT
#endif
#ifdef NMEA0183_DECODE_DRU
    NMEA0183_DRUdata DRU;                   //!< DRU (Dual Doppler Auxiliary Data) extracted. Use if 'SentenceID' = NMEA0183_DRU
#endif
#ifdef NMEA0183_DECODE_DSC
    NMEA0183_DSCdata DSC;                   //!< DSC (Digital Selective Calling Information) extracted. Use if 'SentenceID' = NMEA0183_DSC
#endif
#ifdef NMEA0183_DECODE_DSE
    NMEA0183_DSEdata DSE;                   //!< DSE (Expanded Digital Selective Calling) extracted. Use if 'SentenceID' = NMEA0183_DSE
#endif
#ifdef NMEA0183_DECODE_DSI
    NMEA0183_DSIdata DSCinit;               //!< DSI (DSC Transponder Initialize) extracted. Use if 'SentenceID' = NMEA0183_DSI
#endif
#ifdef NMEA0183_DECODE_DSR
    NMEA0183_DSRdata DSR;                   //!< DSR (DSC Transponder Response) extracted. Use if 'SentenceID' = NMEA0183_DSR
#endif
#ifdef NMEA0183_DECODE_DTM
    NMEA0183_DTMdata DTM;                   //!< DTM (Datum Reference) extracted. Use if 'SentenceID' = NMEA0183_DTM
#endif
#ifdef NMEA0183_DECODE_EVE
    NMEA0183_EVEdata EVE;                   //!< EVE (General Event Message) extracted. Use if 'SentenceID' = NMEA0183_EVE
#endif
#ifdef NMEA0183_DECODE_FIR
    NMEA0183_FIRdata FIR;                   //!< FIR (Fire Detection) extracted. Use if 'SentenceID' = NMEA0183_FIR
#endif
#ifdef NMEA0183_DECODE_FSI
    NMEA0183_FSIdata FSI;                   //!< FSI (Frequency Set Information) extracted. Use if 'SentenceID' = NMEA0183_FSI
#endif
#ifdef NMEA0183_DECODE_GBS
    NMEA0183_GBSdata GBS;                   //!< GBS (GNSS Satellite Fault Detection) extracted. Use if 'SentenceID' = NMEA0183_GBS
#endif
#ifdef NMEA0183_DECODE_GDA
    NMEA0183_WPPdata GDA;                   //!< GDA (Dead Reckoning, Past Position and Time at Waypoint) extracted. Use if 'SentenceID' = NMEA0183_GDA
#endif
#ifdef NMEA0183_DECODE_GDF
    NMEA0183_WPPdata GDF;                   //!< GDF (Dead Reckoning, Predicted Position and Time at Waypoint) extracted. Use if 'SentenceID' = NMEA0183_GDF
#endif
#ifdef NMEA0183_DECODE_GDP
    NMEA0183_WPPdata GDP;                   //!< GDP (Dead Reckoning, Present Position and Time at Waypoint) extracted. Use if 'SentenceID' = NMEA0183_GDP
#endif
#ifdef NMEA0183_DECODE_GFA
    NMEA0183_GFAdata GFA;                   //!< GFA (GNSS Fix Accuracy and Integrity) extracted. Use if 'SentenceID' = NMEA0183_GFA
#endif
#ifdef NMEA0183_DECODE_GGA
    NMEA0183_GGAdata GGA;                   //!< GGA (Global positioning system fixed data) extracted. Use if 'SentenceID' = NMEA0183_GGA
#endif
#ifdef NMEA0183_DECODE_GLA
    NMEA0183_WPPdata GLA;                   //!< GLA (Position Fix of a Loran-C or Omega Receiver) extracted. Use if 'SentenceID' = NMEA0183_GLA
#endif
#ifdef NMEA0183_DECODE_GLC
    NMEA0183_GLCdata GLC;                   //!< GLC (Geographic Position, Loran-C) extracted. Use if 'SentenceID' = NMEA0183_GLC
#endif
#ifdef NMEA0183_DECODE_GLF
    NMEA0183_WPPdata GLF;                   //!< GLF (Position Fix of a Loran-C or Omega Receiver) extracted. Use if 'SentenceID' = NMEA0183_GLF
#endif
#ifdef NMEA0183_DECODE_GLL
    NMEA0183_GLLdata GLL;                   //!< GLL (Geographic Position - Latitude/Longitude) extracted. Use if 'SentenceID' = NMEA0183_GLL
#endif
#ifdef NMEA0183_DECODE_GLP
    NMEA0183_WPPdata GLP;                   //!< GLP (Position Fix of a Loran-C or Omega Receiver) extracted. Use if 'SentenceID' = NMEA0183_GLP
#endif
#ifdef NMEA0183_DECODE_GMP
    NMEA0183_GMPdata GMP;                   //!< GMP (GNSS Map Projection Fix Data) extracted. Use if 'SentenceID' = NMEA0183_GMP
#endif
#ifdef NMEA0183_DECODE_GNS
    NMEA0183_GNSdata GNS;                   //!< GNS (GNSS Fix Data) extracted. Use if 'SentenceID' = NMEA0183_GNS
#endif
#ifdef NMEA0183_DECODE_GOA
    NMEA0183_WPPdata GOA;                   //!< GOA (Position Fix of a Loran-C or Omega Receiver) extracted. Use if 'SentenceID' = NMEA0183_GOA
#endif
#ifdef NMEA0183_DECODE_GOF
    NMEA0183_WPPdata GOF;                   //!< GOF (Position Fix of a Loran-C or Omega Receiver) extracted. Use if 'SentenceID' = NMEA0183_GOF
#endif
#ifdef NMEA0183_DECODE_GOP
    NMEA0183_WPPdata GOP;                   //!< GOP (Position Fix of a Loran-C or Omega Receiver) extracted. Use if 'SentenceID' = NMEA0183_GOP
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
#ifdef NMEA0183_DECODE_GTD
    NMEA0183_GTDdata GTD;                   //!< GTD (Geographic Position in Loran-C Time Differences) extracted. Use if 'SentenceID' = NMEA0183_GTD
#endif
#ifdef NMEA0183_DECODE_GXA
    NMEA0183_GXxdata GXA;                   //!< GXA (Position Fix of a Transit Receiver) extracted. Use if 'SentenceID' = NMEA0183_GXA
#endif
#ifdef NMEA0183_DECODE_GXF
    NMEA0183_GXxdata GXF;                   //!< GXF (Position Fix of a Transit Receiver) extracted. Use if 'SentenceID' = NMEA0183_GXF
#endif
#ifdef NMEA0183_DECODE_GXP
    NMEA0183_GXxdata GXP;                   //!< GXP (Position Fix of a Transit Receiver) extracted. Use if 'SentenceID' = NMEA0183_GXP
#endif
#ifdef NMEA0183_DECODE_HBT
    NMEA0183_HBTdata HBT;                   //!< HBT (Heartbeat Supervision) extracted. Use if 'SentenceID' = NMEA0183_HBT
#endif
#ifdef NMEA0183_DECODE_HCC
    NMEA0183_HCCdata HCC;                   //!< HCC (Compass Heading) extracted. Use if 'SentenceID' = NMEA0183_HCC
#endif
#ifdef NMEA0183_DECODE_HCD
    NMEA0183_HCDdata HCD;                   //!< HCD (Heading and Deviation) extracted. Use if 'SentenceID' = NMEA0183_HCD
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
#ifdef NMEA0183_DECODE_HMR
    NMEA0183_HMRdata HMR;                   //!< HMR (Heading - Monitor Receive) extracted. Use if 'SentenceID' = NMEA0183_HMR
#endif
#ifdef NMEA0183_DECODE_HMS
    NMEA0183_HMSdata HMS;                   //!< HMS (Heading - Monitor Set) extracted. Use if 'SentenceID' = NMEA0183_HMS
#endif
#ifdef NMEA0183_DECODE_HSC
    NMEA0183_HSCdata HSC;                   //!< HSC (Heading Steering Command) extracted. Use if 'SentenceID' = NMEA0183_HSC
#endif
#ifdef NMEA0183_DECODE_HTC
    NMEA0183_HTCdata HTC;                   //!< HTC (Heading/Track Control Command) extracted. Use if 'SentenceID' = NMEA0183_HTC
#endif
#ifdef NMEA0183_DECODE_HTD
    NMEA0183_HTDdata HTD;                   //!< HTD (Heading/Track Control Data) extracted. Use if 'SentenceID' = NMEA0183_HTD
#endif
#ifdef NMEA0183_DECODE_HVD
    NMEA0183_HVxdata HVD;                   //!< HVD (Magnetic Variation) extracted. Use if 'SentenceID' = NMEA0183_HVD
#endif
#ifdef NMEA0183_DECODE_HVM
    NMEA0183_HVxdata HVM;                   //!< HVM (Magnetic Variation) extracted. Use if 'SentenceID' = NMEA0183_HVM
#endif
#ifdef NMEA0183_DECODE_IMA
    NMEA0183_IMAdata IMA;                   //!< IMA (Vessel Identification) extracted. Use if 'SentenceID' = NMEA0183_IMA
#endif
#ifdef NMEA0183_DECODE_LCD
    NMEA0183_LCDdata LoranLCD;              //!< LCD (Loran-C Signal Data) extracted. Use if 'SentenceID' = NMEA0183_LCD
#endif
#ifdef NMEA0183_DECODE_LR1
    NMEA0183_LR1data LR1;                   //!< LR1 (Long-Range Reply with destination for function request "A") extracted. Use if 'SentenceID' = NMEA0183_LR1
#endif
#ifdef NMEA0183_DECODE_LR2
    NMEA0183_LR2data LR2;                   //!< LR2 (Long-Range Reply for function requests "B", "C", "E" and "F") extracted. Use if 'SentenceID' = NMEA0183_LR2
#endif
#ifdef NMEA0183_DECODE_LR3
    NMEA0183_LR3data LR3;                   //!< LR3 (Long-Range Reply for function request "I", "O", "P", "U" and "W") extracted. Use if 'SentenceID' = NMEA0183_LR3
#endif
#ifdef NMEA0183_DECODE_LRF
    NMEA0183_LRFdata LRF;                   //!< LRF (Long-Range Function) extracted. Use if 'SentenceID' = NMEA0183_LRF
#endif
#ifdef NMEA0183_DECODE_LRI
    NMEA0183_LRIdata LRI;                   //!< LRI (Long-Range Interrogation) extracted. Use if 'SentenceID' = NMEA0183_LRI
#endif
#ifdef NMEA0183_DECODE_MDA
    NMEA0183_MDAdata MDA;                   //!< MDA (Meteorological Composite) extracted. Use if 'SentenceID' = NMEA0183_MDA
#endif
#ifdef NMEA0183_DECODE_MEB
    NMEA0183_MEBdata MEB;                   //!< MEB (Message Input for Broadcast, Command) extracted. Use if 'SentenceID' = NMEA0183_MEB
#endif
#ifdef NMEA0183_DECODE_MHU
    NMEA0183_MHUdata MHU;                   //!< MHU (Humidity) extracted. Use if 'SentenceID' = NMEA0183_MHU
#endif
#ifdef NMEA0183_DECODE_MLA
    NMEA0183_MLAdata MLA;                   //!< MLA (GLONASS Almanac Data) extracted. Use if 'SentenceID' = NMEA0183_MLA
#endif
#ifdef NMEA0183_DECODE_MMB
    NMEA0183_MMBdata MMB;                   //!< MMB (Barometer) extracted. Use if 'SentenceID' = NMEA0183_MMB
#endif
#ifdef NMEA0183_DECODE_MSK
    NMEA0183_MSKdata MSK;                   //!< MSK (Control for a Beacon Receiver) extracted. Use if 'SentenceID' = NMEA0183_MSK
#endif
#ifdef NMEA0183_DECODE_MSS
    NMEA0183_MSSdata MSS;                   //!< MSS (MSK Receiver Signal Status) extracted. Use if 'SentenceID' = NMEA0183_MSS
#endif
#ifdef NMEA0183_DECODE_MTA
    NMEA0183_MTAdata MTA;                   //!< MTA (Air Temperature) extracted. Use if 'SentenceID' = NMEA0183_MTA
#endif
#ifdef NMEA0183_DECODE_MTW
    NMEA0183_MTWdata MTW;                   //!< MTW (Water Temperature) extracted. Use if 'SentenceID' = NMEA0183_MTW
#endif
#ifdef NMEA0183_DECODE_MWD
    NMEA0183_MWDdata MWD;                   //!< MWD (Wind Direction & Speed) extracted. Use if 'SentenceID' = NMEA0183_MWD
#endif
#ifdef NMEA0183_DECODE_MWH
    NMEA0183_MWHdata MWH;                   //!< MWH (Wave Height) extracted. Use if 'SentenceID' = NMEA0183_MWH
#endif
#ifdef NMEA0183_DECODE_MWS
    NMEA0183_MWSdata MWS;                   //!< MWS (Wind and Sea State) extracted. Use if 'SentenceID' = NMEA0183_MWS
#endif
#ifdef NMEA0183_DECODE_MWV
    NMEA0183_MWVdata MWV;                   //!< MWV (Wind Speed and Angle) extracted. Use if 'SentenceID' = NMEA0183_MWV
#endif
#ifdef NMEA0183_DECODE_NRM
    NMEA0183_NRMdata NRM;                   //!< NRM (NAVTEX Receiver Mask Command) extracted. Use if 'SentenceID' = NMEA0183_NRM
#endif
#ifdef NMEA0183_DECODE_NRX
    NMEA0183_NRXdata NRX;                   //!< NRX (NAVTEX Received Message) extracted. Use if 'SentenceID' = NMEA0183_NRX
#endif
#ifdef NMEA0183_DECODE_OLN
    NMEA0183_OLNdata OLN;                   //!< OLN (Omega Lane Numbers) extracted. Use if 'SentenceID' = NMEA0183_OLN
#endif
#ifdef NMEA0183_DECODE_OLW
    NMEA0183_OLWdata OLW;                   //!< OLW (Omega Lane Width) extracted. Use if 'SentenceID' = NMEA0183_OLW
#endif
#ifdef NMEA0183_DECODE_OMP
    NMEA0183_OMPdata OMP;                   //!< OMP (Omega Station Pairs) extracted. Use if 'SentenceID' = NMEA0183_OMP
#endif
#ifdef NMEA0183_DECODE_ONZ
    NMEA0183_ONZdata ONZ;                   //!< ONZ (Omega Zone Number) extracted. Use if 'SentenceID' = NMEA0183_ONZ
#endif
#ifdef NMEA0183_DECODE_OSD
    NMEA0183_OSDdata OSD;                   //!< OSD (Own Ship Data) extracted. Use if 'SentenceID' = NMEA0183_OSD
#endif
#ifdef NMEA0183_DECODE_POS
    NMEA0183_POSdata POS;                   //!< POS (Device Position and Ship Dimensions) extracted. Use if 'SentenceID' = NMEA0183_POS
#endif
#ifdef NMEA0183_DECODE_RLM
    NMEA0183_RLMdata RLM;                   //!< RLM (Return Link Message) extracted. Use if 'SentenceID' = NMEA0183_RLM
#endif
#ifdef NMEA0183_DECODE_RMA
    NMEA0183_RMAdata RMA;                   //!< RMA (Recommended Minimum Specific Loran-C Data) extracted. Use if 'SentenceID' = NMEA0183_RMA
#endif
#ifdef NMEA0183_DECODE_RMB
    NMEA0183_RMBdata RMB;                   //!< RMB (Recommended Minimum Navigation Information) extracted. Use if 'SentenceID' = NMEA0183_RMB
#endif
#ifdef NMEA0183_DECODE_RMC
    NMEA0183_RMCdata RMC;                   //!< RMC (Recommended Minimum sentence C) extracted. Use if 'SentenceID' = NMEA0183_RMC
#endif
#ifdef NMEA0183_DECODE_RNN
    NMEA0183_RNNdata RNN;                   //!< RNN (Routes) extracted. Use if 'SentenceID' = NMEA0183_RNN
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
#ifdef NMEA0183_DECODE_RSD
    NMEA0183_RSDdata RSD;                   //!< RSD (RADAR System Data) extracted. Use if 'SentenceID' = NMEA0183_RSD
#endif
#ifdef NMEA0183_DECODE_RTE
    NMEA0183_RTEdata RTE;                   //!< RTE (Routes) extracted. Use if 'SentenceID' = NMEA0183_RTE
#endif
#ifdef NMEA0183_DECODE_SBK
    NMEA0183_SBxdata SBK;                   //!< SBK (Loran-C Warning Status) extracted. Use if 'SentenceID' = NMEA0183_SBK
#endif
#ifdef NMEA0183_DECODE_SCD
    NMEA0183_SCDdata LoranSCD;              //!< SCD (Loran-C ECDs) extracted. Use if 'SentenceID' = NMEA0183_SCD
#endif
#ifdef NMEA0183_DECODE_SCY
    NMEA0183_SBxdata SCY;                   //!< SCY (Loran-C Warning Status) extracted. Use if 'SentenceID' = NMEA0183_SCY
#endif
#ifdef NMEA0183_DECODE_SDB
    NMEA0183_SDBdata SDB;                   //!< SDB (Loran-C Signal Strength) extracted. Use if 'SentenceID' = NMEA0183_SDB
#endif
#ifdef NMEA0183_DECODE_SFI
    NMEA0183_SFIdata SFI;                   //!< SFI (Scanning Frequency Information) extracted. Use if 'SentenceID' = NMEA0183_SFI
#endif
#ifdef NMEA0183_DECODE_SGD
    NMEA0183_SGDdata SGD;                   //!< SGD (Position Accuracy Estimate) extracted. Use if 'SentenceID' = NMEA0183_SGD
#endif
#ifdef NMEA0183_DECODE_SGR
    NMEA0183_SGRdata SGR;                   //!< SGR (Loran-C Chain Identifier) extracted. Use if 'SentenceID' = NMEA0183_SGR
#endif
#ifdef NMEA0183_DECODE_SIU
    NMEA0183_SIUdata SIU;                   //!< SIU (Loran-C Stations in Use) extracted. Use if 'SentenceID' = NMEA0183_SIU
#endif
#ifdef NMEA0183_DECODE_SLC
    NMEA0183_SLCdata SLC;                   //!< SLC (Loran-C Status) extracted. Use if 'SentenceID' = NMEA0183_SLC
#endif
#ifdef NMEA0183_DECODE_SNC
    NMEA0183_SNCdata SNC;                   //!< SNC (Navigation Calculation Basis) extracted. Use if 'SentenceID' = NMEA0183_SNC
#endif
#ifdef NMEA0183_DECODE_SNU
    NMEA0183_SBxdata SNU;                   //!< SNU (Loran-C Warning Status) extracted. Use if 'SentenceID' = NMEA0183_SNU
#endif
#ifdef NMEA0183_DECODE_SPS
    NMEA0183_SDBdata SPS;                   //!< SPS (Loran-C Predicted Signal Strength) extracted. Use if 'SentenceID' = NMEA0183_SPS
#endif
#ifdef NMEA0183_DECODE_SSD
    NMEA0183_SSDdata SSD;                   //!< SSD (Ship Static Data) extracted. Use if 'SentenceID' = NMEA0183_SSD
#endif
#ifdef NMEA0183_DECODE_SSF
    NMEA0183_SSFdata SSF;                   //!< SSF (Position Correction Offset) extracted. Use if 'SentenceID' = NMEA0183_SSF
#endif
#ifdef NMEA0183_DECODE_STC
    NMEA0183_STCdata STC;                   //!< STC (Time Constant) extracted. Use if 'SentenceID' = NMEA0183_STC
#endif
#ifdef NMEA0183_DECODE_STN
    NMEA0183_STNdata STN;                   //!< STN (Multiple Data ID) extracted. Use if 'SentenceID' = NMEA0183_STN
#endif
#ifdef NMEA0183_DECODE_STR
    NMEA0183_STRdata STR;                   //!< STR (Tracking Reference) extracted. Use if 'SentenceID' = NMEA0183_STR
#endif
#ifdef NMEA0183_DECODE_SYS
    NMEA0183_SYSdata SYS;                   //!< SYS (Hybrid System Configuration) extracted. Use if 'SentenceID' = NMEA0183_SYS
#endif
#ifdef NMEA0183_DECODE_TEC
    NMEA0183_TECdata TEC;                   //!< TEC (TRANSIT Satellite Error Code and Doppler Count) extracted. Use if 'SentenceID' = NMEA0183_TEC
#endif
#ifdef NMEA0183_DECODE_TEP
    NMEA0183_TEPdata TEP;                   //!< TEP (Transit Satellite Predicted Elevation) extracted. Use if 'SentenceID' = NMEA0183_TEP
#endif
#ifdef NMEA0183_DECODE_TGA
    NMEA0183_TGAdata TGA;                   //!< TGA (Transit Satellite Antenna and Geoidal Heights) extracted. Use if 'SentenceID' = NMEA0183_TGA
#endif
#ifdef NMEA0183_DECODE_THS
    NMEA0183_THSdata THS;                   //!< THS (True Heading and Status) extracted. Use if 'SentenceID' = NMEA0183_THS
#endif
#ifdef NMEA0183_DECODE_TIF
    NMEA0183_TIFdata TIF;                   //!< TIF (Transit Satellite Initial Flag) extracted. Use if 'SentenceID' = NMEA0183_TIF
#endif
#ifdef NMEA0183_DECODE_TLB
    NMEA0183_TLBdata TLB;                   //!< TLB (Target Label) extracted. Use if 'SentenceID' = NMEA0183_TLB
#endif
#ifdef NMEA0183_DECODE_TLL
    NMEA0183_TLLdata TLL;                   //!< TLL (Target Latitude and Longitude) extracted. Use if 'SentenceID' = NMEA0183_TLL
#endif
#ifdef NMEA0183_DECODE_TRF
    NMEA0183_TRFdata TRF;                   //!< TRF (Transit Fix Data) extracted. Use if 'SentenceID' = NMEA0183_TRF
#endif
#ifdef NMEA0183_DECODE_TRP
    NMEA0183_TRPdata TRP;                   //!< TRP (Transit Satellite Predicted Direction of Rise) extracted. Use if 'SentenceID' = NMEA0183_TRP
#endif
#ifdef NMEA0183_DECODE_TRS
    NMEA0183_TRSdata TRS;                   //!< TRS (Transit Satellite Operating Status) extracted. Use if 'SentenceID' = NMEA0183_TRS
#endif
#ifdef NMEA0183_DECODE_TTD
    NMEA0183_TTDdata TTD;                   //!< TTD (Tracked Target Data) extracted. Use if 'SentenceID' = NMEA0183_TTD
#endif
#ifdef NMEA0183_DECODE_TTM
    NMEA0183_TTMdata TTM;                   //!< TTM (Tracked Target Message) extracted. Use if 'SentenceID' = NMEA0183_TTM
#endif
#ifdef NMEA0183_DECODE_TUT
    NMEA0183_TUTdata TUT;                   //!< TUT (Transmission of Multi-language Text) extracted. Use if 'SentenceID' = NMEA0183_TUT
#endif
#ifdef NMEA0183_DECODE_TXT
    NMEA0183_TXTdata TXT;                   //!< TXT (Text Transmission) extracted. Use if 'SentenceID' = NMEA0183_TXT
#endif
#ifdef NMEA0183_DECODE_VBW
    NMEA0183_VBWdata VBW;                   //!< VBW (Dual Ground/Water Speed) extracted. Use if 'SentenceID' = NMEA0183_VBW
#endif
#ifdef NMEA0183_DECODE_VCD
    NMEA0183_VCDdata VCD;                   //!< VCD (Current at Selected Depth) extracted. Use if 'SentenceID' = NMEA0183_VCD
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
#ifdef NMEA0183_DECODE_VPE
    NMEA0183_VPEdata VPE;                   //!< VPE (Speed, Dead Reckoned Parallel to True Wind) extracted. Use if 'SentenceID' = NMEA0183_VPE
#endif
#ifdef NMEA0183_DECODE_VPW
    NMEA0183_VPWdata VPW;                   //!< VPW (Speed - Measured Parallel to Wind) extracted. Use if 'SentenceID' = NMEA0183_VPW
#endif
#ifdef NMEA0183_DECODE_VSD
    NMEA0183_VSDdata VSD;                   //!< VSD (UAIS Voyage Static Data) extracted. Use if 'SentenceID' = NMEA0183_VSD
#endif
#ifdef NMEA0183_DECODE_VTA
    NMEA0183_VTxdata VTA;                   //!< VTA (Actual Track or Intended Track) extracted. Use if 'SentenceID' = NMEA0183_VTA
#endif
#ifdef NMEA0183_DECODE_VTG
    NMEA0183_VTGdata VTG;                   //!< VTG (Course Over Ground and Ground Speed) extracted. Use if 'SentenceID' = NMEA0183_VTG
#endif
#ifdef NMEA0183_DECODE_VTI
    NMEA0183_VTxdata VTI;                   //!< VTI (Actual Track or Intended Track) extracted. Use if 'SentenceID' = NMEA0183_VTI
#endif
#ifdef NMEA0183_DECODE_VWE
    NMEA0183_VWEdata VWE;                   //!< VWE (Wind Track Efficiency) extracted. Use if 'SentenceID' = NMEA0183_VWE
#endif
#ifdef NMEA0183_DECODE_VWR
    NMEA0183_VWRdata VWR;                   //!< VWR (Relative Wind Speed and Angle) extracted. Use if 'SentenceID' = NMEA0183_VWR
#endif
#ifdef NMEA0183_DECODE_VWT
    NMEA0183_VWRdata VWT;                   //!< VWT (True Wind Speed and Angle) extracted. Use if 'SentenceID' = NMEA0183_VWT
#endif
#ifdef NMEA0183_DECODE_WCV
    NMEA0183_WCVdata WCV;                   //!< WCV (Waypoint Closure Velocity) extracted. Use if 'SentenceID' = NMEA0183_WCV
#endif
#ifdef NMEA0183_DECODE_WDC
    NMEA0183_WDxdata WDC;                   //!< WDC (Distance to Waypoint) extracted. Use if 'SentenceID' = NMEA0183_WDC
#endif
#ifdef NMEA0183_DECODE_WDR
    NMEA0183_WDxdata WDR;                   //!< WDR (Distance to Waypoint) extracted. Use if 'SentenceID' = NMEA0183_WDR
#endif
#ifdef NMEA0183_DECODE_WFM
    NMEA0183_WFMdata WFM;                   //!< WFM (Route Following Mode) extracted. Use if 'SentenceID' = NMEA0183_WFM
#endif
#ifdef NMEA0183_DECODE_WNC
    NMEA0183_WNCdata WNC;                   //!< WNC (Distance - Waypoint to Waypoint) extracted. Use if 'SentenceID' = NMEA0183_WNC
#endif
#ifdef NMEA0183_DECODE_WNR
    NMEA0183_WNCdata WNR;                   //!< WNR (Waypoint to Waypoint Distance, Rhumb Line) extracted. Use if 'SentenceID' = NMEA0183_WNR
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
#ifdef NMEA0183_DECODE_YWP
    NMEA0183_YWPdata YWP;                   //!< YWP (Water Propagation Speed) extracted. Use if 'SentenceID' = NMEA0183_YWP
#endif
#ifdef NMEA0183_DECODE_YWS
    NMEA0183_YWSdata YWS;                   //!< YWS (Water Profile) extracted. Use if 'SentenceID' = NMEA0183_YWS
#endif
#ifdef NMEA0183_DECODE_ZCD
    NMEA0183_ZCDdata ZCD;                   //!< ZCD (Timer) extracted. Use if 'SentenceID' = NMEA0183_ZCD
#endif
#ifdef NMEA0183_DECODE_ZDA
    NMEA0183_ZDAdata ZDA;                   //!< ZDA (Time & Date) extracted. Use if 'SentenceID' = NMEA0183_ZDA
#endif
#ifdef NMEA0183_DECODE_ZDL
    NMEA0183_ZDLdata ZDL;                   //!< ZDL (Time and Distance to Variable Point) extracted. Use if 'SentenceID' = NMEA0183_ZDL
#endif
#ifdef NMEA0183_DECODE_ZEV
    NMEA0183_ZEVdata ZEV;                   //!< ZEV (Event Timer) extracted. Use if 'SentenceID' = NMEA0183_ZEV
#endif
#ifdef NMEA0183_DECODE_ZFI
    NMEA0183_ZTxdata ZFI;                   //!< ZFI (Elapsed Time from Point of Interest) extracted. Use if 'SentenceID' = NMEA0183_ZFI
#endif
#ifdef NMEA0183_DECODE_ZFO
    NMEA0183_ZTxdata ZFO;                   //!< ZFO (UTC & Time from Origin Waypoint) extracted. Use if 'SentenceID' = NMEA0183_ZFO
#endif
#ifdef NMEA0183_DECODE_ZLZ
    NMEA0183_ZLZdata ZLZ;                   //!< ZLZ (Time of Day) extracted. Use if 'SentenceID' = NMEA0183_ZLZ
#endif
#ifdef NMEA0183_DECODE_ZPI
    NMEA0183_ZTxdata ZPI;                   //!< ZPI (Arrival Time at Point of Interest) extracted. Use if 'SentenceID' = NMEA0183_ZPI
#endif
#ifdef NMEA0183_DECODE_ZTA
    NMEA0183_ZTxdata ZTA;                   //!< ZTA (Estimated Time of Arrival at Waypoint) extracted. Use if 'SentenceID' = NMEA0183_ZTA
#endif
#ifdef NMEA0183_DECODE_ZTE
    NMEA0183_ZTxdata ZTE;                   //!< ZTE (Estimated Time to Event) extracted. Use if 'SentenceID' = NMEA0183_ZTE
#endif
#ifdef NMEA0183_DECODE_ZTG
    NMEA0183_ZTxdata ZTG;                   //!< ZTG (UTC & Time to Destination Waypoint) extracted. Use if 'SentenceID' = NMEA0183_ZTG
#endif
#ifdef NMEA0183_DECODE_ZTI
    NMEA0183_ZTxdata ZTI;                   //!< ZTI (Estimated Time to Point of Interest) extracted. Use if 'SentenceID' = NMEA0183_ZTI
#endif
#ifdef NMEA0183_DECODE_ZWP
    NMEA0183_ZTxdata ZWP;                   //!< ZWP (Arrival Time at Waypoint) extracted. Use if 'SentenceID' = NMEA0183_ZWP
#endif
#ifdef NMEA0183_DECODE_ZZU
    NMEA0183_ZZUdata ZZU;                   //!< ZZU (Time, UTC) extracted. Use if 'SentenceID' = NMEA0183_ZZU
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
  uint8_t CurrCalcCRC; //!< CRC currently calculated
  char CRCchars[2];    //!< CRC from the frame
  size_t PosCRC;       //!< If <2 then the frame character is for CRC else for frame buffer (2 at the end of a frame that has its two CRC characters)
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
 * This function process a whole NMEA0183 line at once (from '$' to the char before the CR or LF terminal, they are accepted at the end)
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

typedef NMEA0183_DegreeMinute NMEA0183_DMm; //!< Alias definition

//-----------------------------------------------------------------------------

//! Latitude/Longitude in degree + minute + seconds coordinate structure
//! A coordinate south or west is negative: the Degree is negative, the Minute and the Seconds positive. When the Degree is 0 the sign is on the Minute, and when the Minute is also 0 it is on the Seconds
typedef struct NMEA0183_DegreeMinuteSeconds
{
    int16_t Degree; //!< Degree (Latitude: -90 (S) to 90 (N), Longitude: -180 (W) to 180 (E))
    int8_t Minute;  //!< Minute (0 to 59, negative only if the Degree is 0 and the coordinate is negative)
    double Seconds; //!< Seconds with decimal (negative only if the Degree and the Minute are 0 and the coordinate is negative)
} NMEA0183_DegreeMinuteSeconds;

typedef NMEA0183_DegreeMinuteSeconds NMEA0183_DMS; //!< Alias definition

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

//********************************************************************************************************************
// AIS messages (option NMEA0183_USE_AIS)
//********************************************************************************************************************
#ifdef NMEA0183_USE_AIS
#if !defined(NMEA0183_DECODE_VDM) && !defined(NMEA0183_DECODE_VDO)
#  error The AIS messages need the VDM or the VDO sentence: define NMEA0183_DECODE_VDM or NMEA0183_DECODE_VDO in Conf_NMEA0183.h
#endif

/* AIS messages: assembly of the VDM and VDO sentences and decoding of the messages 1 to 28
 * The payload of the VDM and VDO sentences is the AIS message of ITU-R M.1371 in 6-bit ASCII armoring, sometimes cut in several sentences.
 * NMEA0183_AISaddSentence() assembles the sentences of a message, NMEA0183_AISdecode() decodes it in a NMEA0183_AISmessage structure.
 * The bit layouts are the ones of ITU-R M.1371-6 (02/2026), compared also with M.1371-5 (both in Docs/): the fields added by M.1371-6 are noted. The
 * message 28 was added by M.1371-6. The values are the integers of the message: the description of each field gives its scale. A value that the message gives as
 * 'not available' is NMEA0183_NO_VALUE (cast to the type of the field) or NMEA0183_NO_VALUE_S32 / _S8, except the time stamps (60 to 63 have a
 * meaning) and the other enumerations, given as they are in the message.
 * The data of the binary messages (6, 8, 17, 25, 26) are not interpreted (they depend on their application identifier): their position in the payload
 * is given, NMEA0183_AISgetBits() reads them.
 */

#define NMEA0183_AIS_PAYLOAD_MAX_SIZE  ( 168 + 1 ) //!< Characters of the longest message (5 slots: 1008 bits) + 0 terminal
#if !defined(NMEA0183_AIS_ASSEMBLY_COUNT)
#  define NMEA0183_AIS_ASSEMBLY_COUNT  ( 3 )       //!< Messages of several sentences that can be received at the same time (channels A and B, own vessel)
#endif
#define NMEA0183_AIS_NAME_MAX_SIZE     ( 20 + 1 )  //!< Ship name and destination: 20 characters + 0 terminal
#define NMEA0183_AIS_CALLSIGN_MAX_SIZE (  7 + 1 )  //!< Call sign: 7 characters + 0 terminal
#define NMEA0183_AIS_ATON_NAME_SIZE    ( 34 + 1 )  //!< Name of an aid to navigation with its extension: 34 characters + 0 terminal
#define NMEA0183_AIS_ATON_LABEL_SIZE   ( 15 )      //!< Label or designator of an aid to navigation (14 characters) + 0 terminal
#define NMEA0183_AIS_TEXT_MAX_SIZE     ( 161 + 1 ) //!< Safety related text: 161 characters + 0 terminal

//-----------------------------------------------------------------------------

//! Payload of a complete AIS message
typedef struct NMEA0183_AISpayload
{
  uint16_t BitCount;                        //!< Count of bits of the message
  char Channel;                             //!< Channel of the last sentence: 'A', 'B', '1', '2' or ' '
  bool OwnVessel;                           //!< 'true' for a message of the own vessel (VDO)
  char Data[NMEA0183_AIS_PAYLOAD_MAX_SIZE]; //!< Message in 6-bit ASCII armoring, 0 terminal
} NMEA0183_AISpayload;

//! Message of several sentences being received
typedef struct NMEA0183_AISassembly
{
  uint8_t TotalFragments;                   //!< Count of sentences of the message, 0 if the slot is free
  uint8_t NextFragment;                     //!< Number of the sentence waited
  uint8_t SequentialID;                     //!< Sequential message ID of the sentences
  char Channel;                             //!< Channel of the sentences
  bool OwnVessel;                           //!< 'true' for VDO
  uint8_t Age;                              //!< Order of the start of the assembly, the oldest is replaced when all the slots are used
  uint8_t Length;                           //!< Characters received
  char Data[NMEA0183_AIS_PAYLOAD_MAX_SIZE]; //!< Characters received
} NMEA0183_AISassembly;

//! Assembler of the AIS messages, one for each source of sentences
typedef struct NMEA0183_AISassembler
{
  NMEA0183_AISassembly Slots[NMEA0183_AIS_ASSEMBLY_COUNT]; //!< Messages being received
  uint8_t Count;                                           //!< Count of assemblies started
} NMEA0183_AISassembler;

//-----------------------------------------------------------------------------

//! Messages 1, 2 and 3: position report of a class A station
typedef struct NMEA0183_AISpositionA
{
  uint8_t NavigationStatus;  //!< 0 = under way using engine, 1 = at anchor, 2 = not under command, 3 = restricted, 4 = draught constrained, 5 = moored, 6 = aground, 7 = fishing, 8 = sailing, 11 = towing astern, 12 = pushing ahead or towing alongside, 14 = AIS-SART, MOB or EPIRB, 15 = not defined
  int8_t RateOfTurn;         //!< Raw value of M.1371 (see NMEA0183_AISrateOfTurn()), NMEA0183_NO_VALUE_S8 if not available
  uint16_t SpeedOverGround;  //!< Knots (divide by 10), 1022 = 102.2 knots or more
  bool PositionAccuracy;     //!< 'true': accuracy better than 10 m
  int32_t Longitude;         //!< 1/10000 minute, east positive (divide by 600000 for degrees)
  int32_t Latitude;          //!< 1/10000 minute, north positive
  uint16_t CourseOverGround; //!< Degrees True (divide by 10)
  uint16_t TrueHeading;      //!< Degrees
  uint8_t TimeStamp;         //!< UTC second ; 60 = not available, 61 = manual, 62 = dead reckoning, 63 = inoperative
  uint8_t Maneuver;          //!< 0 = not available, 1 = no special maneuver, 2 = special maneuver
  bool LowPower;             //!< M.1371-6: 'true' = low transmit power. A spare bit before M.1371-6
  bool RAIM;                 //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;      //!< Communication state (19 bits)
} NMEA0183_AISpositionA;

//! Messages 4 (base station report) and 11 (UTC and date response)
typedef struct NMEA0183_AISbaseStation
{
  uint16_t Year;         //!< UTC year
  uint8_t Month;         //!< 1 to 12
  uint8_t Day;           //!< 1 to 31
  uint8_t Hour;          //!< 0 to 23
  uint8_t Minute;        //!< 0 to 59
  uint8_t Second;        //!< 0 to 59
  bool PositionAccuracy; //!< 'true': accuracy better than 10 m
  int32_t Longitude;     //!< 1/10000 minute, east positive
  int32_t Latitude;      //!< 1/10000 minute, north positive
  uint8_t EPFD;          //!< Type of position fix device: 1 = GPS, 2 = GLONASS, 3 = combined, 4 = Loran, 5 = Chayka, 6 = INS, 7 = surveyed, 8 = Galileo, 9 = BDS, 12 = integrated PNT, 13 = inertial, 14 = terrestrial radio navigation, 15 = internal GNSS
  bool LongRangeControl; //!< 'true': the class A stations are asked to send the message 27 in the coverage area of the base station
  bool RAIM;             //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;  //!< Communication state (19 bits)
} NMEA0183_AISbaseStation;

//! Message 5: static and voyage related data
typedef struct NMEA0183_AISstatic
{
  uint8_t AISversion;                            //!< Station compliant with: 0 = M.1371-1, 1 = M.1371-3, 2 = M.1371-5, 3 = M.1371-6 or later
  uint32_t IMOnumber;                            //!< IMO ship identification number
  char CallSign[NMEA0183_AIS_CALLSIGN_MAX_SIZE]; //!< Call sign
  char ShipName[NMEA0183_AIS_NAME_MAX_SIZE];     //!< Name of the vessel
  uint8_t ShipType;                              //!< Type of ship and cargo
  uint16_t ToBow;                                //!< Distance from the position reference to the bow, meters
  uint16_t ToStern;                              //!< To the stern, meters
  uint8_t ToPort;                                //!< To port, meters
  uint8_t ToStarboard;                           //!< To starboard, meters
  uint8_t EPFD;                                  //!< Type of position fix device
  uint8_t ETAmonth;                              //!< Estimated time of arrival, month (1 to 12)
  uint8_t ETAday;                                //!< Day (1 to 31)
  uint8_t ETAhour;                               //!< Hour (0 to 23)
  uint8_t ETAminute;                             //!< Minute (0 to 59)
  uint8_t Draught;                               //!< Meters (divide by 10)
  char Destination[NMEA0183_AIS_NAME_MAX_SIZE];  //!< Destination
  bool DTE;                                      //!< 'true': data terminal not ready
} NMEA0183_AISstatic;

//! Messages 6 (addressed) and 8 (broadcast): binary messages
typedef struct NMEA0183_AISbinary
{
  uint32_t DestinationMMSI; //!< Message 6: destination, NMEA0183_NO_VALUE for the message 8
  uint8_t SequenceNumber;   //!< Message 6 (0 to 3)
  bool Retransmit;          //!< Message 6
  uint16_t AreaCode;        //!< Designated area code of the application
  uint8_t FunctionID;       //!< Function identifier of the application
  uint16_t DataBitOffset;   //!< Position of the binary data in the payload
  uint16_t DataBitCount;    //!< Count of bits of the binary data
} NMEA0183_AISbinary;

//! Messages 7 (acknowledge of binary messages) and 13 (acknowledge of safety messages)
typedef struct NMEA0183_AISacknowledge
{
  uint8_t Count;       //!< Count of stations acknowledged (1 to 4)
  uint32_t MMSI[4];    //!< MMSI of the stations
  uint8_t Sequence[4]; //!< Sequence numbers of the messages acknowledged
} NMEA0183_AISacknowledge;

//! Message 9: position report of a search and rescue aircraft
typedef struct NMEA0183_AISaircraft
{
  uint16_t Altitude;         //!< Meters, 4094 = 4094 m or more
  uint16_t SpeedOverGround;  //!< Knots, 1022 = 1022 knots or more
  bool PositionAccuracy;     //!< 'true': accuracy better than 10 m
  int32_t Longitude;         //!< 1/10000 minute, east positive
  int32_t Latitude;          //!< 1/10000 minute, north positive
  uint16_t CourseOverGround; //!< Degrees True (divide by 10)
  uint8_t TimeStamp;         //!< UTC second (60 to 63: see the position report)
  bool AltitudeBarometric;   //!< 'true': the altitude comes from a barometric sensor ; 'false': from the GNSS
  bool DTE;                  //!< 'true': data terminal not ready
  bool Assigned;             //!< Assigned mode
  bool RAIM;                 //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;      //!< Communication state (20 bits)
} NMEA0183_AISaircraft;

//! Message 10: UTC and date inquiry
typedef struct NMEA0183_AISinquiry
{
  uint32_t DestinationMMSI; //!< Station interrogated
} NMEA0183_AISinquiry;

//! Messages 12 (addressed) and 14 (broadcast): safety related text
typedef struct NMEA0183_AISsafety
{
  uint32_t DestinationMMSI;              //!< Message 12: destination, NMEA0183_NO_VALUE for the message 14
  uint8_t SequenceNumber;                //!< Message 12 (0 to 3)
  bool Retransmit;                       //!< Message 12
  char Text[NMEA0183_AIS_TEXT_MAX_SIZE]; //!< Text
} NMEA0183_AISsafety;

//! Message 15: interrogation
typedef struct NMEA0183_AISinterrogation
{
  uint32_t MMSI1;     //!< First station interrogated
  uint8_t Type1_1;    //!< First message type asked to the first station
  uint16_t Offset1_1; //!< Its slot offset
  uint8_t Type1_2;    //!< Second message type asked to the first station, 0 if none
  uint16_t Offset1_2; //!< Its slot offset
  uint32_t MMSI2;     //!< Second station interrogated, NMEA0183_NO_VALUE if none
  uint8_t Type2_1;    //!< Message type asked to the second station, 0 if none
  uint16_t Offset2_1; //!< Its slot offset
} NMEA0183_AISinterrogation;

//! Message 16: assignment mode command
typedef struct NMEA0183_AISassignment
{
  uint8_t Count;         //!< Count of stations (1 or 2)
  uint32_t MMSI[2];      //!< Stations
  uint16_t Offset[2];    //!< Slot offsets
  uint16_t Increment[2]; //!< Slot increments
} NMEA0183_AISassignment;

//! Message 17: DGNSS corrections
typedef struct NMEA0183_AISdgnss
{
  int32_t Longitude;      //!< 1/10 minute, east positive (divide by 600 for degrees)
  int32_t Latitude;       //!< 1/10 minute, north positive
  uint16_t DataBitOffset; //!< Position of the corrections (ITU-R M.823 format) in the payload
  uint16_t DataBitCount;  //!< Count of bits of the corrections
} NMEA0183_AISdgnss;

//! Message 18: position report of a class B station
typedef struct NMEA0183_AISpositionB
{
  uint16_t SpeedOverGround;  //!< Knots (divide by 10)
  bool PositionAccuracy;     //!< 'true': accuracy better than 10 m
  int32_t Longitude;         //!< 1/10000 minute, east positive
  int32_t Latitude;          //!< 1/10000 minute, north positive
  uint16_t CourseOverGround; //!< Degrees True (divide by 10)
  uint16_t TrueHeading;      //!< Degrees
  uint8_t TimeStamp;         //!< UTC second (60 to 63: see the position report)
  bool LowPower;             //!< M.1371-6: 'true' = low transmit power. A spare bit before M.1371-6
  bool CarrierSenseUnit;     //!< 'true': carrier sense unit ; 'false': SOTDMA unit
  bool Display;              //!< The station has a display
  bool DSC;                  //!< The station is linked to a VHF with DSC
  bool Band;                 //!< The station can use the whole marine band
  bool AcceptsMessage22;     //!< The station accepts a channel management by the message 22
  bool Assigned;             //!< Assigned mode
  bool RAIM;                 //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;      //!< Communication state (20 bits)
} NMEA0183_AISpositionB;

//! Message 19: extended position report of a class B station
typedef struct NMEA0183_AISextendedB
{
  uint16_t SpeedOverGround;                  //!< Knots (divide by 10)
  bool PositionAccuracy;                     //!< 'true': accuracy better than 10 m
  int32_t Longitude;                         //!< 1/10000 minute, east positive
  int32_t Latitude;                          //!< 1/10000 minute, north positive
  uint16_t CourseOverGround;                 //!< Degrees True (divide by 10)
  uint16_t TrueHeading;                      //!< Degrees
  uint8_t TimeStamp;                         //!< UTC second
  char ShipName[NMEA0183_AIS_NAME_MAX_SIZE]; //!< Name of the vessel
  uint8_t ShipType;                          //!< Type of ship and cargo
  uint16_t ToBow;                            //!< Meters
  uint16_t ToStern;                          //!< Meters
  uint8_t ToPort;                            //!< Meters
  uint8_t ToStarboard;                       //!< Meters
  uint8_t EPFD;                              //!< Type of position fix device
  bool RAIM;                                 //!< Receiver autonomous integrity monitoring in use
  bool DTE;                                  //!< 'true': data terminal not ready
  bool Assigned;                             //!< Assigned mode
} NMEA0183_AISextendedB;

//! Message 20: data link management (slots reserved by a base station)
typedef struct NMEA0183_AISdataLink
{
  uint8_t Count;         //!< Count of reservations (1 to 4)
  uint16_t Offset[4];    //!< Slot offsets
  uint8_t Slots[4];      //!< Count of consecutive slots
  uint8_t Timeout[4];    //!< Timeouts in minutes
  uint16_t Increment[4]; //!< Repeat increments
} NMEA0183_AISdataLink;

//! Message 21: aid to navigation report
typedef struct NMEA0183_AISaidToNavigation
{
  uint8_t AidType;                          //!< Type of aid to navigation
  char Name[NMEA0183_AIS_ATON_NAME_SIZE];   //!< Name, with the name extension after a name of 20 characters
  char Label[NMEA0183_AIS_ATON_LABEL_SIZE]; //!< Label (extension preceded by '@@@', M.1371-6) or designator (extension after a shorter name), empty if none
  bool PositionAccuracy;                    //!< 'true': accuracy better than 10 m
  int32_t Longitude;                        //!< 1/10000 minute, east positive
  int32_t Latitude;                         //!< 1/10000 minute, north positive
  uint16_t ToBow;                           //!< Meters
  uint16_t ToStern;                         //!< Meters
  uint8_t ToPort;                           //!< Meters
  uint8_t ToStarboard;                      //!< Meters
  uint8_t EPFD;                             //!< Type of position fix device
  uint8_t TimeStamp;                        //!< UTC second
  bool OffPosition;                         //!< The aid is not at its position
  uint8_t AtoNstatus;                       //!< Status bits of the aid to navigation (IALA R0126), 0 = default
  bool RAIM;                                //!< Receiver autonomous integrity monitoring in use
  bool Virtual;                             //!< Virtual aid to navigation
  bool Assigned;                            //!< Assigned mode
} NMEA0183_AISaidToNavigation;

//! Message 22: channel management
typedef struct NMEA0183_AISchannelManagement
{
  uint16_t ChannelA;   //!< Channel number
  uint16_t ChannelB;   //!< Channel number
  uint8_t TxRxMode;    //!< Transmit and receive mode
  bool HighPower;      //!< 'true': high power
  bool Addressed;      //!< 'true': addressed to 2 stations ; 'false': broadcast for an area
  uint32_t MMSI[2];    //!< Addressed: stations, else NMEA0183_NO_VALUE
  int32_t NElongitude; //!< Broadcast: north east corner of the area, 1/10 minute, else NMEA0183_NO_VALUE_S32
  int32_t NElatitude;  //!< North east latitude, 1/10 minute
  int32_t SWlongitude; //!< South west longitude, 1/10 minute
  int32_t SWlatitude;  //!< South west latitude, 1/10 minute
  bool NarrowBandA;    //!< Channel A with a 12.5 kHz bandwidth (always 25 kHz since M.1371-5 or earlier: 0)
  bool NarrowBandB;    //!< Channel B with a 12.5 kHz bandwidth
  uint8_t ZoneSize;    //!< Size of the transitional zone
} NMEA0183_AISchannelManagement;

//! Message 23: group assignment command
typedef struct NMEA0183_AISgroupAssignment
{
  int32_t NElongitude;    //!< North east corner of the area, 1/10 minute
  int32_t NElatitude;     //!< 1/10 minute
  int32_t SWlongitude;    //!< South west corner, 1/10 minute
  int32_t SWlatitude;     //!< 1/10 minute
  uint8_t StationType;    //!< Type of the stations addressed
  uint8_t ShipType;       //!< Type of ship and cargo addressed
  uint8_t TxRxMode;       //!< Transmit and receive mode
  uint8_t ReportInterval; //!< Reporting interval
  uint8_t QuietTime;      //!< Quiet time in minutes, 0 = none
} NMEA0183_AISgroupAssignment;

//! Message 24: static data report of a class B station (part A or part B)
typedef struct NMEA0183_AISstaticReport
{
  uint8_t PartNumber;                            //!< 0 = part A (name) ; 1 = part B (the other fields)
  char ShipName[NMEA0183_AIS_NAME_MAX_SIZE];     //!< Part A: name of the vessel
  uint8_t ShipType;                              //!< Part B: type of ship and cargo
  char VendorID[4];                              //!< Part B: manufacturer, 3 characters
  uint8_t UnitModel;                             //!< Part B: unit model code
  uint32_t SerialNumber;                         //!< Part B: serial number
  char CallSign[NMEA0183_AIS_CALLSIGN_MAX_SIZE]; //!< Part B: call sign
  uint16_t ToBow;                                //!< Part B: meters. Not significant for an auxiliary craft of a station before M.1371-5 (see MothershipMMSI)
  uint16_t ToStern;                              //!< Meters
  uint8_t ToPort;                                //!< Meters
  uint8_t ToStarboard;                           //!< Meters
  uint32_t MothershipMMSI;                       //!< Part B of an auxiliary craft (MMSI 98xxxxxxx), M.1371-4 and before: MMSI of the mother ship, sent in place of the dimensions. Else NMEA0183_NO_VALUE
  uint8_t EPFD;                                  //!< Part B: type of position fix device (see the base station)
  uint8_t VDEScapabilities;                      //!< Part B, M.1371-6: 0 = AIS only, 1 = VDES ASM, 2 = ASM and VDE-TER, 3 = ASM, VDE-TER and VDE-SAT
} NMEA0183_AISstaticReport;

//! Messages 25 (single slot binary) and 26 (multiple slots binary)
typedef struct NMEA0183_AISslotBinary
{
  bool Addressed;           //!< Has a destination
  bool Structured;          //!< Has an application identifier
  uint32_t DestinationMMSI; //!< Destination, NMEA0183_NO_VALUE if broadcast
  uint16_t AreaCode;        //!< Designated area code if structured, else NMEA0183_NO_VALUE
  uint8_t FunctionID;       //!< Function identifier if structured, else NMEA0183_NO_VALUE
  uint16_t DataBitOffset;   //!< Position of the binary data in the payload
  uint16_t DataBitCount;    //!< Count of bits of the binary data (message 26: without the 4 spare bits before the communication state)
  uint32_t RadioStatus;     //!< Message 26: communication state (20 bits), else NMEA0183_NO_VALUE
} NMEA0183_AISslotBinary;

//! Message 27: long range broadcast
typedef struct NMEA0183_AISlongRange
{
  bool PositionAccuracy;     //!< 'true': accuracy better than 10 m
  bool RAIM;                 //!< Receiver autonomous integrity monitoring in use
  uint8_t NavigationStatus;  //!< As in the position report
  int32_t Longitude;         //!< 1/10 minute, east positive (divide by 600 for degrees)
  int32_t Latitude;          //!< 1/10 minute, north positive
  uint8_t SpeedOverGround;   //!< Knots (0 to 62)
  uint16_t CourseOverGround; //!< Degrees True
  bool PositionLatency;      //!< 'true': the latency of the position is greater than 5 s (M.1371-4 and before: not a current GNSS position)
} NMEA0183_AISlongRange;

//! Message 28: aid to navigation report in a single slot (M.1371-6)
typedef struct NMEA0183_AISaidSingleSlot
{
  uint8_t TimeStamp;       //!< UTC second ; 60 = not available, 61 = manual, 62 = dead reckoning, 63 = inoperative
  int32_t Longitude;       //!< 1/10000 minute, east positive
  int32_t Latitude;        //!< 1/10000 minute, north positive
  uint8_t RestrictedUse;   //!< Where the aid may be operated: 0 = everywhere, 1 = territorial waters of the flag state, 2 = its exclusive economic zone, 3 = as defined by it
  uint8_t StationType;     //!< 0 = physical floating, 1 = physical fixed, 2 = synthetic predicted, 3 = synthetic monitored, 4 = virtual, 5 = mobile
  uint8_t AidType;         //!< Type of aid to navigation: 0 = not available, 1 to 31 as in the message 21, 32 and more = mobile aids (M.1371-6 table 85)
  uint32_t MRN;            //!< National identification number of the IALA Marine Resource Name (1 to 131071), NMEA0183_NO_VALUE if not assigned
  uint8_t DimensionType;   //!< Meaning of DimensionA and DimensionB: 0 = as the message 21, 1 = radius and height, 2 = swing circle, 3 = course and speed of a mobile aid, 4 to 13 = areas and lines
  uint16_t DimensionA;     //!< Raw value, its unit and meaning depend on DimensionType (M.1371-6 table 84), 0 = unknown except for the polygons
  uint16_t DimensionB;     //!< Raw value, its unit and meaning depend on DimensionType
  bool MultipleDimensions; //!< 'true': the aid sends several dimension types, in several messages
  bool Charted;            //!< 'true': the aid is charted
  uint8_t OnStationStatus; //!< 0 = on station, 1 = on station or on course, 2 = on station but damaged or hidden, 3 to 7 = off station, 8 = new or temporary, 9 = unmarked hazard, 10 = unmarked obstruction
  uint8_t AtoNstatus;      //!< Status bits of the aid to navigation (IALA R0126), 0 = default
  bool Authenticated;      //!< 'true': message authenticated (IALA G1192)
} NMEA0183_AISaidSingleSlot;

//-----------------------------------------------------------------------------

//! Decoded AIS message
typedef struct NMEA0183_AISmessage
{
  uint8_t Type;                                      //!< Message type (1 to 28)
  uint8_t Repeat;                                    //!< Repeat indicator (3 = do not repeat)
  uint32_t MMSI;                                     //!< MMSI of the source
  union
  {
    NMEA0183_AISpositionA PositionA;                 //!< Messages 1, 2 and 3
    NMEA0183_AISbaseStation BaseStation;             //!< Messages 4 and 11
    NMEA0183_AISstatic Static;                       //!< Message 5
    NMEA0183_AISbinary Binary;                       //!< Messages 6 and 8
    NMEA0183_AISacknowledge Acknowledge;             //!< Messages 7 and 13
    NMEA0183_AISaircraft Aircraft;                   //!< Message 9
    NMEA0183_AISinquiry Inquiry;                     //!< Message 10
    NMEA0183_AISsafety Safety;                       //!< Messages 12 and 14
    NMEA0183_AISinterrogation Interrogation;         //!< Message 15
    NMEA0183_AISassignment Assignment;               //!< Message 16
    NMEA0183_AISdgnss DGNSS;                         //!< Message 17
    NMEA0183_AISpositionB PositionB;                 //!< Message 18
    NMEA0183_AISextendedB ExtendedB;                 //!< Message 19
    NMEA0183_AISdataLink DataLink;                   //!< Message 20
    NMEA0183_AISaidToNavigation AidToNavigation;     //!< Message 21
    NMEA0183_AISchannelManagement ChannelManagement; //!< Message 22
    NMEA0183_AISgroupAssignment GroupAssignment;     //!< Message 23
    NMEA0183_AISstaticReport StaticReport;           //!< Message 24
    NMEA0183_AISslotBinary SlotBinary;               //!< Messages 25 and 26
    NMEA0183_AISlongRange LongRange;                 //!< Message 27
    NMEA0183_AISaidSingleSlot AidSingleSlot;         //!< Message 28
  };
} NMEA0183_AISmessage;

//-----------------------------------------------------------------------------





//********************************************************************************************************************
// AIS messages API
//********************************************************************************************************************
/*! @brief Initialize an assembler of AIS messages
 * @param[out] *pAssembler Is the assembler to initialize
 */
void NMEA0183_AISinit(NMEA0183_AISassembler* const pAssembler);

/*! @brief Add the sentence VDM or VDO decoded by the library to the message being received
 *
 * The sentences of a message are identified by their sequential message ID, their channel and their formatter (VDM or VDO)
 * @param[in,out] *pAssembler Is the assembler
 * @param[in] *pSentence Is the data of the sentence (NMEA0183_DecodedData.VDM or .VDO)
 * @param[in] ownVessel Set to 'true' for a VDO sentence
 * @param[out] *pPayload Receives the message when it is complete
 * @return Returns #ERR_OK when the message is complete, #ERR__NOT_READY when other sentences are waited, #ERR__BAD_DATA if the sentence is refused (its values
 *         are wrong or a previous sentence of the message is missing) and #ERR__BAD_DATA_SIZE if the message is too long
 */
eERRORRESULT NMEA0183_AISaddSentence(NMEA0183_AISassembler* const pAssembler, const NMEA0183_VDxdata* const pSentence, bool ownVessel, NMEA0183_AISpayload* const pPayload);

/*! @brief Get bits of a message as an unsigned value
 * @param[in] *pPayload Is the message
 * @param[in] bitOffset Is the position of the first bit
 * @param[in] bitCount Is the count of bits (1 to 32). The bits after the end of the message are 0
 * @return Returns the value
 */
uint32_t NMEA0183_AISgetBits(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount);

/*! @brief Get bits of a message as a signed value (two's complement)
 * @param[in] *pPayload Is the message
 * @param[in] bitOffset Is the position of the first bit
 * @param[in] bitCount Is the count of bits (2 to 32)
 * @return Returns the value
 */
int32_t NMEA0183_AISgetSigned(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount);

/*! @brief Get a text of a message (6-bit ASCII of M.1371), without the '@' and the spaces at its end
 * @param[in] *pPayload Is the message
 * @param[in] bitOffset Is the position of the first character
 * @param[in] charCount Is the count of characters of the field
 * @param[out] *pText Receives the text, 0 terminal
 * @param[in] size Is the size of pText
 */
void NMEA0183_AISgetText(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint16_t charCount, char* const pText, size_t size);

/*! @brief Decode an AIS message
 * @param[in] *pPayload Is the message
 * @param[out] *pMessage Receives the decoded message
 * @return Returns #ERR_OK, #ERR__BAD_DATA_SIZE if the message is shorter than its type needs, #ERR__UNKNOWN_ELEMENT for a type that is not 1 to 28
 */
eERRORRESULT NMEA0183_AISdecode(const NMEA0183_AISpayload* const pPayload, NMEA0183_AISmessage* const pMessage);

#ifdef NMEA0183_FLOAT_BASED_TOOLS
/*! @brief Convert a coordinate in 1/10000 minute (messages 1 to 4, 9, 11, 18, 19, 21, 28) in degrees
 * @param[in] coordinate Is the longitude or latitude
 * @return Returns the degrees, NAN if the coordinate is not available
 */
double NMEA0183_AISdegrees(int32_t coordinate);

/*! @brief Convert a coordinate in 1/10 minute (messages 17, 22, 23, 27) in degrees
 * @param[in] coordinate Is the longitude or latitude
 * @return Returns the degrees, NAN if the coordinate is not available
 */
double NMEA0183_AISdegreesFromTenthMinute(int32_t coordinate);

/*! @brief Convert the rate of turn of a position report in degrees per minute: (value / 4.733)^2 with the sign of the value, positive to the right
 * @param[in] rateOfTurn Is the raw value
 * @return Returns the rate of turn, NAN if not available. The values +-127 (turning more than 5 degrees in 30 s, no turn indicator) give +-10: the rate is more
 */
float NMEA0183_AISrateOfTurn(int8_t rateOfTurn);
#endif

#endif // NMEA0183_USE_AIS

//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif
//-----------------------------------------------------------------------------
#endif /* NMEA0183_LIB_H_ */