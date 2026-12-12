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
// Autopilot
//=============================================================================
#define NMEA0183_DECODE_APB
#define NMEA0183_DECODE_BEC


//=============================================================================
// Communications
//=============================================================================
#define NMEA0183_DECODE_FSI


//=============================================================================
// Compass
//=============================================================================
#define NMEA0183_DECODE_VTG


//=============================================================================
// Echo Sounder
//=============================================================================
#define NMEA0183_DECODE_DBK
#define NMEA0183_DECODE_DBS
#define NMEA0183_DECODE_DBT
#define NMEA0183_DECODE_DPT
#define NMEA0183_DECODE_MTW


//=============================================================================
// GPS sentences
//=============================================================================
#define NMEA0183_DECODE_AAM
#define NMEA0183_DECODE_ALM
#define NMEA0183_DECODE_BOD
#define NMEA0183_DECODE_BWW
#define NMEA0183_DECODE_GGA
#define NMEA0183_DECODE_GSA
#define NMEA0183_DECODE_GSV
#define NMEA0183_DECODE_GLL
#define NMEA0183_DECODE_RMC


//=============================================================================
// Heading
//=============================================================================
#define NMEA0183_DECODE_HDG
#define NMEA0183_DECODE_HDM
#define NMEA0183_DECODE_HDT


//=============================================================================
// Others sentences
//=============================================================================
#define NMEA0183_DECODE_TXT
#define NMEA0183_DECODE_VHW
#define NMEA0183_DECODE_ZDA


//=============================================================================
// Weather Instruments
//=============================================================================
#define NMEA0183_DECODE_MWV


//=============================================================================
// Sentences added in the version 1.2.0
//=============================================================================
#define NMEA0183_DECODE_ACK
#define NMEA0183_DECODE_ALR
#define NMEA0183_DECODE_BWC
#define NMEA0183_DECODE_BWR
#define NMEA0183_DECODE_DTM
#define NMEA0183_DECODE_GBS
#define NMEA0183_DECODE_GNS
#define NMEA0183_DECODE_GRS
#define NMEA0183_DECODE_GST
#define NMEA0183_DECODE_HSC
#define NMEA0183_DECODE_MDA
#define NMEA0183_DECODE_MWD
#define NMEA0183_DECODE_RMB
#define NMEA0183_DECODE_ROT
#define NMEA0183_DECODE_RPM
#define NMEA0183_DECODE_RSA
#define NMEA0183_DECODE_THS
#define NMEA0183_DECODE_VBW
#define NMEA0183_DECODE_VDM
#define NMEA0183_DECODE_VDO
#define NMEA0183_DECODE_VDR
#define NMEA0183_DECODE_VLW
#define NMEA0183_DECODE_VPW
#define NMEA0183_DECODE_VWR
#define NMEA0183_DECODE_WPL
#define NMEA0183_DECODE_XDR
#define NMEA0183_DECODE_XTE
#define NMEA0183_DECODE_XTR
#define NMEA0183_DECODE_ZFO
#define NMEA0183_DECODE_ZTG


//=============================================================================
// Standard sentences added in the version 1.3.0
//=============================================================================
#define NMEA0183_DECODE_ABK
#define NMEA0183_DECODE_ACA
#define NMEA0183_DECODE_ACS
#define NMEA0183_DECODE_AIR
#define NMEA0183_DECODE_CUR
#define NMEA0183_DECODE_HMR
#define NMEA0183_DECODE_HMS
#define NMEA0183_DECODE_HTC
#define NMEA0183_DECODE_HTD
#define NMEA0183_DECODE_LR1
#define NMEA0183_DECODE_LR2
#define NMEA0183_DECODE_LR3
#define NMEA0183_DECODE_LRF
#define NMEA0183_DECODE_LRI
#define NMEA0183_DECODE_MSK
#define NMEA0183_DECODE_MSS
#define NMEA0183_DECODE_OSD
#define NMEA0183_DECODE_RSD
#define NMEA0183_DECODE_RTE
#define NMEA0183_DECODE_SFI
#define NMEA0183_DECODE_SSD
#define NMEA0183_DECODE_STN
#define NMEA0183_DECODE_TLB
#define NMEA0183_DECODE_TLL
#define NMEA0183_DECODE_TTM
#define NMEA0183_DECODE_TUT
#define NMEA0183_DECODE_VSD
#define NMEA0183_DECODE_WCV
#define NMEA0183_DECODE_WNC
#define NMEA0183_DECODE_ZDL

