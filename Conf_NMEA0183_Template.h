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
#ifndef CONF_NMEA0183_H
#define CONF_NMEA0183_H
//=============================================================================

// If in debug mode, check NULL parameters that are mandatory in each functions of the driver
#ifdef DEBUG
#  define CHECK_NULL_PARAM
#endif

//-----------------------------------------------------------------------------

//! Uncomment the following line to have the decoder with its input buffer (NMEA0183_AddReceivedCharacter...). It is always enabled in C++ (NMEA0183.hpp)
#define NMEA0183_USE_INPUT_BUFFER // This will add the functions Init_NMEA0183(), NMEA0183_AddReceivedCharacter(), NMEA0183_GetDecoderState(), NMEA0183_IsFrameReadyToProcess() and NMEA0183_ProcessFrame()

//-----------------------------------------------------------------------------

//! Uncomment the following line if you want the float based tools
#define NMEA0183_FLOAT_BASED_TOOLS // This will add float use of the library to support unit conversion and data conversions

//-----------------------------------------------------------------------------

//! Uncomment the following line if you want the GPS decoder class available (needs NMEA0183_FLOAT_BASED_TOOLS define)
#define NMEA0183_GPS_DECODER_CLASS // This will add the GPS decoder class in case you only want to decode GPS frames

//-----------------------------------------------------------------------------

//! Uncomment the following line if you want the AIS messages (assembly of the VDM and VDO sentences, decoding of the messages 1 to 28). Needs the VDM or the VDO sentence
#define NMEA0183_USE_AIS // This will add NMEA0183_AISinit(), NMEA0183_AISaddSentence(), NMEA0183_AISdecode(), NMEA0183_AISgetBits() and the NMEA0183_AIS... structures

//-----------------------------------------------------------------------------



/******************************************************************************
 * Uncomment each sentence you want to decode.
 * Each sentence commented will not be decoded but available in NMEA0183_DecodedData.SentenceID
 * as NMEA0183_UNKNOWN and the frame will be here: NMEA0183_DecodedData.Frame
 */

//=============================================================================
// AIS base stations and aids to navigation
//=============================================================================
#define NMEA0183_DECODE_ACF
#define NMEA0183_DECODE_ACG
#define NMEA0183_DECODE_ACM
#define NMEA0183_DECODE_AID
#define NMEA0183_DECODE_ASN
#define NMEA0183_DECODE_CBR
#define NMEA0183_DECODE_DLM
#define NMEA0183_DECODE_MEB


//=============================================================================
// Alerts
//=============================================================================
#define NMEA0183_DECODE_ACN
#define NMEA0183_DECODE_ALA
#define NMEA0183_DECODE_ALC
#define NMEA0183_DECODE_ALF
#define NMEA0183_DECODE_ARC


//=============================================================================
// Autopilot
//=============================================================================
#define NMEA0183_DECODE_APA //!< NOT RECOMMENDED for new designs: use APB
#define NMEA0183_DECODE_APB
#define NMEA0183_DECODE_BEC
#define NMEA0183_DECODE_BER //!< NOT RECOMMENDED for new designs: use BEC
#define NMEA0183_DECODE_BPI //!< NOT RECOMMENDED for new designs: use BWC
#define NMEA0183_DECODE_BWC
#define NMEA0183_DECODE_BWR
#define NMEA0183_DECODE_HSC
#define NMEA0183_DECODE_HTC
#define NMEA0183_DECODE_HTD
#define NMEA0183_DECODE_RMB
#define NMEA0183_DECODE_RNN //!< NOT RECOMMENDED for new designs: use RTE (sentences R00 to R99)
#define NMEA0183_DECODE_RTE
#define NMEA0183_DECODE_WCV
#define NMEA0183_DECODE_WDC //!< NOT RECOMMENDED for new designs: use BWC
#define NMEA0183_DECODE_WDR //!< NOT RECOMMENDED for new designs: use WDC
#define NMEA0183_DECODE_WFM //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_WNC
#define NMEA0183_DECODE_WNR //!< NOT RECOMMENDED for new designs: use WNC
#define NMEA0183_DECODE_WPL
#define NMEA0183_DECODE_XTE
#define NMEA0183_DECODE_XTR
#define NMEA0183_DECODE_ZDL
#define NMEA0183_DECODE_ZFI //!< NOT RECOMMENDED for new designs: use ZFO
#define NMEA0183_DECODE_ZFO
#define NMEA0183_DECODE_ZPI //!< NOT RECOMMENDED for new designs: use ZTG
#define NMEA0183_DECODE_ZTA //!< NOT RECOMMENDED for new designs: use ZTG
#define NMEA0183_DECODE_ZTE //!< NOT RECOMMENDED for new designs: use ZTG
#define NMEA0183_DECODE_ZTG
#define NMEA0183_DECODE_ZTI //!< NOT RECOMMENDED for new designs: use ZTG
#define NMEA0183_DECODE_ZWP //!< NOT RECOMMENDED for new designs: use ZTG


