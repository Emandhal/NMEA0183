/*!*****************************************************************************
 * @file    NMEA0183_AIS.h
 * @author  Fabien 'Emandhal' MAILLY
 * @version 1.3.0
 * @date    05/12/2026
 * @brief   AIS messages of the NMEA0183 library: assembly of the VDM and VDO sentences and decoding of the messages 1 to 27
 * @details The payload of the VDM and VDO sentences (NMEA0183.h) is the AIS message of ITU-R M.1371 in 6-bit ASCII armoring, sometimes cut in several sentences.
 *          NMEA0183_AISaddSentence() assembles the sentences of a message, NMEA0183_AISdecode() decodes it in a NMEA0183_AISmessage structure.
 *          The bit layouts follow the 'AIVDM/AIVDO protocol decoding' document of the gpsd project (https://gpsd.gitlab.io/gpsd/AIVDM.html), which follows
 *          ITU-R M.1371. The values are the integers of the message: the description of each field gives its scale. A value that the message gives as
 *          'not available' is NMEA0183_NO_VALUE (cast to the type of the field) or NMEA0183_NO_VALUE_S32 / _S8, except the time stamps (60 to 63 have a
 *          meaning) and the other enumerations, given as they are in the message.
 *          The data of the binary messages (6, 8, 17, 25, 26) are not interpreted (they depend on their application identifier): their position in the payload
 *          is given, NMEA0183_AISgetBits() reads them.
 *          Add NMEA0183_AIS.cpp to the project (rename it NMEA0183_AIS.c in a C project). The sentences VDM or VDO shall be decoded (Conf_NMEA0183.h)
 ******************************************************************************/
 /* @page License
 *
 * Copyright (c) 2020-2026 Fabien MAILLY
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
#ifndef NMEA0183_AIS_H_INC
#define NMEA0183_AIS_H_INC
//=============================================================================

//-----------------------------------------------------------------------------
#include "NMEA0183.h"
#if !defined(NMEA0183_DECODE_VDM) && !defined(NMEA0183_DECODE_VDO)
#  error The AIS messages need the VDM or the VDO sentence: define NMEA0183_DECODE_VDM or NMEA0183_DECODE_VDO in Conf_NMEA0183.h
#endif
//-----------------------------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif
//-----------------------------------------------------------------------------

#define NMEA0183_AIS_PAYLOAD_MAX_SIZE  ( 168 + 1 ) //!< Characters of the longest message (5 slots: 1008 bits) + 0 terminal
#if !defined(NMEA0183_AIS_ASSEMBLY_COUNT)
#  define NMEA0183_AIS_ASSEMBLY_COUNT  ( 3 )       //!< Messages of several sentences that can be received at the same time (channels A and B, own vessel)
#endif
#define NMEA0183_AIS_NAME_MAX_SIZE     ( 20 + 1 )  //!< Ship name and destination: 20 characters + 0 terminal
#define NMEA0183_AIS_CALLSIGN_MAX_SIZE (  7 + 1 )  //!< Call sign: 7 characters + 0 terminal
#define NMEA0183_AIS_ATON_NAME_SIZE    ( 34 + 1 )  //!< Name of an aid to navigation with its extension: 34 characters + 0 terminal
#define NMEA0183_AIS_TEXT_MAX_SIZE     ( 161 + 1 ) //!< Safety related text: 161 characters + 0 terminal

//-----------------------------------------------------------------------------

//! Payload of a complete AIS message
typedef struct NMEA0183_AISpayload
{
  uint16_t BitCount;                       //!< Count of bits of the message
  char Channel;                            //!< Channel of the last sentence: 'A', 'B', '1', '2' or ' '
  bool OwnVessel;                          //!< 'true' for a message of the own vessel (VDO)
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
  uint8_t NavigationStatus;   //!< 0 = under way using engine, 1 = at anchor, 2 = not under command, 3 = restricted, 4 = draught constrained, 5 = moored, 6 = aground, 7 = fishing, 8 = sailing, 14 = AIS-SART, 15 = not defined
  int8_t RateOfTurn;          //!< Raw value of M.1371 (see NMEA0183_AISrateOfTurn()), NMEA0183_NO_VALUE_S8 if not available
  uint16_t SpeedOverGround;   //!< Knots (divide by 10), 1022 = 102.2 knots or more
  bool PositionAccuracy;      //!< 'true': accuracy better than 10 m
  int32_t Longitude;          //!< 1/10000 minute, east positive (divide by 600000 for degrees)
  int32_t Latitude;           //!< 1/10000 minute, north positive
  uint16_t CourseOverGround;  //!< Degrees True (divide by 10)
  uint16_t TrueHeading;       //!< Degrees
  uint8_t TimeStamp;          //!< UTC second ; 60 = not available, 61 = manual, 62 = dead reckoning, 63 = inoperative
  uint8_t Maneuver;           //!< 0 = not available, 1 = no special maneuver, 2 = special maneuver
  bool RAIM;                  //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;       //!< Communication state (19 bits)
} NMEA0183_AISpositionA;

//! Messages 4 (base station report) and 11 (UTC and date response)
typedef struct NMEA0183_AISbaseStation
{
  uint16_t Year;              //!< UTC year
  uint8_t Month;              //!< 1 to 12
  uint8_t Day;                //!< 1 to 31
  uint8_t Hour;               //!< 0 to 23
  uint8_t Minute;             //!< 0 to 59
  uint8_t Second;             //!< 0 to 59
  bool PositionAccuracy;      //!< 'true': accuracy better than 10 m
  int32_t Longitude;          //!< 1/10000 minute, east positive
  int32_t Latitude;           //!< 1/10000 minute, north positive
  uint8_t EPFD;               //!< Type of position fix device (1 = GPS, 2 = GLONASS, 4 = Loran-C, 7 = surveyed, 8 = Galileo...)
  bool RAIM;                  //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;       //!< Communication state (19 bits)
} NMEA0183_AISbaseStation;

//! Message 5: static and voyage related data
typedef struct NMEA0183_AISstatic
{
  uint8_t AISversion;                                //!< 0 = ITU-R M.1371
  uint32_t IMOnumber;                                //!< IMO ship identification number
  char CallSign[NMEA0183_AIS_CALLSIGN_MAX_SIZE];     //!< Call sign
  char ShipName[NMEA0183_AIS_NAME_MAX_SIZE];         //!< Name of the vessel
  uint8_t ShipType;                                  //!< Type of ship and cargo
  uint16_t ToBow;                                    //!< Distance from the position reference to the bow, meters
  uint16_t ToStern;                                  //!< To the stern, meters
  uint8_t ToPort;                                    //!< To port, meters
  uint8_t ToStarboard;                               //!< To starboard, meters
  uint8_t EPFD;                                      //!< Type of position fix device
  uint8_t ETAmonth;                                  //!< Estimated time of arrival, month (1 to 12)
  uint8_t ETAday;                                    //!< Day (1 to 31)
  uint8_t ETAhour;                                   //!< Hour (0 to 23)
  uint8_t ETAminute;                                 //!< Minute (0 to 59)
  uint8_t Draught;                                   //!< Meters (divide by 10)
  char Destination[NMEA0183_AIS_NAME_MAX_SIZE];      //!< Destination
  bool DTE;                                          //!< 'true': data terminal not ready
} NMEA0183_AISstatic;

//! Messages 6 (addressed) and 8 (broadcast): binary messages
typedef struct NMEA0183_AISbinary
{
  uint32_t DestinationMMSI;   //!< Message 6: destination, NMEA0183_NO_VALUE for the message 8
  uint8_t SequenceNumber;     //!< Message 6 (0 to 3)
  bool Retransmit;            //!< Message 6
  uint16_t AreaCode;          //!< Designated area code of the application
  uint8_t FunctionID;         //!< Function identifier of the application
  uint16_t DataBitOffset;     //!< Position of the binary data in the payload
  uint16_t DataBitCount;      //!< Count of bits of the binary data
} NMEA0183_AISbinary;

//! Messages 7 (acknowledge of binary messages) and 13 (acknowledge of safety messages)
typedef struct NMEA0183_AISacknowledge
{
  uint8_t Count;              //!< Count of stations acknowledged (1 to 4)
  uint32_t MMSI[4];           //!< MMSI of the stations
  uint8_t Sequence[4];        //!< Sequence numbers of the messages acknowledged
} NMEA0183_AISacknowledge;

//! Message 9: position report of a search and rescue aircraft
typedef struct NMEA0183_AISaircraft
{
  uint16_t Altitude;          //!< Meters, 4094 = 4094 m or more
  uint16_t SpeedOverGround;   //!< Knots, 1022 = 1022 knots or more
  bool PositionAccuracy;      //!< 'true': accuracy better than 10 m
  int32_t Longitude;          //!< 1/10000 minute, east positive
  int32_t Latitude;           //!< 1/10000 minute, north positive
  uint16_t CourseOverGround;  //!< Degrees True (divide by 10)
  uint8_t TimeStamp;          //!< UTC second (60 to 63: see the position report)
  bool DTE;                   //!< 'true': data terminal not ready
  bool Assigned;              //!< Assigned mode
  bool RAIM;                  //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;       //!< Communication state (20 bits)
} NMEA0183_AISaircraft;

//! Message 10: UTC and date inquiry
typedef struct NMEA0183_AISinquiry
{
  uint32_t DestinationMMSI;   //!< Station interrogated
} NMEA0183_AISinquiry;

//! Messages 12 (addressed) and 14 (broadcast): safety related text
typedef struct NMEA0183_AISsafety
{
  uint32_t DestinationMMSI;                 //!< Message 12: destination, NMEA0183_NO_VALUE for the message 14
  uint8_t SequenceNumber;                   //!< Message 12 (0 to 3)
  bool Retransmit;                          //!< Message 12
  char Text[NMEA0183_AIS_TEXT_MAX_SIZE];    //!< Text
} NMEA0183_AISsafety;

//! Message 15: interrogation
typedef struct NMEA0183_AISinterrogation
{
  uint32_t MMSI1;             //!< First station interrogated
  uint8_t Type1_1;            //!< First message type asked to the first station
  uint16_t Offset1_1;         //!< Its slot offset
  uint8_t Type1_2;            //!< Second message type asked to the first station, 0 if none
  uint16_t Offset1_2;         //!< Its slot offset
  uint32_t MMSI2;             //!< Second station interrogated, NMEA0183_NO_VALUE if none
  uint8_t Type2_1;            //!< Message type asked to the second station, 0 if none
  uint16_t Offset2_1;         //!< Its slot offset
} NMEA0183_AISinterrogation;

//! Message 16: assignment mode command
typedef struct NMEA0183_AISassignment
{
  uint8_t Count;              //!< Count of stations (1 or 2)
  uint32_t MMSI[2];           //!< Stations
  uint16_t Offset[2];         //!< Slot offsets
  uint16_t Increment[2];      //!< Slot increments
} NMEA0183_AISassignment;

//! Message 17: DGNSS corrections
typedef struct NMEA0183_AISdgnss
{
  int32_t Longitude;          //!< 1/10 minute, east positive (divide by 600 for degrees)
  int32_t Latitude;           //!< 1/10 minute, north positive
  uint16_t DataBitOffset;     //!< Position of the corrections (ITU-R M.823 format) in the payload
  uint16_t DataBitCount;      //!< Count of bits of the corrections
} NMEA0183_AISdgnss;

//! Message 18: position report of a class B station
typedef struct NMEA0183_AISpositionB
{
  uint16_t SpeedOverGround;   //!< Knots (divide by 10)
  bool PositionAccuracy;      //!< 'true': accuracy better than 10 m
  int32_t Longitude;          //!< 1/10000 minute, east positive
  int32_t Latitude;           //!< 1/10000 minute, north positive
  uint16_t CourseOverGround;  //!< Degrees True (divide by 10)
  uint16_t TrueHeading;       //!< Degrees
  uint8_t TimeStamp;          //!< UTC second (60 to 63: see the position report)
  bool CarrierSenseUnit;      //!< 'true': carrier sense unit ; 'false': SOTDMA unit
  bool Display;               //!< The station has a display
  bool DSC;                   //!< The station is linked to a VHF with DSC
  bool Band;                  //!< The station can use the whole marine band
  bool AcceptsMessage22;      //!< The station accepts a channel management by the message 22
  bool Assigned;              //!< Assigned mode
  bool RAIM;                  //!< Receiver autonomous integrity monitoring in use
  uint32_t RadioStatus;       //!< Communication state (20 bits)
} NMEA0183_AISpositionB;

//! Message 19: extended position report of a class B station
typedef struct NMEA0183_AISextendedB
{
  uint16_t SpeedOverGround;                   //!< Knots (divide by 10)
  bool PositionAccuracy;                      //!< 'true': accuracy better than 10 m
  int32_t Longitude;                          //!< 1/10000 minute, east positive
  int32_t Latitude;                           //!< 1/10000 minute, north positive
  uint16_t CourseOverGround;                  //!< Degrees True (divide by 10)
  uint16_t TrueHeading;                       //!< Degrees
  uint8_t TimeStamp;                          //!< UTC second
  char ShipName[NMEA0183_AIS_NAME_MAX_SIZE];  //!< Name of the vessel
  uint8_t ShipType;                           //!< Type of ship and cargo
  uint16_t ToBow;                             //!< Meters
  uint16_t ToStern;                           //!< Meters
  uint8_t ToPort;                             //!< Meters
  uint8_t ToStarboard;                        //!< Meters
  uint8_t EPFD;                               //!< Type of position fix device
  bool RAIM;                                  //!< Receiver autonomous integrity monitoring in use
  bool DTE;                                   //!< 'true': data terminal not ready
  bool Assigned;                              //!< Assigned mode
} NMEA0183_AISextendedB;

//! Message 20: data link management (slots reserved by a base station)
typedef struct NMEA0183_AISdataLink
{
  uint8_t Count;              //!< Count of reservations (1 to 4)
  uint16_t Offset[4];         //!< Slot offsets
  uint8_t Slots[4];           //!< Count of consecutive slots
  uint8_t Timeout[4];         //!< Timeouts in minutes
  uint16_t Increment[4];      //!< Repeat increments
} NMEA0183_AISdataLink;

//! Message 21: aid to navigation report
typedef struct NMEA0183_AISaidToNavigation
{
  uint8_t AidType;                            //!< Type of aid to navigation
  char Name[NMEA0183_AIS_ATON_NAME_SIZE];     //!< Name, with the name extension
  bool PositionAccuracy;                      //!< 'true': accuracy better than 10 m
  int32_t Longitude;                          //!< 1/10000 minute, east positive
  int32_t Latitude;                           //!< 1/10000 minute, north positive
  uint16_t ToBow;                             //!< Meters
  uint16_t ToStern;                           //!< Meters
  uint8_t ToPort;                             //!< Meters
  uint8_t ToStarboard;                        //!< Meters
  uint8_t EPFD;                               //!< Type of position fix device
  uint8_t TimeStamp;                          //!< UTC second
  bool OffPosition;                           //!< The aid is not at its position
  bool RAIM;                                  //!< Receiver autonomous integrity monitoring in use
  bool Virtual;                               //!< Virtual aid to navigation
  bool Assigned;                              //!< Assigned mode
} NMEA0183_AISaidToNavigation;

//! Message 22: channel management
typedef struct NMEA0183_AISchannelManagement
{
  uint16_t ChannelA;          //!< Channel number
  uint16_t ChannelB;          //!< Channel number
  uint8_t TxRxMode;           //!< Transmit and receive mode
  bool HighPower;             //!< 'true': high power
  bool Addressed;             //!< 'true': addressed to 2 stations ; 'false': broadcast for an area
  uint32_t MMSI[2];           //!< Addressed: stations, else NMEA0183_NO_VALUE
  int32_t NElongitude;        //!< Broadcast: north east corner of the area, 1/10 minute, else NMEA0183_NO_VALUE_S32
  int32_t NElatitude;         //!< North east latitude, 1/10 minute
  int32_t SWlongitude;        //!< South west longitude, 1/10 minute
  int32_t SWlatitude;         //!< South west latitude, 1/10 minute
  bool NarrowBandA;           //!< Channel A with a 12.5 kHz bandwidth
  bool NarrowBandB;           //!< Channel B with a 12.5 kHz bandwidth
  uint8_t ZoneSize;           //!< Size of the transitional zone
} NMEA0183_AISchannelManagement;

//! Message 23: group assignment command
typedef struct NMEA0183_AISgroupAssignment
{
  int32_t NElongitude;        //!< North east corner of the area, 1/10 minute
  int32_t NElatitude;         //!< 1/10 minute
  int32_t SWlongitude;        //!< South west corner, 1/10 minute
  int32_t SWlatitude;         //!< 1/10 minute
  uint8_t StationType;        //!< Type of the stations addressed
  uint8_t ShipType;           //!< Type of ship and cargo addressed
  uint8_t TxRxMode;           //!< Transmit and receive mode
  uint8_t ReportInterval;     //!< Reporting interval
  uint8_t QuietTime;          //!< Quiet time in minutes, 0 = none
} NMEA0183_AISgroupAssignment;

//! Message 24: static data report of a class B station (part A or part B)
typedef struct NMEA0183_AISstaticReport
{
  uint8_t PartNumber;                             //!< 0 = part A (name) ; 1 = part B (the other fields)
  char ShipName[NMEA0183_AIS_NAME_MAX_SIZE];      //!< Part A: name of the vessel
  uint8_t ShipType;                               //!< Part B: type of ship and cargo
  char VendorID[4];                               //!< Part B: manufacturer, 3 characters
  uint8_t UnitModel;                              //!< Part B: unit model code
  uint32_t SerialNumber;                          //!< Part B: serial number
  char CallSign[NMEA0183_AIS_CALLSIGN_MAX_SIZE];  //!< Part B: call sign
  uint16_t ToBow;                                 //!< Part B: meters, not for an auxiliary craft
  uint16_t ToStern;                               //!< Meters
  uint8_t ToPort;                                 //!< Meters
  uint8_t ToStarboard;                            //!< Meters
  uint32_t MothershipMMSI;                        //!< Part B of an auxiliary craft (MMSI 98xxxxxxx): MMSI of the mother ship, else NMEA0183_NO_VALUE
} NMEA0183_AISstaticReport;

//! Messages 25 (single slot binary) and 26 (multiple slots binary)
typedef struct NMEA0183_AISslotBinary
{
  bool Addressed;             //!< Has a destination
  bool Structured;            //!< Has an application identifier
  uint32_t DestinationMMSI;   //!< Destination, NMEA0183_NO_VALUE if broadcast
  uint16_t AreaCode;          //!< Designated area code if structured, else NMEA0183_NO_VALUE
  uint8_t FunctionID;         //!< Function identifier if structured, else NMEA0183_NO_VALUE
  uint16_t DataBitOffset;     //!< Position of the binary data in the payload
  uint16_t DataBitCount;      //!< Count of bits of the binary data
  uint32_t RadioStatus;       //!< Message 26: communication state (20 bits), else NMEA0183_NO_VALUE
} NMEA0183_AISslotBinary;

//! Message 27: long range broadcast
typedef struct NMEA0183_AISlongRange
{
  bool PositionAccuracy;      //!< 'true': accuracy better than 10 m
  bool RAIM;                  //!< Receiver autonomous integrity monitoring in use
  uint8_t NavigationStatus;   //!< As in the position report
  int32_t Longitude;          //!< 1/10 minute, east positive (divide by 600 for degrees)
  int32_t Latitude;           //!< 1/10 minute, north positive
  uint8_t SpeedOverGround;    //!< Knots (0 to 62)
  uint16_t CourseOverGround;  //!< Degrees True
  bool NotGNSSposition;       //!< 'true': the position is not a current GNSS position
} NMEA0183_AISlongRange;

//-----------------------------------------------------------------------------

//! Decoded AIS message
typedef struct NMEA0183_AISmessage
{
  uint8_t Type;               //!< Message type (1 to 27)
  uint8_t Repeat;             //!< Repeat indicator (3 = do not repeat)
  uint32_t MMSI;              //!< MMSI of the source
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
 * @return Returns #ERR_OK, #ERR__BAD_DATA_SIZE if the message is shorter than its type needs, #ERR__UNKNOWN_ELEMENT for a type that is not 1 to 27
 */
eERRORRESULT NMEA0183_AISdecode(const NMEA0183_AISpayload* const pPayload, NMEA0183_AISmessage* const pMessage);

#ifdef NMEA0183_FLOAT_BASED_TOOLS
/*! @brief Convert a coordinate in 1/10000 minute (messages 1 to 4, 9, 11, 18, 19, 21) in degrees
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

//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif
//-----------------------------------------------------------------------------
#endif /* NMEA0183_AIS_H_INC */