//=============================================================================
// Other sentences not recommended for new designs
//=============================================================================
#define NMEA0183_DECODE_APA
#define NMEA0183_DECODE_BER
#define NMEA0183_DECODE_BPI
#define NMEA0183_DECODE_DRU
#define NMEA0183_DECODE_GDA
#define NMEA0183_DECODE_GDF
#define NMEA0183_DECODE_GDP
#define NMEA0183_DECODE_HCC
#define NMEA0183_DECODE_HCD
#define NMEA0183_DECODE_HVD
#define NMEA0183_DECODE_HVM
#define NMEA0183_DECODE_IMA
#define NMEA0183_DECODE_MHU
#define NMEA0183_DECODE_MMB
#define NMEA0183_DECODE_MTA
#define NMEA0183_DECODE_MWH
#define NMEA0183_DECODE_MWS
#define NMEA0183_DECODE_RNN
#define NMEA0183_DECODE_SGD
#define NMEA0183_DECODE_SNC
#define NMEA0183_DECODE_SPS
#define NMEA0183_DECODE_SSF
#define NMEA0183_DECODE_STC
#define NMEA0183_DECODE_STR
#define NMEA0183_DECODE_SYS
#define NMEA0183_DECODE_TEC
#define NMEA0183_DECODE_VCD
#define NMEA0183_DECODE_VPE
#define NMEA0183_DECODE_VTA
#define NMEA0183_DECODE_VTI
#define NMEA0183_DECODE_VWE
#define NMEA0183_DECODE_VWT
#define NMEA0183_DECODE_WDC
#define NMEA0183_DECODE_WDR
#define NMEA0183_DECODE_WFM
#define NMEA0183_DECODE_WNR
#define NMEA0183_DECODE_YWP
#define NMEA0183_DECODE_YWS
#define NMEA0183_DECODE_ZCD
#define NMEA0183_DECODE_ZEV
#define NMEA0183_DECODE_ZFI
#define NMEA0183_DECODE_ZLZ
#define NMEA0183_DECODE_ZPI
#define NMEA0183_DECODE_ZTA
#define NMEA0183_DECODE_ZTE
#define NMEA0183_DECODE_ZTI
#define NMEA0183_DECODE_ZWP
#define NMEA0183_DECODE_ZZU

//=============================================================================
// Sentences added from the manuals of the manufacturers
//=============================================================================
#define NMEA0183_DECODE_ACF
#define NMEA0183_DECODE_ACG
#define NMEA0183_DECODE_ACM
#define NMEA0183_DECODE_ACN
#define NMEA0183_DECODE_AID
#define NMEA0183_DECODE_ALA
#define NMEA0183_DECODE_ALC
#define NMEA0183_DECODE_ALF
#define NMEA0183_DECODE_ARC
#define NMEA0183_DECODE_ASN
#define NMEA0183_DECODE_CBR
#define NMEA0183_DECODE_DDC
#define NMEA0183_DECODE_DLM
#define NMEA0183_DECODE_DOR
#define NMEA0183_DECODE_EVE
#define NMEA0183_DECODE_FIR
#define NMEA0183_DECODE_GFA
#define NMEA0183_DECODE_HBT
#define NMEA0183_DECODE_MEB
#define NMEA0183_DECODE_NRM
#define NMEA0183_DECODE_NRX
#define NMEA0183_DECODE_POS
#define NMEA0183_DECODE_TTD

//=============================================================================
// DSC, obsolete navigation systems and other sentences added in the version 1.3.0
//=============================================================================
#define NMEA0183_DECODE_ABM
#define NMEA0183_DECODE_BBM
#define NMEA0183_DECODE_DCN
#define NMEA0183_DECODE_DSC
#define NMEA0183_DECODE_DSE
#define NMEA0183_DECODE_DSI
#define NMEA0183_DECODE_DSR
#define NMEA0183_DECODE_GLA
#define NMEA0183_DECODE_GLC
#define NMEA0183_DECODE_GLF
#define NMEA0183_DECODE_GLP
#define NMEA0183_DECODE_GMP
#define NMEA0183_DECODE_GOA
#define NMEA0183_DECODE_GOF
#define NMEA0183_DECODE_GOP
#define NMEA0183_DECODE_GTD
#define NMEA0183_DECODE_GXA
#define NMEA0183_DECODE_GXF
#define NMEA0183_DECODE_GXP
#define NMEA0183_DECODE_LCD
#define NMEA0183_DECODE_MLA
#define NMEA0183_DECODE_OLN
#define NMEA0183_DECODE_OLW
#define NMEA0183_DECODE_OMP
#define NMEA0183_DECODE_ONZ
#define NMEA0183_DECODE_RLM
#define NMEA0183_DECODE_RMA
#define NMEA0183_DECODE_SBK
#define NMEA0183_DECODE_SCD
#define NMEA0183_DECODE_SCY
#define NMEA0183_DECODE_SDB
#define NMEA0183_DECODE_SGR
#define NMEA0183_DECODE_SIU
#define NMEA0183_DECODE_SLC
#define NMEA0183_DECODE_SNU
#define NMEA0183_DECODE_TEP
#define NMEA0183_DECODE_TGA
#define NMEA0183_DECODE_TIF
#define NMEA0183_DECODE_TRF
#define NMEA0183_DECODE_TRP
#define NMEA0183_DECODE_TRS
//-----------------------------------------------------------------------------



//=============================================================================
// Checks
//=============================================================================
#if defined(NMEA0183_GPS_DECODER_CLASS) && !defined(NMEA0183_FLOAT_BASED_TOOLS)
# error NMEA0183_GPS_DECODER_CLASS needs NMEA0183_FLOAT_BASED_TOOLS to work
#endif
//-----------------------------------------------------------------------------
#endif /* CONF_NMEA0183_H */