//=============================================================================
// Communications
//=============================================================================
#define NMEA0183_DECODE_ABK
#define NMEA0183_DECODE_ABM
#define NMEA0183_DECODE_ACA
#define NMEA0183_DECODE_ACS
#define NMEA0183_DECODE_AIR
#define NMEA0183_DECODE_BBM
#define NMEA0183_DECODE_FSI
#define NMEA0183_DECODE_LR1
#define NMEA0183_DECODE_LR2
#define NMEA0183_DECODE_LR3
#define NMEA0183_DECODE_LRF
#define NMEA0183_DECODE_LRI
#define NMEA0183_DECODE_MSK
#define NMEA0183_DECODE_MSS
#define NMEA0183_DECODE_SFI
#define NMEA0183_DECODE_SSD
#define NMEA0183_DECODE_VDM
#define NMEA0183_DECODE_VDO
#define NMEA0183_DECODE_VSD


//=============================================================================
// Compass
//=============================================================================
#define NMEA0183_DECODE_HMR
#define NMEA0183_DECODE_HMS
#define NMEA0183_DECODE_ROT
#define NMEA0183_DECODE_THS
#define NMEA0183_DECODE_VTG


//=============================================================================
// Digital selective calling
//=============================================================================
#define NMEA0183_DECODE_DSC
#define NMEA0183_DECODE_DSE
#define NMEA0183_DECODE_DSI
#define NMEA0183_DECODE_DSR


//=============================================================================
// Echo Sounder
//=============================================================================
#define NMEA0183_DECODE_DBK //!< NOT RECOMMENDED for new designs: use DPT
#define NMEA0183_DECODE_DBS //!< NOT RECOMMENDED for new designs: use DPT
#define NMEA0183_DECODE_DBT
#define NMEA0183_DECODE_DPT
#define NMEA0183_DECODE_DRU //!< NOT RECOMMENDED for new designs: use DPT, RPM and ROT
#define NMEA0183_DECODE_MTW
#define NMEA0183_DECODE_YWP //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_YWS //!< NOT RECOMMENDED for new designs


//=============================================================================
// GPS sentences
//=============================================================================
#define NMEA0183_DECODE_AAM
#define NMEA0183_DECODE_ALM
#define NMEA0183_DECODE_BOD
#define NMEA0183_DECODE_BWW
#define NMEA0183_DECODE_DTM
#define NMEA0183_DECODE_GBS
#define NMEA0183_DECODE_GDA //!< NOT RECOMMENDED for new designs: use WPL or GLL with ZDA
#define NMEA0183_DECODE_GDF //!< NOT RECOMMENDED for new designs: use WPL with ZTG
#define NMEA0183_DECODE_GDP //!< NOT RECOMMENDED for new designs: use WPL or GLL with ZDA
#define NMEA0183_DECODE_GFA
#define NMEA0183_DECODE_GGA
#define NMEA0183_DECODE_GLL
#define NMEA0183_DECODE_GMP
#define NMEA0183_DECODE_GNS
#define NMEA0183_DECODE_GRS
#define NMEA0183_DECODE_GSA
#define NMEA0183_DECODE_GST
#define NMEA0183_DECODE_GSV
#define NMEA0183_DECODE_MLA
#define NMEA0183_DECODE_RLM
#define NMEA0183_DECODE_RMC
#define NMEA0183_DECODE_SGD //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_SSF //!< NOT RECOMMENDED for new designs


//=============================================================================
// Heading
//=============================================================================
#define NMEA0183_DECODE_HCC //!< NOT RECOMMENDED for new designs: use HDG
#define NMEA0183_DECODE_HCD //!< NOT RECOMMENDED for new designs: use HDG
#define NMEA0183_DECODE_HDG
#define NMEA0183_DECODE_HDM //!< NOT RECOMMENDED for new designs: use HDG
#define NMEA0183_DECODE_HDT //!< NOT RECOMMENDED for new designs: THS gives the true heading with a status
#define NMEA0183_DECODE_HVD //!< NOT RECOMMENDED for new designs: use HDG
#define NMEA0183_DECODE_HVM //!< NOT RECOMMENDED for new designs: use HDG


//=============================================================================
// NAVTEX
//=============================================================================
#define NMEA0183_DECODE_NRM
#define NMEA0183_DECODE_NRX


//=============================================================================
// OBSOLETE sentences: obsolete navigation systems (Loran-C, Decca, Omega, Transit)
// Only needed to decode old equipments or records: they can be commented to reduce the size of the library
//=============================================================================
#define NMEA0183_DECODE_DCN //!< OBSOLETE (Decca): position
#define NMEA0183_DECODE_GLA //!< OBSOLETE (Loran-C): past position and time at a waypoint
#define NMEA0183_DECODE_GLC //!< OBSOLETE (Loran-C): geographic position
#define NMEA0183_DECODE_GLF //!< OBSOLETE (Loran-C): predicted position and time at a waypoint
#define NMEA0183_DECODE_GLP //!< OBSOLETE (Loran-C): present position and time at a waypoint
#define NMEA0183_DECODE_GOA //!< OBSOLETE (Omega): past position and time at a waypoint
#define NMEA0183_DECODE_GOF //!< OBSOLETE (Omega): predicted position and time at a waypoint
#define NMEA0183_DECODE_GOP //!< OBSOLETE (Omega): present position and time at a waypoint
#define NMEA0183_DECODE_GTD //!< OBSOLETE (Loran-C): time differences
#define NMEA0183_DECODE_GXA //!< OBSOLETE (Transit): past position and time at a waypoint
#define NMEA0183_DECODE_GXF //!< OBSOLETE (Transit): predicted position and time at a waypoint
#define NMEA0183_DECODE_GXP //!< OBSOLETE (Transit): present position and time at a waypoint
#define NMEA0183_DECODE_LCD //!< OBSOLETE (Loran-C): signal data
#define NMEA0183_DECODE_OLN //!< OBSOLETE (Omega): lane numbers
#define NMEA0183_DECODE_OLW //!< OBSOLETE (Omega): lane width
#define NMEA0183_DECODE_OMP //!< OBSOLETE (Omega): station pairs
#define NMEA0183_DECODE_ONZ //!< OBSOLETE (Omega): zone number
#define NMEA0183_DECODE_RMA //!< OBSOLETE (Loran-C): recommended minimum data
#define NMEA0183_DECODE_SBK //!< OBSOLETE (Loran-C): blink status
#define NMEA0183_DECODE_SCD //!< OBSOLETE (Loran-C): ECDs
#define NMEA0183_DECODE_SCY //!< OBSOLETE (Loran-C): cycle lock status
#define NMEA0183_DECODE_SDB //!< OBSOLETE (Loran-C): signal strength
#define NMEA0183_DECODE_SGR //!< OBSOLETE (Loran-C): chain identifier
#define NMEA0183_DECODE_SIU //!< OBSOLETE (Loran-C): stations in use
#define NMEA0183_DECODE_SLC //!< OBSOLETE (Loran-C): status
#define NMEA0183_DECODE_SNU //!< OBSOLETE (Loran-C): SNR status
#define NMEA0183_DECODE_SPS //!< OBSOLETE (Loran-C): predicted signal strength
#define NMEA0183_DECODE_TEC //!< OBSOLETE (Transit): error code and Doppler count
#define NMEA0183_DECODE_TEP //!< OBSOLETE (Transit): satellite predicted elevation
#define NMEA0183_DECODE_TGA //!< OBSOLETE (Transit): satellite antenna and geoidal heights
#define NMEA0183_DECODE_TIF //!< OBSOLETE (Transit): satellite initial flag
#define NMEA0183_DECODE_TRF //!< OBSOLETE (Transit): fix data
#define NMEA0183_DECODE_TRP //!< OBSOLETE (Transit): satellite predicted direction of rise
#define NMEA0183_DECODE_TRS //!< OBSOLETE (Transit): satellite operating status


//=============================================================================
// Others sentences
//=============================================================================
#define NMEA0183_DECODE_ACK
#define NMEA0183_DECODE_ALR
#define NMEA0183_DECODE_CUR
#define NMEA0183_DECODE_DDC
#define NMEA0183_DECODE_HBT
#define NMEA0183_DECODE_IMA //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_OSD
#define NMEA0183_DECODE_POS
#define NMEA0183_DECODE_RPM
#define NMEA0183_DECODE_RSA
#define NMEA0183_DECODE_RSD
#define NMEA0183_DECODE_SNC //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_STC //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_STN
#define NMEA0183_DECODE_STR //!< NOT RECOMMENDED for new designs: use VBW, VHW or VTG
#define NMEA0183_DECODE_SYS //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_TLB
#define NMEA0183_DECODE_TLL
#define NMEA0183_DECODE_TTD
#define NMEA0183_DECODE_TTM
#define NMEA0183_DECODE_TUT
#define NMEA0183_DECODE_TXT
#define NMEA0183_DECODE_VBW
#define NMEA0183_DECODE_VCD //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_VDR
#define NMEA0183_DECODE_VHW
#define NMEA0183_DECODE_VLW
#define NMEA0183_DECODE_VPE //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_VTA //!< NOT RECOMMENDED for new designs: see VTG
#define NMEA0183_DECODE_VTI //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_XDR
#define NMEA0183_DECODE_ZCD //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_ZDA
#define NMEA0183_DECODE_ZEV //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_ZLZ //!< NOT RECOMMENDED for new designs: use ZDA
#define NMEA0183_DECODE_ZZU //!< NOT RECOMMENDED for new designs: use ZDA



//=============================================================================
// Ship systems (doors, fire, events)
//=============================================================================
#define NMEA0183_DECODE_DOR
#define NMEA0183_DECODE_EVE
#define NMEA0183_DECODE_FIR


//=============================================================================
// Weather Instruments
//=============================================================================
#define NMEA0183_DECODE_MDA //!< NOT RECOMMENDED for new designs: use MTW, MWV and XDR
#define NMEA0183_DECODE_MHU //!< NOT RECOMMENDED for new designs: use XDR
#define NMEA0183_DECODE_MMB //!< NOT RECOMMENDED for new designs: use XDR
#define NMEA0183_DECODE_MTA //!< NOT RECOMMENDED for new designs: use XDR
#define NMEA0183_DECODE_MWD
#define NMEA0183_DECODE_MWH //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_MWS //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_MWV
#define NMEA0183_DECODE_VPW
#define NMEA0183_DECODE_VWE //!< NOT RECOMMENDED for new designs
#define NMEA0183_DECODE_VWR //!< NOT RECOMMENDED for new designs: use MWV
#define NMEA0183_DECODE_VWT //!< NOT RECOMMENDED for new designs: use MWV


//-----------------------------------------------------------------------------



//=============================================================================
// Checks
//=============================================================================
#if defined(NMEA0183_GPS_DECODER_CLASS) && !defined(NMEA0183_FLOAT_BASED_TOOLS)
# error NMEA0183_GPS_DECODER_CLASS needs NMEA0183_FLOAT_BASED_TOOLS to work
#endif
//-----------------------------------------------------------------------------
#endif /* CONF_NMEA0183_H */