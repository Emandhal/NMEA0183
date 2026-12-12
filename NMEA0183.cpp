/*!*****************************************************************************
 * @file    NMEA0183.cpp
 * @author  Fabien 'Emandhal' MAILLY
 * @version 1.4.0
 * @date    15/11/2026
 * @brief   NMEA decoder library
 * @details Supports common GPS frames
 ******************************************************************************/

//-----------------------------------------------------------------------------
#if !defined(__cplusplus)
#  include "NMEA0183.h"
#else
#  if !defined(ARDUINO)
#    include <cstdint>
#  endif
#  include "NMEA0183.hpp"
extern "C" {
#endif
//-----------------------------------------------------------------------------





//=============================================================================
// Private helpers needed by the sentences selected in the configuration
//=============================================================================
#if defined(NMEA0183_DECODE_AAM) || \
    defined(NMEA0183_DECODE_ABK) || \
    defined(NMEA0183_DECODE_ACA) || \
    defined(NMEA0183_DECODE_ACK) || \
    defined(NMEA0183_DECODE_ACS) || \
    defined(NMEA0183_DECODE_AIR) || \
    defined(NMEA0183_DECODE_ALR) || \
    defined(NMEA0183_DECODE_APB) || \
    defined(NMEA0183_DECODE_BEC) || \
    defined(NMEA0183_DECODE_BOD) || \
    defined(NMEA0183_DECODE_BWC) || \
    defined(NMEA0183_DECODE_BWR) || \
    defined(NMEA0183_DECODE_BWW) || \
    defined(NMEA0183_DECODE_CUR) || \
    defined(NMEA0183_DECODE_DTM) || \
    defined(NMEA0183_DECODE_FSI) || \
    defined(NMEA0183_DECODE_GBS) || \
    defined(NMEA0183_DECODE_GGA) || \
    defined(NMEA0183_DECODE_GLL) || \
    defined(NMEA0183_DECODE_GNS) || \
    defined(NMEA0183_DECODE_GRS) || \
    defined(NMEA0183_DECODE_GSA) || \
    defined(NMEA0183_DECODE_GST) || \
    defined(NMEA0183_DECODE_HDG) || \
    defined(NMEA0183_DECODE_HMR) || \
    defined(NMEA0183_DECODE_HMS) || \
    defined(NMEA0183_DECODE_HSC) || \
    defined(NMEA0183_DECODE_HTC) || \
    defined(NMEA0183_DECODE_HTD) || \
    defined(NMEA0183_DECODE_LR1) || \
    defined(NMEA0183_DECODE_LR2) || \
    defined(NMEA0183_DECODE_LR3) || \
    defined(NMEA0183_DECODE_LRF) || \
    defined(NMEA0183_DECODE_LRI) || \
    defined(NMEA0183_DECODE_MDA) || \
    defined(NMEA0183_DECODE_MSK) || \
    defined(NMEA0183_DECODE_MSS) || \
    defined(NMEA0183_DECODE_MWD) || \
    defined(NMEA0183_DECODE_MWV) || \
    defined(NMEA0183_DECODE_OSD) || \
    defined(NMEA0183_DECODE_RMB) || \
    defined(NMEA0183_DECODE_RMC) || \
    defined(NMEA0183_DECODE_ROT) || \
    defined(NMEA0183_DECODE_RPM) || \
    defined(NMEA0183_DECODE_RSA) || \
    defined(NMEA0183_DECODE_RSD) || \
    defined(NMEA0183_DECODE_RTE) || \
    defined(NMEA0183_DECODE_SFI) || \
    defined(NMEA0183_DECODE_SSD) || \
    defined(NMEA0183_DECODE_STN) || \
    defined(NMEA0183_DECODE_THS) || \
    defined(NMEA0183_DECODE_TLB) || \
    defined(NMEA0183_DECODE_TLL) || \
    defined(NMEA0183_DECODE_TTM) || \
    defined(NMEA0183_DECODE_TUT) || \
    defined(NMEA0183_DECODE_VBW) || \
    defined(NMEA0183_DECODE_VDM) || \
    defined(NMEA0183_DECODE_VDO) || \
    defined(NMEA0183_DECODE_VDR) || \
    defined(NMEA0183_DECODE_VLW) || \
    defined(NMEA0183_DECODE_VPW) || \
    defined(NMEA0183_DECODE_VSD) || \
    defined(NMEA0183_DECODE_VTG) || \
    defined(NMEA0183_DECODE_VWR) || \
    defined(NMEA0183_DECODE_WCV) || \
    defined(NMEA0183_DECODE_WNC) || \
    defined(NMEA0183_DECODE_WPL) || \
    defined(NMEA0183_DECODE_XDR) || \
    defined(NMEA0183_DECODE_XTE) || \
    defined(NMEA0183_DECODE_XTR) || \
    defined(NMEA0183_DECODE_ZDL) || \
    defined(NMEA0183_DECODE_ZFO) || \
    defined(NMEA0183_DECODE_ABM) || \
    defined(NMEA0183_DECODE_BBM) || \
    defined(NMEA0183_DECODE_DCN) || \
    defined(NMEA0183_DECODE_DSC) || \
    defined(NMEA0183_DECODE_DSE) || \
    defined(NMEA0183_DECODE_DSI) || \
    defined(NMEA0183_DECODE_DSR) || \
    defined(NMEA0183_DECODE_GLA) || \
    defined(NMEA0183_DECODE_GLC) || \
    defined(NMEA0183_DECODE_GLF) || \
    defined(NMEA0183_DECODE_GLP) || \
    defined(NMEA0183_DECODE_GMP) || \
    defined(NMEA0183_DECODE_GOA) || \
    defined(NMEA0183_DECODE_GOF) || \
    defined(NMEA0183_DECODE_GOP) || \
    defined(NMEA0183_DECODE_GTD) || \
    defined(NMEA0183_DECODE_GXA) || \
    defined(NMEA0183_DECODE_GXF) || \
    defined(NMEA0183_DECODE_GXP) || \
    defined(NMEA0183_DECODE_LCD) || \
    defined(NMEA0183_DECODE_MLA) || \
    defined(NMEA0183_DECODE_OLN) || \
    defined(NMEA0183_DECODE_OLW) || \
    defined(NMEA0183_DECODE_OMP) || \
    defined(NMEA0183_DECODE_ONZ) || \
    defined(NMEA0183_DECODE_RLM) || \
    defined(NMEA0183_DECODE_RMA) || \
    defined(NMEA0183_DECODE_SBK) || \
    defined(NMEA0183_DECODE_SCD) || \
    defined(NMEA0183_DECODE_SCY) || \
    defined(NMEA0183_DECODE_SDB) || \
    defined(NMEA0183_DECODE_SGR) || \
    defined(NMEA0183_DECODE_SIU) || \
    defined(NMEA0183_DECODE_SLC) || \
    defined(NMEA0183_DECODE_SNU) || \
    defined(NMEA0183_DECODE_TEP) || \
    defined(NMEA0183_DECODE_TGA) || \
    defined(NMEA0183_DECODE_TIF) || \
    defined(NMEA0183_DECODE_TRF) || \
    defined(NMEA0183_DECODE_TRP) || \
    defined(NMEA0183_DECODE_TRS) || \
    defined(NMEA0183_DECODE_ACF) || \
    defined(NMEA0183_DECODE_ACG) || \
    defined(NMEA0183_DECODE_ACM) || \
    defined(NMEA0183_DECODE_ACN) || \
    defined(NMEA0183_DECODE_AID) || \
    defined(NMEA0183_DECODE_ALA) || \
    defined(NMEA0183_DECODE_ALC) || \
    defined(NMEA0183_DECODE_ALF) || \
    defined(NMEA0183_DECODE_ARC) || \
    defined(NMEA0183_DECODE_ASN) || \
    defined(NMEA0183_DECODE_CBR) || \
    defined(NMEA0183_DECODE_DDC) || \
    defined(NMEA0183_DECODE_DLM) || \
    defined(NMEA0183_DECODE_DOR) || \
    defined(NMEA0183_DECODE_EVE) || \
    defined(NMEA0183_DECODE_FIR) || \
    defined(NMEA0183_DECODE_GFA) || \
    defined(NMEA0183_DECODE_HBT) || \
    defined(NMEA0183_DECODE_MEB) || \
    defined(NMEA0183_DECODE_NRM) || \
    defined(NMEA0183_DECODE_NRX) || \
    defined(NMEA0183_DECODE_POS) || \
    defined(NMEA0183_DECODE_TTD) || \
    defined(NMEA0183_DECODE_APA) || \
    defined(NMEA0183_DECODE_BER) || \
    defined(NMEA0183_DECODE_BPI) || \
    defined(NMEA0183_DECODE_DRU) || \
    defined(NMEA0183_DECODE_GDA) || \
    defined(NMEA0183_DECODE_GDF) || \
    defined(NMEA0183_DECODE_GDP) || \
    defined(NMEA0183_DECODE_HCC) || \
    defined(NMEA0183_DECODE_HCD) || \
    defined(NMEA0183_DECODE_HVD) || \
    defined(NMEA0183_DECODE_HVM) || \
    defined(NMEA0183_DECODE_IMA) || \
    defined(NMEA0183_DECODE_MHU) || \
    defined(NMEA0183_DECODE_MMB) || \
    defined(NMEA0183_DECODE_MTA) || \
    defined(NMEA0183_DECODE_MWH) || \
    defined(NMEA0183_DECODE_MWS) || \
    defined(NMEA0183_DECODE_RNN) || \
    defined(NMEA0183_DECODE_SGD) || \
    defined(NMEA0183_DECODE_SNC) || \
    defined(NMEA0183_DECODE_SPS) || \
    defined(NMEA0183_DECODE_SSF) || \
    defined(NMEA0183_DECODE_STC) || \
    defined(NMEA0183_DECODE_STR) || \
    defined(NMEA0183_DECODE_SYS) || \
    defined(NMEA0183_DECODE_TEC) || \
    defined(NMEA0183_DECODE_VCD) || \
    defined(NMEA0183_DECODE_VPE) || \
    defined(NMEA0183_DECODE_VTA) || \
    defined(NMEA0183_DECODE_VTI) || \
    defined(NMEA0183_DECODE_VWE) || \
    defined(NMEA0183_DECODE_VWT) || \
    defined(NMEA0183_DECODE_WDC) || \
    defined(NMEA0183_DECODE_WDR) || \
    defined(NMEA0183_DECODE_WFM) || \
    defined(NMEA0183_DECODE_WNR) || \
    defined(NMEA0183_DECODE_YWP) || \
    defined(NMEA0183_DECODE_YWS) || \
    defined(NMEA0183_DECODE_ZCD) || \
    defined(NMEA0183_DECODE_ZEV) || \
    defined(NMEA0183_DECODE_ZFI) || \
    defined(NMEA0183_DECODE_ZLZ) || \
    defined(NMEA0183_DECODE_ZPI) || \
    defined(NMEA0183_DECODE_ZTA) || \
    defined(NMEA0183_DECODE_ZTE) || \
    defined(NMEA0183_DECODE_ZTI) || \
    defined(NMEA0183_DECODE_ZWP) || \
    defined(NMEA0183_DECODE_ZZU) || \
    defined(NMEA0183_DECODE_ZTG)
#  define NMEA0183_NEED_FIELD_TOOLS // At least one sentence that uses the field tools (__NMEA0183_GetChar, __NMEA0183_GetString, __NMEA0183_StringToSigned) is decoded
#endif
#if defined(NMEA0183_DECODE_BEC) || defined(NMEA0183_DECODE_GGA) || defined(NMEA0183_DECODE_GLL) || defined(NMEA0183_DECODE_RMC) || defined(NMEA0183_DECODE_BWC) || defined(NMEA0183_DECODE_BWR) || defined(NMEA0183_DECODE_GNS) || defined(NMEA0183_DECODE_RMB) || defined(NMEA0183_DECODE_WPL) || defined(NMEA0183_DECODE_ACA) || defined(NMEA0183_DECODE_LR2) || defined(NMEA0183_DECODE_LRI) || defined(NMEA0183_DECODE_TLL) || defined(NMEA0183_DECODE_GLA) || defined(NMEA0183_DECODE_GLF) || defined(NMEA0183_DECODE_GLP) || defined(NMEA0183_DECODE_GOA) || defined(NMEA0183_DECODE_GOF) || defined(NMEA0183_DECODE_GOP) || defined(NMEA0183_DECODE_GXA) || defined(NMEA0183_DECODE_GXF) || defined(NMEA0183_DECODE_GXP) || defined(NMEA0183_DECODE_RMA) || defined(NMEA0183_DECODE_TRF) || defined(NMEA0183_DECODE_ACF) || defined(NMEA0183_DECODE_BER) || defined(NMEA0183_DECODE_BPI) || defined(NMEA0183_DECODE_GDA) || defined(NMEA0183_DECODE_GDF) || defined(NMEA0183_DECODE_GDP) || defined(NMEA0183_DECODE_IMA)
#  define NMEA0183_NEED_COORDINATE
#endif
#if defined(NMEA0183_DECODE_BEC) || defined(NMEA0183_DECODE_GGA) || defined(NMEA0183_DECODE_GLL) || defined(NMEA0183_DECODE_RMC) || defined(NMEA0183_DECODE_BWC) || defined(NMEA0183_DECODE_BWR) || defined(NMEA0183_DECODE_GNS) || defined(NMEA0183_DECODE_ZDA) || defined(NMEA0183_DECODE_ALR) || defined(NMEA0183_DECODE_GBS) || defined(NMEA0183_DECODE_GRS) || defined(NMEA0183_DECODE_GST) || defined(NMEA0183_DECODE_ZFO) || defined(NMEA0183_DECODE_ZTG) || defined(NMEA0183_DECODE_ACA) || defined(NMEA0183_DECODE_ACS) || defined(NMEA0183_DECODE_LR2) || defined(NMEA0183_DECODE_LR3) || defined(NMEA0183_DECODE_TLL) || defined(NMEA0183_DECODE_TTM) || defined(NMEA0183_DECODE_VSD) || defined(NMEA0183_DECODE_ZDL) || defined(NMEA0183_DECODE_GLA) || defined(NMEA0183_DECODE_GLF) || defined(NMEA0183_DECODE_GLP) || defined(NMEA0183_DECODE_GMP) || defined(NMEA0183_DECODE_GOA) || defined(NMEA0183_DECODE_GOF) || defined(NMEA0183_DECODE_GOP) || defined(NMEA0183_DECODE_GXA) || defined(NMEA0183_DECODE_GXF) || defined(NMEA0183_DECODE_GXP) || defined(NMEA0183_DECODE_RLM) || defined(NMEA0183_DECODE_TRF) || defined(NMEA0183_DECODE_ACN) || defined(NMEA0183_DECODE_ALA) || defined(NMEA0183_DECODE_ALF) || defined(NMEA0183_DECODE_ARC) || defined(NMEA0183_DECODE_DOR) || defined(NMEA0183_DECODE_EVE) || defined(NMEA0183_DECODE_FIR) || defined(NMEA0183_DECODE_GFA) || defined(NMEA0183_DECODE_NRX) || defined(NMEA0183_DECODE_BER) || defined(NMEA0183_DECODE_BPI) || defined(NMEA0183_DECODE_GDA) || defined(NMEA0183_DECODE_GDF) || defined(NMEA0183_DECODE_GDP) || defined(NMEA0183_DECODE_ZEV) || defined(NMEA0183_DECODE_ZFI) || defined(NMEA0183_DECODE_ZLZ) || defined(NMEA0183_DECODE_ZPI) || defined(NMEA0183_DECODE_ZTA) || defined(NMEA0183_DECODE_ZTE) || defined(NMEA0183_DECODE_ZTI) || defined(NMEA0183_DECODE_ZWP) || defined(NMEA0183_DECODE_ZZU)
#  define NMEA0183_NEED_TIME
#endif
#if defined(NMEA0183_DECODE_ALM) || defined(NMEA0183_DECODE_GSA) || defined(NMEA0183_DECODE_GSV) || defined(NMEA0183_DECODE_TXT) || defined(NMEA0183_DECODE_GBS) || defined(NMEA0183_DECODE_GRS) || defined(NMEA0183_DECODE_TUT) || defined(NMEA0183_DECODE_MLA) || defined(NMEA0183_DECODE_ACG) || defined(NMEA0183_DECODE_NRM) || defined(NMEA0183_DECODE_TTD)
#  define NMEA0183_NEED_HEX
#endif
#if defined(NMEA0183_NEED_TIME)   || defined(NMEA0183_NEED_FIELD_TOOLS) || defined(NMEA0183_DECODE_AAM) || defined(NMEA0183_DECODE_ALM) || defined(NMEA0183_DECODE_APB) || defined(NMEA0183_DECODE_BOD) || defined(NMEA0183_DECODE_BWW) || \
    defined(NMEA0183_DECODE_DBK)  || defined(NMEA0183_DECODE_DBS) || defined(NMEA0183_DECODE_DBT) || defined(NMEA0183_DECODE_DPT) || defined(NMEA0183_DECODE_FSI) || defined(NMEA0183_DECODE_GSA) || \
    defined(NMEA0183_DECODE_GSV)  || defined(NMEA0183_DECODE_HDG) || defined(NMEA0183_DECODE_HDM) || defined(NMEA0183_DECODE_HDT) || defined(NMEA0183_DECODE_MTW) || defined(NMEA0183_DECODE_MWV) || \
    defined(NMEA0183_DECODE_TXT)  || defined(NMEA0183_DECODE_VHW) || defined(NMEA0183_DECODE_VTG)
#  define NMEA0183_NEED_INT
#endif
#if defined(__GNUC__) || defined(__clang__)
#  define NMEA0183_MAYBE_UNUSED __attribute__((unused)) // The tools of the sentences are not all used when only some sentences are decoded
#else
#  define NMEA0183_MAYBE_UNUSED
#endif
//-----------------------------------------------------------------------------





//=============================================================================
// Prototypes for private functions
//=============================================================================
#ifdef NMEA0183_NEED_INT
/*! @brief Parse a string as an int
 * This function will stop parsing at first char not in '0'..'9', '.'
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or the end of the string
 * @param[in] max Is the max count of digit to extract. Set to 0 if no limit wanted. If >20 then it is the stop character
 * @param[in] digits Is the digit count to extract from the string after the decimal separator '.'
 * @param[out] *pValue Is the value extracted
 * @return Returns 'true' if a value is extracted, 'false' if the field is empty
 */
static bool __NMEA0183_ParseInt(char** pStr, size_t max, size_t digits, int32_t* pValue);
/*! @brief Convert a string to int
 * This function will stop parsing at first char not in '0'..'9', '.'
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or the end of the string
 * @param[in] max Is the max count of digit to extract. Set to 0 if no limit wanted. If >20 then it is the stop character
 * @param[in] digits Is the digit count to extract from the string after the decimal separator '.'
 * @return Returns the value extracted from string, or NMEA0183_NO_VALUE if the field is empty
 */
static NMEA0183_MAYBE_UNUSED int32_t __NMEA0183_StringToInt(char** pStr, size_t max, size_t digits);
/*! @brief Convert a string to a signed int, with its own value for an empty field
 * The value of an empty field is 'noValue': a signed value of -1 is then different from an empty field
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or the end of the string
 * @param[in] digits Is the digit count to extract from the string after the decimal separator '.'
 * @param[in] noValue Is the value returned when the field is empty (NMEA0183_NO_VALUE_S32, NMEA0183_NO_VALUE_S16 or NMEA0183_NO_VALUE_S8)
 * @return Returns the value extracted from string
 */
static NMEA0183_MAYBE_UNUSED int32_t __NMEA0183_StringToSigned(char** pStr, size_t digits, int32_t noValue);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_NEED_FIELD_TOOLS
/*! @brief Get a field of one character
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced by one if the field is not empty)
 * @return Returns the character, or ' ' if the field is empty
 */
static NMEA0183_MAYBE_UNUSED char __NMEA0183_GetChar(char** pStr);
/*! @brief Get a field of text (until the next ',' or '*')
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or '*', or the end of the string
 * @param[out] *pBuffer Is the buffer where the text is copied, with a 0 terminal. A text longer than the buffer is truncated
 * @param[in] size Is the size of the buffer (at least 1)
 */
static NMEA0183_MAYBE_UNUSED void __NMEA0183_GetString(char** pStr, char* pBuffer, size_t size);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_NEED_HEX
/*! @brief Hex string to value
 * This function will stop parsing at first char not in '0'..'9', 'a'..'f', 'A'..'F'
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or the end of the string
 * @param[in] max Is the max count of digit to extract. Set to 0 if no limit wanted. If >20 then it is the stop character
 * @return Returns the value extracted
 */
static uint32_t __NMEA0183_HexStringToUint(char** pStr, size_t max);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_NEED_COORDINATE
/*! @brief Extract coordinate from string
 * This function will stop parsing at first parsing error
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced)
 * @param[out] *pData Is the coordinate extracted
 * @return Returns 'true' if the parse is successful else 'false'
 */
static NMEA0183_MAYBE_UNUSED bool __NMEA0183_ExtractCoordinate(char** pStr, NMEA0183_Coordinate* pData);
/*! @brief Extract a coordinate from string without the ',' after the direction (the value, ',' and the direction)
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced)
 * @param[out] *pData Is the coordinate extracted
 * @return Returns 'true' if the parse is successful else 'false'
 */
static NMEA0183_MAYBE_UNUSED bool __NMEA0183_ExtractCoordinateField(char** pStr, NMEA0183_Coordinate* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_NEED_TIME
/*! @brief Extract time from string
 * This function will stop parsing at first parsing error
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced)
 * @param[out] *pData Is the time extracted
 * @return Returns 'true' if the parse is successful else 'false'
 */
static NMEA0183_MAYBE_UNUSED bool __NMEA0183_ExtractTime(char** pStr, NMEA0183_Time* pData);
/*! @brief Extract a time from string without the ',' after it
 * @param[in,out] **pStr Is the string to parse (the original pointer will be advanced)
 * @param[out] *pData Is the time extracted
 */
static NMEA0183_MAYBE_UNUSED void __NMEA0183_ExtractTimeField(char** pStr, NMEA0183_Time* pData);
#endif
//-----------------------------------------------------------------------------
/*! @brief Convert the two hexadecimal characters of a checksum
 * @param[in] *chars Is the two characters of the checksum
 * @param[out] *pCRC Is the checksum extracted
 * @return Returns 'true' if the two characters are hexadecimal digits else 'false'
 */
static bool __NMEA0183_ChecksumToValue(const char* chars, uint8_t* pCRC);
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_AAM
/*! @brief Process the AAM (Waypoint Arrival Alarm) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessAAM(const char* pSentence, NMEA0183_AAMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ABK
/*! @brief Process the ABK (UAIS Addressed and Binary Broadcast Acknowledgement) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessABK(const char* pSentence, NMEA0183_ABKdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ABM
/*! @brief Process the ABM (UAIS Addressed Binary and Safety Related Message) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessABM(const char* pSentence, NMEA0183_ABMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ACA
/*! @brief Process the ACA (AIS Regional Channel Assignment Message) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessACA(const char* pSentence, NMEA0183_ACAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ACF
/*! @brief Process the ACF (General AtoN Station Configuration Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessACF(const char* pSentence, NMEA0183_ACFdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ACG
/*! @brief Process the ACG (Extended General AtoN Station Configuration Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessACG(const char* pSentence, NMEA0183_ACGdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ACK
/*! @brief Process the ACK (Alarm Acknowledgment) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessACK(const char* pSentence, NMEA0183_ACKdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ACM
/*! @brief Process the ACM (AIS Base Station Addressed Channel Management Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessACM(const char* pSentence, NMEA0183_ACMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ACN
/*! @brief Process the ACN (Alert Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessACN(const char* pSentence, NMEA0183_ACNdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ACS
/*! @brief Process the ACS (AIS Channel Management Information Source) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessACS(const char* pSentence, NMEA0183_ACSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_AID
/*! @brief Process the AID (AtoN Identification Configuration Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessAID(const char* pSentence, NMEA0183_AIDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_AIR
/*! @brief Process the AIR (AIS Interrogation Request) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessAIR(const char* pSentence, NMEA0183_AIRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ALA
/*! @brief Process the ALA (Set Detail Alarm Condition) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessALA(const char* pSentence, NMEA0183_ALAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ALC
/*! @brief Process the ALC (Cyclic Alert List) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessALC(const char* pSentence, NMEA0183_ALCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ALF
/*! @brief Process the ALF (Alert Sentence) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessALF(const char* pSentence, NMEA0183_ALFdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ALM
/*! @brief Process the ALM (GPS Almanac Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessALM(const char* pSentence, NMEA0183_ALMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ALR
/*! @brief Process the ALR (Set Alarm State) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessALR(const char* pSentence, NMEA0183_ALRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_APA
/*! @brief Process the APA (Autopilot Sentence "A") sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessAPA(const char* pSentence, NMEA0183_APAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_APB
/*! @brief Process the APB (Heading/Track Controller (Autopilot) Sentence "B") sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessAPB(const char* pSentence, NMEA0183_APBdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ARC
/*! @brief Process the ARC (Alert Command Refused) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessARC(const char* pSentence, NMEA0183_ARCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ASN
/*! @brief Process the ASN (AIS Base Station Broadcast of Assignment Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessASN(const char* pSentence, NMEA0183_ASNdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_BBM
/*! @brief Process the BBM (UAIS Broadcast Binary Message) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessBBM(const char* pSentence, NMEA0183_BBMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_BEC
/*! @brief Process the BEC (Bearing and distance to waypoint - dead reckoning) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessBEC(const char* pSentence, NMEA0183_BECdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_BOD
/*! @brief Process the BOD (Bearing - Origin to Destination) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessBOD(const char* pSentence, NMEA0183_BODdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_BWC) || defined(NMEA0183_DECODE_BWR) || defined(NMEA0183_DECODE_BER) || defined(NMEA0183_DECODE_BPI)
/*! @brief Process the BWC (Bearing and Distance to Waypoint - Great Circle) or BWR (Bearing and Distance to Waypoint - Rhumb Line) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessBWx(const char* pSentence, NMEA0183_BWxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_BWW
/*! @brief Process the BWW (Bearing - Waypoint to Waypoint) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessBWW(const char* pSentence, NMEA0183_BWWdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_CBR
/*! @brief Process the CBR (Configure Broadcast Rates for AIS AtoN Station Message Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessCBR(const char* pSentence, NMEA0183_CBRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_CUR
/*! @brief Process the CUR (Water Current Layer - Multi-layer Water Current Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessCUR(const char* pSentence, NMEA0183_CURdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_DBK) || defined(NMEA0183_DECODE_DBS) || defined(NMEA0183_DECODE_DBT)
/*! @brief Process the DBK (Depth Below Keel), DBS (Depth Below Surface), or DBT (Depth Below Tranducer) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDBx(const char* pSentence, NMEA0183_DBxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DCN
/*! @brief Process the DCN (Decca Position) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDCN(const char* pSentence, NMEA0183_DCNdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DDC
/*! @brief Process the DDC (Display Dimming Control) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDDC(const char* pSentence, NMEA0183_DDCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DLM
/*! @brief Process the DLM (Data Link Management Slot Allocations for Base Station Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDLM(const char* pSentence, NMEA0183_DLMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DOR
/*! @brief Process the DOR (Door Status Detection) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDOR(const char* pSentence, NMEA0183_DORdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DPT
/*! @brief Process the DPT (Depth) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDPT(const char* pSentence, NMEA0183_DPTdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DRU
/*! @brief Process the DRU (Dual Doppler Auxiliary Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDRU(const char* pSentence, NMEA0183_DRUdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DSC
/*! @brief Process the DSC (Digital Selective Calling Information) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDSC(const char* pSentence, NMEA0183_DSCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DSE
/*! @brief Process the DSE (Expanded Digital Selective Calling) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDSE(const char* pSentence, NMEA0183_DSEdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DSI
/*! @brief Process the DSI (DSC Transponder Initialize) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDSI(const char* pSentence, NMEA0183_DSIdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DSR
/*! @brief Process the DSR (DSC Transponder Response) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDSR(const char* pSentence, NMEA0183_DSRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_DTM
/*! @brief Process the DTM (Datum Reference) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessDTM(const char* pSentence, NMEA0183_DTMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_EVE
/*! @brief Process the EVE (General Event Message) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessEVE(const char* pSentence, NMEA0183_EVEdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_FIR
/*! @brief Process the FIR (Fire Detection) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessFIR(const char* pSentence, NMEA0183_FIRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_FSI
/*! @brief Process the FSI (Frequency Set Information) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessFSI(const char* pSentence, NMEA0183_FSIdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GBS
/*! @brief Process the GBS (GNSS Satellite Fault Detection) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGBS(const char* pSentence, NMEA0183_GBSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GFA
/*! @brief Process the GFA (GNSS Fix Accuracy and Integrity) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGFA(const char* pSentence, NMEA0183_GFAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GGA
/*! @brief Process the GGA (Global positioning system fixed data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGGA(const char* pSentence, NMEA0183_GGAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GLC
/*! @brief Process the GLC (Geographic Position, Loran-C) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGLC(const char* pSentence, NMEA0183_GLCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GLL
/*! @brief Process the GLL (Geographic Position - Latitude/Longitude) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGLL(const char* pSentence, NMEA0183_GLLdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GMP
/*! @brief Process the GMP (GNSS Map Projection Fix Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGMP(const char* pSentence, NMEA0183_GMPdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GNS
/*! @brief Process the GNS (GNSS Fix Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGNS(const char* pSentence, NMEA0183_GNSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GRS
/*! @brief Process the GRS (GNSS Range Residuals) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGRS(const char* pSentence, NMEA0183_GRSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GSA
/*! @brief Process the GSA (GNSS DOP and Active Satellites) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGSA(const char* pSentence, NMEA0183_GSAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GST
/*! @brief Process the GST (GNSS Pseudorange Error Statistics) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGST(const char* pSentence, NMEA0183_GSTdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GSV
/*! @brief Process the GSV (GNSS Satellites in View) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGSV(const char* pSentence, NMEA0183_GSVdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_GTD
/*! @brief Process the GTD (Geographic Position in Loran-C Time Differences) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGTD(const char* pSentence, NMEA0183_GTDdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_GXA) || defined(NMEA0183_DECODE_GXF) || defined(NMEA0183_DECODE_GXP)
/*! @brief Process the GXA or GXF or GXP (Position Fix of a Transit Receiver) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessGXx(const char* pSentence, NMEA0183_GXxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HBT
/*! @brief Process the HBT (Heartbeat Supervision) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHBT(const char* pSentence, NMEA0183_HBTdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HCC
/*! @brief Process the HCC (Compass Heading) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHCC(const char* pSentence, NMEA0183_HCCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HCD
/*! @brief Process the HCD (Heading and Deviation) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHCD(const char* pSentence, NMEA0183_HCDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HDG
/*! @brief Process the HDG (Heading - Deviation and Variation) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHDG(const char* pSentence, NMEA0183_HDGdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HDM
/*! @brief Process the HDM (Heading - Magnetic) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHDM(const char* pSentence, NMEA0183_HDMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HDT
/*! @brief Process the HDT (Heading - True) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHDT(const char* pSentence, NMEA0183_HDTdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HMR
/*! @brief Process the HMR (Heading - Monitor Receive) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHMR(const char* pSentence, NMEA0183_HMRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HMS
/*! @brief Process the HMS (Heading - Monitor Set) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHMS(const char* pSentence, NMEA0183_HMSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HSC
/*! @brief Process the HSC (Heading Steering Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHSC(const char* pSentence, NMEA0183_HSCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HTC
/*! @brief Process the HTC (Heading/Track Control Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHTC(const char* pSentence, NMEA0183_HTCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_HTD
/*! @brief Process the HTD (Heading/Track Control Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHTD(const char* pSentence, NMEA0183_HTDdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_HVD) || defined(NMEA0183_DECODE_HVM)
/*! @brief Process the HVD or HVM (Magnetic Variation) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessHVx(const char* pSentence, NMEA0183_HVxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_IMA
/*! @brief Process the IMA (Vessel Identification) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessIMA(const char* pSentence, NMEA0183_IMAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_LCD
/*! @brief Process the LCD (Loran-C Signal Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessLCD(const char* pSentence, NMEA0183_LCDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_LR1
/*! @brief Process the LR1 (Long-Range Reply with destination for function request "A") sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessLR1(const char* pSentence, NMEA0183_LR1data* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_LR2
/*! @brief Process the LR2 (Long-Range Reply for function requests "B", "C", "E" and "F") sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessLR2(const char* pSentence, NMEA0183_LR2data* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_LR3
/*! @brief Process the LR3 (Long-Range Reply for function request "I", "O", "P", "U" and "W") sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessLR3(const char* pSentence, NMEA0183_LR3data* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_LRF
/*! @brief Process the LRF (Long-Range Function) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessLRF(const char* pSentence, NMEA0183_LRFdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_LRI
/*! @brief Process the LRI (Long-Range Interrogation) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessLRI(const char* pSentence, NMEA0183_LRIdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MDA
/*! @brief Process the MDA (Meteorological Composite) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMDA(const char* pSentence, NMEA0183_MDAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MEB
/*! @brief Process the MEB (Message Input for Broadcast, Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMEB(const char* pSentence, NMEA0183_MEBdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MHU
/*! @brief Process the MHU (Humidity) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMHU(const char* pSentence, NMEA0183_MHUdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MLA
/*! @brief Process the MLA (GLONASS Almanac Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMLA(const char* pSentence, NMEA0183_MLAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MMB
/*! @brief Process the MMB (Barometer) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMMB(const char* pSentence, NMEA0183_MMBdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MSK
/*! @brief Process the MSK (Control for a Beacon Receiver) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMSK(const char* pSentence, NMEA0183_MSKdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MSS
/*! @brief Process the MSS (MSK Receiver Signal Status) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMSS(const char* pSentence, NMEA0183_MSSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MTA
/*! @brief Process the MTA (Air Temperature) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMTA(const char* pSentence, NMEA0183_MTAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MTW
/*! @brief Process the MTW (Water Temperature) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMTW(const char* pSentence, NMEA0183_MTWdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MWD
/*! @brief Process the MWD (Wind Direction & Speed) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMWD(const char* pSentence, NMEA0183_MWDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MWH
/*! @brief Process the MWH (Wave Height) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMWH(const char* pSentence, NMEA0183_MWHdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MWS
/*! @brief Process the MWS (Wind and Sea State) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMWS(const char* pSentence, NMEA0183_MWSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_MWV
/*! @brief Process the MWV (Wind Speed and Angle) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessMWV(const char* pSentence, NMEA0183_MWVdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_NRM
/*! @brief Process the NRM (NAVTEX Receiver Mask Command) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessNRM(const char* pSentence, NMEA0183_NRMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_NRX
/*! @brief Process the NRX (NAVTEX Received Message) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessNRX(const char* pSentence, NMEA0183_NRXdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_OLN
/*! @brief Process the OLN (Omega Lane Numbers) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessOLN(const char* pSentence, NMEA0183_OLNdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_OLW
/*! @brief Process the OLW (Omega Lane Width) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessOLW(const char* pSentence, NMEA0183_OLWdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_OMP
/*! @brief Process the OMP (Omega Station Pairs) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessOMP(const char* pSentence, NMEA0183_OMPdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ONZ
/*! @brief Process the ONZ (Omega Zone Number) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessONZ(const char* pSentence, NMEA0183_ONZdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_OSD
/*! @brief Process the OSD (Own Ship Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessOSD(const char* pSentence, NMEA0183_OSDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_POS
/*! @brief Process the POS (Device Position and Ship Dimensions) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessPOS(const char* pSentence, NMEA0183_POSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RLM
/*! @brief Process the RLM (Return Link Message) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRLM(const char* pSentence, NMEA0183_RLMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RMA
/*! @brief Process the RMA (Recommended Minimum Specific Loran-C Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRMA(const char* pSentence, NMEA0183_RMAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RMB
/*! @brief Process the RMB (Recommended Minimum Navigation Information) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRMB(const char* pSentence, NMEA0183_RMBdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RMC
/*! @brief Process the RMC (Recommended Minimum sentence C) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRMC(const char* pSentence, NMEA0183_RMCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RNN
/*! @brief Process the RNN (Routes) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRNN(const char* pSentence, NMEA0183_RNNdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ROT
/*! @brief Process the ROT (Rate Of Turn) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessROT(const char* pSentence, NMEA0183_ROTdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RPM
/*! @brief Process the RPM (Revolutions) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRPM(const char* pSentence, NMEA0183_RPMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RSA
/*! @brief Process the RSA (Rudder Sensor Angle) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRSA(const char* pSentence, NMEA0183_RSAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RSD
/*! @brief Process the RSD (RADAR System Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRSD(const char* pSentence, NMEA0183_RSDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_RTE
/*! @brief Process the RTE (Routes) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessRTE(const char* pSentence, NMEA0183_RTEdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_SBK) || defined(NMEA0183_DECODE_SCY) || defined(NMEA0183_DECODE_SNU)
/*! @brief Process the SBK or SCY or SNU (Loran-C Warning Status) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSBx(const char* pSentence, NMEA0183_SBxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SCD
/*! @brief Process the SCD (Loran-C ECDs) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSCD(const char* pSentence, NMEA0183_SCDdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_SDB) || defined(NMEA0183_DECODE_SPS)
/*! @brief Process the SDB (Loran-C Signal Strength) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSDB(const char* pSentence, NMEA0183_SDBdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SFI
/*! @brief Process the SFI (Scanning Frequency Information) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSFI(const char* pSentence, NMEA0183_SFIdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SGD
/*! @brief Process the SGD (Position Accuracy Estimate) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSGD(const char* pSentence, NMEA0183_SGDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SGR
/*! @brief Process the SGR (Loran-C Chain Identifier) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSGR(const char* pSentence, NMEA0183_SGRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SIU
/*! @brief Process the SIU (Loran-C Stations in Use) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSIU(const char* pSentence, NMEA0183_SIUdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SLC
/*! @brief Process the SLC (Loran-C Status) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSLC(const char* pSentence, NMEA0183_SLCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SNC
/*! @brief Process the SNC (Navigation Calculation Basis) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSNC(const char* pSentence, NMEA0183_SNCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SSD
/*! @brief Process the SSD (Ship Static Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSSD(const char* pSentence, NMEA0183_SSDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SSF
/*! @brief Process the SSF (Position Correction Offset) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSSF(const char* pSentence, NMEA0183_SSFdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_STC
/*! @brief Process the STC (Time Constant) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSTC(const char* pSentence, NMEA0183_STCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_STN
/*! @brief Process the STN (Multiple Data ID) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSTN(const char* pSentence, NMEA0183_STNdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_STR
/*! @brief Process the STR (Tracking Reference) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSTR(const char* pSentence, NMEA0183_STRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_SYS
/*! @brief Process the SYS (Hybrid System Configuration) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessSYS(const char* pSentence, NMEA0183_SYSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TEC
/*! @brief Process the TEC (TRANSIT Satellite Error Code and Doppler Count) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTEC(const char* pSentence, NMEA0183_TECdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TEP
/*! @brief Process the TEP (Transit Satellite Predicted Elevation) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTEP(const char* pSentence, NMEA0183_TEPdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TGA
/*! @brief Process the TGA (Transit Satellite Antenna and Geoidal Heights) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTGA(const char* pSentence, NMEA0183_TGAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_THS
/*! @brief Process the THS (True Heading and Status) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTHS(const char* pSentence, NMEA0183_THSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TIF
/*! @brief Process the TIF (Transit Satellite Initial Flag) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTIF(const char* pSentence, NMEA0183_TIFdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TLB
/*! @brief Process the TLB (Target Label) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTLB(const char* pSentence, NMEA0183_TLBdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TLL
/*! @brief Process the TLL (Target Latitude and Longitude) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTLL(const char* pSentence, NMEA0183_TLLdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TRF
/*! @brief Process the TRF (Transit Fix Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTRF(const char* pSentence, NMEA0183_TRFdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TRP
/*! @brief Process the TRP (Transit Satellite Predicted Direction of Rise) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTRP(const char* pSentence, NMEA0183_TRPdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TRS
/*! @brief Process the TRS (Transit Satellite Operating Status) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTRS(const char* pSentence, NMEA0183_TRSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TTD
/*! @brief Process the TTD (Tracked Target Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTTD(const char* pSentence, NMEA0183_TTDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TTM
/*! @brief Process the TTM (Tracked Target Message) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTTM(const char* pSentence, NMEA0183_TTMdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TUT
/*! @brief Process the TUT (Transmission of Multi-language Text) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTUT(const char* pSentence, NMEA0183_TUTdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_TXT
/*! @brief Process the TXT (Text Transmission) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessTXT(const char* pSentence, NMEA0183_TXTdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VBW
/*! @brief Process the VBW (Dual Ground/Water Speed) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVBW(const char* pSentence, NMEA0183_VBWdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VCD
/*! @brief Process the VCD (Current at Selected Depth) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVCD(const char* pSentence, NMEA0183_VCDdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_VDM) || defined(NMEA0183_DECODE_VDO)
/*! @brief Process the VDM (AIS VHF Data-Link Message) or VDO (AIS VHF Data-Link Own-Vessel Report) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVDx(const char* pSentence, NMEA0183_VDxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VDR
/*! @brief Process the VDR (Set and Drift) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVDR(const char* pSentence, NMEA0183_VDRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VHW
/*! @brief Process the VHW (Water Speed and Heading) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVHW(const char* pSentence, NMEA0183_VHWdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VLW
/*! @brief Process the VLW (Distance Traveled through Water) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVLW(const char* pSentence, NMEA0183_VLWdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VPE
/*! @brief Process the VPE (Speed, Dead Reckoned Parallel to True Wind) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVPE(const char* pSentence, NMEA0183_VPEdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VPW
/*! @brief Process the VPW (Speed - Measured Parallel to Wind) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVPW(const char* pSentence, NMEA0183_VPWdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VSD
/*! @brief Process the VSD (UAIS Voyage Static Data) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVSD(const char* pSentence, NMEA0183_VSDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VTG
/*! @brief Process the VTG (Course Over Ground and Ground Speed) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVTG(const char* pSentence, NMEA0183_VTGdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_VTA) || defined(NMEA0183_DECODE_VTI)
/*! @brief Process the VTA or VTI (Actual Track or Intended Track) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVTx(const char* pSentence, NMEA0183_VTxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_VWE
/*! @brief Process the VWE (Wind Track Efficiency) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVWE(const char* pSentence, NMEA0183_VWEdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_VWR) || defined(NMEA0183_DECODE_VWT)
/*! @brief Process the VWR (Relative Wind Speed and Angle) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessVWR(const char* pSentence, NMEA0183_VWRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_WCV
/*! @brief Process the WCV (Waypoint Closure Velocity) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessWCV(const char* pSentence, NMEA0183_WCVdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_WDC) || defined(NMEA0183_DECODE_WDR)
/*! @brief Process the WDC or WDR (Distance to Waypoint) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessWDx(const char* pSentence, NMEA0183_WDxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_WFM
/*! @brief Process the WFM (Route Following Mode) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessWFM(const char* pSentence, NMEA0183_WFMdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_WNC) || defined(NMEA0183_DECODE_WNR)
/*! @brief Process the WNC (Distance - Waypoint to Waypoint) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessWNC(const char* pSentence, NMEA0183_WNCdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_WPL
/*! @brief Process the WPL (Waypoint Location) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessWPL(const char* pSentence, NMEA0183_WPLdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_GLA) || defined(NMEA0183_DECODE_GLF) || defined(NMEA0183_DECODE_GLP) || defined(NMEA0183_DECODE_GOA) || defined(NMEA0183_DECODE_GOF) || defined(NMEA0183_DECODE_GOP) || defined(NMEA0183_DECODE_GDA) || defined(NMEA0183_DECODE_GDF) || defined(NMEA0183_DECODE_GDP)
/*! @brief Process the GLA, GLF, GLP, GOA, GOF, GOP (Position Fix of a Loran-C or Omega Receiver) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessWPP(const char* pSentence, NMEA0183_WPPdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_XDR
/*! @brief Process the XDR (Transducer Measurements) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessXDR(const char* pSentence, NMEA0183_XDRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_XTE
/*! @brief Process the XTE (Cross-Track Error, Measured) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessXTE(const char* pSentence, NMEA0183_XTEdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_XTR
/*! @brief Process the XTR (Cross-Track Error, Dead Reckoning) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessXTR(const char* pSentence, NMEA0183_XTRdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_YWP
/*! @brief Process the YWP (Water Propagation Speed) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessYWP(const char* pSentence, NMEA0183_YWPdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_YWS
/*! @brief Process the YWS (Water Profile) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessYWS(const char* pSentence, NMEA0183_YWSdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ZCD
/*! @brief Process the ZCD (Timer) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessZCD(const char* pSentence, NMEA0183_ZCDdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ZDA
/*! @brief Process the ZDA (Time & Date) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessZDA(const char* pSentence, NMEA0183_ZDAdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ZDL
/*! @brief Process the ZDL (Time and Distance to Variable Point) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessZDL(const char* pSentence, NMEA0183_ZDLdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ZEV
/*! @brief Process the ZEV (Event Timer) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessZEV(const char* pSentence, NMEA0183_ZEVdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ZLZ
/*! @brief Process the ZLZ (Time of Day) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessZLZ(const char* pSentence, NMEA0183_ZLZdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_ZFO) || defined(NMEA0183_DECODE_ZTG) || defined(NMEA0183_DECODE_ZFI) || defined(NMEA0183_DECODE_ZPI) || defined(NMEA0183_DECODE_ZTA) || defined(NMEA0183_DECODE_ZTE) || defined(NMEA0183_DECODE_ZTI) || defined(NMEA0183_DECODE_ZWP)
/*! @brief Process the ZFO (UTC & Time from Origin Waypoint) or ZTG (UTC & Time to Destination Waypoint) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessZTx(const char* pSentence, NMEA0183_ZTxdata* pData);
#endif
//-----------------------------------------------------------------------------
#ifdef NMEA0183_DECODE_ZZU
/*! @brief Process the ZZU (Time, UTC) sentence
 * @param[in] *pSentence Is the sentence to process, from the first field after the sentence ID
 * @param[out] *pData Is the data extracted
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT NMEA0183_ProcessZZU(const char* pSentence, NMEA0183_ZZUdata* pData);
#endif
//-----------------------------------------------------------------------------
#if defined(NMEA0183_DECODE_DSE) || defined(NMEA0183_DECODE_DSI) || defined(NMEA0183_DECODE_DSR)
/*! @brief Get the data sets of a DSE, DSI or DSR sentence, until its end
 * @param[in,out] **pStr Is the position in the sentence, on the delimiter before the first data set (or on the '*')
 * @param[out] *pSets Is the data sets, at most #NMEA0183_DSC_SET_MAX_COUNT are kept
 * @param[out] *pCount Is the count of data sets kept
 * @param[out] *pExpansion Is the expansion indicator after the data sets (DSI and DSR), NULL if there is none (DSE)
 * @return Returns #ERR__PARSE_ERROR if the data sets are not pairs of fields, else #ERR_OK
 */
static NMEA0183_MAYBE_UNUSED eERRORRESULT __NMEA0183_GetDSCdataSets(char** pStr, NMEA0183_DSCdataSet* pSets, uint8_t* pCount, char* pExpansion);
#endif
//-----------------------------------------------------------------------------
/*! @brief Decode the NMEA0183 sentence (the frame is already checked)
 * @param[in] *pRaw Is the frame string, starting with the '$' or '!' delimiter
 * @param[out] *pData Is the decoded data (talker ID, sentence ID and the data of the sentence)
 * @return Returns #ERR__PARSE_ERROR if the sentence has not the expected format, else #ERR_OK
 */
static eERRORRESULT __NMEA0183_DecodeSentence(const char* pRaw, NMEA0183_DecodedData* pData);
//-----------------------------------------------------------------------------
#define NMEA0183_CHECK_FIELD_DELIMITER  do{ if (*pStr != NMEA0183_FIELD_DELIMITER) return ERR__PARSE_ERROR; ++pStr; } while(0)                                                                       // Should be a ',' and go to the next character of the string
#define NMEA0183_CHECK_END              do{ if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; } while(0)                                                                            // Should be a '*'
#define NMEA0183_CHECK_FIELD_DELIMITER_AT(p) do{ if (*(p) != NMEA0183_FIELD_DELIMITER) return ERR__PARSE_ERROR; ++(p); } while(0)// Same as NMEA0183_CHECK_FIELD_DELIMITER with the string pointer given
#define NMEA0183_CHECK_UNIT(unit)       do{ if (*pStr == (unit)) ++pStr; else if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER)) return ERR__PARSE_ERROR; } while(0) // The unit field is the character 'unit' or empty
#define NMEA0183_GET_OPTIONAL_CHAR(var) do{ (var) = ' '; if (*pStr == NMEA0183_FIELD_DELIMITER) { ++pStr; (var) = __NMEA0183_GetChar(&pStr); } } while(0)                                            // An optional field of one character at the end of the sentence (' ' if it is not in the frame)
//-----------------------------------------------------------------------------





//********************************************************************************************************************
// NMEA0183 decoder API
//********************************************************************************************************************
#ifdef NMEA0183_USE_INPUT_BUFFER
//=============================================================================
// Initialize NMEA0183
//=============================================================================
eERRORRESULT Init_NMEA0183(NMEA0183_DecodeInput* pDecoder)
{
#ifdef CHECK_NULL_PARAM
  if (pDecoder == NULL) return ERR__PARAMETER_ERROR;
#endif
  //--- Initialize vars ---
  memset(pDecoder, 0, sizeof(NMEA0183_DecodeInput)); // Init GPS input structure
  pDecoder->PosCRC = sizeof(pDecoder->CRCchars);     // Set that this is not the CRC for now
  return ERR_OK;
}

//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
//=============================================================================
// Add NMEA0183 received frame character data
//=============================================================================
eERRORRESULT NMEA0183_AddReceivedCharacter(NMEA0183_DecodeInput* pDecoder, char data)
{
#ifdef CHECK_NULL_PARAM
  if (pDecoder == NULL) return ERR__PARAMETER_ERROR;
#endif
  eERRORRESULT Error = ERR_OK;

  //--- Checks ---
  if (pDecoder->State == NMEA0183_IN_PROCESS) return ERR__BUSY;                 // The previous frame is being parced

  //--- Process character ---
  char Character = data;                                                                                                                  // Character to process
  if ((data == NMEA0183_START_ENCAPSULATION_DELIMITER) && (pDecoder->State != NMEA0183_ACCUMULATE)) Character = NMEA0183_START_DELIMITER; // A '!' starts a frame (encapsulation sentence), but in a frame that is being received it is a character of the frame
  switch (Character)                                                                                                                      // Do something with the current character received
  {
    case NMEA0183_START_DELIMITER:                                              // Start a new frame
      pDecoder->BufferPos = 0;                                                  // Initialize buffer position
      pDecoder->PosCRC    = sizeof(pDecoder->CRCchars);                         // Initialize to current char is for frame input
      pDecoder->CurrCalcCRC = 0;                                                // Initialize the current CRC calculus
      pDecoder->Overflow  = false;
      if (pDecoder->State == NMEA0183_TO_PROCESS) Error = ERR__BUFFER_OVERRIDE; // The previous buffer does not have been processed but new data available
      pDecoder->State = NMEA0183_ACCUMULATE;
      break;

    case NMEA0183_CHECKSUM_DELIMITER:                                           // Next characters will be for CRC
      if (pDecoder->State == NMEA0183_TO_PROCESS) break;                        // A frame is waiting to be processed: it shall not be changed
      pDecoder->PosCRC = 0;                                                     // Next will be the CRC value
      break;

    case NMEA0183_END_CR_DELIMITER:
    case NMEA0183_END_LF_DELIMITER:
      if (pDecoder->State == NMEA0183_ACCUMULATE)
      {
        if (pDecoder->BufferPos < NMEA0183_FRAME_BUFFER_SIZE)
             pDecoder->RawFrame[pDecoder->BufferPos] = '\0';                    // End of the frame string
        else pDecoder->Overflow = true;                                         // No room for the end of the string: the frame is too long
        pDecoder->State = NMEA0183_TO_PROCESS;                                  // Frame have to be processed as soon as possible (in the main loop). Not now, in case we are in an interrupt...
      }
      return Error;                                                             // The terminator is not added to the frame

    default:
      if (pDecoder->State == NMEA0183_TO_PROCESS) return Error;                 // A frame is waiting to be processed: it shall not be changed
      if (pDecoder->PosCRC < sizeof(pDecoder->CRCchars))                        // In CRC?
      {
        pDecoder->CRCchars[pDecoder->PosCRC] = (char)data;                      // Set CRC char
        ++pDecoder->PosCRC;                                                     // Select next char
      }
      else pDecoder->CurrCalcCRC ^= (uint8_t)data;                              // Else compute CRC
      break;
  }

  //--- Add char to raw frame buffer ---
  if (pDecoder->BufferPos < NMEA0183_FRAME_BUFFER_SIZE)
  {
    pDecoder->RawFrame[pDecoder->BufferPos] = (char)data;                       // Set Frame char
    pDecoder->BufferPos++;                                                      // Select next char
  }
  else if (pDecoder->State != NMEA0183_WAIT_START) Error = ERR__BUFFER_FULL;    // The frame is too long: it will be refused at its end (the buffer is full)
  return Error;
}
#endif
//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
#ifdef NMEA0183_NEED_INT
//=============================================================================
// [STATIC] Parse a string as an int
//=============================================================================
bool __NMEA0183_ParseInt(char** pStr, size_t max, size_t digits, int32_t* pValue)
{
  if (**pStr == '\0') return false;                                                                  // Empty string: no value
  bool Sign = (**pStr == '-');                                                                       // Minus character? Save it
  if (Sign || (**pStr == '+')) ++(*pStr);                                                            // Minus character or Plus character? Go to next one
  if (**pStr == '\0') return false;                                                                  // Empty string: no value
  if ((**pStr == NMEA0183_FIELD_DELIMITER) || (**pStr == NMEA0183_CHECKSUM_DELIMITER)) return false; // If the field is empty, no value
  size_t CharCount = (max == 0 ? NMEA0183_FRAME_BUFFER_SIZE : max);                                  // If max = 0, then extract until ',', '*', or '\0'
  uint32_t Result = 0;                                                                               // Unsigned: a number too long wraps around without undefined behavior

  //--- Extract value ---
  bool PointFound = false;
  while (CharCount > 0)
  {
    if (**pStr == (char)max) break;                                                                  // Stop char found
    if (**pStr != '.')
    {
      if ((uint_fast8_t)(**pStr - '0') > 9) break;                                                   // If pStr[0] = '\0' or other char, the result should be > 9 then break the while...
      if (PointFound)                                                                                // Decrement digit only if the char '.' have been found
      {
        if (digits == 0) break;
        --digits;
      }
      Result *= 10u;                                                                                 // Multiply the int part by 10
      Result += (uint32_t)(**pStr - '0');                                                            // Add the unit value
    }
    else PointFound = true;
    --CharCount;
    ++(*pStr);                                                                                       // Next char
  }
  while (digits > 0) { Result *= 10u; --digits; }                                                    // Force multiplier to digits
  if (max == 0)
    while ((**pStr != NMEA0183_FIELD_DELIMITER) && (**pStr != NMEA0183_CHECKSUM_DELIMITER) && (**pStr != 0)) ++(*pStr); // Go to the end of the field or the end of the string
  if (Sign) Result = 0u - Result;                                                                                       // If negative value, then set negative IntPart as result
  *pValue = (int32_t)Result;
  return true;
}


//=============================================================================
// [STATIC] Convert a string to int
//=============================================================================
int32_t __NMEA0183_StringToInt(char** pStr, size_t max, size_t digits)
{
  int32_t Value = (int32_t)NMEA0183_NO_VALUE;           // Empty field: no value
  (void)__NMEA0183_ParseInt(pStr, max, digits, &Value);
  return Value;
}


//=============================================================================
// [STATIC] Convert a string to a signed int
//=============================================================================
int32_t __NMEA0183_StringToSigned(char** pStr, size_t digits, int32_t noValue)
{
  int32_t Value = noValue;                            // Empty field: the value given
  (void)__NMEA0183_ParseInt(pStr, 0, digits, &Value);
  return Value;
}
#endif

//-----------------------------------------------------------------------------



#ifdef NMEA0183_NEED_HEX
//=============================================================================
// [STATIC] Hex string to value
//=============================================================================
uint32_t __NMEA0183_HexStringToUint(char** pStr, size_t max)
{
  if (**pStr == '\0') return NMEA0183_NO_VALUE;                                                                  // Empty string? return error value
  if ((**pStr == NMEA0183_FIELD_DELIMITER) || (**pStr == NMEA0183_CHECKSUM_DELIMITER)) return NMEA0183_NO_VALUE; // If the field is empty, set no data
  size_t CharCount = (max == 0 ? NMEA0183_FRAME_BUFFER_SIZE : max);                                              // If max = 0, then extract until ',', '*', or '\0'
  uint32_t Result = 0;

  //--- Extract uint32 from hex string ---
  while ((CharCount > 0) && (**pStr != 0))
  {
    if (**pStr == (char)max) break;       // Stop char found
    uint32_t CurChar = (uint32_t)(**pStr);
    if ((CurChar - 0x30) <= 9u)           // Char in '0'..'9' ?
    {
      Result <<= 4;
      Result += (CurChar - 0x30);         // 0x30 for '0'
    }
    else
    {
      CurChar &= 0xDF;                    // Transform 'a'..'f' into 'A'..'F'
      if ((CurChar - 0x41) <= 5u)         // Char in 'A'..'F' ?
      {
        Result <<= 4;
        Result += (CurChar - 0x41) + 10u; // 0x41 for 'A' and add 10 to the value
      }
      else break;
    }
    ++(*pStr);
    --CharCount;
  }
  return Result;
}
#endif

//-----------------------------------------------------------------------------



#ifdef NMEA0183_NEED_FIELD_TOOLS
//=============================================================================
// [STATIC] Get a field of one character
//=============================================================================
char __NMEA0183_GetChar(char** pStr)
{
  char Result = ' ';                                         // Empty field: no character
  if ((**pStr != NMEA0183_FIELD_DELIMITER) && (**pStr != NMEA0183_CHECKSUM_DELIMITER) && (**pStr != '\0'))
  {
    Result = **pStr;
    ++(*pStr);
  }
  return Result;
}


//=============================================================================
// [STATIC] Get a field of text
//=============================================================================
void __NMEA0183_GetString(char** pStr, char* pBuffer, size_t size)
{
  static const char Delimiters[] = { NMEA0183_FIELD_DELIMITER, NMEA0183_CHECKSUM_DELIMITER, '\0' };
  const size_t Length = strcspn(*pStr, Delimiters);                    // Length of the field: until the next ',' or '*', or the end of the string
  const size_t Count  = (Length < (size - 1u) ? Length : (size - 1u)); // Keep the room for the 0 terminal: the characters after are skipped
  (void)memcpy(pBuffer, *pStr, Count);
  pBuffer[Count] = '\0';
  *pStr += Length;
}
#endif

//-----------------------------------------------------------------------------



//=============================================================================
// [STATIC] Convert the two hexadecimal characters of a checksum
//=============================================================================
bool __NMEA0183_ChecksumToValue(const char* chars, uint8_t* pCRC)
{
  uint8_t Value = 0;
  for (size_t z = 0; z < 2; ++z)
  {
    const uint32_t Char = (uint8_t)chars[z];
    uint32_t Digit;
    if ((Char - 0x30u) <= 9u) Digit = Char - 0x30u;                                // '0'..'9'
    else if (((Char & 0xDFu) - 0x41u) <= 5u) Digit = (Char & 0xDFu) - 0x41u + 10u; // 'A'..'F' and 'a'..'f'
    else return false;                                                             // Not an hexadecimal digit
    Value = (uint8_t)((Value << 4) | Digit);
  }
  *pCRC = Value;
  return true;
}

//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
#ifdef NMEA0183_NEED_COORDINATE
//=============================================================================
// [STATIC] Extract coordinate
//=============================================================================
bool __NMEA0183_ExtractCoordinateField(char** pStr, NMEA0183_Coordinate* pData)
{
  if (**pStr != NMEA0183_FIELD_DELIMITER)                                            // Value found?
  {
    int32_t Value = __NMEA0183_StringToInt(pStr, '.', 0);                            //*** Get degree and minute <(d)ddmm>
    //--- Get Degree ---
    pData->Degree = (uint8_t)(Value / 100);                                          //    And save degree
    //--- Get Minute ---
    if (**pStr == '.') pData->Minute = (uint32_t)__NMEA0183_StringToInt(pStr, 0, 7); //*** Get and save decimal minute <.mmmm[m][m][m]> (divide by 10^7 to get the real minute)
    else               pData->Minute = 0;                                            //    No decimal minute
    pData->Minute += (uint32_t)((Value % 100) * 10000000);                           //    And save minute with decimal minute
    if (**pStr != NMEA0183_FIELD_DELIMITER) return false;                            // Parsing: Should be a ','
    ++(*pStr);                                                                       // Parsing: Skip ','
  }
  else                                                                               // else no value found
  {
    pData->Degree = (uint8_t)NMEA0183_NO_VALUE;
    pData->Minute = (uint32_t)NMEA0183_NO_VALUE;
    ++(*pStr);                                                                       // Parsing: Skip ','
  }
  //--- Get Direction ---
  if ((**pStr != NMEA0183_FIELD_DELIMITER) && (**pStr != NMEA0183_CHECKSUM_DELIMITER) && (**pStr != '\0')) // Value found?
  {
    pData->Direction = **pStr;                                                       //*** Get coordinate direction <N/S or E/W>
    ++(*pStr);                                                                       // Parsing: Skip <N/S or E/W>
  }
  else pData->Direction = ' ';                                                       // Else no direction
  return true;
}


bool __NMEA0183_ExtractCoordinate(char** pStr, NMEA0183_Coordinate* pData)
{
  if (__NMEA0183_ExtractCoordinateField(pStr, pData) == false) return false;
  if (**pStr != NMEA0183_FIELD_DELIMITER) return false; // Parsing: Should be a ','
  ++(*pStr);                                            // Parsing: Skip ','
  return true;
}
#endif


#ifdef NMEA0183_NEED_TIME
//=============================================================================
// [STATIC] Extract time
//=============================================================================
void __NMEA0183_ExtractTimeField(char** pStr, NMEA0183_Time* pData)
{
  //--- Get Time ---
  pData->Hour   = (uint8_t)__NMEA0183_StringToInt(pStr, 2, 0);    //*** Get and save hour <hh>
  pData->Minute = (uint8_t)__NMEA0183_StringToInt(pStr, 2, 0);    //*** Get and save minute <mm>
  pData->Second = (uint8_t)__NMEA0183_StringToInt(pStr, 2, 0);    //*** Get and save second <ss>
  //--- Get milliseconds ---
  if (**pStr == '.')                                              // If the next char is '.' then there is a millisecond value to get
  {
    pData->MilliS = (uint16_t)__NMEA0183_StringToInt(pStr, 0, 3); //*** Get and save milliseconds <zzz>
  } else pData->MilliS = (uint16_t)NMEA0183_NO_VALUE;             // else set no value
}


bool __NMEA0183_ExtractTime(char** pStr, NMEA0183_Time* pData)
{
  __NMEA0183_ExtractTimeField(pStr, pData);
  if (**pStr != NMEA0183_FIELD_DELIMITER) return false;           // Parsing: Should be a ','
  ++(*pStr);                                                      // Parsing: Skip ','
  return true;
}
#endif

//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
#ifdef NMEA0183_DECODE_AAM
//=============================================================================
// [STATIC] Process the AAM (Waypoint Arrival Alarm) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessAAM(const char* pSentence, NMEA0183_AAMdata* pData)
{ // Format: $--AAM,<Entered:A/V>,<Waypoint:A/V>,<Circle:r.rr[r][r]>,N,<WaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Status ---
  pData->ArrivalStatus = __NMEA0183_GetChar(&pStr);                          //*** Get status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PassedWaypoint = __NMEA0183_GetChar(&pStr);                         //*** Get status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Arrival circle radius ---
  pData->CircleRadius = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);       //*** Get and save Arrival circle radius <Circle:r.rr[r][r]> (divide by 10^4 to get the circle radius in nautical miles)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'N') return ERR__PARSE_ERROR;                                 // Parsing: Should be 'N'
  ++pStr;                                                                    // Parsing: Skip 'N'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Waypoint ID ---
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID)); //*** Get the waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ABK
//=============================================================================
// [STATIC] Process the ABK (UAIS Addressed and Binary Broadcast Acknowledgement) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessABK(const char* pSentence, NMEA0183_ABKdata* pData)
{ // Format: $--ABK,<MMSI>,<Channel>,<MessageID>,<SequenceNumber>,<AckType>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** Get mmsi of the addressed ais unit
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel = __NMEA0183_GetChar(&pStr);                            //*** Get ais channel of reception: a, b, or 1, 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageID = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 1);      //*** Get itu-r m.1371 message id and sub-section
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** Get message sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AckType = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** Get type of acknowledgement: 0 = message received, 1 = message not received, 2 = no acknowledgement, 3 = could not be broadcast, 4 = not addressed to this unit
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ABM
//=============================================================================
// [STATIC] Process the ABM (UAIS Addressed Binary and Safety Related Message) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessABM(const char* pSentence, NMEA0183_ABMdata* pData)
{ // Format: !--ABM,<Total:x>,<Number:x>,<SeqID:x>,<DestMMSI:xxxxxxxxx>,<Channel:x>,<MessageID:xx>,<Data:s--s>,<FillBits:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** total number of sentences needed to transfer the message (1 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** sentence number (1 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);   //*** sequential message identifier (0 to 3), sequence number of the messages 6 and 12
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** MMSI of the destination AIS unit
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** AIS channel for the broadcast: 0 = no preference, 1 = channel A, 2 = channel B, 3 = both
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** ITU-R M.1371 message ID: 6 or 12
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Data, sizeof(pData->Data));        //*** encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FillBits = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** count of fill bits at the end of the data (0 to 5)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ACA
//=============================================================================
// [STATIC] Process the ACA (AIS Regional Channel Assignment Message) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessACA(const char* pSentence, NMEA0183_ACAdata* pData)
{ // Format: $--ACA,<SequenceNumber>,<NorthEastLatitude>,<N/S>,<NorthEastLongitude>,<E/W>,<SouthWestLatitude>,<N/S>,<SouthWestLongitude>,<E/W>,<TransitionZoneSize>,<ChannelA>,<ChannelABandwidth>,<ChannelB>,<ChannelBBandwidth>,<TxRxMode>,<PowerLevel>,<InformationSource>,<InUseFlag>,<TimeOfInUseChange>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                       //*** Get sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->NorthEastLatitude) == false) return ERR__PARSE_ERROR;  //*** Get latitude of the north-east corner
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->NorthEastLongitude) == false) return ERR__PARSE_ERROR; //*** Get longitude of the north-east corner
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->SouthWestLatitude) == false) return ERR__PARSE_ERROR;  //*** Get latitude of the south-west corner
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->SouthWestLongitude) == false) return ERR__PARSE_ERROR; //*** Get longitude of the south-west corner
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TransitionZoneSize = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                   //*** Get transition zone size in nautical miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ChannelA = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                            //*** Get channel a
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ChannelABandwidth = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                    //*** Get channel a bandwidth: 0 = specified by the channel number, 1 = 12.5 khz
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ChannelB = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                            //*** Get channel b
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ChannelBBandwidth = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                    //*** Get channel b bandwidth: 0 = specified by the channel number, 1 = 12.5 khz
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TxRxMode = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                             //*** Get tx/rx mode control
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PowerLevel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                           //*** Get power level control: 0 = high, 1 = low
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->InformationSource = __NMEA0183_GetChar(&pStr);                                                       //*** Get information source: a = itu-r m.1371 message 22, b = addressed message 22, c = aca sentence, d = dsc, m = operator
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->InUseFlag = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                            //*** Get in-use flag: 0 = not in use, 1 = in use, 2 = in use
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->TimeOfInUseChange);                                              //*** Get utc time of the in-use change
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ACF
//=============================================================================
// [STATIC] Process the ACF (General AtoN Station Configuration Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessACF(const char* pSentence, NMEA0183_ACFdata* pData)
{ // Format: $--ACF,<MMSI:xxxxxxxxx>,<EPFS:x>,<Latitude>,<N/S>,<Longitude>,<E/W>,<Accuracy:x>,<Rx1:xxxx>,<Rx2:xxxx>,<Tx1:xxxx>,<Tx2:xxxx>,<Power:x>,<AtoNtype:xx>,<Virtual:x>,<Flag:R/C>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                       //*** MMSI of the station
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->EPFS = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                        //*** type of electronic position fixing device (message 21 of ITU-R M.1371)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** latitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PositionAccuracy = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                            //*** position accuracy: 0 = more than 10 m, 1 = less than 10 m
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RxChannel1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                 //*** rx channel 1: VHF channel number (ITU-R M.1084)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RxChannel2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                 //*** rx channel 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TxChannel1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                 //*** tx channel 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TxChannel2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                 //*** tx channel 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PowerLevel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                  //*** power level: 0 = default of the manufacturer, 1 to 9
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AtoNtype = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                    //*** type of aid to navigation
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Virtual = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                     //*** virtual flag: 0 = real, 1 = virtual, 2 = synthetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                                                     //*** 'R' = report of the current settings, 'C' = command to change them
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ACG
//=============================================================================
// [STATIC] Process the ACG (Extended General AtoN Station Configuration Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessACG(const char* pSentence, NMEA0183_ACGdata* pData)
{ // Format: $--ACG,<MMSI:xxxxxxxxx>,<StatusBits:hh>,<Threshold:xxxx>,<AckProcedure:x>,<OffPosition:x>,<SyncLost:x>,<Name:c--c>,<Dimensions:aaabbbccdd>,<Flag:R/C>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                 //*** MMSI of the station, previously given by AID
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusBits = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 0);           //*** atoN status bits (IEC 62320-2), the 3 most significant bits are the page ID
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffPositionThreshold = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** off position threshold, meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AckProcedure = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** acknowledgement (messages 7 and 13): 0 = as defined by the manufacturer, 1 = none
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffPositionBehaviour = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** off position: 0 = keep the transmission schedule, 1 = use the schedule of CBR index 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SyncLostBehaviour = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** UTC source lost: 0 = silent, 1 = continue
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Name, sizeof(pData->Name));               //*** name of the aid to navigation
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ToBow       = (uint16_t)__NMEA0183_StringToInt(&pStr, 3, 0);          //*** dimensions aaabbbccdd: A
  pData->ToStern     = (uint16_t)__NMEA0183_StringToInt(&pStr, 3, 0);          //*** B
  pData->ToPort      = (uint16_t)__NMEA0183_StringToInt(&pStr, 2, 0);          //*** C
  pData->ToStarboard = (uint16_t)__NMEA0183_StringToInt(&pStr, 2, 0);          //*** D
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                               //*** 'R' = report of the current settings, 'C' = command to change them
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ACK
//=============================================================================
// [STATIC] Process the ACK (Alarm Acknowledgment) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessACK(const char* pSentence, NMEA0183_ACKdata* pData)
{ // Format: $--ACK,<AlarmNumber:xxx>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->AlarmNumber = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save the alarm number <xxx>
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ACM
//=============================================================================
// [STATIC] Process the ACM (AIS Base Station Addressed Channel Management Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessACM(const char* pSentence, NMEA0183_ACMdata* pData)
{ // Format: $--ACM,<MMSI1:xxxxxxxxx>,<MMSI2:xxxxxxxxx>,<ChannelA:xxxx>,<BandwidthA:x>,<ChannelB:xxxx>,<BandwidthB:x>,<TxRxMode:x>,<Power:x>,<Broadcast:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MMSI1 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** MMSI of the first addressed unit
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSI2 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** MMSI of the second addressed unit
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ChannelA = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** channel A: VHF channel number (ITU-R M.1084)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BandwidthA = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** bandwidth of the channel A: 0 = given by the channel number, 1 = 12.5 kHz
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ChannelB = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** channel B
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BandwidthB = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** bandwidth of the channel B
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TxRxMode = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** 0 = Tx A and B, Rx A and B ; 1 = Tx A, Rx A and B ; 2 = Tx B, Rx A and B
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PowerLevel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** power level: 0 = high, 1 = low
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BroadcastChannel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** channel for the broadcast of the message: 0 = no preference, 1 = A, 2 = B, 3 = both
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ACN
//=============================================================================
// [STATIC] Process the ACN (Alert Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessACN(const char* pSentence, NMEA0183_ACNdata* pData)
{ // Format: $--ACN,<hhmmss.ss>,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Command:c>,<Flag:C>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                              //*** UTC of the release of the command (optional)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Manufacturer, sizeof(pData->Manufacturer)); //*** manufacturer mnemonic of a proprietary alert, empty for a standardized one
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AlertID = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** alert identifier (10000 to 9999999 for the proprietary alerts, 0 = all the alerts)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AlertInstance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** alert instance (1 to 999999, 0 = all)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Command = __NMEA0183_GetChar(&pStr);                                    //*** 'A' = acknowledge, 'Q' = request or repeat information, 'O' = responsibility transfer, 'S' = silence
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                                 //*** 'C' = command
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ACS
//=============================================================================
// [STATIC] Process the ACS (AIS Channel Management Information Source) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessACS(const char* pSentence, NMEA0183_ACSdata* pData)
{ // Format: $--ACS,<SequenceNumber>,<MMSI>,<Time>,<Day>,<Month>,<Year>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** Get mmsi of the originator
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                     //*** Get utc of the receipt of the channel management information
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Day = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);            //*** Get day
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Month = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** Get month
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Year = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** Get year
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_AID
//=============================================================================
// [STATIC] Process the AID (AtoN Identification Configuration Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessAID(const char* pSentence, NMEA0183_AIDdata* pData)
{ // Format: $--AID,<MMSI:xxxxxxxxx>,<Create:x>,<NewMMSI:xxxxxxxxx>,<Type:R/V/P/C>,<Flag:R/C>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->CurrentMMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** current MMSI of the station addressed
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Create = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** 1 = the MMSI is created or changed, 0 = deleted
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** MMSI created, changed or deleted
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AtoNkind = __NMEA0183_GetChar(&pStr);                        //*** 'R' = real, 'V' = virtual or synthetic, 'P' = parent in a chain, 'C' = child in a chain
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                      //*** 'R' = report of the current settings, 'C' = command to change them
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_AIR
//=============================================================================
// [STATIC] Process the AIR (AIS Interrogation Request) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessAIR(const char* pSentence, NMEA0183_AIRdata* pData)
{ // Format: $--AIR,<MMSI1>,<Message1>,<SubSection1>,<Message1b>,<SubSection1b>,<MMSI2>,<Message2>,<SubSection2>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MMSI1 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** Get mmsi of the first interrogated station
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Message1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 1);    //*** Get first message requested from the first station
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SubSection1 = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** Get message sub-section of the first message
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Message1b = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 1);   //*** Get second message requested from the first station
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SubSection1b = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get message sub-section of the second message
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSI2 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** Get mmsi of the second interrogated station
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Message2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 1);    //*** Get message requested from the second station
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SubSection2 = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** Get message sub-section of the message of the second station
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ALA
//=============================================================================
// [STATIC] Process the ALA (Set Detail Alarm Condition) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessALA(const char* pSentence, NMEA0183_ALAdata* pData)
{ // Format: $--ALA,<hhmmss.ss>,<System:aa>,<SubSystem:aa>,<Equipment:xx>,<Alarm:xxx>,<Condition:a>,<AckState:a>,<Text:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                        //*** UTC of the event
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->System, sizeof(pData->System));       //*** system indicator
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->SubSystem, sizeof(pData->SubSystem)); //*** sub-system
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Instance = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** number of the equipment
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AlarmNumber = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** number of the alarm source
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Condition = __NMEA0183_GetChar(&pStr);                            //*** 'N' = normal, 'H' = alarm
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AckState = __NMEA0183_GetChar(&pStr);                             //*** 'A' = acknowledged, 'V' = not acknowledged
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Text, sizeof(pData->Text));           //*** description of the alarm
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ALC
//=============================================================================
// [STATIC] Process the ALC (Cyclic Alert List) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessALC(const char* pSentence, NMEA0183_ALCdata* pData)
{ // Format: $--ALC,<Total:xx>,<Number:xx>,<SeqID:xx>,<Entries:x.x>[,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Revision:x.x>]...*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** total number of sentences of the message (1 to 99)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** sentence number (1 to 99)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);            //*** sequential message identifier (0 to 99)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AnnouncedEntries = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** number of alert entries given by the sentence
  pData->EntryCount = 0;
  while (*pStr == NMEA0183_FIELD_DELIMITER)                                      // Alert entries of 4 fields
  {
    NMEA0183_AlertEntry Entry;
    ++pStr;
    __NMEA0183_GetString(&pStr, Entry.Manufacturer, sizeof(Entry.Manufacturer)); //*** manufacturer mnemonic
    NMEA0183_CHECK_FIELD_DELIMITER;
    Entry.AlertID = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);               //*** alert identifier
    NMEA0183_CHECK_FIELD_DELIMITER;
    Entry.AlertInstance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** alert instance
    NMEA0183_CHECK_FIELD_DELIMITER;
    Entry.RevisionCounter = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** revision counter
    if (pData->EntryCount < NMEA0183_ALC_ENTRY_MAX_COUNT) { pData->Entries[pData->EntryCount] = Entry; ++pData->EntryCount; } // The entries after the maximum count are ignored
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ALF
//=============================================================================
// [STATIC] Process the ALF (Alert Sentence) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessALF(const char* pSentence, NMEA0183_ALFdata* pData)
{ // Format: $--ALF,<Total:x>,<Number:x>,<SeqID:x>,<hhmmss.ss>,<Category:a>,<Priority:a>,<State:a>,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Revision:x.x>,<Escalation:x>,<Text:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** total number of sentences of the message (1 or 2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** sentence number (1 or 2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);            //*** sequential message identifier (0 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                              //*** UTC of the last change (optional)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Category = __NMEA0183_GetChar(&pStr);                                   //*** 'A', 'B' or 'C' (IMO MSC.302(87))
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Priority = __NMEA0183_GetChar(&pStr);                                   //*** 'E' = emergency alarm, 'A' = alarm, 'W' = warning, 'C' = caution
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->State = __NMEA0183_GetChar(&pStr);                                      //*** 'V' = active unacknowledged, 'S' = silenced, 'A' = acknowledged, 'O' = responsibility transferred, 'U' = rectified unacknowledged, 'N' = normal
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Manufacturer, sizeof(pData->Manufacturer)); //*** manufacturer mnemonic of a proprietary alert, empty for a standardized one
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AlertID = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** alert identifier (10000 to 9999999 for the proprietary alerts, 0 = all the alerts)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AlertInstance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** alert instance (1 to 999999, 0 = all)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RevisionCounter = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** revision counter (1 to 99)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->EscalationCounter = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** escalation counter (0 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Text, sizeof(pData->Text));                 //*** alert title or description
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ALM
//=============================================================================
// [STATIC] Process the ALM (GPS Almanac Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessALM(const char* pSentence, NMEA0183_ALMdata* pData)
{ // Format: $--ALM,<Total:t>,<Curr:c>,<SatPRN:ss>,<WeekNum:[w][w][w]w>,<SV:vv>,<e:eeee>,<toa:yy>,<Sigma_i:iiii>,<OMEGADOT:dddd>,<rootA:rrrrrr>,<OMEGA:oooooo>,<OMEGA0:aaaaaa>,<Mo:mmmmmm>,<af0:aaa>,<af1:bbb>*<CheckSum>
  char* pStr = (char*)pSentence;
  uint32_t Value;

  //--- Get message informations ---
  pData->TotalSentence      =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save total sentence <t>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber     =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save sequence number <c>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SatellitePRNnumber =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save satellite PRN number <ss>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GPSweekNumber      = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save GPS week number <[w][w][w]w>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get data ---
  pData->SV_NAVhealth = (uint8_t)__NMEA0183_HexStringToUint(&pStr, ',');     //*** Get and save NAV+SV health <vv>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->e        = (uint16_t)__NMEA0183_HexStringToUint(&pStr, ',');        //*** Get and save inclination eccentricity <eeee>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->toa      =  (uint8_t)__NMEA0183_HexStringToUint(&pStr, ',');        //*** Get and save almanac reference time in seconds <yy>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Sigma_i  =  (int16_t)__NMEA0183_HexStringToUint(&pStr, ',');        //*** Get and save inclination angle <iiii>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OMEGADOT =  (int16_t)__NMEA0183_HexStringToUint(&pStr, ',');        //*** Get and save rate of right ascension <dddd>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Root_A   = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');        //*** Get and save root of semi-major axis <rrrrrr>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                  //*** Get 24-bit signed longitude of ascension node <oooooo>
  pData->OMEGA = NMEA0183_DATA_EXTRACT_TO_SIGNED(int32_t, Value, 0, 24);     //*** Save 32-bit signed longitude of ascension node <oooooo>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                  //*** Get 24-bit signed argument of perigee <aaaaaa>
  pData->OMEGA_0 = NMEA0183_DATA_EXTRACT_TO_SIGNED(int32_t, Value, 0, 24);   //*** Save 32-bit signed argument of perigee <aaaaaa>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                  //*** Get 24-bit signed mean anomaly <mmmmmm>
  pData->Mo = NMEA0183_DATA_EXTRACT_TO_SIGNED(int32_t, Value, 0, 24);        //*** Save 32-bit signed mean anomaly <mmmmmm>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                  //*** Get 11-bit clock parameter <aaa>
  pData->af0 = NMEA0183_DATA_EXTRACT_TO_SIGNED(int16_t, Value, 0, 11);       //*** Save 16-bit clock parameter <aaa>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                  //*** Get 11-bit clock parameter <bbb>
  pData->af1 = NMEA0183_DATA_EXTRACT_TO_SIGNED(int16_t, Value, 0, 11);       //*** Save 16-bit clock parameter <bbb>

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ALR
//=============================================================================
// [STATIC] Process the ALR (Set Alarm State) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessALR(const char* pSentence, NMEA0183_ALRdata* pData)
{ // Format: $--ALR,<hhmmss.zzz>,<AlarmNumber:xxx>,<Condition:A/V>,<AckState:A/V>,<Text>*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time of the alarm condition change
  pData->AlarmNumber = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** Get and save the alarm number <xxx>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Condition = __NMEA0183_GetChar(&pStr);                                      //*** Get the alarm condition <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AckState = __NMEA0183_GetChar(&pStr);                                       //*** Get the acknowledge state <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Text, sizeof(pData->Text));                     //*** Get the description text
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_APA
//=============================================================================
// [STATIC] Process the APA (Autopilot Sentence "A") sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessAPA(const char* pSentence, NMEA0183_APAdata* pData)
{ // Format: $--APA,<Status:A/V>,<CycleLock:A/V>,<XTE:x.x>,<L/R>,N,<Arrival:A/V>,<Perpendicular:A/V>,<Bearing:x.x>,M,<DestID:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Status = __NMEA0183_GetChar(&pStr);                                 //*** Loran-C blink and SNR warning flags: 'A' = data valid ; 'V' = warning
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CycleLockStatus = __NMEA0183_GetChar(&pStr);                        //*** Loran-C cycle lock warning flag: 'A' = data valid ; 'V' = warning
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MagnitudeXTE = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** magnitude of the cross-track error, nautical miles (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionSteer = __NMEA0183_GetChar(&pStr);                         //*** direction to steer: 'L' = left ; 'R' = right
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ArrivalStatus = __NMEA0183_GetChar(&pStr);                          //*** 'A' = arrival circle entered
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PerpendicularStatus = __NMEA0183_GetChar(&pStr);                    //*** 'A' = perpendicular passed at the waypoint
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** bearing from the origin to the destination, degrees Magnetic (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID)); //*** destination waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_APB
//=============================================================================
// [STATIC] Process the APB (Heading/Track Controller (Autopilot) Sentence "B") sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessAPB(const char* pSentence, NMEA0183_APBdata* pData)
{ // Format: $--APB,<Status:A/V>,<Status:A/V>,<Magnitude:m.m[m][m][m]>,<L/R>,<N/K>,<A/V>,<A/V>,<BOtoD:b[.b][b]>,<M/T>,<WaypointID>,<BCPtoD:c[.c][c]>,<M/T>,<H2StoD:h[.h][h]>,<M/T>,<FAA:A/D/E/M/S/N>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Status ---
  pData->Status1 = __NMEA0183_GetChar(&pStr);                                       //*** Get status1 <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status2 = __NMEA0183_GetChar(&pStr);                                       //*** Get status2 <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get magnitude of XTE ---
  pData->MagnitudeXTE = __NMEA0183_StringToSigned(&pStr, 4, NMEA0183_NO_VALUE_S32); //*** Get magnitude of XTE (cross-track-error) <m.m[m][m][m]> (divide by 10^4 to get the real magnitude of XTE)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionSteer = __NMEA0183_GetChar(&pStr);                                //*** Get direction to steer <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->XTEunit = __NMEA0183_GetChar(&pStr);                                       //*** Get XTE unit <N/K>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Status ---
  pData->ArrivalStatus = __NMEA0183_GetChar(&pStr);                                 //*** Get status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PassedWaypoint = __NMEA0183_GetChar(&pStr);                                //*** Get status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing origin ---
  pData->BearingOriginToDest = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get bearing origin to destination <b[.b][b]> (divide by 10^2 to get the real bearing origin to destination)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingOtoDunit = __NMEA0183_GetChar(&pStr);                               //*** Get bearing origin to destination unit: 'M' = magnetic ; 'T' = true
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Waypoint ID ---
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));        //*** Get the waypoint ID
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing current position ---
  pData->BearingCurPosToDest = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get bearing present position to destination <c[.c][c]> (divide by 10^2 to get the real bearing origin to destination)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingCPtoDunit = __NMEA0183_GetChar(&pStr);                              //*** Get bearing present position to destination unit: 'M' = magnetic ; 'T' = true
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Heading to steer ---
  pData->HeadingToSteerToDest = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);      //*** Get heading-to-steer to destination waypoint <h[.h][h]> (divide by 10^2 to get the real bearing origin to destination)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->H2StoDunit = __NMEA0183_GetChar(&pStr);                                    //*** Get heading-to-steer to destination waypoint unit: 'M' = magnetic ; 'T' = true

  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                                       //*** Get FAA mode (if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ARC
//=============================================================================
// [STATIC] Process the ARC (Alert Command Refused) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessARC(const char* pSentence, NMEA0183_ARCdata* pData)
{ // Format: $--ARC,<hhmmss.ss>,<Manufacturer:aaa>,<AlertID:x.x>,<Instance:x.x>,<Command:c>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                              //*** UTC of the release (optional)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Manufacturer, sizeof(pData->Manufacturer)); //*** manufacturer mnemonic of a proprietary alert, empty for a standardized one
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AlertID = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** alert identifier (10000 to 9999999 for the proprietary alerts, 0 = all the alerts)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AlertInstance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** alert instance (1 to 999999, 0 = all)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Command = __NMEA0183_GetChar(&pStr);                                    //*** refused command: 'A' = acknowledge, 'Q' = request or repeat information, 'O' = responsibility transfer, 'S' = silence
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ASN
//=============================================================================
// [STATIC] Process the ASN (AIS Base Station Broadcast of Assignment Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessASN(const char* pSentence, NMEA0183_ASNdata* pData)
{ // Format: $--ASN,<MMSI1:xxxxxxxxx>,<Rate1:x.x>,<Offset1:x.x>,<Increment1:x>,<MMSI2:xxxxxxxxx>,<Rate2:x.x>,<Offset2:x.x>,<Increment2:x>,<Channel:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MMSI1 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** MMSI of the first addressed unit
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ReportRate1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** reports per 10 minutes assigned to the unit 1 (increment 0)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SlotOffset1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** slot offset of the unit 1 (increment not 0)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Increment1 = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** slot increment: 0 = rate used, 1 = 1125, 2 = 375, 3 = 225, 4 = 125, 5 = 75, 6 = 45 slots
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSI2 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** MMSI of the second unit
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ReportRate2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** reports per 10 minutes of the unit 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SlotOffset2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** slot offset of the unit 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Increment2 = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** slot increment of the unit 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BroadcastChannel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** 0 = no preference, 1 = A, 2 = B
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_BBM
//=============================================================================
// [STATIC] Process the BBM (UAIS Broadcast Binary Message) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessBBM(const char* pSentence, NMEA0183_BBMdata* pData)
{ // Format: !--BBM,<Total:x>,<Number:x>,<SeqID:x>,<Channel:x>,<MessageID:xx>,<Data:s--s>,<FillBits:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** total number of sentences needed to transfer the message (1 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** sentence number (1 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);   //*** sequential message identifier (0 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** AIS channel for the broadcast: 0 = no preference, 1 = channel A, 2 = channel B, 3 = both
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** ITU-R M.1371 message ID: 8 or 14
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Data, sizeof(pData->Data));        //*** encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FillBits = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** count of fill bits at the end of the data (0 to 5)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_BEC
//=============================================================================
// [STATIC] Process the BEC (Bearing and distance to waypoint - dead reckoning) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessBEC(const char* pSentence, NMEA0183_BECdata* pData)
{ // Format: $--BEC,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Time ---
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;               //*** Get time

  //--- Get Latitude and Longitude ---
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLat ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLong) == false) return ERR__PARSE_ERROR; //*** Get longitude

  //--- Get Bearing True ---
  pData->BearingTrue     = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                          //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing True)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR; // Parsing: Should be 'T'
  ++pStr;                                    // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing Magntic ---
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                          //*** Get bearing Magntic <m[.m][m]> (divide by 10^2 to get the real bearing Magntic)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR; // Parsing: Should be 'M'
  ++pStr;                                    // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Distance ---
  pData->Distance        = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                          //*** Get distance <sss.ss[s][s]> (divide by 10^4 to get the real distance)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'N') return ERR__PARSE_ERROR; // Parsing: Should be 'N'
  ++pStr;                                    // Parsing: Skip 'N'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Waypoint ID ---
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));                       //*** Get the waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_BOD
//=============================================================================
// [STATIC] Process the BOD (Bearing - Origin to Destination) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessBOD(const char* pSentence, NMEA0183_BODdata* pData)
{ // Format: $--BOD,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<DestWaypointID>,<OriginWaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Bearing True ---
  pData->BearingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                      //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing True)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR;                                               // Parsing: Should be 'T'
  ++pStr;                                                                                  // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing Magntic ---
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                  //*** Get bearing Magntic <m[.m][m]> (divide by 10^2 to get the real bearing Magntic)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                                               // Parsing: Should be 'M'
  ++pStr;                                                                                  // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Destination Waypoint ID ---
  __NMEA0183_GetString(&pStr, pData->DestWaypointID, sizeof(pData->DestWaypointID));       //*** Get the destination waypoint ID

  //--- Get Origin Waypoint ID ---
  pData->OriginWaypointID[0] = '\0';
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;                                                                                // Parsing: Skip ','
    __NMEA0183_GetString(&pStr, pData->OriginWaypointID, sizeof(pData->OriginWaypointID)); //*** Get the origin waypoint ID
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_BWC) || defined(NMEA0183_DECODE_BWR) || defined(NMEA0183_DECODE_BER) || defined(NMEA0183_DECODE_BPI)
//=============================================================================
// [STATIC] Process the BWC (Bearing and Distance to Waypoint - Great Circle) or BWR (Bearing and Distance to Waypoint - Rhumb Line) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessBWx(const char* pSentence, NMEA0183_BWxdata* pData)
{ // Format: $--BWx,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>[,<FAA:A/D/E/M/S/N>]*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;               //*** Get time
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLat ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLong) == false) return ERR__PARSE_ERROR; //*** Get longitude
  pData->BearingTrue     = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                          //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                          //*** Get bearing Magnetic <m[.m][m]> (divide by 10^2 to get the real bearing)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Distance        = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                          //*** Get distance <sss.ss[s][s]> (divide by 10^2 to get the real distance)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));                       //*** Get waypoint ID
  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                                                      //*** Get FAA mode (if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_BWW
//=============================================================================
// [STATIC] Process the BWW (Bearing - Waypoint to Waypoint) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessBWW(const char* pSentence, NMEA0183_BWWdata* pData)
{ // Format: $--BWW,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<DestWaypointID>,<OriginWaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Bearing True ---
  pData->BearingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing True)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR;                                         // Parsing: Should be 'T'
  ++pStr;                                                                            // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing Magntic ---
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** Get bearing Magntic <m[.m][m]> (divide by 10^2 to get the real bearing Magntic)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                                         // Parsing: Should be 'M'
  ++pStr;                                                                            // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get TO Waypoint ID ---
  __NMEA0183_GetString(&pStr, pData->ToWaypointID, sizeof(pData->ToWaypointID));     //*** Get the TO waypoint ID
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get FROM Waypoint ID ---
  __NMEA0183_GetString(&pStr, pData->FromWaypointID, sizeof(pData->FromWaypointID)); //*** Get the FROM waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_CBR
//=============================================================================
// [STATIC] Process the CBR (Configure Broadcast Rates for AIS AtoN Station Message Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessCBR(const char* pSentence, NMEA0183_CBRdata* pData)
{ // Format: $--CBR,<MMSI:xxxxxxxxx>,<MessageID:xx>,<Index:x>,<HourA:xx>,<MinuteA:xx>,<SlotA:xxxx>,<IntervalA:x.x>,<Setup:x>,<HourB:xx>,<MinuteB:xx>,<SlotB:xxxx>,<IntervalB:x.x>,<Flag:R/C>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                //*** MMSI defined for the station (AID)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                            //*** ITU-R M.1371 message scheduled, 0 = slots for chaining or MEB
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageIDindex = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                       //*** index of the same MMSI and message (0 to 7)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StartHourA = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                           //*** start UTC hour, channel A
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StartMinuteA = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                         //*** start UTC minute, channel A
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StartSlotA = (int16_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S16);    //*** start slot, channel A (-1 to 2249, -1 = not scheduled)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SlotIntervalA = (int32_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S32); //*** slot interval, channel A (-1 to 3240000, -1 = not set)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Setup = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                //*** 0 = FATDMA, 1 = RATDMA, 2 = CSTDMA
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StartHourB = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                           //*** start UTC hour, channel B
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StartMinuteB = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                         //*** start UTC minute, channel B
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StartSlotB = (int16_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S16);    //*** start slot, channel B
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SlotIntervalB = (int32_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S32); //*** slot interval, channel B
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                                              //*** 'R' = report of the current settings, 'C' = command to change them
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_CUR
//=============================================================================
// [STATIC] Process the CUR (Water Current Layer - Multi-layer Water Current Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessCUR(const char* pSentence, NMEA0183_CURdata* pData)
{ // Format: $--CUR,<Validity>,<DataSetNumber>,<LayerNumber>,<Depth>,<Direction>,<DirectionReference>,<Speed>,<ReferenceLayerDepth>,<Heading>,<HeadingReference>,<SpeedReference>,*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Validity = __NMEA0183_GetChar(&pStr);                                //*** Get validity of the data: a = valid, v = not valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DataSetNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get data set number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LayerNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** Get layer number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Depth = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);               //*** Get current depth in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Direction = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get current direction in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionReference = __NMEA0183_GetChar(&pStr);                      //*** Get direction reference in use: t = true, r = relative
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Speed = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);               //*** Get current speed in knots
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ReferenceLayerDepth = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get reference layer depth in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Heading = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);             //*** Get heading in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingReference = __NMEA0183_GetChar(&pStr);                        //*** Get heading reference in use: t = true, m = magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedReference = __NMEA0183_GetChar(&pStr);                          //*** Get speed reference: b = bottom track, w = water track, p = positioning system
  if (*pStr == NMEA0183_FIELD_DELIMITER) ++pStr;                              // Parsing: an empty field after the last one is accepted
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_DBK) || defined(NMEA0183_DECODE_DBS) || defined(NMEA0183_DECODE_DBT)
//=============================================================================
// [STATIC] Process the DBK (Depth Below Keel), DBS (Depth Below Surface), or DBT (Depth Below Tranducer) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDBx(const char* pSentence, NMEA0183_DBxdata* pData)
{ // Format: $--DBx,<DepthFeet:d[.d][d][d]>,f,<DepthMeter:m[.m][m][m]>,M,<DepthMeter:f[.f][f][f]>,F*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Depth ---
  pData->DepthFeet = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);   //*** Get and save depth <d[.d][d][d]> (divide by 10^3 to get the real depth)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'f') return ERR__PARSE_ERROR;                          // Parsing: Should be 'f'
  ++pStr;
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DepthMeter = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);  //*** Get and save depth <m[.m][m][m]> (divide by 10^3 to get the real depth)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                          // Parsing: Should be 'M'
  ++pStr;
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DepthFathom = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** Get and save depth <f[.f][f][f]> (divide by 10^3 to get the real depth)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'F') return ERR__PARSE_ERROR;                          // Parsing: Should be 'F'
  ++pStr;

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DCN
//=============================================================================
// [STATIC] Process the DCN (Decca Position) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDCN(const char* pSentence, NMEA0183_DCNdata* pData)
{ // Format: $--DCN,<ChainID:xx>,<RedZone:cc>,<RedLOP:x.x>,<RedStatus:A/V>,<GreenZone:cc>,<GreenLOP:x.x>,<GreenStatus:A/V>,<PurpleZone:cc>,<PurpleLOP:x.x>,<PurpleStatus:A/V>,<RedNav:A/V>,<GreenNav:A/V>,<PurpleNav:A/V>,<Uncertainty:x.x>,N,<FixBasis:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->ChainID, sizeof(pData->ChainID));       //*** decca chain identifier
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->RedZone, sizeof(pData->RedZone));       //*** red zone identifier, number-letter
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RedLOP = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);             //*** red line of position (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RedStatus = __NMEA0183_GetChar(&pStr);                              //*** status of the red master line: 'A' = valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->GreenZone, sizeof(pData->GreenZone));   //*** green zone identifier
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GreenLOP = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);           //*** green line of position (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GreenStatus = __NMEA0183_GetChar(&pStr);                            //*** status of the green line: 'A' = valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->PurpleZone, sizeof(pData->PurpleZone)); //*** purple zone identifier
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PurpleLOP = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);          //*** purple line of position (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PurpleStatus = __NMEA0183_GetChar(&pStr);                           //*** status of the purple line: 'A' = valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RedNavigationUse = __NMEA0183_GetChar(&pStr);                       //*** red line navigation use: 'A' = valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GreenNavigationUse = __NMEA0183_GetChar(&pStr);                     //*** green line navigation use: 'A' = valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PurpleNavigationUse = __NMEA0183_GetChar(&pStr);                    //*** purple line navigation use: 'A' = valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Uncertainty = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);        //*** position uncertainty in nautical miles (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FixDataBasis = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** fix data basis: 1 = normal pattern, 2 = lane identification pattern, 3 = lane identification transmissions
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DDC
//=============================================================================
// [STATIC] Process the DDC (Display Dimming Control) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDDC(const char* pSentence, NMEA0183_DDCdata* pData)
{ // Format: $--DDC,<Preset:a>,<Brightness:xx>,<Palette:a>,<Flag:R/C>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Preset = __NMEA0183_GetChar(&pStr);                        //*** 'D' = day, 'K' = dusk, 'N' = night, 'O' = backlight off
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Brightness = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** brightness percentage (0 to 99)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Palette = __NMEA0183_GetChar(&pStr);                       //*** color palette: same letters as the preset
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                    //*** 'R' = report of the current settings, 'C' = command to change them
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DLM
//=============================================================================
// [STATIC] Process the DLM (Data Link Management Slot Allocations for Base Station Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDLM(const char* pSentence, NMEA0183_DLMdata* pData)
{ // Format: $--DLM,<Record:x>,<Channel:A/B>[,<Ownership:L/R/C>,<StartSlot:x.x>,<Slots:x>,<Timeout:x>,<Increment:x.x>]x4*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->RecordNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** sequence number (0 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel = __NMEA0183_GetChar(&pStr);                                //*** AIS channel: 'A' or 'B'
  pData->ReservationCount = 0;
  while ((*pStr == NMEA0183_FIELD_DELIMITER) && (pData->ReservationCount < NMEA0183_DLM_RESERVATION_MAX_COUNT)) // Reservations of 5 fields
  {
    NMEA0183_DLMreservation* pReservation = &pData->Reservations[pData->ReservationCount];
    ++pStr;
    pReservation->Ownership = __NMEA0183_GetChar(&pStr);                     //*** ownership
    NMEA0183_CHECK_FIELD_DELIMITER;
    pReservation->StartSlot = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** start slot
    NMEA0183_CHECK_FIELD_DELIMITER;
    pReservation->SlotCount = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** count of slots
    NMEA0183_CHECK_FIELD_DELIMITER;
    pReservation->Timeout = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);    //*** time out
    NMEA0183_CHECK_FIELD_DELIMITER;
    pReservation->Increment = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** increment
    ++pData->ReservationCount;
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DOR
//=============================================================================
// [STATIC] Process the DOR (Door Status Detection) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDOR(const char* pSentence, NMEA0183_DORdata* pData)
{ // Format: $--DOR,<Type:a>,<hhmmss>,<System:aa>,<Division1:aa>,<Division2:xxx>,<Door:xxx>,<Status:a>,<Switch:a>,<Text:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MessageType = __NMEA0183_GetChar(&pStr);                          //*** 'E' = single door, 'F' = fault, 'S' = section of doors
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                        //*** UTC of the event
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->System, sizeof(pData->System));       //*** system indicator
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Division1, sizeof(pData->Division1)); //*** division indicator 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Division2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** division indicator 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DoorNumber = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** door number, or count of activated doors
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                               //*** 'O' = open, 'C' = closed, 'X' = fault
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SwitchSetting = __NMEA0183_GetChar(&pStr);                        //*** 'O' = harbour mode (allowed open), 'C' = sea mode (ordered closed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Text, sizeof(pData->Text));           //*** description
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DPT
//=============================================================================
// [STATIC] Process the DPT (Depth) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDPT(const char* pSentence, NMEA0183_DPTdata* pData)
{ // Format: $--DPT,<WaterDepth:m[.m][m][m]>,<OffsetTrans:(-)o[.o][o]>,<RangeScale:r[.r][r]>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Water Depth ---
  pData->DepthMeter = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);   //*** Get and save water depth <m[.m][m][m]> (divide by 10^3 to get the real depth)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Offset from Transducer ---
  if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER))
  {
    pData->OffsetTrans = (int16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get and save offset from transducer <(-)o[.o][o]> (divide by 10^2 to get the real offset)
  }
  else pData->OffsetTrans = 0;                                         // If no offset, in this case, the depth offset will always be zero (see NMEA-0183-Information-sheet-issue-4-1-1)
  if (*pStr == NMEA0183_FIELD_DELIMITER) ++pStr;                       // Parsing: Skip ','

  if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER))
  {
    //--- Get Maximum range scale in use (if available) ---
    pData->RangeScale = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save maximum range scale in use <r[.r][r]>
  }
  else pData->RangeScale = NMEA0183_NO_VALUE;

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DRU
//=============================================================================
// [STATIC] Process the DRU (Dual Doppler Auxiliary Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDRU(const char* pSentence, NMEA0183_DRUdata* pData)
{ // Format: $--DRU,<Depth:x.x>,<DepthStatus:A/V>,<TurnRate:x.x>,<TurnStatus:A/V>,<Shaft:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Depth = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                               //*** depth, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DepthStatus = __NMEA0183_GetChar(&pStr);                                             //*** status of the depth
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnRate = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);      //*** rate of turn, degrees per minute, negative = port (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnStatus = __NMEA0183_GetChar(&pStr);                                              //*** status of the rate of turn
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ShaftRotation = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** propeller shaft rotation, percent of the maximum, negative = astern (divide by 10^2)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DSC
//=============================================================================
// [STATIC] Process the DSC (Digital Selective Calling Information) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDSC(const char* pSentence, NMEA0183_DSCdata* pData)
{ // Format: $--DSC,<FormatSpecifier:xx>,<Address:xxxxxxxxxx>,<Category:xx>,<Nature:xx>,<CommType:xx>,<Position:x.x>,<Time:x.x>,<DistressMMSI:xxxxxxxxxx>,<DistressNature:xx>,<Ack:R/B/S>,<Expansion:E>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->FormatSpecifier = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** format specifier
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Address, sizeof(pData->Address));           //*** MMSI of the station (a 0 is added after the 9 digits) or coded geographic area
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Category = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** category
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Nature = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                  //*** nature of distress (distress calls) or first telecommand
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CommunicationType = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** type of communication (distress calls) or second telecommand
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Position, sizeof(pData->Position));         //*** latitude and longitude (10 digits, M.493 8.1.2) or channel / frequency (6 or 12 digits)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->TimeOrPhone, sizeof(pData->TimeOrPhone));   //*** UTC of the position (hhmm) or telephone number (16 digits maximum)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->DistressMMSI, sizeof(pData->DistressMMSI)); //*** MMSI of the ship in distress (distress acknowledgements and relays)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DistressNature = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** nature of the distress (distress acknowledgements and relays)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Acknowledgement = __NMEA0183_GetChar(&pStr);                            //*** 'R' = acknowledge request, 'B' = acknowledgement, 'S' = end of sequence
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Expansion = __NMEA0183_GetChar(&pStr);                                  //*** 'E' if a DSE sentence follows, ' ' else
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DSE
//=============================================================================
// [STATIC] Process the DSE (Expanded Digital Selective Calling) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDSE(const char* pSentence, NMEA0183_DSEdata* pData)
{ // Format: $--DSE,<Total:x>,<Number:x>,<Flag:Q/R/A>,<MMSI:xxxxxxxxxx>[,<Code:xx>,<Data:c--c>][...]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                          //*** total number of sentences of the message (1 and more)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                          //*** sentence number (1 and more)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Flag = __NMEA0183_GetChar(&pStr);                                                                       //*** 'Q' = query, 'R' = reply, 'A' = automatic
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->MMSI, sizeof(pData->MMSI));                                                 //*** vessel MMSI, as in the associated sentence
  const eERRORRESULT Error = __NMEA0183_GetDSCdataSets(&pStr, &pData->DataSets[0], &pData->DataSetsCount, NULL); //*** data sets
  if (Error != ERR_OK) return Error;
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DSI
//=============================================================================
// [STATIC] Process the DSI (DSC Transponder Initialize) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDSI(const char* pSentence, NMEA0183_DSIdata* pData)
{ // Format: $--DSI,<Total:x>,<Number:x>,<MMSI:xxxxxxxxxx>,<Course:xxx>,<VesselType:xx>,<Area:x--x>[,<Code:xx>,<Data:c--c>][...],<Expansion:E>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                                       //*** total number of sentences of the message
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                                       //*** sentence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->MMSI, sizeof(pData->MMSI));                                                              //*** MMSI of the station to call, empty for a call by area
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Course = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                                              //*** course of the vessels addressed, degrees True
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VesselType = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                                           //*** type of the vessels addressed
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Area, sizeof(pData->Area));                                                              //*** geographic area addressed, coded as ITU-R M.825
  const eERRORRESULT Error = __NMEA0183_GetDSCdataSets(&pStr, &pData->DataSets[0], &pData->DataSetsCount, &pData->Expansion); //*** data sets
  if (Error != ERR_OK) return Error;
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DSR
//=============================================================================
// [STATIC] Process the DSR (DSC Transponder Response) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDSR(const char* pSentence, NMEA0183_DSRdata* pData)
{ // Format: $--DSR,<Total:x>,<Number:x>,<MMSI:xxxxxxxxxx>[,<Code:xx>,<Data:c--c>][...],<Expansion:E>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                                       //*** total number of sentences of the message
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                                       //*** sentence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->MMSI, sizeof(pData->MMSI));                                                              //*** MMSI of the station responding
  const eERRORRESULT Error = __NMEA0183_GetDSCdataSets(&pStr, &pData->DataSets[0], &pData->DataSetsCount, &pData->Expansion); //*** data sets
  if (Error != ERR_OK) return Error;
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_DTM
//=============================================================================
// [STATIC] Process the DTM (Datum Reference) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessDTM(const char* pSentence, NMEA0183_DTMdata* pData)
{ // Format: $--DTM,<LocalDatum:ccc>,<Subdivision:a>,<LatOffset:x.x>,<N/S>,<LonOffset:x.x>,<E/W>,<AltOffset:x.x>,<RefDatum:ccc>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->LocalDatum, sizeof(pData->LocalDatum));          //*** Get the local datum code
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LocalDatumSubdivision = __NMEA0183_GetChar(&pStr);                           //*** Get the local datum subdivision code
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LatitudeOffset = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 7);              //*** Get the latitude offset in minutes (divide by 10^7 to get the real offset)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LatitudeDirection = __NMEA0183_GetChar(&pStr);                               //*** Get the latitude offset direction <N/S>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LongitudeOffset = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 7);             //*** Get the longitude offset in minutes (divide by 10^7 to get the real offset)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LongitudeDirection = __NMEA0183_GetChar(&pStr);                              //*** Get the longitude offset direction <E/W>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AltitudeOffset = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the altitude offset in meters (divide by 10^2 to get the real offset)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->ReferenceDatum, sizeof(pData->ReferenceDatum));  //*** Get the reference datum code
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_EVE
//=============================================================================
// [STATIC] Process the EVE (General Event Message) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessEVE(const char* pSentence, NMEA0183_EVEdata* pData)
{ // Format: $--EVE,<hhmmss>,<Tag:c--c>,<Text:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                    //*** UTC of the event
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->TagCode, sizeof(pData->TagCode)); //*** tag code of the source
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Text, sizeof(pData->Text));       //*** event text
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_FIR
//=============================================================================
// [STATIC] Process the FIR (Fire Detection) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessFIR(const char* pSentence, NMEA0183_FIRdata* pData)
{ // Format: $--FIR,<Type:a>,<hhmmss>,<System:aa>,<Division1:aa>,<Division2:xxx>,<Detector:xxx>,<Condition:a>,<AckState:a>,<Text:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MessageType = __NMEA0183_GetChar(&pStr);                          //*** 'E' = event (fire alarm), 'F' = fault, 'D' = disablement
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                        //*** UTC of the event
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->System, sizeof(pData->System));       //*** type of detector
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Division1, sizeof(pData->Division1)); //*** division indicator 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Division2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** division indicator 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DetectorNumber = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);   //*** detector number, or count of activated detectors
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Condition = __NMEA0183_GetChar(&pStr);                            //*** 'A' = activation, 'V' = non-activation, 'X' = unknown
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AckState = __NMEA0183_GetChar(&pStr);                             //*** 'A' = acknowledged, 'V' = not acknowledged
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Text, sizeof(pData->Text));           //*** description
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_FSI
//=============================================================================
// [STATIC] Process the FSI (Frequency Set Information) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessFSI(const char* pSentence, NMEA0183_FSIdata* pData)
{ // Format: $--FSI,<TxFreq:tttttt>,<RxFreq:rrrrrr>,<Mode:d/e/m/o/q/s/t/w/x/{/|>,<PowerLevel:0/1..9>[,<Status:R/C>]*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Tx Frequency ---
  pData->TxFrequency = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** Get and save transmitting frequency <tttttt>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Rx Frequency ---
  pData->RxFrequency = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** Get and save receiving frequency <rrrrrr>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Mode of Operation ---
  pData->Mode = __NMEA0183_GetChar(&pStr);                            //*** Get mode of Operation
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Power Level ---
  pData->PowerLevel = __NMEA0183_GetChar(&pStr);                      //*** Get power level: '0' = Standby ; '1' = Lowest ; ... ; '9' = Highest
  NMEA0183_GET_OPTIONAL_CHAR(pData->Status);                          //*** Get the sentence status flag <R/C> (IEC 61162-1 2010 and later, if available)

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GBS
//=============================================================================
// [STATIC] Process the GBS (GNSS Satellite Fault Detection) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGBS(const char* pSentence, NMEA0183_GBSdata* pData)
{ // Format: $--GBS,<hhmmss.zzz>,<ErrLat:x.x>,<ErrLon:x.x>,<ErrAlt:x.x>,<FailedSat:xx>,<Probability:x.x>,<Bias:x.x>,<BiasStdDev:x.x>[,<SystemID:h>,<SignalID:h>]*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time
  pData->ErrorLatitude  = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);             //*** Get the expected error in latitude (divide by 10^3 to get the real error)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ErrorLongitude = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);             //*** Get the expected error in longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ErrorAltitude  = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);             //*** Get the expected error in altitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FailedSatelliteID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** Get the ID of the most likely failed satellite
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MissedProbability = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);          //*** Get the probability of missed detection
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->EstimatedBias = __NMEA0183_StringToSigned(&pStr, 3, NMEA0183_NO_VALUE_S32); //*** Get the estimate of the bias
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BiasStdDev = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                 //*** Get the standard deviation of the bias estimate

  pData->SystemID = 0xFF;                                                            // No system ID and signal ID for now
  pData->SignalID = 0xFF;
  if (*pStr == NMEA0183_FIELD_DELIMITER)                                             // NMEA 4.10 and later
  {
    ++pStr;                                                                          // Parsing: Skip ','
    pData->SystemID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1);                 //*** Get the GNSS system ID <h>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SignalID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1);                 //*** Get the GNSS signal ID <h>
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GFA
//=============================================================================
// [STATIC] Process the GFA (GNSS Fix Accuracy and Integrity) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGFA(const char* pSentence, NMEA0183_GFAdata* pData)
{ // Format: $--GFA,<hhmmss.ss>,<HPL:x.x>,<VPL:x.x>,<StdMajor:x.x>,<StdMinor:x.x>,<Orientation:x.x>,<StdAltitude:x.x>,<SAL:x.x>,<Integrity:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                 //*** UTC of the GGA or GNS fix
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HorizontalProtectionLevel = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** hPL, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VerticalProtectionLevel = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);   //*** vPL, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevSemiMajor = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** standard deviation of the semi-major axis of the error ellipse, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevSemiMinor = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** standard deviation of the semi-minor axis, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Orientation = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);               //*** orientation of the semi-major axis, degrees True (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevAltitude = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** standard deviation of the altitude, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SelectedAccuracy = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);          //*** selected accuracy level, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Integrity, sizeof(pData->Integrity));          //*** one character by integrity source (RAIM, SBAS, Galileo): 'V' = not in use, 'S' = safe, 'C' = caution, 'U' = unsafe
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GGA
//=============================================================================
// [STATIC] Process the GGA (Global positioning system fixed data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGGA(const char* pSentence, NMEA0183_GGAdata* pData)
{ // Format: $--GGA,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<GPSquality:0/1/2/3/4/5/6/7/8>,<SatUsed:ss>,<HDOP:h.h(h)>,<Altitude:(-)aaa.a[a]>,M,<GeoidSep:(-)gg.g[g]>,M,<AgeDiff:cc.c[c]>,<DiffRef:rrrr>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Time ---
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;            //*** Get time

  //--- Get Latitude and Longitude ---
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude

  //--- Get GPS Quality Indicator ---
  pData->GPSquality = __NMEA0183_GetChar(&pStr);                                                //*** Get GPS quality indicator <0/1/2/3/4/5/6/7/8>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Satellite Used ---
  pData->SatellitesUsed = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                         //*** Get and save satellite used <ss>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get HDOP ---
  pData->HDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                  //*** Get and save HDOP <h.h(h)> (divide by 100 to get the real HDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Altitude ---
  pData->Altitude = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);                 //*** Get and save altitude <(-)aaa.a[a]> (divide by 10^2 to get the real altitude)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == 'M') ++pStr;                                                                     // Parsing: Skip 'M' (the unit is empty when there is no fix)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Geoid Separation ---
  pData->GeoidSeparation = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);          //*** Get and save geoid separation <(-)gg.g[g]> (divide by 10^2 to get the real geoid separation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == 'M') ++pStr;                                                                     // Parsing: Skip 'M' (the unit is empty when there is no fix)

  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    //--- Get Age of differential GPS data (if available) ---
    ++pStr;                                                                                     // Parsing: Skip ','
    pData->AgeOfDiffCorr = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                       //*** Get age of differential GPS data <cc.c[c]> (divide by 10^2 to get the real age of differential GPS data)

    if (*pStr == NMEA0183_FIELD_DELIMITER)
    {
      //--- Get Differential reference station ID (if available) ---
      ++pStr;                                                                                   // Parsing: Skip ','
      pData->DiffRefStationID = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                  //*** Get and save differential reference station ID <rrrr>
    }
    else pData->DiffRefStationID = (uint16_t)NMEA0183_NO_VALUE;                                 //*** Set age of differential GPS data not specified
  }
  else                                                                                          //*** Set age of differential GPS data and reference station not specified
  {
    pData->AgeOfDiffCorr    = (uint16_t)NMEA0183_NO_VALUE;
    pData->DiffRefStationID = (uint16_t)NMEA0183_NO_VALUE;
  }

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GLC
//=============================================================================
// [STATIC] Process the GLC (Geographic Position, Loran-C) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGLC(const char* pSentence, NMEA0183_GLCdata* pData)
{ // Format: $--GLC,<GRI:xxxx>,<MasterTOA:x.x>,<Status:A/B/C/S>[,<TD:x.x>,<Status:A/B/C/S>]x5*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->GRI = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** group repetition interval, tens of microseconds
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MasterTOA = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** time of arrival of the master, microseconds (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MasterStatus = __NMEA0183_GetChar(&pStr);                  //*** status of the master
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD1 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** time difference 1, microseconds (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD1status = __NMEA0183_GetChar(&pStr);                     //*** status of TD1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD2 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** time difference 2 (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD2status = __NMEA0183_GetChar(&pStr);                     //*** status of TD2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD3 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** time difference 3 (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD3status = __NMEA0183_GetChar(&pStr);                     //*** status of TD3
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD4 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** time difference 4 (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD4status = __NMEA0183_GetChar(&pStr);                     //*** status of TD4
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD5 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** time difference 5 (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD5status = __NMEA0183_GetChar(&pStr);                     //*** status of TD5
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GLL
//=============================================================================
// [STATIC] Process the GLL (Geographic Position - Latitude/Longitude) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGLL(const char* pSentence, NMEA0183_GLLdata* pData)
{ // Format: $--GLL,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<hhmmss.zzz>,<Status:A/V>,<FAA:A/D/E/M/S/N>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Latitude and Longitude ---
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude

  //--- Get Time ---
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;            //*** Get time

  //--- Get Status ---
  pData->Status = __NMEA0183_GetChar(&pStr);                                                    //*** Get status: A=Active=Good ; V=Void=NotGood

  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode); //*** Get FAA mode (if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GMP
//=============================================================================
// [STATIC] Process the GMP (GNSS Map Projection Fix Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGMP(const char* pSentence, NMEA0183_GMPdata* pData)
{ // Format: $--GMP,<hhmmss.zzz>,<Projection:c--c>,<Zone:c--c>,<X:x.x>,<Y:x.x>,<Mode:c--c>,<Satellites:xx>,<HDOP:x.x>,<Altitude:x.x>,<Separation:x.x>,<DiffAge:x.x>,<DiffStation:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                               //*** UTC of the position
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Projection, sizeof(pData->Projection));                      //*** map projection: 'UTM' or 'LOC' (local)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->MapZone, sizeof(pData->MapZone));                            //*** map projection zone
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->X = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);                 //*** X (northern) component of the grid coordinates (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Y = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);                 //*** Y (eastern) component of the grid coordinates (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Mode, sizeof(pData->Mode));                                  //*** mode indicator, one character by system (GPS, GLONASS, others)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SatellitesInUse = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                          //*** total number of satellites in use
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                    //*** HDOP (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Altitude = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);          //*** antenna altitude above mean sea level, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GeoidalSeparation = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** geoidal separation, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DiffAge = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                 //*** age of the differential data, seconds (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DiffStation = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                             //*** differential reference station ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GNS
//=============================================================================
// [STATIC] Process the GNS (GNSS Fix Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGNS(const char* pSentence, NMEA0183_GNSdata* pData)
{ // Format: $--GNS,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<Mode:c--c>,<SatUsed:ss>,<HDOP:h.h>,<Altitude:(-)aaa.a>,<GeoidSep:(-)gg.g>,<AgeDiff:cc.c>,<DiffRef:rrrr>[,<NavStatus:S/C/U/V>]*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;            //*** Get time
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude
  __NMEA0183_GetString(&pStr, pData->ModeIndicator, sizeof(pData->ModeIndicator));              //*** Get the mode indicators
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SatellitesUsed = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                         //*** Get the number of satellites used <ss>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                  //*** Get HDOP <h.h> (divide by 100 to get the real HDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Altitude = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);                 //*** Get altitude <(-)aaa.a> (divide by 10^2 to get the real altitude)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GeoidSeparation = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);          //*** Get geoid separation <(-)gg.g> (divide by 10^2 to get the real geoid separation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AgeOfDiffCorr = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                         //*** Get age of differential data <cc.c> (divide by 10^2 to get the real age)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DiffRefStationID = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                      //*** Get differential reference station ID <rrrr>
  NMEA0183_GET_OPTIONAL_CHAR(pData->NavigationStatus);                                          //*** Get navigational status (NMEA 4.1 and later, if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GRS
//=============================================================================
// [STATIC] Process the GRS (GNSS Range Residuals) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGRS(const char* pSentence, NMEA0183_GRSdata* pData)
{ // Format: $--GRS,<hhmmss.zzz>,<Mode:0/1>,<Res1:x.x>,...,<Res12:x.x>[,<SystemID:h>,<SignalID:h>]*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time
  pData->Mode = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                        //*** Get the mode <0/1>
  for (size_t z = 0; z < NMEA0183_GRS_RESIDUAL_COUNT; ++z)
  {
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->Residual[z] = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the range residual (divide by 10^2 to get the real residual)
  }

  pData->SystemID = 0xFF;                                                            // No system ID and signal ID for now
  pData->SignalID = 0xFF;
  if (*pStr == NMEA0183_FIELD_DELIMITER)                                             // NMEA 4.10 and later
  {
    ++pStr;                                                                          // Parsing: Skip ','
    pData->SystemID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1);                 //*** Get the GNSS system ID <h>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SignalID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1);                 //*** Get the GNSS signal ID <h>
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GSA
//=============================================================================
// [STATIC] Process the GSA (GNSS DOP and Active Satellites) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGSA(const char* pSentence, NMEA0183_GSAdata* pData)
{ // Format: $--GSA,<Mode1:A/M>,<Mode2:1/2/3>,[<Sat1:xx>],[<Sat2:xx>],[<Sat3:xx>],[<Sat4:xx>],[<Sat5:xx>],[<Sat6:xx>],[<Sat7:xx>],[<Sat8:xx>],[<Sat9:xx>],[<Sat10:xx>],[<Sat11:xx>],[<Sat12:xx>],<PDOP:p.p>,<HDOP:h.h>,<VDOP:v.v>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Mode 1 ---
  pData->Mode1 = __NMEA0183_GetChar(&pStr);                                   //*** Get mode <A/M>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Mode 2 ---
  pData->Mode2 = __NMEA0183_GetChar(&pStr);                                   //*** Get mode <1/2/3>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Satellite IDs ---
  for (size_t zSat = 0; zSat < NMEA0183_SATELLITE_ID_COUNT; ++zSat)
  {
    //--- Get Satellite ID ---
    pData->SatelliteIDs[zSat] = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save satellite ID <xx>
    NMEA0183_CHECK_FIELD_DELIMITER;
  }

  //--- Get DOPs ---
  pData->PDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get PDOP <p.p> (divide by 100 to get the real PDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get HDOP <h.h> (divide by 100 to get the real HDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get VDOP <v.v> (divide by 100 to get the real VDOP)

  //--- Get System ID (NMEA 4.10 and later, if available) ---
  pData->SystemID = 0xFF;
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;                                                                   // Parsing: Skip ','
    pData->SystemID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1);          //*** Get and save the system ID <h>
  }

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GST
//=============================================================================
// [STATIC] Process the GST (GNSS Pseudorange Error Statistics) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGST(const char* pSentence, NMEA0183_GSTdata* pData)
{ // Format: $--GST,<hhmmss.zzz>,<RMS:x.x>,<StdDevMajor:x.x>,<StdDevMinor:x.x>,<Orientation:x.x>,<StdDevLat:x.x>,<StdDevLon:x.x>,<StdDevAlt:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time
  pData->TotalRMS             = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** Get the RMS value of the standard deviation of the range inputs (divide by 10^3 to get the real value)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevSemiMajor      = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** Get the standard deviation of semi-major axis
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevSemiMinor      = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** Get the standard deviation of semi-minor axis
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OrientationSemiMajor = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get the orientation of semi-major axis (divide by 10^2 to get the real value)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevLatitude       = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** Get the standard deviation of latitude error
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevLongitude      = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** Get the standard deviation of longitude error
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevAltitude       = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);       //*** Get the standard deviation of altitude error
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GSV
//=============================================================================
// [STATIC] Process the GSV (GNSS Satellites in View) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGSV(const char* pSentence, NMEA0183_GSVdata* pData)
{ // Format: $--GSV,<Total:t>,<Curr:c>,<SatCount:ss>,<SV1:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>[,<SV2:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SV3:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>][,<SV4:<SatNum:nn>,<Elev:ee>,<Azim:aaa>,<SNR:rr>>],<Text>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get message informations ---
  pData->TotalSentence  = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);               //*** Get and save total sentence <t>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);               //*** Get and save sequence number <c>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TotalSatellite = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);               //*** Get and save total satellite <ss>

  size_t zSat = 0;
  pData->SignalID = 0xFF;                                                             // No signal ID for now
  while ((zSat < NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES) && (*pStr == NMEA0183_FIELD_DELIMITER))
  {
    ++pStr;                                                                           // Parsing: Skip ','
    //--- Get Satellite informations ---
    pData->SatView[zSat].SatelliteID =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save satellite ID <nn>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SatView[zSat].Elevation   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save elevation <ee>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SatView[zSat].Azimuth     = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save azimuth <aaa>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SatView[zSat].SNR         =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save SNR <rr>
    ++zSat;
    if (*pStr == NMEA0183_FIELD_DELIMITER)                                            // Another field: a satellite or the signal ID (NMEA 4.10 and later) that is the last field
    {
      const char* pNext = pStr + 1;
      while ((*pNext != NMEA0183_FIELD_DELIMITER) && (*pNext != NMEA0183_CHECKSUM_DELIMITER) && (*pNext != '\0')) ++pNext;
      if (*pNext != NMEA0183_FIELD_DELIMITER)                                         // The next field is the last: it is the signal ID
      {
        ++pStr;                                                                       // Parsing: Skip ','
        pData->SignalID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1);              //*** Get and save the signal ID <h>
        break;
      }
    }
  }
  for (size_t z = zSat; z < NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES; ++z)
    memset(&pData->SatView[z], 0xFF, sizeof(NMEA0183_SatelliteView));                 // Clear data of satellite in view not setted

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_GTD
//=============================================================================
// [STATIC] Process the GTD (Geographic Position in Loran-C Time Differences) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGTD(const char* pSentence, NMEA0183_GTDdata* pData)
{ // Format: $--GTD,<TD1:x.x>,<TD2:x.x>,<TD3:x.x>,<TD4:x.x>,<TD5:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TD1 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** time difference 1, microseconds (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD2 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** time difference 2 (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD3 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** time difference 3 (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD4 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** time difference 4 (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TD5 = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** time difference 5 (divide by 10^3)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_GXA) || defined(NMEA0183_DECODE_GXF) || defined(NMEA0183_DECODE_GXP)
//=============================================================================
// [STATIC] Process the GXA or GXF or GXP (Position Fix of a Transit Receiver) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGXx(const char* pSentence, NMEA0183_GXxdata* pData)
{ // Format: $--GXA,<hhmmss.zzz>,<Latitude>,<N/S>,<Longitude>,<E/W>,<WaypointID>,<Satellite:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                                  //*** UTC of the position fix
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** latitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));                         //*** waypoint ID
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SatelliteNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                             //*** transit satellite number
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HBT
//=============================================================================
// [STATIC] Process the HBT (Heartbeat Supervision) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHBT(const char* pSentence, NMEA0183_HBTdata* pData)
{ // Format: $--HBT,<Interval:x.x>,<Status:A/V>,<SeqID:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Interval = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 1);    //*** configured repeat interval, seconds (divide by 10^1)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                          //*** 'A' = normal operation, 'V' = not
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** sequential sentence identifier (0 to 9)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HCC
//=============================================================================
// [STATIC] Process the HCC (Compass Heading) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHCC(const char* pSentence, NMEA0183_HCCdata* pData)
{ // Format: $--HCC,<Heading:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Heading = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** compass heading, degrees (divide by 10^2)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HCD
//=============================================================================
// [STATIC] Process the HCD (Heading and Deviation) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHCD(const char* pSentence, NMEA0183_HCDdata* pData)
{ // Format: $--HCD,<Magnetic:x.x>,M,<Compass:x.x>,H,<Deviation:x.x>,<E/W>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->HeadingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** magnetic heading, degrees (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingCompass = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** compass heading, degrees (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('H');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Deviation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** magnetic variation (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Deviation.Direction = __NMEA0183_GetChar(&pStr);                 //*** direction E/W
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HDG
//=============================================================================
// [STATIC] Process the HDG (Heading - Deviation and Variation) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHDG(const char* pSentence, NMEA0183_HDGdata* pData)
{ // Format: $--HDG,<Heading:hh.h[h]>,<MagDev:dd.d[d]>,<E/W>,<MagVar:vv.v[v]>,<E/W>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Heading ---
  pData->Heading = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);         //*** Get and save heading <hh.h[h]> (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Magnetic Deviation ---
  pData->Deviation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get track <dd.d[d]> (divide by 10^2 to get the real magnetic deviation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Deviation.Direction = __NMEA0183_GetChar(&pStr);                 //*** Get magnetic deviation direction <E/W>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Magnetic Variation ---
  pData->Variation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get track <vv.v[v]> (divide by 10^2 to get the real magnetic variation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Variation.Direction = __NMEA0183_GetChar(&pStr);                 //*** Get magnetic variation direction <E/W>

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HDM
//=============================================================================
// [STATIC] Process the HDM (Heading - Magnetic) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHDM(const char* pSentence, NMEA0183_HDMdata* pData)
{ // Format: $--HDM,<Heading:hh.h[h]>,M,<E/W>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Heading ---
  pData->Heading = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get and save heading <hh.h[h]> (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                      // Parsing: Should be 'M'
  ++pStr;

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HDT
//=============================================================================
// [STATIC] Process the HDT (Heading - True) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHDT(const char* pSentence, NMEA0183_HDTdata* pData)
{ // Format: $--HDT,<Heading:hh.h[h]>,T,<E/W>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Heading ---
  pData->Heading = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get and save heading <hh.h[h]> (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR;                      // Parsing: Should be 'T'
  ++pStr;

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HMR
//=============================================================================
// [STATIC] Process the HMR (Heading - Monitor Receive) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHMR(const char* pSentence, NMEA0183_HMRdata* pData)
{ // Format: $--HMR,<Sensor1ID>,<Sensor2ID>,<DifferenceLimit>,<ActualDifference>,<WarningFlag>,<Reading1>,<Status1>,<Type1>,<Deviation1>,<DeviationDirection1>,<Reading2>,<Status2>,<Type2>,<Deviation2>,<DeviationDirection2>,<Variation>,<VariationDirection>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->Sensor1ID, sizeof(pData->Sensor1ID)); //*** Get heading sensor 1 id
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Sensor2ID, sizeof(pData->Sensor2ID)); //*** Get heading sensor 2 id
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DifferenceLimit = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get difference limit setting in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ActualDifference = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get actual heading sensor difference in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WarningFlag = __NMEA0183_GetChar(&pStr);                          //*** Get warning flag: a = difference within the set limit, v = difference exceeds the set limit
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Reading1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);         //*** Get heading reading of the sensor 1 in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status1 = __NMEA0183_GetChar(&pStr);                              //*** Get status of the sensor 1: a = data valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Type1 = __NMEA0183_GetChar(&pStr);                                //*** Get sensor 1 type: t = true, m = magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Deviation1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get deviation of the sensor 1 in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DeviationDirection1 = __NMEA0183_GetChar(&pStr);                  //*** Get deviation direction of the sensor 1: e or w
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Reading2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);         //*** Get heading reading of the sensor 2 in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status2 = __NMEA0183_GetChar(&pStr);                              //*** Get status of the sensor 2: a = data valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Type2 = __NMEA0183_GetChar(&pStr);                                //*** Get sensor 2 type: t = true, m = magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Deviation2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get deviation of the sensor 2 in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DeviationDirection2 = __NMEA0183_GetChar(&pStr);                  //*** Get deviation direction of the sensor 2: e or w
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Variation = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);        //*** Get variation in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VariationDirection = __NMEA0183_GetChar(&pStr);                   //*** Get variation direction: e or w
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HMS
//=============================================================================
// [STATIC] Process the HMS (Heading - Monitor Set) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHMS(const char* pSentence, NMEA0183_HMSdata* pData)
{ // Format: $--HMS,<Sensor1ID>,<Sensor2ID>,<MaximumDifference>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->Sensor1ID, sizeof(pData->Sensor1ID));  //*** Get heading sensor 1 id
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Sensor2ID, sizeof(pData->Sensor2ID));  //*** Get heading sensor 2 id
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MaximumDifference = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get maximum difference allowed between the sensors in degrees
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HSC
//=============================================================================
// [STATIC] Process the HSC (Heading Steering Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHSC(const char* pSentence, NMEA0183_HSCdata* pData)
{ // Format: $--HSC,<HeadingTrue:h.h>,T,<HeadingMag:h.h>,M[,<Status:R/C>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->HeadingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** Get the heading to steer, degrees True (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the heading to steer, degrees Magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_GET_OPTIONAL_CHAR(pData->Status);                              //*** Get the sentence status flag <R/C> (IEC 61162-1 2010 and later, if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HTC
//=============================================================================
// [STATIC] Process the HTC (Heading/Track Control Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHTC(const char* pSentence, NMEA0183_HTCdata* pData)
{ // Format: $--HTC,<Override>,<RudderAngle>,<RudderDirection>,<SteeringMode>,<TurnMode>,<RudderLimit>,<OffHeadingLimit>,<TurnRadius>,<TurnRate>,<HeadingToSteer>,<OffTrackLimit>,<Track>,<HeadingReference>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Override = __NMEA0183_GetChar(&pStr);                                     //*** Get override: a = in use, v = not in use
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RudderAngle = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get commanded rudder angle in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RudderDirection = __NMEA0183_GetChar(&pStr);                              //*** Get commanded rudder direction: l = port, r = starboard
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SteeringMode = __NMEA0183_GetChar(&pStr);                                 //*** Get selected steering mode: m = manual, s = stand-alone, h = heading control, t = track control, r = rudder control
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnMode = __NMEA0183_GetChar(&pStr);                                     //*** Get turn mode: r = radius controlled, t = turn rate controlled, n = turn is not controlled
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RudderLimit = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);              //*** Get commanded rudder limit in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffHeadingLimit = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);          //*** Get commanded off-heading limit in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnRadius = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);               //*** Get commanded radius of turn for heading changes in nautical miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnRate = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);    //*** Get commanded rate of turn for heading changes in degrees per minute
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingToSteer = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get commanded heading-to-steer in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffTrackLimit = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** Get commanded off-track limit in nautical miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Track = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                    //*** Get commanded track in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingReference = __NMEA0183_GetChar(&pStr);                             //*** Get heading reference in use: t = true, m = magnetic
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HTD
//=============================================================================
// [STATIC] Process the HTD (Heading/Track Control Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHTD(const char* pSentence, NMEA0183_HTDdata* pData)
{ // Format: $--HTD,<Override>,<RudderAngle>,<RudderDirection>,<SteeringMode>,<TurnMode>,<RudderLimit>,<OffHeadingLimit>,<TurnRadius>,<TurnRate>,<HeadingToSteer>,<OffTrackLimit>,<Track>,<HeadingReference>,<RudderStatus>,<OffHeadingStatus>,<OffTrackStatus>,<VesselHeading>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Override = __NMEA0183_GetChar(&pStr);                                     //*** Get override: a = in use, v = not in use
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RudderAngle = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get commanded rudder angle in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RudderDirection = __NMEA0183_GetChar(&pStr);                              //*** Get commanded rudder direction: l = port, r = starboard
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SteeringMode = __NMEA0183_GetChar(&pStr);                                 //*** Get selected steering mode: m = manual, s = stand-alone, h = heading control, t = track control, r = rudder control
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnMode = __NMEA0183_GetChar(&pStr);                                     //*** Get turn mode: r = radius controlled, t = turn rate controlled, n = turn is not controlled
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RudderLimit = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);              //*** Get commanded rudder limit in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffHeadingLimit = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);          //*** Get commanded off-heading limit in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnRadius = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);               //*** Get commanded radius of turn for heading changes in nautical miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TurnRate = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);    //*** Get commanded rate of turn for heading changes in degrees per minute
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingToSteer = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get commanded heading-to-steer in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffTrackLimit = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** Get commanded off-track limit in nautical miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Track = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                    //*** Get commanded track in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingReference = __NMEA0183_GetChar(&pStr);                             //*** Get heading reference in use: t = true, m = magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RudderStatus = __NMEA0183_GetChar(&pStr);                                 //*** Get rudder status: a = within limits, v = limit reached or exceeded
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffHeadingStatus = __NMEA0183_GetChar(&pStr);                             //*** Get off-heading status: a = within limits, v = limit reached or exceeded
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OffTrackStatus = __NMEA0183_GetChar(&pStr);                               //*** Get off-track status: a = within limits, v = limit reached or exceeded
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VesselHeading = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** Get vessel heading in degrees
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_HVD) || defined(NMEA0183_DECODE_HVM)
//=============================================================================
// [STATIC] Process the HVD or HVM (Magnetic Variation) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHVx(const char* pSentence, NMEA0183_HVxdata* pData)
{ // Format: $--HVx,<Variation:x.x>,<E/W>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Variation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** magnetic variation (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Variation.Direction = __NMEA0183_GetChar(&pStr);                 //*** direction E/W
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_IMA
//=============================================================================
// [STATIC] Process the IMA (Vessel Identification) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessIMA(const char* pSentence, NMEA0183_IMAdata* pData)
{ // Format: $--IMA,<Name:c--c>,<CallSign:c--c>,<Latitude:llll.ll>,<N/S>,<Longitude:yyyyy.yy>,<E/W>,<HeadingTrue:x.x>,T,<HeadingMag:x.x>,M,<Speed:x.x>,N*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->VesselName, sizeof(pData->VesselName));                         //*** vessel name (12 characters)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->CallSign, sizeof(pData->CallSign));                             //*** radio call sign
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** latitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                //*** heading, degrees True (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                            //*** heading, degrees Magnetic (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Speed = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                      //*** speed, knots (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_LCD
//=============================================================================
// [STATIC] Process the LCD (Loran-C Signal Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessLCD(const char* pSentence, NMEA0183_LCDdata* pData)
{ // Format: $--LCD,<GRI:xxxx>[,<SNR:xxx>,<ECD:xxx>]x6*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->GRI = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                            //*** group repetition interval, tens of microseconds
  NMEA0183_CHECK_FIELD_DELIMITER;
  for (size_t z = 0; z < NMEA0183_LORAN_STATIONS; ++z)                                   // Master then secondaries 1 to 5
  {
    if (z > 0) NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SNR[z] = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                       //*** signal to noise ratio
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->ECD[z] = (int16_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S16); //*** relative ECD
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_LR1
//=============================================================================
// [STATIC] Process the LR1 (Long-Range Reply with destination for function request "A") sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessLR1(const char* pSentence, NMEA0183_LR1data* pData)
{ // Format: $--LR1,<SequenceNumber>,<MMSIResponder>,<MMSIRequestor>,<ShipName>,<CallSign>,<IMOnumber>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** Get sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSIResponder = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** Get mmsi of the responder
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSIRequestor = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** Get mmsi of the requestor
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->ShipName, sizeof(pData->ShipName)); //*** Get ship name
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->CallSign, sizeof(pData->CallSign)); //*** Get call sign
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->IMOnumber = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** Get imo number
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_LR2
//=============================================================================
// [STATIC] Process the LR2 (Long-Range Reply for function requests "B", "C", "E" and "F") sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessLR2(const char* pSentence, NMEA0183_LR2data* pData)
{ // Format: $--LR2,<SequenceNumber>,<MMSIResponder>,<Date>,<Time>,<Latitude>,<N/S>,<Longitude>,<E/W>,<CourseTrue>,T,<SpeedKnots>,N*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                              //*** Get sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSIResponder = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                              //*** Get mmsi of the responder
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                       //*** Get date of the position
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                                  //*** Get utc of the position
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** Get latitude of the responder
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude of the responder
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CourseTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                 //*** Get course over ground in degrees true
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedKnots = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                 //*** Get speed over ground in knots
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_LR3
//=============================================================================
// [STATIC] Process the LR3 (Long-Range Reply for function request "I", "O", "P", "U" and "W") sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessLR3(const char* pSentence, NMEA0183_LR3data* pData)
{ // Format: $--LR3,<SequenceNumber>,<MMSIResponder>,<Destination>,<ETAdate>,<ETAtime>,<Draught>,<ShipCargo>,<ShipLength>,<ShipBreadth>,<ShipType>,<PersonsOnBoard>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSIResponder = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get mmsi of the responder
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Destination, sizeof(pData->Destination)); //*** Get voyage destination
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ETAdate = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);              //*** Get eta date
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->ETAtime);                         //*** Get eta time
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Draught = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);              //*** Get draught in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ShipCargo = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** Get ship and cargo
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ShipLength = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get ship length in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ShipBreadth = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);          //*** Get ship breadth in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ShipType = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);             //*** Get ship type
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PersonsOnBoard = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get persons on board
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_LRF
//=============================================================================
// [STATIC] Process the LRF (Long-Range Function) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessLRF(const char* pSentence, NMEA0183_LRFdata* pData)
{ // Format: $--LRF,<SequenceNumber>,<MMSIRequestor>,<NameOfRequestor>,<FunctionRequest>,<FunctionReplyStatus>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                        //*** Get sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSIRequestor = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                        //*** Get mmsi of the requestor
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->NameOfRequestor, sizeof(pData->NameOfRequestor));         //*** Get name of the requestor
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->FunctionRequest, sizeof(pData->FunctionRequest));         //*** Get function request
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->FunctionReplyStatus, sizeof(pData->FunctionReplyStatus)); //*** Get function reply status
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_LRI
//=============================================================================
// [STATIC] Process the LRI (Long-Range Interrogation) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessLRI(const char* pSentence, NMEA0183_LRIdata* pData)
{ // Format: $--LRI,<SequenceNumber>,<ControlFlag>,<MMSIRequestor>,<MMSIDestination>,<NorthEastLatitude>,<N/S>,<NorthEastLongitude>,<E/W>,<SouthWestLatitude>,<N/S>,<SouthWestLongitude>,<E/W>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SequenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                       //*** Get sequence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ControlFlag = __NMEA0183_GetChar(&pStr);                                                             //*** Get control flag
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSIRequestor = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                       //*** Get mmsi of the requestor
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSIDestination = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                     //*** Get mmsi of the destination
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->NorthEastLatitude) == false) return ERR__PARSE_ERROR;  //*** Get latitude of the north-east corner
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->NorthEastLongitude) == false) return ERR__PARSE_ERROR; //*** Get longitude of the north-east corner
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->SouthWestLatitude) == false) return ERR__PARSE_ERROR;  //*** Get latitude of the south-west corner
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->SouthWestLongitude) == false) return ERR__PARSE_ERROR; //*** Get longitude of the south-west corner
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MDA
//=============================================================================
// [STATIC] Process the MDA (Meteorological Composite) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMDA(const char* pSentence, NMEA0183_MDAdata* pData)
{ // Format: $--MDA,<PressInch:x.x>,I,<PressBar:x.x>,B,<AirTemp:x.x>,C,<WaterTemp:x.x>,C,<RelHumidity:x.x>,<AbsHumidity:x.x>,<DewPoint:x.x>,C,<WindTrue:x.x>,T,<WindMag:x.x>,M,<WindKnots:x.x>,N,<WindMS:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->PressureInches = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                //*** Get the barometric pressure in inches of mercury (divide by 10^4 to get the real pressure)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('I');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PressureBars = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                  //*** Get the barometric pressure in bars (divide by 10^4 to get the real pressure)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('B');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AirTemperature = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);   //*** Get the air temperature (divide by 10^2 to get the real temperature)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WaterTemperature = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the water temperature
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RelativeHumidity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);              //*** Get the relative humidity (divide by 10^2 to get the real humidity)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AbsoluteHumidity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);              //*** Get the absolute humidity
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DewPoint = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);         //*** Get the dew point
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindDirectionTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);             //*** Get the wind direction, degrees True (divide by 10^2 to get the real direction)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindDirectionMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);         //*** Get the wind direction, degrees Magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindSpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get the wind speed in knots (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindSpeedMS = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                   //*** Get the wind speed in meters per second
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MEB
//=============================================================================
// [STATIC] Process the MEB (Message Input for Broadcast, Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMEB(const char* pSentence, NMEA0183_MEBdata* pData)
{ // Format: !--MEB,<Total:x>,<Number:x>,<SeqID:x>,<Channel:x>,<MMSI:xxxxxxxxx>,<MessageID:xx>,<Index:x>,<Behaviour:x>,<DestMMSI:xxxxxxxxx>,<BinaryFlag:x>,<Flag:R/C>,<Data:s--s>,<FillBits:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);   //*** total number of sentences needed to transfer the message (1 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);   //*** sentence number (1 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** sequential message identifier (0 to 3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** channel for the broadcast: 0 = no preference, 1 = A, 2 = B, 3 = both
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);            //*** MMSI of the station (AID and CBR)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** ITU-R M.1371 message: 6, 8, 12, 14, 25 or 26
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageIDindex = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);   //*** index of the message
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Behaviour = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** broadcast behaviour: 0 = stored and scheduled by CBR, 1 = single transmission
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DestinationMMSI = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** destination of an addressed message
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BinaryDataFlag = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);   //*** 0 = unstructured binary data, 1 = application identifier used
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                          //*** 'R' = report of the current settings, 'C' = command to change them
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Data, sizeof(pData->Data));          //*** encapsulated data (AIS 6-bit ASCII armoring), 0 terminal
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FillBits = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** count of fill bits at the end of the data
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MHU
//=============================================================================
// [STATIC] Process the MHU (Humidity) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMHU(const char* pSentence, NMEA0183_MHUdata* pData)
{ // Format: $--MHU,<Relative:x.x>,<Absolute:x.x>,<DewPoint:x.x>,C*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->RelativeHumidity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);               //*** relative humidity, percent (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AbsoluteHumidity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);               //*** absolute humidity, percent (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DewPoint = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** dew point, degrees Celsius (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MLA
//=============================================================================
// [STATIC] Process the MLA (GLONASS Almanac Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMLA(const char* pSentence, NMEA0183_MLAdata* pData)
{ // Format: $--MLA,<Total:x.x>,<Number:x.x>,<SatID:xx>,<Day:x.x>,<Health:hh>,<e:hhhh>,<dT:hh>,<w:hhhh>,<tcMSB:hhhh>,<dTn:hhhhhh>,<tn:hhhhhh>,<Lambda:hhhhhh>,<di:hhhhhh>,<tcLSB:hhh>,<tn:hhh>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** total number of sentences
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);           //*** sentence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SatelliteID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);              //*** satellite ID (slot number + 64)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CalendarDay = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);             //*** NA, calendar day count within the four years period
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HealthAndFrequency = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 0);      //*** CnA health (bits 7:6) and HnA carrier frequency number (bits 4:0)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Eccentricity = (uint16_t)__NMEA0183_HexStringToUint(&pStr, 0);           //*** eccentricity
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DeltaTdot = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 0);               //*** rate of change of the draconitic circling time
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ArgumentOfPerigee = (uint16_t)__NMEA0183_HexStringToUint(&pStr, 0);      //*** argument of perigee
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TimeScaleCorrectionMSB = (uint16_t)__NMEA0183_HexStringToUint(&pStr, 0); //*** 16 MSB of the system time scale correction
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DeltaT = (uint32_t)__NMEA0183_HexStringToUint(&pStr, 0);                 //*** correction of the draconitic circling time
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AscendingNodeTime = (uint32_t)__NMEA0183_HexStringToUint(&pStr, 0);      //*** time of the ascending node (almanac reference time)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AscendingNodeLongitude = (uint32_t)__NMEA0183_HexStringToUint(&pStr, 0); //*** greenwich longitude of the ascending node
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->InclinationCorrection = (uint32_t)__NMEA0183_HexStringToUint(&pStr, 0);  //*** correction of the average inclination angle
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TimeScaleCorrectionLSB = (uint16_t)__NMEA0183_HexStringToUint(&pStr, 0); //*** 12 LSB of the system time scale correction
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TimeScaleShift = (uint16_t)__NMEA0183_HexStringToUint(&pStr, 0);         //*** course value of the time scale shift
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MMB
//=============================================================================
// [STATIC] Process the MMB (Barometer) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMMB(const char* pSentence, NMEA0183_MMBdata* pData)
{ // Format: $--MMB,<Inches:x.x>,I,<Bars:x.x>,B*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->PressureInches = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** barometric pressure, inches of mercury (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('I');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PressureBars = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);   //*** barometric pressure, bars (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('B');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MSK
//=============================================================================
// [STATIC] Process the MSK (Control for a Beacon Receiver) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMSK(const char* pSentence, NMEA0183_MSKdata* pData)
{ // Format: $--MSK,<Frequency>,<FrequencyMode>,<BitRate>,<BitRateMode>,<StatusInterval>,<Channel>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Frequency = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 1);     //*** Get beacon frequency in khz
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FrequencyMode = __NMEA0183_GetChar(&pStr);                     //*** Get frequency mode: a = auto, m = manual
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BitRate = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** Get beacon bit rate in bits per second
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BitRateMode = __NMEA0183_GetChar(&pStr);                       //*** Get bit rate mode: a = auto, m = manual
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusInterval = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get interval for sending the mss sentence in seconds, null if not sent
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get channel number
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MSS
//=============================================================================
// [STATIC] Process the MSS (MSK Receiver Signal Status) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMSS(const char* pSentence, NMEA0183_MSSdata* pData)
{ // Format: $--MSS,<SignalStrength>,<SNR>,<Frequency>,<BitRate>,<Channel>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SignalStrength = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get signal strength in db re: 1 uv/m
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SNR = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);            //*** Get signal-to-noise ratio in db
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Frequency = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 1);      //*** Get beacon frequency in khz
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BitRate = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get beacon bit rate in bits per second
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** Get channel number
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MTA
//=============================================================================
// [STATIC] Process the MTA (Air Temperature) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMTA(const char* pSentence, NMEA0183_MTAdata* pData)
{ // Format: $--MTA,<Temperature:x.x>,C*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->AirTemperature = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** air temperature, degrees Celsius (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MTW
//=============================================================================
// [STATIC] Process the MTW (Water Temperature) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMTW(const char* pSentence, NMEA0183_MTWdata* pData)
{ // Format: $--MTW,<WaterTemp:t.t[t]>,C*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Water Temperature ---
  pData->WaterTemp = (int16_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S16); //*** Get and save water temperature <hh.h[h]> (divide by 10^2 to get the real temperature)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'C') return ERR__PARSE_ERROR;                                              // Parsing: Should be 'C'
  ++pStr;

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MWD
//=============================================================================
// [STATIC] Process the MWD (Wind Direction & Speed) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMWD(const char* pSentence, NMEA0183_MWDdata* pData)
{ // Format: $--MWD,<DirTrue:x.x>,T,<DirMag:x.x>,M,<Knots:x.x>,N,<MS:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->DirectionTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** Get the wind direction, degrees True (divide by 10^2 to get the real direction)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the wind direction, degrees Magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);        //*** Get the wind speed in knots (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedMS = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get the wind speed in meters per second
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MWH
//=============================================================================
// [STATIC] Process the MWH (Wave Height) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMWH(const char* pSentence, NMEA0183_MWHdata* pData)
{ // Format: $--MWH,<Feet:x.x>,f,<Meters:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->HeightFeet = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);   //*** wave height, feet (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('f');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeightMeters = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** wave height, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MWS
//=============================================================================
// [STATIC] Process the MWS (Wind and Sea State) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMWS(const char* pSentence, NMEA0183_MWSdata* pData)
{ // Format: $--MWS,<WindForce:xx>,<SeaState:xx>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->WindForce = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Beaufort wind force code
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SeaState = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);  //*** Beaufort sea state code
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_MWV
//=============================================================================
// [STATIC] Process the MWV (Wind Speed and Angle) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessMWV(const char* pSentence, NMEA0183_MWVdata* pData)
{ // Format: $--MWV,<WindAngle:www[.w][w]>,<T/R>,<WindSpeed:ss[.s][s]>,<K/M/N/S>,<A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Wind Angle ---
  pData->WindAngle = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get and save wind angle <www[.w][w]> (divide by 10^2 to get the real angle)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Reference = __NMEA0183_GetChar(&pStr);                     //*** Get reference: 'R' = relative ; 'T' = true
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Wind Speed ---
  pData->WindSpeed = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get and save wind speed <ss[.s][s]> (divide by 10^2 to get the real angle)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindSpeedUnit = __NMEA0183_GetChar(&pStr);                 //*** Get wind speed unit: 'K' = Kilometres per hour ; 'M' = Meter per second ; 'N' = Knots ; 'S' = ?
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Status ---
  pData->Status = __NMEA0183_GetChar(&pStr);                        //*** Get status: A=Active=Good ; V=Void=NotGood

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_NRM
//=============================================================================
// [STATIC] Process the NRM (NAVTEX Receiver Mask Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessNRM(const char* pSentence, NMEA0183_NRMdata* pData)
{ // Format: $--NRM,<Function:x>,<Frequency:x>,<AreaMask:hhhhhhhh>,<TypeMask:hhhhhhhh>[,<Flag:R/C>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->FunctionCode = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** 0 = request, 1 = storage mask, 2 = printer mask, 3 = INS mask
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FrequencyIndex = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);    //*** 1 = 490 kHz, 2 = 518 kHz, 3 = 4209.5 kHz
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AreaMask = (uint32_t)__NMEA0183_HexStringToUint(&pStr, 0);        //*** transmitter coverage areas: bit 0 = 'A' to bit 25 = 'Z'
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageTypeMask = (uint32_t)__NMEA0183_HexStringToUint(&pStr, 0); //*** message types: bit 0 = 'A' to bit 25 = 'Z'
  NMEA0183_GET_OPTIONAL_CHAR(pData->StatusFlag);                           //*** 'R' or 'C' (' ' if not in the frame)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_NRX
//=============================================================================
// [STATIC] Process the NRX (NAVTEX Received Message) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessNRX(const char* pSentence, NMEA0183_NRXdata* pData)
{ // Format: $--NRX,<Total:xxx>,<Number:xxx>,<SeqID:xx>,<Code:aaxx>,<Frequency:x>,<hhmmss.ss>,<Day:xx>,<Month:xx>,<Year:xxxx>,<Characters:x.x>,<BadCharacters:x.x>,<Status:A/V>,<Body:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** total number of sentences of the message (1 to 999)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** sentence number (1 to 999)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** sequential message identifier (0 to 99)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->MessageCode, sizeof(pData->MessageCode)); //*** NAVTEX code: area, type and serial number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FrequencyIndex = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** 0 = not received on air, 1 = 490 kHz, 2 = 518 kHz, 3 = 4209.5 kHz
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                            //*** UTC of the reception
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Day   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0);           //*** day
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Month =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0);           //*** month
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Year  = (uint16_t)__NMEA0183_StringToInt(&pStr, 4, 0);           //*** year
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CharacterCount = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** count of characters of the body of the message
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BadCharacterCount = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);    //*** count of bad characters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                                   //*** 'A' = correct reception, 'V' = incorrect
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Body, sizeof(pData->Body));               //*** message body of this sentence
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_OLN
//=============================================================================
// [STATIC] Process the OLN (Omega Lane Numbers) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessOLN(const char* pSentence, NMEA0183_OLNdata* pData)
{ // Format: $--OLN,<Pair1:aa>,<Lane:xxx>,<Centilane:xxx>,<Pair2:aa>,<Lane:xxx>,<Centilane:xxx>,<Pair3:aa>,<Lane:xxx>,<Centilane:xxx>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->Pair1, sizeof(pData->Pair1));   //*** station pair 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Lane1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** lane number of the pair 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Centilane1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** centilane number of the pair 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Pair2, sizeof(pData->Pair2));   //*** station pair 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Lane2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** lane number of the pair 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Centilane2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** centilane number of the pair 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Pair3, sizeof(pData->Pair3));   //*** station pair 3
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Lane3 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** lane number of the pair 3
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Centilane3 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** centilane number of the pair 3
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_OLW
//=============================================================================
// [STATIC] Process the OLW (Omega Lane Width) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessOLW(const char* pSentence, NMEA0183_OLWdata* pData)
{ // Format: $--OLW,<Width:x.x>,N,<Width:xxxx>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->WidthNM = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);     //*** lane width, nautical miles (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WidthMeters = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** lane width, meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_OMP
//=============================================================================
// [STATIC] Process the OMP (Omega Station Pairs) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessOMP(const char* pSentence, NMEA0183_OMPdata* pData)
{ // Format: $--OMP,1,<Pair1:aa>,2,<Pair2:aa>,3,<Pair3:aa>*<CheckSum>
  char* pStr = (char*)pSentence;

  if (*pStr == '1') ++pStr; else if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER)) return ERR__PARSE_ERROR; // The field '1'
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Pair1, sizeof(pData->Pair1)); //*** station pair 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == '2') ++pStr; else if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER)) return ERR__PARSE_ERROR; // The field '2'
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Pair2, sizeof(pData->Pair2)); //*** station pair 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == '3') ++pStr; else if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER)) return ERR__PARSE_ERROR; // The field '3'
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Pair3, sizeof(pData->Pair3)); //*** station pair 3
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ONZ
//=============================================================================
// [STATIC] Process the ONZ (Omega Zone Number) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessONZ(const char* pSentence, NMEA0183_ONZdata* pData)
{ // Format: $--ONZ,<Zone:a>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Zone = __NMEA0183_GetChar(&pStr); //*** zone
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_OSD
//=============================================================================
// [STATIC] Process the OSD (Own Ship Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessOSD(const char* pSentence, NMEA0183_OSDdata* pData)
{ // Format: $--OSD,<Heading>,<HeadingStatus>,<Course>,<CourseReference>,<Speed>,<SpeedReference>,<Set>,<Drift>,<SpeedUnits>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Heading = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get heading in degrees true
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingStatus = __NMEA0183_GetChar(&pStr);               //*** Get heading status: a = data valid, v = data invalid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Course = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get vessel course in degrees true
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CourseReference = __NMEA0183_GetChar(&pStr);             //*** Get course reference: b = bottom tracking, m = manual, w = water referenced, r = radar tracking, p = positioning system
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Speed = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);   //*** Get vessel speed
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedReference = __NMEA0183_GetChar(&pStr);              //*** Get speed reference: b, m, w, r, p
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Set = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** Get vessel set in degrees true
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Drift = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);   //*** Get vessel drift
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedUnits = __NMEA0183_GetChar(&pStr);                  //*** Get speed units: k = km/h, n = knots, s = statute miles per hour
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_POS
//=============================================================================
// [STATIC] Process the POS (Device Position and Ship Dimensions) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessPOS(const char* pSentence, NMEA0183_POSdata* pData)
{ // Format: $--POS,<Equipment:cc>,<Number:xx>,<Validity:A/V>,<X:x.x>,<Y:x.x>,<Z:x.x>,<SizeValidity:A/V>,<Width:x.x>,<Length:x.x>,<Flag:R/C>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->EquipmentID, sizeof(pData->EquipmentID));    //*** talker identifier of the equipment
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->EquipmentNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);          //*** number of the equipment (1 to 99)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PositionValidity = __NMEA0183_GetChar(&pStr);                            //*** 'A' = valid, 'V' = invalid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->X = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** X position of the device, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Y = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Y position, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Z = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** z position, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SizeValidity = __NMEA0183_GetChar(&pStr);                                //*** 'A' = width and length valid
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Width = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                   //*** width of the ship, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Length = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                  //*** length of the ship, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StatusFlag = __NMEA0183_GetChar(&pStr);                                  //*** 'R' = report of the current settings, 'C' = command to change them
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RLM
//=============================================================================
// [STATIC] Process the RLM (Return Link Message) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRLM(const char* pSentence, NMEA0183_RLMdata* pData)
{ // Format: $--RLM,<Beacon:hhhhhhhhhhhhhhh>,<hhmmss.zzz>,<Code:h>,<Body:h--h>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->Beacon, sizeof(pData->Beacon)); //*** beacon identification, 15 hexadecimal characters
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                  //*** UTC of the reception
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->MessageCode = __NMEA0183_GetChar(&pStr);                    //*** type of service: '1' = acknowledgement, '2' = command, '3' = message, 'F' = test
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Body, sizeof(pData->Body));     //*** message body, hexadecimal characters
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RMA
//=============================================================================
// [STATIC] Process the RMA (Recommended Minimum Specific Loran-C Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRMA(const char* pSentence, NMEA0183_RMAdata* pData)
{ // Format: $--RMA,<Status:A/V>,<Latitude>,<N/S>,<Longitude>,<E/W>,<TDA:x.x>,<TDB:x.x>,<Speed:x.x>,<Track:x.x>,<MagVar:x.x>,<E/W>[,<Mode:A/D/E/M/S/N>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Status = __NMEA0183_GetChar(&pStr);                                                         //*** 'A' = valid, 'V' = blink, cycle or SNR warning
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** latitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TDA = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                                        //*** time difference A, microseconds (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TDB = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                                        //*** time difference B, microseconds (divide by 10^3)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Speed = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                                      //*** speed over ground, knots (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Track = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                                      //*** course over ground, degrees True (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Variation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                            //*** magnetic variation (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Variation.Direction = __NMEA0183_GetChar(&pStr);                                            //*** direction E/W
  NMEA0183_GET_OPTIONAL_CHAR(pData->Mode);                                                           //*** positioning system mode (' ' if not in the frame)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RMB
//=============================================================================
// [STATIC] Process the RMB (Recommended Minimum Navigation Information) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRMB(const char* pSentence, NMEA0183_RMBdata* pData)
{ // Format: $--RMB,<Status:A/V>,<XTE:x.x>,<L/R>,<OriginID>,<DestID>,<Latitude:llll.ll>,<N/S>,<Longitude:yyyyy.yy>,<E/W>,<Range:x.x>,<Bearing:x.x>,<Closing:x.x>,<Arrival:A/V>[,<FAA:A/D/E/M/S/N>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Status = __NMEA0183_GetChar(&pStr);                                                        //*** Get the data status <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CrossTrackError = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                           //*** Get the cross track error (divide by 10^2 to get the real error)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionToSteer = __NMEA0183_GetChar(&pStr);                                              //*** Get the direction to steer <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->OriginWaypointID, sizeof(pData->OriginWaypointID));            //*** Get the origin waypoint ID
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->DestWaypointID, sizeof(pData->DestWaypointID));                //*** Get the destination waypoint ID
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->DestLatitude ) == false) return ERR__PARSE_ERROR; //*** Get the destination latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->DestLongitude) == false) return ERR__PARSE_ERROR; //*** Get the destination longitude
  pData->Range = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                     //*** Get the range to the destination (divide by 10^2 to get the real range)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                               //*** Get the bearing to the destination (divide by 10^2 to get the real bearing)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ClosingVelocity = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);              //*** Get the destination closing velocity (divide by 10^2 to get the real velocity)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ArrivalStatus = __NMEA0183_GetChar(&pStr);                                                 //*** Get the arrival status <A/V>
  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                                                       //*** Get FAA mode (if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RMC
//=============================================================================
// [STATIC] Process the RMC (Recommended Minimum sentence C) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRMC(const char* pSentence, NMEA0183_RMCdata* pData)
{ // Format: $--RMC,<hhmmss.zzz>,<Status:A/V>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<Speed:sss.ss[s][s]>,<Track:ttt.tt[t][t]>,<ddmmyy>,<MagVar:vv.v[v]>,<E/W>[,<FAA:A/D/E/M/S/N>][,<NavStatus:S/C/U/V>]*<CheckSum>
  char* pStr = (char*)pSentence;
  pData->FAAmode = ' ';                                                                         // FAA mode and navigation status not specified for now
  pData->NavigationStatus = ' ';

  //--- Get Time ---
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;            //*** Get time

  //--- Get Status ---
  pData->Status = __NMEA0183_GetChar(&pStr);                                                    //*** Get status: A=Active=Good ; V=Void=NotGood
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Latitude and Longitude ---
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude

  //--- Get Speed ---
  pData->Speed = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                                 //*** Get speed <sss.ss[s][s]> (divide by 10^4 to get the real minute)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Track ---
  pData->Track = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                                 //*** Get track <ttt.tt[t][t]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Date ---
  pData->Date.Day   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0);                            //*** Get and save day <dd>
  pData->Date.Month =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0);                            //*** Get and save month <mm>
  pData->Date.Year  = (uint16_t)__NMEA0183_StringToInt(&pStr, 2, 0);                            //*** Get and save year <yy>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Magnetic Variation ---
  pData->Variation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                       //*** Get track <vv.v[v]> (divide by 10^2 to get the real magnetic variation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Variation.Direction = __NMEA0183_GetChar(&pStr);                                       //*** Get magnetic variation direction <E/W>

  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                                                   //*** Get FAA mode (if available)
  NMEA0183_GET_OPTIONAL_CHAR(pData->NavigationStatus);                                          //*** Get Navigation Status <S/C/U/V> (NMEA 4.1 and later, if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RNN
//=============================================================================
// [STATIC] Process the RNN (Routes) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRNN(const char* pSentence, NMEA0183_RNNdata* pData)
{ // Format: $--Rnn,<ID:c--c>,...,<ID:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  for (size_t z = 0; z < NMEA0183_RNN_WAYPOINT_COUNT; ++z) pData->Waypoints[z][0] = '\0';
  size_t Count = 0;
  while (Count < NMEA0183_RNN_WAYPOINT_COUNT)                                              // Waypoint fields
  {
    if (Count > 0)
    {
      if (*pStr != NMEA0183_FIELD_DELIMITER) break;
      ++pStr;
    }
    __NMEA0183_GetString(&pStr, pData->Waypoints[Count], sizeof(pData->Waypoints[Count])); //*** waypoint identifier
    ++Count;
  }
  pData->WaypointsCount = (uint8_t)Count;
  pData->RouteNumber = 0;                                                                  // Set by the caller from the address of the sentence
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ROT
//=============================================================================
// [STATIC] Process the ROT (Rate Of Turn) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessROT(const char* pSentence, NMEA0183_ROTdata* pData)
{ // Format: $--ROT,<Rate:(-)x.x>,<Status:A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->RateOfTurn = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the rate of turn (divide by 10^2 to get the real rate)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                                      //*** Get the status <A/V>
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RPM
//=============================================================================
// [STATIC] Process the RPM (Revolutions) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRPM(const char* pSentence, NMEA0183_RPMdata* pData)
{ // Format: $--RPM,<Source:S/E>,<Number:x>,<Speed:x.x>,<Pitch:(-)x.x>,<Status:A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Source = __NMEA0183_GetChar(&pStr);                                 //*** Get the source <S/E>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SourceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get the engine or shaft number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Speed = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the speed in RPM (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Pitch = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the propeller pitch in percent (divide by 10^2 to get the real pitch)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                                 //*** Get the status <A/V>
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RSA
//=============================================================================
// [STATIC] Process the RSA (Rudder Sensor Angle) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRSA(const char* pSentence, NMEA0183_RSAdata* pData)
{ // Format: $--RSA,<Starboard:(-)x.x>,<Status:A/V>,<Port:(-)x.x>,<Status:A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->StarboardRudder = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the starboard (or single) rudder angle (divide by 10^2 to get the real angle)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StarboardStatus = __NMEA0183_GetChar(&pStr);                                  //*** Get the status <A/V>
  pData->PortRudder  = NMEA0183_NO_VALUE_S32;                                          // No port rudder for now
  pData->PortStatus  = ' ';
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;                                                                            // Parsing: Skip ','
    pData->PortRudder = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);    //*** Get the port rudder angle
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->PortStatus = __NMEA0183_GetChar(&pStr);                                     //*** Get the status <A/V>
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RSD
//=============================================================================
// [STATIC] Process the RSD (RADAR System Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRSD(const char* pSentence, NMEA0183_RSDdata* pData)
{ // Format: $--RSD,<Origin1Range>,<Origin1Bearing>,<VRM1>,<EBL1>,<Origin2Range>,<Origin2Bearing>,<VRM2>,<EBL2>,<CursorRange>,<CursorBearing>,<RangeScale>,<RangeUnits>,<DisplayRotation>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Origin1Range = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);   //*** Get origin 1 range from the own ship
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Origin1Bearing = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get origin 1 bearing in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VRM1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get variable range marker 1
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->EBL1 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get electronic bearing line 1 in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Origin2Range = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);   //*** Get origin 2 range from the own ship
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Origin2Bearing = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get origin 2 bearing in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VRM2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get variable range marker 2
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->EBL2 = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** Get electronic bearing line 2 in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CursorRange = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get cursor range from the own ship
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CursorBearing = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get cursor bearing in degrees clockwise from 0
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RangeScale = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** Get range scale in use
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RangeUnits = __NMEA0183_GetChar(&pStr);                         //*** Get range units: k = km, n = nautical miles, s = statute miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DisplayRotation = __NMEA0183_GetChar(&pStr);                    //*** Get display rotation: c = course-up, h = head-up, n = north-up
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_RTE
//=============================================================================
// [STATIC] Process the RTE (Routes) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRTE(const char* pSentence, NMEA0183_RTEdata* pData)
{ // Format: $--RTE,<TotalSentences>,<SentenceNumber>,<Mode>,<RouteID>,<ID>[,...]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                  //*** Get total number of sentences being transmitted
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                  //*** Get sentence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Mode = __NMEA0183_GetChar(&pStr);                                                               //*** Get sentence mode: c = complete route, all waypoints; w = working route, the first waypoint is from, the second is to, then the rest of the route
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->RouteID, sizeof(pData->RouteID));                                   //*** Get route identifier
  pData->WaypointsCount = 0;
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;                                                                                              // Parsing: Skip ','
    while ((pData->WaypointsCount < NMEA0183_RTE_WAYPOINT_MAX_COUNT) && (*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0'))
    {
      __NMEA0183_GetString(&pStr, pData->Waypoints[pData->WaypointsCount], sizeof(pData->Waypoints[0])); //*** Get waypoint identifier
      ++pData->WaypointsCount;
      if (*pStr == NMEA0183_FIELD_DELIMITER) ++pStr;                                                     // Parsing: Skip ',' and go to the next one
    }
    while ((*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0')) ++pStr;                            // The items after the maximum count are ignored
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_SBK) || defined(NMEA0183_DECODE_SCY) || defined(NMEA0183_DECODE_SNU)
//=============================================================================
// [STATIC] Process the SBK or SCY or SNU (Loran-C Warning Status) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSBx(const char* pSentence, NMEA0183_SBxdata* pData)
{ // Format: $--SBK,<Flag:A>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->WarningFlag = __NMEA0183_GetChar(&pStr); //*** warning flag
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SCD
//=============================================================================
// [STATIC] Process the SCD (Loran-C ECDs) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSCD(const char* pSentence, NMEA0183_SCDdata* pData)
{ // Format: $--SCD,0,<ECD:xxx>,1,<ECD:xxx>,2,<ECD:xxx>,3,<ECD:xxx>,4,<ECD:xxx>,5,<ECD:xxx>*<CheckSum>
  char* pStr = (char*)pSentence;

  for (size_t z = 0; z < NMEA0183_LORAN_STATIONS; ++z)                                   // Master (0) then secondaries 1 to 5
  {
    if (z > 0) NMEA0183_CHECK_FIELD_DELIMITER;
    if (*pStr == (char)('0' + z)) ++pStr; else if (*pStr != NMEA0183_FIELD_DELIMITER) return ERR__PARSE_ERROR; // The number of the station
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->ECD[z] = (int16_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S16); //*** ECD
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_SDB) || defined(NMEA0183_DECODE_SPS)
//=============================================================================
// [STATIC] Process the SDB (Loran-C Signal Strength) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSDB(const char* pSentence, NMEA0183_SDBdata* pData)
{ // Format: $--SDB,<Strength:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Strength = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** signal strength, dB (divide by 10^2)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SFI
//=============================================================================
// [STATIC] Process the SFI (Scanning Frequency Information) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSFI(const char* pSentence, NMEA0183_SFIdata* pData)
{ // Format: $--SFI,<TotalSentences>,<SentenceNumber>,<Frequency:Mode>[,...]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);               //*** Get total number of sentences being transmitted
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);               //*** Get sentence number
  pData->FrequenciesCount = 0;
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;                                                                           // Parsing: Skip ','
    while ((pData->FrequenciesCount < NMEA0183_SFI_FREQUENCY_MAX_COUNT) && (*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0'))
    {
      NMEA0183_SFI_Frequencies* pItem = &pData->Frequencies[pData->FrequenciesCount];
      pItem->Frequency = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0);               //*** Get frequency or itu channel
      NMEA0183_CHECK_FIELD_DELIMITER;
      pItem->Mode = __NMEA0183_GetChar(&pStr);                                        //*** Get mode of operation: d = f3e/g3e simplex telephone, e = f3e/g3e duplex telephone, m = j3e telephone, o = h3e telephone, q, s, t, w = telex/teleprinter, x, { = a1a morse, | = f1c/f2c/f3c fax, null if no information
      ++pData->FrequenciesCount;
      if (*pStr == NMEA0183_FIELD_DELIMITER) ++pStr;                                  // Parsing: Skip ',' and go to the next one
    }
    while ((*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0')) ++pStr;         // The items after the maximum count are ignored
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SGD
//=============================================================================
// [STATIC] Process the SGD (Position Accuracy Estimate) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSGD(const char* pSentence, NMEA0183_SGDdata* pData)
{ // Format: $--SGD,<NM:x.x>,N,<Feet:x.x>,f*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->AccuracyNM = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);   //*** accuracy, nautical miles (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AccuracyFeet = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** accuracy, feet (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('f');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SGR
//=============================================================================
// [STATIC] Process the SGR (Loran-C Chain Identifier) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSGR(const char* pSentence, NMEA0183_SGRdata* pData)
{ // Format: $--SGR,<GRI:xxxx>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->GRI = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** group repetition interval, tens of microseconds
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SIU
//=============================================================================
// [STATIC] Process the SIU (Loran-C Stations in Use) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSIU(const char* pSentence, NMEA0183_SIUdata* pData)
{ // Format: $--SIU,<S1>,<S2>,<S3>,<S4>,<S5>,<S6>,<S7>,<S8>*<CheckSum>
  char* pStr = (char*)pSentence;

  for (size_t z = 0; z < NMEA0183_SIU_STATIONS; ++z)
  {
    if (z > 0) NMEA0183_CHECK_FIELD_DELIMITER;
    pData->Stations[z] = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** station in use
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SLC
//=============================================================================
// [STATIC] Process the SLC (Loran-C Status) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSLC(const char* pSentence, NMEA0183_SLCdata* pData)
{ // Format: $--SLC,<M blink:A>,<M cycle:A>,<M SNR:A>,<M SNR value:xxx>[,<Used:A>,<Blink:A>,<Cycle:A>,<SNR:A>,<SNR value:xxx>]x5*<CheckSum>
  char* pStr = (char*)pSentence;

  for (size_t z = 0; z < NMEA0183_LORAN_STATIONS; ++z)             // Master then secondaries 1 to 5
  {
    NMEA0183_SLCstation* pStation = &pData->Stations[z];
    pStation->Used = ' ';
    if (z > 0)                                                     // The master has no "used" flag
    {
      NMEA0183_CHECK_FIELD_DELIMITER;
      pStation->Used = __NMEA0183_GetChar(&pStr);                  //*** used in the calculation
      NMEA0183_CHECK_FIELD_DELIMITER;
    }
    pStation->Blink = __NMEA0183_GetChar(&pStr);                   //*** blink warning
    NMEA0183_CHECK_FIELD_DELIMITER;
    pStation->CycleLock = __NMEA0183_GetChar(&pStr);               //*** cycle lock warning
    NMEA0183_CHECK_FIELD_DELIMITER;
    pStation->SNRwarning = __NMEA0183_GetChar(&pStr);              //*** SNR warning
    NMEA0183_CHECK_FIELD_DELIMITER;
    pStation->SNR = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** SNR value
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SNC
//=============================================================================
// [STATIC] Process the SNC (Navigation Calculation Basis) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSNC(const char* pSentence, NMEA0183_SNCdata* pData)
{ // Format: $--SNC,<Basis:G/R>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Basis = __NMEA0183_GetChar(&pStr); //*** 'G' = great circle ; 'R' = rhumb line
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SSD
//=============================================================================
// [STATIC] Process the SSD (Ship Static Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSSD(const char* pSentence, NMEA0183_SSDdata* pData)
{ // Format: $--SSD,<CallSign>,<Name>,<RefPointFromBow>,<RefPointFromStern>,<RefPointFromPort>,<RefPointFromStarboard>,<DTEflag>,<SourceID>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->CallSign, sizeof(pData->CallSign));       //*** Get ship call sign
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Name, sizeof(pData->Name));               //*** Get ship name
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RefPointFromBow = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** Get position reference point distance a from the bow in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RefPointFromStern = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);    //*** Get position reference point distance b from the stern in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RefPointFromPort = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);      //*** Get position reference point distance c from the port beam in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RefPointFromStarboard = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get position reference point distance d from the starboard beam in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DTEflag = __NMEA0183_GetChar(&pStr);                                  //*** Get dte indicator flag: 0 = available, 1 = not available
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->SourceID, sizeof(pData->SourceID));       //*** Get source identifier
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SSF
//=============================================================================
// [STATIC] Process the SSF (Position Correction Offset) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSSF(const char* pSentence, NMEA0183_SSFdata* pData)
{ // Format: $--SSF,<LatOffset:x.x>,<N/S>,<LonOffset:x.x>,<E/W>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->LatitudeOffset = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);  //*** latitude offset, minutes (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LatitudeDirection = __NMEA0183_GetChar(&pStr);                   //*** 'N' or 'S'
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LongitudeOffset = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** longitude offset, minutes (divide by 10^4)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LongitudeDirection = __NMEA0183_GetChar(&pStr);                  //*** 'E' or 'W'
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_STC
//=============================================================================
// [STATIC] Process the STC (Time Constant) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSTC(const char* pSentence, NMEA0183_STCdata* pData)
{ // Format: $--STC,<Seconds:xxx>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TimeConstant = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** time constant, seconds (0 to 999)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_STN
//=============================================================================
// [STATIC] Process the STN (Multiple Data ID) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSTN(const char* pSentence, NMEA0183_STNdata* pData)
{ // Format: $--STN,<TalkerNumber>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TalkerNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get talker id number
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_STR
//=============================================================================
// [STATIC] Process the STR (Tracking Reference) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSTR(const char* pSentence, NMEA0183_STRdata* pData)
{ // Format: $--STR,<Reference:A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Reference = __NMEA0183_GetChar(&pStr); //*** 'A' = ground reference ; 'V' = water reference
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_SYS
//=============================================================================
// [STATIC] Process the SYS (Hybrid System Configuration) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessSYS(const char* pSentence, NMEA0183_SYSdata* pData)
{ // Format: $--SYS,<L>,<O>,<T>,<G>,<D>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->LoranC = __NMEA0183_GetChar(&pStr);  //*** 'L' if Loran-C is in use, ' ' else
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Omega = __NMEA0183_GetChar(&pStr);   //*** 'O' if Omega is in use, ' ' else
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Transit = __NMEA0183_GetChar(&pStr); //*** 'T' if Transit is in use, ' ' else
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GPS = __NMEA0183_GetChar(&pStr);     //*** 'G' if GPS is in use, ' ' else
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Decca = __NMEA0183_GetChar(&pStr);   //*** 'D' if Decca is in use, ' ' else
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TEC
//=============================================================================
// [STATIC] Process the TEC (TRANSIT Satellite Error Code and Doppler Count) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTEC(const char* pSentence, NMEA0183_TECdata* pData)
{ // Format: $--TEC,<MaxAngle:A/V>,<DopplerCount:A/V>,<Iterations:A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->MaximumAngleStatus = __NMEA0183_GetChar(&pStr); //*** status of the maximum angle
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DopplerCountStatus = __NMEA0183_GetChar(&pStr); //*** status of the Doppler count
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->IterationStatus = __NMEA0183_GetChar(&pStr);    //*** status of the iteration number
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TEP
//=============================================================================
// [STATIC] Process the TEP (Transit Satellite Predicted Elevation) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTEP(const char* pSentence, NMEA0183_TEPdata* pData)
{ // Format: $--TEP,<Elevation:x.x>,D*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Elevation = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** elevation, degrees (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('D');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TGA
//=============================================================================
// [STATIC] Process the TGA (Transit Satellite Antenna and Geoidal Heights) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTGA(const char* pSentence, NMEA0183_TGAdata* pData)
{ // Format: $--TGA,<Antenna:x.x>,M,<Geoidal:x.x>,M,<AntennaGeoidal:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->AntennaHeight = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);        //*** antenna height, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GeoidalHeight = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);        //*** geoidal height, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AntennaGeoidalHeight = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** antenna geoidal height, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_THS
//=============================================================================
// [STATIC] Process the THS (True Heading and Status) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTHS(const char* pSentence, NMEA0183_THSdata* pData)
{ // Format: $--THS,<Heading:x.x>,<Mode:A/E/M/S/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->HeadingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the heading, degrees True (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Mode = __NMEA0183_GetChar(&pStr);                            //*** Get the mode indicator
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TIF
//=============================================================================
// [STATIC] Process the TIF (Transit Satellite Initial Flag) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTIF(const char* pSentence, NMEA0183_TIFdata* pData)
{ // Format: $--TIF,<Flag:A/V/J>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Flag = __NMEA0183_GetChar(&pStr); //*** 'A' = normal operation, 'V' = set initialization data, 'J' = initialization complete
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TLB
//=============================================================================
// [STATIC] Process the TLB (Target Label) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTLB(const char* pSentence, NMEA0183_TLBdata* pData)
{ // Format: $--TLB,<TargetNumber:Label>[,...]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->LabelsCount = 0;
  {
    while ((pData->LabelsCount < NMEA0183_TLB_LABEL_MAX_COUNT) && (*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0'))
    {
      NMEA0183_TLB_Labels* pItem = &pData->Labels[pData->LabelsCount];
      pItem->TargetNumber = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);    //*** Get target number reported by the device
      NMEA0183_CHECK_FIELD_DELIMITER;
      __NMEA0183_GetString(&pStr, pItem->Label, sizeof(pItem->Label));        //*** Get label assigned to the target
      ++pData->LabelsCount;
      if (*pStr == NMEA0183_FIELD_DELIMITER) ++pStr;                          // Parsing: Skip ',' and go to the next one
    }
    while ((*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0')) ++pStr; // The items after the maximum count are ignored
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TLL
//=============================================================================
// [STATIC] Process the TLL (Target Latitude and Longitude) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTLL(const char* pSentence, NMEA0183_TLLdata* pData)
{ // Format: $--TLL,<TargetNumber>,<Latitude>,<N/S>,<Longitude>,<E/W>,<Name>,<Time>,<Status>,<Reference>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TargetNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                //*** Get target number
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** Get target latitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get target longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Name, sizeof(pData->Name));                                     //*** Get target name
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                                  //*** Get utc of the data
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                                                         //*** Get target status: l = lost, q = query
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Reference = __NMEA0183_GetChar(&pStr);                                                      //*** Get r = reference target, null otherwise
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TRF
//=============================================================================
// [STATIC] Process the TRF (Transit Fix Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTRF(const char* pSentence, NMEA0183_TRFdata* pData)
{ // Format: $--TRF,<hhmmss.zzz>,<ddmmyy>,<Latitude>,<N/S>,<Longitude>,<E/W>,<Elevation:x.x>,<Iterations:x.x>,<Doppler:x.x>,<Distance:x.x>,<SatID:xxx>,<Status:A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                                  //*** UTC of the fix
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Day   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0);                                 //*** date of the fix: day <dd>
  pData->Date.Month =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0);                                 //*** month <mm>
  pData->Date.Year  = (uint16_t)__NMEA0183_StringToInt(&pStr, 2, 0);                                 //*** year <yy>
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** latitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Elevation = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                  //*** elevation angle, degrees (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Iterations = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                 //*** number of iterations
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DopplerIntervals = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                           //*** number of Doppler intervals
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->UpdateDistance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                             //*** update distance, nautical miles (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SatelliteID = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                                //*** satellite ID
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                                                         //*** 'A' = valid, 'V' = invalid
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TRP
//=============================================================================
// [STATIC] Process the TRP (Transit Satellite Predicted Direction of Rise) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTRP(const char* pSentence, NMEA0183_TRPdata* pData)
{ // Format: $--TRP,<Direction:aa>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->Direction, sizeof(pData->Direction)); //*** 'SE' = southeasterly, 'SW' = southwesterly
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TRS
//=============================================================================
// [STATIC] Process the TRS (Transit Satellite Operating Status) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTRS(const char* pSentence, NMEA0183_TRSdata* pData)
{ // Format: $--TRS,<Status:a>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Status = __NMEA0183_GetChar(&pStr); //*** 'A' = acquiring, 'c' = calculating, 'e' = error, 'm' = message, 'T' = test, 'U' = dead reckoning
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TTD
//=============================================================================
// [STATIC] Process the TTD (Tracked Target Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTTD(const char* pSentence, NMEA0183_TTDdata* pData)
{ // Format: !--TTD,<Total:hh>,<Number:hh>,<SeqID:x>,<Data:s--s>,<FillBits:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalSentences = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 0); //*** total number of sentences of the message (1 to 255)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 0); //*** sentence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);    //*** sequential message identifier (0 to 9)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Data, sizeof(pData->Data));         //*** encapsulated data (6-bit ASCII armoring), 0 terminal
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FillBits = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** count of fill bits at the end of the data (0 to 5)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TTM
//=============================================================================
// [STATIC] Process the TTM (Tracked Target Message) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTTM(const char* pSentence, NMEA0183_TTMdata* pData)
{ // Format: $--TTM,<TargetNumber>,<Distance>,<Bearing>,<BearingReference>,<Speed>,<Course>,<CourseReference>,<CPAdistance>,<TimeToCPA>,<Units>,<Name>,<Status>,<Reference>[,<Time>,<Acquisition>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TargetNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);            //*** Get target number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Distance = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);               //*** Get target distance from the own ship
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Bearing = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get bearing from the own ship in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingReference = __NMEA0183_GetChar(&pStr);                           //*** Get bearing reference: t = true, r = relative
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Speed = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                  //*** Get target speed
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Course = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                 //*** Get target course in degrees
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CourseReference = __NMEA0183_GetChar(&pStr);                            //*** Get course reference: t = true, r = relative
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CPAdistance = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** Get distance of the closest point of approach
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TimeToCPA = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get time to cpa in minutes, negative if the cpa is increasing
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Units = __NMEA0183_GetChar(&pStr);                                      //*** Get speed and distance units: k = km, n = nautical miles, s = statute miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Name, sizeof(pData->Name));                 //*** Get target name
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                                     //*** Get target status: l = lost, q = query, t = tracking
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Reference = __NMEA0183_GetChar(&pStr);                                  //*** Get r = reference target, null otherwise
  const bool HasTime = (*pStr == NMEA0183_FIELD_DELIMITER);                      // The older talkers end the sentence here
  if (HasTime) ++pStr;                                                           // Parsing: Skip ','
  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                              //*** Get utc of the data (no value without field)
  pData->Acquisition = ' ';
  if (HasTime)
  {
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->Acquisition = __NMEA0183_GetChar(&pStr);                              //*** Get type of acquisition: a = automatic, m = manual, r = reported
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TUT
//=============================================================================
// [STATIC] Process the TUT (Transmission of Multi-language Text) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTUT(const char* pSentence, NMEA0183_TUTdata* pData)
{ // Format: $--TUT,<SourceID>,<TotalSentences>,<SentenceNumber>,<SequentialID>,<TranslationCode>,<TextBody>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_GetString(&pStr, pData->SourceID, sizeof(pData->SourceID));               //*** Get source identifier
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TotalSentences = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 0);               //*** Get total number of sentences
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 0);               //*** Get sentence number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                  //*** Get sequential message identifier
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->TranslationCode, sizeof(pData->TranslationCode)); //*** Get translation code of the text body
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->TextBody, sizeof(pData->TextBody));               //*** Get text body
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_TXT
//=============================================================================
// [STATIC] Process the TXT (Text Transmission) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessTXT(const char* pSentence, NMEA0183_TXTdata* pData)
{ // Format: $--TXT,<Total:tt>,<Curr:cc>,<TextID:ii>,<Text>,*<CheckSum>
  char* pStr = (char*)pSentence;
  eERRORRESULT Error = ERR_OK;
  pData->TextMessage[0] = '\0';

  //--- Get message informations ---
  pData->TotalSentence  = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get and save total sentence <tt>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get and save sequence number <cc>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TextIdentifier = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);        //*** Get and save text identifier <ii>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get text of the message ---
  size_t TxtPos = 0;
  while (TxtPos < NMEA0183_TXT_MESSAGE_MAX_SIZE)
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
    if (*pStr != NMEA0183_CHAR_HEX_DELIMITER)
    {
      pData->TextMessage[TxtPos] = *pStr;                                      //*** Get char
      ++pStr;
    }
    else                                                                       // '^' detected
    {
      ++pStr;
      if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER))
      { Error = ERR__PARSE_ERROR; break; }
      pData->TextMessage[TxtPos] = (char)__NMEA0183_HexStringToUint(&pStr, 2); //*** Get hex encoded char (2 hex chars to decode)
    }
    ++TxtPos;
  }
  pData->TextMessage[TxtPos] = '\0';
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) Error = ERR__PARSE_ERROR;          // Should be a '*'
  return Error;
}
#endif



#ifdef NMEA0183_DECODE_VBW
//=============================================================================
// [STATIC] Process the VBW (Dual Ground/Water Speed) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVBW(const char* pSentence, NMEA0183_VBWdata* pData)
{ // Format: $--VBW,<WaterLong:x.x>,<WaterTrans:x.x>,<Status:A/V>,<GroundLong:x.x>,<GroundTrans:x.x>,<Status:A/V>[,<SternWater:x.x>,<Status:A/V>,<SternGround:x.x>,<Status:A/V>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->WaterSpeedLongitudinal  = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the longitudinal water speed (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WaterSpeedTransverse    = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the transverse water speed
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WaterSpeedStatus        = __NMEA0183_GetChar(&pStr);                                  //*** Get the water speed status <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GroundSpeedLongitudinal = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the longitudinal ground speed
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GroundSpeedTransverse   = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the transverse ground speed
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GroundSpeedStatus       = __NMEA0183_GetChar(&pStr);                                  //*** Get the ground speed status <A/V>

  pData->SternWaterSpeed        = NMEA0183_NO_VALUE_S32;                                       // No stern speeds for now
  pData->SternWaterSpeedStatus  = ' ';
  pData->SternGroundSpeed       = NMEA0183_NO_VALUE_S32;
  pData->SternGroundSpeedStatus = ' ';
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;                                                                                    // Parsing: Skip ','
    pData->SternWaterSpeed = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);       //*** Get the stern traverse water speed
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SternWaterSpeedStatus = __NMEA0183_GetChar(&pStr);                                  //*** Get the stern traverse water speed status <A/V>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SternGroundSpeed = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);      //*** Get the stern traverse ground speed
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SternGroundSpeedStatus = __NMEA0183_GetChar(&pStr);                                 //*** Get the stern traverse ground speed status <A/V>
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VCD
//=============================================================================
// [STATIC] Process the VCD (Current at Selected Depth) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVCD(const char* pSentence, NMEA0183_VCDdata* pData)
{ // Format: $--VCD,<Feet:x.x>,f,<Meters:x.x>,M,<Knots:x.x>,N,<MS:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->DepthFeet = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** depth, feet (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('f');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DepthMeters = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** depth, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CurrentKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** current, knots (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CurrentMS = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** current, meters per second (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_VDM) || defined(NMEA0183_DECODE_VDO)
//=============================================================================
// [STATIC] Process the VDM (AIS VHF Data-Link Message) or VDO (AIS VHF Data-Link Own-Vessel Report) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVDx(const char* pSentence, NMEA0183_VDxdata* pData)
{ // Format: !--VDx,<Total:x>,<Number:x>,<SeqID:x>,<Channel:A/B>,<Payload:s--s>,<FillBits:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalFragments = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get the total count of sentences <x>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FragmentNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get the sentence number <x>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID   = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get the sequential message ID <x>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel        = __NMEA0183_GetChar(&pStr);                    //*** Get the AIS channel <A/B>
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Payload, sizeof(pData->Payload));  //*** Get the payload
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FillBits       = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get the count of fill bits <x>
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VDR
//=============================================================================
// [STATIC] Process the VDR (Set and Drift) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVDR(const char* pSentence, NMEA0183_VDRdata* pData)
{ // Format: $--VDR,<SetTrue:x.x>,T,<SetMag:x.x>,M,<Drift:x.x>,N*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SetTrue     = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the direction of the current, degrees True (divide by 10^2 to get the real direction)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SetMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the direction of the current, degrees Magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DriftKnots  = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the speed of the current in knots (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VHW
//=============================================================================
// [STATIC] Process the VHW (Water Speed and Heading) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVHW(const char* pSentence, NMEA0183_VHWdata* pData)
{ // Format: $--VHW,<CourseTrue:t.t[t][t][t]>,T,<CourseMag:m.m[m][m][m]>,M,<SpeedKnots:k.k[k][k][k]>,N,<SpeedKmHr:h.h[h][h][h]>,K*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Heading ---
  pData->HeadingTrue = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);     //*** Get heading in degrees True <ttt.t[t][t][t]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR; // Parsing: Should be 'T'
  ++pStr;                                    // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingMagnetic = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** Get heading in degrees Magnetic <mmm.m[m][m][m]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR; // Parsing: Should be 'M'
  ++pStr;                                    // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Speed ---
  pData->SpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);      //*** Get speed over the ground in knots <kkk.k[k][k][k]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'N') return ERR__PARSE_ERROR; // Parsing: Should be 'N'
  ++pStr;                                    // Parsing: Skip 'N'
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedKmHr = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);       //*** Get speed over the ground in km/hr <hhh.h[h][h][h]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'K') return ERR__PARSE_ERROR; // Parsing: Should be 'K'
  ++pStr;                                    // Parsing: Skip 'K'

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VLW
//=============================================================================
// [STATIC] Process the VLW (Distance Traveled through Water) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVLW(const char* pSentence, NMEA0183_VLWdata* pData)
{ // Format: $--VLW,<TotalWater:x.x>,N,<TripWater:x.x>,N[,<TotalGround:x.x>,N,<TripGround:x.x>,N]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalWaterDistance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get the total cumulative water distance (divide by 10^2 to get the real distance)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TripWaterDistance  = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get the water distance since reset
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');

  pData->TotalGroundDistance = (uint32_t)NMEA0183_NO_VALUE;                     // No ground distances for now
  pData->TripGroundDistance  = (uint32_t)NMEA0183_NO_VALUE;
  if (*pStr == NMEA0183_FIELD_DELIMITER)                                        // NMEA 3.01 and later
  {
    ++pStr;                                                                     // Parsing: Skip ','
    pData->TotalGroundDistance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the total cumulative ground distance
    NMEA0183_CHECK_FIELD_DELIMITER;
    NMEA0183_CHECK_UNIT('N');
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->TripGroundDistance  = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the ground distance since reset
    NMEA0183_CHECK_FIELD_DELIMITER;
    NMEA0183_CHECK_UNIT('N');
  }
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VPE
//=============================================================================
// [STATIC] Process the VPE (Speed, Dead Reckoned Parallel to True Wind) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVPE(const char* pSentence, NMEA0183_VPEdata* pData)
{ // Format: $--VPE,<Knots:x.x>,N,<MS:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SpeedKnots = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** speed, knots (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedMS = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);    //*** speed, meters per second (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VPW
//=============================================================================
// [STATIC] Process the VPW (Speed - Measured Parallel to Wind) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVPW(const char* pSentence, NMEA0183_VPWdata* pData)
{ // Format: $--VPW,<Knots:(-)x.x>,N,<MS:(-)x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SpeedKnots = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the speed in knots (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedMS    = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the speed in meters per second
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VSD
//=============================================================================
// [STATIC] Process the VSD (UAIS Voyage Static Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVSD(const char* pSentence, NMEA0183_VSDdata* pData)
{ // Format: $--VSD,<ShipType>,<Draught>,<PersonsOnBoard>,<Destination>,<ETA>,<ETAday>,<ETAmonth>,<NavigationalStatus>,<RegionalFlags>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->ShipType = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);              //*** Get type of ship and cargo category
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Draught = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 1);               //*** Get maximum present static draught in meters
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PersonsOnBoard = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);       //*** Get persons on board
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Destination, sizeof(pData->Destination)); //*** Get destination
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->ETA);                             //*** Get estimated utc of arrival at the destination
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ETAday = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** Get estimated day of arrival
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ETAmonth = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);              //*** Get estimated month of arrival
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->NavigationalStatus = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);    //*** Get navigational status
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RegionalFlags = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);         //*** Get regional application flags
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VTG
//=============================================================================
// [STATIC] Process the VTG (Course Over Ground and Ground Speed) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVTG(const char* pSentence, NMEA0183_VTGdata* pData)
{ // Format: $--VTG,<CourseTrue:t.t[t][t][t]>[,T],<CourseMag:m.m[m][m][m]>[,M],<SpeedKnots:k.k[k][k][k]>[,N],<SpeedKmHr:h.h[h][h][h]>[,K][,<FAA:A/D/E/M/S/N>]*<CheckSum>
  char* pStr = (char*)pSentence;
  pData->FAAmode = ' ';                                                  // FAA mode not specified for now

  //--- Get Course ---
  pData->CourseTrue     = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** Get course over ground in degrees True <ttt.t[t][t][t]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == 'T') { ++pStr; NMEA0183_CHECK_FIELD_DELIMITER; }          // Parsing: Can be 'T' in new frame so, skip 'T'
  pData->CourseMagnetic = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** Get course over ground in degrees Magnetic <mmm.m[m][m][m]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == 'M') { ++pStr; NMEA0183_CHECK_FIELD_DELIMITER; }          // Parsing: Can be 'M' in new frame so, skip 'M'

  //--- Get Speed ---
  pData->SpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);     //*** Get speed over the ground in knots <kkk.k[k][k][k]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == 'N') { ++pStr; NMEA0183_CHECK_FIELD_DELIMITER; }          // Parsing: Can be 'N' in new frame so, skip 'N'
  pData->SpeedKmHr = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);      //*** Get speed over the ground in km/hr <hhh.h[h][h][h]> (divide by 10^4 to get the real track)
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER)
  {
    NMEA0183_CHECK_FIELD_DELIMITER;
    if (*pStr == 'K') { ++pStr; }                                        // Parsing: Can be 'K' in new frame so, skip 'K'

    if (*pStr != NMEA0183_CHECKSUM_DELIMITER)
    {
      NMEA0183_CHECK_FIELD_DELIMITER;
      //--- Get FAA mode ---
      pData->FAAmode = __NMEA0183_GetChar(&pStr);                        //*** Get FAA mode <A/D/E/M/S/N>
    }
  }

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_VTA) || defined(NMEA0183_DECODE_VTI)
//=============================================================================
// [STATIC] Process the VTA or VTI (Actual Track or Intended Track) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVTx(const char* pSentence, NMEA0183_VTxdata* pData)
{ // Format: $--VTx,<TrackTrue:x.x>,T,<TrackMag:x.x>,M,<Knots:x.x>,N,<Distance:x.x>,N*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TrackTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** track, degrees True (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TrackMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** track, degrees Magnetic (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** speed made good, knots (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Distance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);      //*** distance made good, nautical miles (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_VWE
//=============================================================================
// [STATIC] Process the VWE (Wind Track Efficiency) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVWE(const char* pSentence, NMEA0183_VWEdata* pData)
{ // Format: $--VWE,<Efficiency:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Efficiency = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** efficiency, percent (divide by 10^2)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_VWR) || defined(NMEA0183_DECODE_VWT)
//=============================================================================
// [STATIC] Process the VWR (Relative Wind Speed and Angle) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVWR(const char* pSentence, NMEA0183_VWRdata* pData)
{ // Format: $--VWR,<Angle:x.x>,<L/R>,<Knots:x.x>,N,<MS:x.x>,M,<KmHr:x.x>,K*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->WindAngle = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get the wind angle (divide by 10^2 to get the real angle)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Side = __NMEA0183_GetChar(&pStr);                           //*** Get the side of the bow <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the wind speed in knots (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedMS = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get the wind speed in meters per second
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedKmHr = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get the wind speed in kilometers per hour
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('K');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_WCV
//=============================================================================
// [STATIC] Process the WCV (Waypoint Closure Velocity) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessWCV(const char* pSentence, NMEA0183_WCVdata* pData)
{ // Format: $--WCV,<Velocity>,N,<WaypointID>[,<ModeIndicator>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Velocity = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get velocity component in knots
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));    //*** Get waypoint identifier
  NMEA0183_GET_OPTIONAL_CHAR(pData->ModeIndicator);                             //*** Get mode indicator (NMEA 2.30 and later, if available): a = autonomous, d = differential, e = estimated, m = manual, s = simulator, n = data not valid
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_WDC) || defined(NMEA0183_DECODE_WDR)
//=============================================================================
// [STATIC] Process the WDC or WDR (Distance to Waypoint) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessWDx(const char* pSentence, NMEA0183_WDxdata* pData)
{ // Format: $--WDx,<Distance:x.x>,N,<WaypointID:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Distance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);           //*** distance, nautical miles (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID)); //*** waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_WFM
//=============================================================================
// [STATIC] Process the WFM (Route Following Mode) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessWFM(const char* pSentence, NMEA0183_WFMdata* pData)
{ // Format: $--WFM,<Mode:A/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Mode = __NMEA0183_GetChar(&pStr); //*** 'A' = automatic ; 'V' = manual
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_WNC) || defined(NMEA0183_DECODE_WNR)
//=============================================================================
// [STATIC] Process the WNC (Distance - Waypoint to Waypoint) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessWNC(const char* pSentence, NMEA0183_WNCdata* pData)
{ // Format: $--WNC,<DistanceNM>,N,<DistanceKm>,K,<ToWaypointID>,<FromWaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->DistanceNM = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                 //*** Get distance in nautical miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DistanceKm = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                 //*** Get distance in kilometers
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('K');
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->ToWaypointID, sizeof(pData->ToWaypointID));     //*** Get to waypoint identifier
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->FromWaypointID, sizeof(pData->FromWaypointID)); //*** Get from waypoint identifier
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_WPL
//=============================================================================
// [STATIC] Process the WPL (Waypoint Location) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessWPL(const char* pSentence, NMEA0183_WPLdata* pData)
{ // Format: $--WPL,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<WaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));                    //*** Get waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_GLA) || defined(NMEA0183_DECODE_GLF) || defined(NMEA0183_DECODE_GLP) || defined(NMEA0183_DECODE_GOA) || defined(NMEA0183_DECODE_GOF) || defined(NMEA0183_DECODE_GOP) || defined(NMEA0183_DECODE_GDA) || defined(NMEA0183_DECODE_GDF) || defined(NMEA0183_DECODE_GDP)
//=============================================================================
// [STATIC] Process the GLA, GLF, GLP, GOA, GOF, GOP (Position Fix of a Loran-C or Omega Receiver) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessWPP(const char* pSentence, NMEA0183_WPPdata* pData)
{ // Format: $--GLA,<hhmmss.zzz>,<Latitude>,<N/S>,<Longitude>,<E/W>,<WaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                                  //*** UTC of the position fix
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Latitude) == false) return ERR__PARSE_ERROR;  //*** latitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinateField(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** longitude
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));                         //*** waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_XDR
//=============================================================================
// [STATIC] Process the XDR (Transducer Measurements) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessXDR(const char* pSentence, NMEA0183_XDRdata* pData)
{ // Format: $--XDR,<Type:a>,<Value:x.x>,<Unit:a>,<ID:c--c>[,<Type:a>,<Value:x.x>,<Unit:a>,<ID:c--c>]...*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Count = 0;
  while ((pData->Count < NMEA0183_XDR_MEASUREMENT_MAX_COUNT) && (*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0'))
  {
    NMEA0183_XDRmeasurement* pMeasure = &pData->Measurement[pData->Count];
    pMeasure->Type = __NMEA0183_GetChar(&pStr);                                   //*** Get the transducer type
    NMEA0183_CHECK_FIELD_DELIMITER;
    pMeasure->Value = __NMEA0183_StringToSigned(&pStr, 3, NMEA0183_NO_VALUE_S32); //*** Get the measurement value (divide by 10^3 to get the real value)
    NMEA0183_CHECK_FIELD_DELIMITER;
    pMeasure->Unit = __NMEA0183_GetChar(&pStr);                                   //*** Get the unit of the measurement
    NMEA0183_CHECK_FIELD_DELIMITER;
    __NMEA0183_GetString(&pStr, pMeasure->Name, sizeof(pMeasure->Name));          //*** Get the transducer ID
    ++pData->Count;
    if (*pStr == NMEA0183_FIELD_DELIMITER) ++pStr;                                // Parsing: Skip ',' and go to the next measurement
  }
  while ((*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0')) ++pStr;       // The measurements after the maximum count are ignored
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_XTE
//=============================================================================
// [STATIC] Process the XTE (Cross-Track Error, Measured) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessXTE(const char* pSentence, NMEA0183_XTEdata* pData)
{ // Format: $--XTE,<Status:A/V>,<Status:A/V>,<Magnitude:x.x>,<L/R>,N[,<FAA:A/D/E/M/S/N>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Status1 = __NMEA0183_GetChar(&pStr);                       //*** Get the status <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status2 = __NMEA0183_GetChar(&pStr);                       //*** Get the status <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Magnitude = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the magnitude of the cross-track error (divide by 10^2 to get the real error)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionToSteer = __NMEA0183_GetChar(&pStr);              //*** Get the direction to steer <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                       //*** Get FAA mode (if available)
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_XTR
//=============================================================================
// [STATIC] Process the XTR (Cross-Track Error, Dead Reckoning) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessXTR(const char* pSentence, NMEA0183_XTRdata* pData)
{ // Format: $--XTR,<Magnitude:x.x>,<L/R>,N*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Magnitude = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the magnitude of the cross-track error (divide by 10^2 to get the real error)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionToSteer = __NMEA0183_GetChar(&pStr);              //*** Get the direction to steer <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_YWP
//=============================================================================
// [STATIC] Process the YWP (Water Propagation Speed) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessYWP(const char* pSentence, NMEA0183_YWPdata* pData)
{ // Format: $--YWP,<Feet:x.x>,f,<Meters:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->SpeedFeet = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);   //*** speed, feet per second (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('f');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedMeters = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** speed, meters per second (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_YWS
//=============================================================================
// [STATIC] Process the YWS (Water Profile) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessYWS(const char* pSentence, NMEA0183_YWSdata* pData)
{ // Format: $--YWS,<Salinity:x.x>,<Chlorinity:x.x>,<Temperature:x.x>,C,<Feet:x.x>,f,<Meters:x.x>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Salinity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                          //*** salinity, parts per thousand (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Chlorinity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                        //*** chlorinity, parts per thousand (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Temperature = (int32_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** temperature at the depth, degrees Celsius (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DepthFeet = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                         //*** depth, feet (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('f');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DepthMeters = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                       //*** depth, meters (divide by 10^2)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ZCD
//=============================================================================
// [STATIC] Process the ZCD (Timer) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessZCD(const char* pSentence, NMEA0183_ZCDdata* pData)
{ // Format: $--ZCD,<InitialValue:xxxxxx>,<Control:+/-/V>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->InitialValue = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** initial value of the timer, seconds
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Control = __NMEA0183_GetChar(&pStr);                          //*** '+' = count up ; '-' = count down ; 'V' = stop count
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ZDA
//=============================================================================
// [STATIC] Process the ZDA (Time & Date) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessZDA(const char* pSentence, NMEA0183_ZDAdata* pData)
{ // Format: $--ZDA,<hhmmss.zzz>,<Day:dd>,<Month:mm>,<Year:yyyy>,<LocalHour:(-)hh>,<LocalMinute:mm>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Time ---
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;           //*** Get time

  //--- Get Date ---
  pData->Date.Day   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                           //*** Get and save day <dd>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Month =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                           //*** Get and save month <mm>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Year  = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                           //*** Get and save year <yyyy>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Local Zone Time ---
  const bool IsNegativeLocalTime = (*pStr == '-');
  pData->LocalZoneHour   =  (int8_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S8); //*** Get and save local zone hour <(-)hh>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LocalZoneMinute =  (int8_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S8); //*** Get and save local zone minute <mm>
  if (IsNegativeLocalTime && (pData->LocalZoneHour == 0) && (pData->LocalZoneMinute != NMEA0183_NO_VALUE_S8))
    pData->LocalZoneMinute = (int8_t)-pData->LocalZoneMinute;                                  // Set LocalZoneMinute negative in case of -00 of LocalZoneHour

  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ZDL
//=============================================================================
// [STATIC] Process the ZDL (Time and Distance to Variable Point) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessZDL(const char* pSentence, NMEA0183_ZDLdata* pData)
{ // Format: $--ZDL,<TimeToPoint>,<DistanceNM>,<PointType>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->TimeToPoint);           //*** Get time to the point
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DistanceNM = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get distance to the point in nautical miles
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PointType = __NMEA0183_GetChar(&pStr);                      //*** Get type of point: c = collision, t = turning point, r = reference, w = wheel-over
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ZEV
//=============================================================================
// [STATIC] Process the ZEV (Event Timer) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessZEV(const char* pSentence, NMEA0183_ZEVdata* pData)
{ // Format: $--ZEV,<hhmmss.ss>,<InitialValue:hhmmss.ss>,<Control:+/-/V>,<WaypointID:c--c>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                          //*** UTC of the observation
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->InitialValue);                  //*** initial value of the timer
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Control = __NMEA0183_GetChar(&pStr);                                //*** '+' = count up ; '-' = count down ; 'V' = stop count
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID)); //*** waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ZLZ
//=============================================================================
// [STATIC] Process the ZLZ (Time of Day) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessZLZ(const char* pSentence, NMEA0183_ZLZdata* pData)
{ // Format: $--ZLZ,<UTC:hhmmss.ss>,<LocalTime:hhmmss.ss>,<Zone:xx>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time);                                           //*** UTC
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_ExtractTimeField(&pStr, &pData->LocalTime);                                      //*** local time
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ZoneDescription = (int8_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S8); //*** whole hours added to the local time to give GMT (negative for East longitudes), NMEA0183_NO_VALUE_S8 if empty
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_ZFO) || defined(NMEA0183_DECODE_ZTG) || defined(NMEA0183_DECODE_ZFI) || defined(NMEA0183_DECODE_ZPI) || defined(NMEA0183_DECODE_ZTA) || defined(NMEA0183_DECODE_ZTE) || defined(NMEA0183_DECODE_ZTI) || defined(NMEA0183_DECODE_ZWP)
//=============================================================================
// [STATIC] Process the ZFO (UTC & Time from Origin Waypoint) or ZTG (UTC & Time to Destination Waypoint) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessZTx(const char* pSentence, NMEA0183_ZTxdata* pData)
{ // Format: $--ZTx,<hhmmss.zzz>,<hhmmss.zzz>,<WaypointID>*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time    ) == false) return ERR__PARSE_ERROR; //*** Get the UTC time of the observation
  if (__NMEA0183_ExtractTime(&pStr, &pData->Duration) == false) return ERR__PARSE_ERROR; //*** Get the elapsed time or the time to go
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));             //*** Get waypoint ID
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_ZZU
//=============================================================================
// [STATIC] Process the ZZU (Time, UTC) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessZZU(const char* pSentence, NMEA0183_ZZUdata* pData)
{ // Format: $--ZZU,<hhmmss.ss>*<CheckSum>
  char* pStr = (char*)pSentence;

  __NMEA0183_ExtractTimeField(&pStr, &pData->Time); //*** UTC
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_DSE) || defined(NMEA0183_DECODE_DSI) || defined(NMEA0183_DECODE_DSR)
//=============================================================================
// [STATIC] Get the data sets of a DSC expansion sentence
//=============================================================================
eERRORRESULT __NMEA0183_GetDSCdataSets(char** pStr, NMEA0183_DSCdataSet* pSets, uint8_t* pCount, char* pExpansion)
{
  *pCount = 0;
  if (pExpansion != NULL) *pExpansion = ' ';
  if (**pStr != NMEA0183_FIELD_DELIMITER) return ERR_OK;                             // No data set
  size_t Fields = 0;                                                                 // Count of fields after the position
  for (const char* p = *pStr; (*p != NMEA0183_CHECKSUM_DELIMITER) && (*p != '\0'); ++p) if (*p == NMEA0183_FIELD_DELIMITER) ++Fields;
  const size_t Extra = (pExpansion != NULL ? 1u : 0u);                               // The expansion indicator is the last field
  if ((Fields < Extra) || (((Fields - Extra) & 1u) != 0)) return ERR__PARSE_ERROR;   // The data sets are pairs of fields
  for (size_t z = 0; z < ((Fields - Extra) / 2u); ++z)
  {
    NMEA0183_DSCdataSet Set;
    NMEA0183_CHECK_FIELD_DELIMITER_AT(*pStr);
    __NMEA0183_GetString(pStr, Set.Code, sizeof(Set.Code));                          //*** Get the code
    NMEA0183_CHECK_FIELD_DELIMITER_AT(*pStr);
    __NMEA0183_GetString(pStr, Set.Data, sizeof(Set.Data));                          //*** Get the data
    if (*pCount < NMEA0183_DSC_SET_MAX_COUNT) { pSets[*pCount] = Set; ++(*pCount); } // The sets after the maximum count are ignored
  }
  if (pExpansion != NULL)
  {
    NMEA0183_CHECK_FIELD_DELIMITER_AT(*pStr);
    *pExpansion = __NMEA0183_GetChar(pStr);                                          //*** Get the expansion indicator
  }
  return ERR_OK;
}
#endif



//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
#ifdef NMEA0183_USE_INPUT_BUFFER
//=============================================================================
// Get decoder state
//=============================================================================
eNMEA0183_State NMEA0183_GetDecoderState(NMEA0183_DecodeInput* pDecoder)
{
#ifdef CHECK_NULL_PARAM
  if (pDecoder == NULL) return NMEA0183_WAIT_START;
#endif
  return pDecoder->State;
}


//=============================================================================
// Is a frame ready to process?
//=============================================================================
bool NMEA0183_IsFrameReadyToProcess(NMEA0183_DecodeInput* pDecoder)
{
#ifdef CHECK_NULL_PARAM
  if (pDecoder == NULL) return false;
#endif
  return pDecoder->State == NMEA0183_TO_PROCESS;
}
#endif


//=============================================================================
// [STATIC] Decode the NMEA0183 sentence
//=============================================================================
static eERRORRESULT __NMEA0183_DecodeSentence(const char* pRaw, NMEA0183_DecodedData* pData)
{
  eERRORRESULT Error = ERR_OK;

  //--- Select sentence ---
  char* pStr = (char*)&pRaw[1];                                                                                                                                       // Parsing: Skip the '$' or '!' (start delimiter)
  size_t AddressLength = 0;                                                                                                                                           // Length of the address field (talker ID + sentence ID)
  while ((pStr[AddressLength] != NMEA0183_FIELD_DELIMITER) && (pStr[AddressLength] != NMEA0183_CHECKSUM_DELIMITER) && (pStr[AddressLength] != '\0')) ++AddressLength; // Never read after the end of the string
  uint32_t SentenceID = (AddressLength == 5 ? NMEA0183_SENTENCE_ID(pStr[2], pStr[3], pStr[4]) : (uint32_t)NMEA0183_UNKNOWN);                                          // Extract sentence ID (if not 3 characters, it is unknown by this library. User needs to parce externaly)
#ifdef NMEA0183_DECODE_RNN
  if ((AddressLength == 5) && (pStr[2] == 'R') && (pStr[3] >= '0') && (pStr[3] <= '9') && (pStr[4] >= '0') && (pStr[4] <= '9')) SentenceID = (uint32_t)NMEA0183_RNN;  // Rnn: the two last characters are the number of the route
#endif
  const bool IsEncapsulationSentence = (SentenceID == NMEA0183_SENTENCE_ID('V', 'D', 'M')) || (SentenceID == NMEA0183_SENTENCE_ID('V', 'D', 'O'))
                                    || (SentenceID == NMEA0183_SENTENCE_ID('A', 'B', 'M')) || (SentenceID == NMEA0183_SENTENCE_ID('B', 'B', 'M'))
                                    || (SentenceID == NMEA0183_SENTENCE_ID('M', 'E', 'B')) || (SentenceID == NMEA0183_SENTENCE_ID('T', 'T', 'D'));                    // The encapsulation sentences ('!') known, all the other sentences start with '$'
  if ((pRaw[0] == NMEA0183_START_ENCAPSULATION_DELIMITER) != IsEncapsulationSentence) SentenceID = (uint32_t)NMEA0183_UNKNOWN;
  pData->TalkerID   = (eNMEA0183_TalkerID)(AddressLength >= 2 ? NMEA0183_TALKER_ID(pStr[0], pStr[1]) : 0);                                                            // Extract talker ID
  pData->SentenceID = (eNMEA0183_SentencesID)SentenceID;
  pStr += AddressLength;                                                                                                                                              // Skip Talker and Sentence IDs
  if (*pStr != NMEA0183_FIELD_DELIMITER) return ERR__PARSE_ERROR;                                                                                                     // Check field delimiter
  ++pStr;

  //--- Parse sentence ---
  switch (pData->SentenceID)
  {
#ifdef NMEA0183_DECODE_AAM
    case NMEA0183_AAM: Error = NMEA0183_ProcessAAM(pStr, &pData->AAM); break;
#endif
#ifdef NMEA0183_DECODE_ABK
    case NMEA0183_ABK: Error = NMEA0183_ProcessABK(pStr, &pData->ABK); break;
#endif
#ifdef NMEA0183_DECODE_ABM
    case NMEA0183_ABM: Error = NMEA0183_ProcessABM(pStr, &pData->ABM); break;
#endif
#ifdef NMEA0183_DECODE_ACA
    case NMEA0183_ACA: Error = NMEA0183_ProcessACA(pStr, &pData->ACA); break;
#endif
#ifdef NMEA0183_DECODE_ACF
    case NMEA0183_ACF: Error = NMEA0183_ProcessACF(pStr, &pData->ACF); break;
#endif
#ifdef NMEA0183_DECODE_ACG
    case NMEA0183_ACG: Error = NMEA0183_ProcessACG(pStr, &pData->ACG); break;
#endif
#ifdef NMEA0183_DECODE_ACK
    case NMEA0183_ACK: Error = NMEA0183_ProcessACK(pStr, &pData->ACK); break;
#endif
#ifdef NMEA0183_DECODE_ACM
    case NMEA0183_ACM: Error = NMEA0183_ProcessACM(pStr, &pData->ACM); break;
#endif
#ifdef NMEA0183_DECODE_ACN
    case NMEA0183_ACN: Error = NMEA0183_ProcessACN(pStr, &pData->ACN); break;
#endif
#ifdef NMEA0183_DECODE_ACS
    case NMEA0183_ACS: Error = NMEA0183_ProcessACS(pStr, &pData->ACS); break;
#endif
#ifdef NMEA0183_DECODE_AID
    case NMEA0183_AID: Error = NMEA0183_ProcessAID(pStr, &pData->AID); break;
#endif
#ifdef NMEA0183_DECODE_AIR
    case NMEA0183_AIR: Error = NMEA0183_ProcessAIR(pStr, &pData->AIR); break;
#endif
#ifdef NMEA0183_DECODE_ALA
    case NMEA0183_ALA: Error = NMEA0183_ProcessALA(pStr, &pData->ALA); break;
#endif
#ifdef NMEA0183_DECODE_ALC
    case NMEA0183_ALC: Error = NMEA0183_ProcessALC(pStr, &pData->ALC); break;
#endif
#ifdef NMEA0183_DECODE_ALF
    case NMEA0183_ALF: Error = NMEA0183_ProcessALF(pStr, &pData->ALF); break;
#endif
#ifdef NMEA0183_DECODE_ALM
    case NMEA0183_ALM: Error = NMEA0183_ProcessALM(pStr, &pData->ALM); break;
#endif
#ifdef NMEA0183_DECODE_ALR
    case NMEA0183_ALR: Error = NMEA0183_ProcessALR(pStr, &pData->ALR); break;
#endif
#ifdef NMEA0183_DECODE_APA
    case NMEA0183_APA: Error = NMEA0183_ProcessAPA(pStr, &pData->APA); break;
#endif
#ifdef NMEA0183_DECODE_APB
    case NMEA0183_APB: Error = NMEA0183_ProcessAPB(pStr, &pData->APB); break;
#endif
#ifdef NMEA0183_DECODE_ARC
    case NMEA0183_ARC: Error = NMEA0183_ProcessARC(pStr, &pData->ARC); break;
#endif
#ifdef NMEA0183_DECODE_ASN
    case NMEA0183_ASN: Error = NMEA0183_ProcessASN(pStr, &pData->ASN); break;
#endif
#ifdef NMEA0183_DECODE_BBM
    case NMEA0183_BBM: Error = NMEA0183_ProcessBBM(pStr, &pData->AISbroadcast); break;
#endif
#ifdef NMEA0183_DECODE_BEC
    case NMEA0183_BEC: Error = NMEA0183_ProcessBEC(pStr, &pData->BEC); break;
#endif
#ifdef NMEA0183_DECODE_BER
    case NMEA0183_BER: Error = NMEA0183_ProcessBWx(pStr, &pData->BER); break;
#endif
#ifdef NMEA0183_DECODE_BOD
    case NMEA0183_BOD: Error = NMEA0183_ProcessBOD(pStr, &pData->BOD); break;
#endif
#ifdef NMEA0183_DECODE_BPI
    case NMEA0183_BPI: Error = NMEA0183_ProcessBWx(pStr, &pData->BPI); break;
#endif
#ifdef NMEA0183_DECODE_BWC
    case NMEA0183_BWC: Error = NMEA0183_ProcessBWx(pStr, &pData->BWC); break;
#endif
#ifdef NMEA0183_DECODE_BWR
    case NMEA0183_BWR: Error = NMEA0183_ProcessBWx(pStr, &pData->BWR); break;
#endif
#ifdef NMEA0183_DECODE_BWW
    case NMEA0183_BWW: Error = NMEA0183_ProcessBWW(pStr, &pData->BWW); break;
#endif
#ifdef NMEA0183_DECODE_CBR
    case NMEA0183_CBR: Error = NMEA0183_ProcessCBR(pStr, &pData->CBR); break;
#endif
#ifdef NMEA0183_DECODE_CUR
    case NMEA0183_CUR: Error = NMEA0183_ProcessCUR(pStr, &pData->CUR); break;
#endif
#ifdef NMEA0183_DECODE_DBK
    case NMEA0183_DBK: Error = NMEA0183_ProcessDBx(pStr, &pData->DBK); break;
#endif
#ifdef NMEA0183_DECODE_DBS
    case NMEA0183_DBS: Error = NMEA0183_ProcessDBx(pStr, &pData->DBS); break;
#endif
#ifdef NMEA0183_DECODE_DBT
    case NMEA0183_DBT: Error = NMEA0183_ProcessDBx(pStr, &pData->DBT); break;
#endif
#ifdef NMEA0183_DECODE_DCN
    case NMEA0183_DCN: Error = NMEA0183_ProcessDCN(pStr, &pData->DCN); break;
#endif
#ifdef NMEA0183_DECODE_DDC
    case NMEA0183_DDC: Error = NMEA0183_ProcessDDC(pStr, &pData->DDC); break;
#endif
#ifdef NMEA0183_DECODE_DLM
    case NMEA0183_DLM: Error = NMEA0183_ProcessDLM(pStr, &pData->DLM); break;
#endif
#ifdef NMEA0183_DECODE_DOR
    case NMEA0183_DOR: Error = NMEA0183_ProcessDOR(pStr, &pData->DOR); break;
#endif
#ifdef NMEA0183_DECODE_DPT
    case NMEA0183_DPT: Error = NMEA0183_ProcessDPT(pStr, &pData->DPT); break;
#endif
#ifdef NMEA0183_DECODE_DRU
    case NMEA0183_DRU: Error = NMEA0183_ProcessDRU(pStr, &pData->DRU); break;
#endif
#ifdef NMEA0183_DECODE_DSC
    case NMEA0183_DSC: Error = NMEA0183_ProcessDSC(pStr, &pData->DSC); break;
#endif
#ifdef NMEA0183_DECODE_DSE
    case NMEA0183_DSE: Error = NMEA0183_ProcessDSE(pStr, &pData->DSE); break;
#endif
#ifdef NMEA0183_DECODE_DSI
    case NMEA0183_DSI: Error = NMEA0183_ProcessDSI(pStr, &pData->DSCinit); break;
#endif
#ifdef NMEA0183_DECODE_DSR
    case NMEA0183_DSR: Error = NMEA0183_ProcessDSR(pStr, &pData->DSR); break;
#endif
#ifdef NMEA0183_DECODE_DTM
    case NMEA0183_DTM: Error = NMEA0183_ProcessDTM(pStr, &pData->DTM); break;
#endif
#ifdef NMEA0183_DECODE_EVE
    case NMEA0183_EVE: Error = NMEA0183_ProcessEVE(pStr, &pData->EVE); break;
#endif
#ifdef NMEA0183_DECODE_FIR
    case NMEA0183_FIR: Error = NMEA0183_ProcessFIR(pStr, &pData->FIR); break;
#endif
#ifdef NMEA0183_DECODE_FSI
    case NMEA0183_FSI: Error = NMEA0183_ProcessFSI(pStr, &pData->FSI); break;
#endif
#ifdef NMEA0183_DECODE_GBS
    case NMEA0183_GBS: Error = NMEA0183_ProcessGBS(pStr, &pData->GBS); break;
#endif
#ifdef NMEA0183_DECODE_GDA
    case NMEA0183_GDA: Error = NMEA0183_ProcessWPP(pStr, &pData->GDA); break;
#endif
#ifdef NMEA0183_DECODE_GDF
    case NMEA0183_GDF: Error = NMEA0183_ProcessWPP(pStr, &pData->GDF); break;
#endif
#ifdef NMEA0183_DECODE_GDP
    case NMEA0183_GDP: Error = NMEA0183_ProcessWPP(pStr, &pData->GDP); break;
#endif
#ifdef NMEA0183_DECODE_GFA
    case NMEA0183_GFA: Error = NMEA0183_ProcessGFA(pStr, &pData->GFA); break;
#endif
#ifdef NMEA0183_DECODE_GGA
    case NMEA0183_GGA: Error = NMEA0183_ProcessGGA(pStr, &pData->GGA); break;
#endif
#ifdef NMEA0183_DECODE_GLA
    case NMEA0183_GLA: Error = NMEA0183_ProcessWPP(pStr, &pData->GLA); break;
#endif
#ifdef NMEA0183_DECODE_GLC
    case NMEA0183_GLC: Error = NMEA0183_ProcessGLC(pStr, &pData->GLC); break;
#endif
#ifdef NMEA0183_DECODE_GLF
    case NMEA0183_GLF: Error = NMEA0183_ProcessWPP(pStr, &pData->GLF); break;
#endif
#ifdef NMEA0183_DECODE_GLL
    case NMEA0183_GLL: Error = NMEA0183_ProcessGLL(pStr, &pData->GLL); break;
#endif
#ifdef NMEA0183_DECODE_GLP
    case NMEA0183_GLP: Error = NMEA0183_ProcessWPP(pStr, &pData->GLP); break;
#endif
#ifdef NMEA0183_DECODE_GMP
    case NMEA0183_GMP: Error = NMEA0183_ProcessGMP(pStr, &pData->GMP); break;
#endif
#ifdef NMEA0183_DECODE_GNS
    case NMEA0183_GNS: Error = NMEA0183_ProcessGNS(pStr, &pData->GNS); break;
#endif
#ifdef NMEA0183_DECODE_GOA
    case NMEA0183_GOA: Error = NMEA0183_ProcessWPP(pStr, &pData->GOA); break;
#endif
#ifdef NMEA0183_DECODE_GOF
    case NMEA0183_GOF: Error = NMEA0183_ProcessWPP(pStr, &pData->GOF); break;
#endif
#ifdef NMEA0183_DECODE_GOP
    case NMEA0183_GOP: Error = NMEA0183_ProcessWPP(pStr, &pData->GOP); break;
#endif
#ifdef NMEA0183_DECODE_GRS
    case NMEA0183_GRS: Error = NMEA0183_ProcessGRS(pStr, &pData->GRS); break;
#endif
#ifdef NMEA0183_DECODE_GSA
    case NMEA0183_GSA: Error = NMEA0183_ProcessGSA(pStr, &pData->GSA); break;
#endif
#ifdef NMEA0183_DECODE_GST
    case NMEA0183_GST: Error = NMEA0183_ProcessGST(pStr, &pData->GST); break;
#endif
#ifdef NMEA0183_DECODE_GSV
    case NMEA0183_GSV: Error = NMEA0183_ProcessGSV(pStr, &pData->GSV); break;
#endif
#ifdef NMEA0183_DECODE_GTD
    case NMEA0183_GTD: Error = NMEA0183_ProcessGTD(pStr, &pData->GTD); break;
#endif
#ifdef NMEA0183_DECODE_GXA
    case NMEA0183_GXA: Error = NMEA0183_ProcessGXx(pStr, &pData->GXA); break;
#endif
#ifdef NMEA0183_DECODE_GXF
    case NMEA0183_GXF: Error = NMEA0183_ProcessGXx(pStr, &pData->GXF); break;
#endif
#ifdef NMEA0183_DECODE_GXP
    case NMEA0183_GXP: Error = NMEA0183_ProcessGXx(pStr, &pData->GXP); break;
#endif
#ifdef NMEA0183_DECODE_HBT
    case NMEA0183_HBT: Error = NMEA0183_ProcessHBT(pStr, &pData->HBT); break;
#endif
#ifdef NMEA0183_DECODE_HCC
    case NMEA0183_HCC: Error = NMEA0183_ProcessHCC(pStr, &pData->HCC); break;
#endif
#ifdef NMEA0183_DECODE_HCD
    case NMEA0183_HCD: Error = NMEA0183_ProcessHCD(pStr, &pData->HCD); break;
#endif
#ifdef NMEA0183_DECODE_HDG
    case NMEA0183_HDG: Error = NMEA0183_ProcessHDG(pStr, &pData->HDG); break;
#endif
#ifdef NMEA0183_DECODE_HDM
    case NMEA0183_HDM: Error = NMEA0183_ProcessHDM(pStr, &pData->HDM); break;
#endif
#ifdef NMEA0183_DECODE_HDT
    case NMEA0183_HDT: Error = NMEA0183_ProcessHDT(pStr, &pData->HDT); break;
#endif
#ifdef NMEA0183_DECODE_HMR
    case NMEA0183_HMR: Error = NMEA0183_ProcessHMR(pStr, &pData->HMR); break;
#endif
#ifdef NMEA0183_DECODE_HMS
    case NMEA0183_HMS: Error = NMEA0183_ProcessHMS(pStr, &pData->HMS); break;
#endif
#ifdef NMEA0183_DECODE_HSC
    case NMEA0183_HSC: Error = NMEA0183_ProcessHSC(pStr, &pData->HSC); break;
#endif
#ifdef NMEA0183_DECODE_HTC
    case NMEA0183_HTC: Error = NMEA0183_ProcessHTC(pStr, &pData->HTC); break;
#endif
#ifdef NMEA0183_DECODE_HTD
    case NMEA0183_HTD: Error = NMEA0183_ProcessHTD(pStr, &pData->HTD); break;
#endif
#ifdef NMEA0183_DECODE_HVD
    case NMEA0183_HVD: Error = NMEA0183_ProcessHVx(pStr, &pData->HVD); break;
#endif
#ifdef NMEA0183_DECODE_HVM
    case NMEA0183_HVM: Error = NMEA0183_ProcessHVx(pStr, &pData->HVM); break;
#endif
#ifdef NMEA0183_DECODE_IMA
    case NMEA0183_IMA: Error = NMEA0183_ProcessIMA(pStr, &pData->IMA); break;
#endif
#ifdef NMEA0183_DECODE_LCD
    case NMEA0183_LCD: Error = NMEA0183_ProcessLCD(pStr, &pData->LoranLCD); break;
#endif
#ifdef NMEA0183_DECODE_LR1
    case NMEA0183_LR1: Error = NMEA0183_ProcessLR1(pStr, &pData->LR1); break;
#endif
#ifdef NMEA0183_DECODE_LR2
    case NMEA0183_LR2: Error = NMEA0183_ProcessLR2(pStr, &pData->LR2); break;
#endif
#ifdef NMEA0183_DECODE_LR3
    case NMEA0183_LR3: Error = NMEA0183_ProcessLR3(pStr, &pData->LR3); break;
#endif
#ifdef NMEA0183_DECODE_LRF
    case NMEA0183_LRF: Error = NMEA0183_ProcessLRF(pStr, &pData->LRF); break;
#endif
#ifdef NMEA0183_DECODE_LRI
    case NMEA0183_LRI: Error = NMEA0183_ProcessLRI(pStr, &pData->LRI); break;
#endif
#ifdef NMEA0183_DECODE_MDA
    case NMEA0183_MDA: Error = NMEA0183_ProcessMDA(pStr, &pData->MDA); break;
#endif
#ifdef NMEA0183_DECODE_MEB
    case NMEA0183_MEB: Error = NMEA0183_ProcessMEB(pStr, &pData->MEB); break;
#endif
#ifdef NMEA0183_DECODE_MHU
    case NMEA0183_MHU: Error = NMEA0183_ProcessMHU(pStr, &pData->MHU); break;
#endif
#ifdef NMEA0183_DECODE_MLA
    case NMEA0183_MLA: Error = NMEA0183_ProcessMLA(pStr, &pData->MLA); break;
#endif
#ifdef NMEA0183_DECODE_MMB
    case NMEA0183_MMB: Error = NMEA0183_ProcessMMB(pStr, &pData->MMB); break;
#endif
#ifdef NMEA0183_DECODE_MSK
    case NMEA0183_MSK: Error = NMEA0183_ProcessMSK(pStr, &pData->MSK); break;
#endif
#ifdef NMEA0183_DECODE_MSS
    case NMEA0183_MSS: Error = NMEA0183_ProcessMSS(pStr, &pData->MSS); break;
#endif
#ifdef NMEA0183_DECODE_MTA
    case NMEA0183_MTA: Error = NMEA0183_ProcessMTA(pStr, &pData->MTA); break;
#endif
#ifdef NMEA0183_DECODE_MTW
    case NMEA0183_MTW: Error = NMEA0183_ProcessMTW(pStr, &pData->MTW); break;
#endif
#ifdef NMEA0183_DECODE_MWD
    case NMEA0183_MWD: Error = NMEA0183_ProcessMWD(pStr, &pData->MWD); break;
#endif
#ifdef NMEA0183_DECODE_MWH
    case NMEA0183_MWH: Error = NMEA0183_ProcessMWH(pStr, &pData->MWH); break;
#endif
#ifdef NMEA0183_DECODE_MWS
    case NMEA0183_MWS: Error = NMEA0183_ProcessMWS(pStr, &pData->MWS); break;
#endif
#ifdef NMEA0183_DECODE_MWV
    case NMEA0183_MWV: Error = NMEA0183_ProcessMWV(pStr, &pData->MWV); break;
#endif
#ifdef NMEA0183_DECODE_NRM
    case NMEA0183_NRM: Error = NMEA0183_ProcessNRM(pStr, &pData->NRM); break;
#endif
#ifdef NMEA0183_DECODE_NRX
    case NMEA0183_NRX: Error = NMEA0183_ProcessNRX(pStr, &pData->NRX); break;
#endif
#ifdef NMEA0183_DECODE_OLN
    case NMEA0183_OLN: Error = NMEA0183_ProcessOLN(pStr, &pData->OLN); break;
#endif
#ifdef NMEA0183_DECODE_OLW
    case NMEA0183_OLW: Error = NMEA0183_ProcessOLW(pStr, &pData->OLW); break;
#endif
#ifdef NMEA0183_DECODE_OMP
    case NMEA0183_OMP: Error = NMEA0183_ProcessOMP(pStr, &pData->OMP); break;
#endif
#ifdef NMEA0183_DECODE_ONZ
    case NMEA0183_ONZ: Error = NMEA0183_ProcessONZ(pStr, &pData->ONZ); break;
#endif
#ifdef NMEA0183_DECODE_OSD
    case NMEA0183_OSD: Error = NMEA0183_ProcessOSD(pStr, &pData->OSD); break;
#endif
#ifdef NMEA0183_DECODE_POS
    case NMEA0183_POS: Error = NMEA0183_ProcessPOS(pStr, &pData->POS); break;
#endif
#ifdef NMEA0183_DECODE_RLM
    case NMEA0183_RLM: Error = NMEA0183_ProcessRLM(pStr, &pData->RLM); break;
#endif
#ifdef NMEA0183_DECODE_RMA
    case NMEA0183_RMA: Error = NMEA0183_ProcessRMA(pStr, &pData->RMA); break;
#endif
#ifdef NMEA0183_DECODE_RMB
    case NMEA0183_RMB: Error = NMEA0183_ProcessRMB(pStr, &pData->RMB); break;
#endif
#ifdef NMEA0183_DECODE_RMC
    case NMEA0183_RMC: Error = NMEA0183_ProcessRMC(pStr, &pData->RMC); break;
#endif
#ifdef NMEA0183_DECODE_RNN
    case NMEA0183_RNN:
      Error = NMEA0183_ProcessRNN(pStr, &pData->RNN);
      pData->RNN.RouteNumber = (uint8_t)(((pRaw[4] - '0') * 10) + (pRaw[5] - '0')); // The two last characters of the address (checked above)
      break;
#endif
#ifdef NMEA0183_DECODE_ROT
    case NMEA0183_ROT: Error = NMEA0183_ProcessROT(pStr, &pData->ROT); break;
#endif
#ifdef NMEA0183_DECODE_RPM
    case NMEA0183_RPM: Error = NMEA0183_ProcessRPM(pStr, &pData->RPM); break;
#endif
#ifdef NMEA0183_DECODE_RSA
    case NMEA0183_RSA: Error = NMEA0183_ProcessRSA(pStr, &pData->RSA); break;
#endif
#ifdef NMEA0183_DECODE_RSD
    case NMEA0183_RSD: Error = NMEA0183_ProcessRSD(pStr, &pData->RSD); break;
#endif
#ifdef NMEA0183_DECODE_RTE
    case NMEA0183_RTE: Error = NMEA0183_ProcessRTE(pStr, &pData->RTE); break;
#endif
#ifdef NMEA0183_DECODE_SBK
    case NMEA0183_SBK: Error = NMEA0183_ProcessSBx(pStr, &pData->SBK); break;
#endif
#ifdef NMEA0183_DECODE_SCD
    case NMEA0183_SCD: Error = NMEA0183_ProcessSCD(pStr, &pData->LoranSCD); break;
#endif
#ifdef NMEA0183_DECODE_SCY
    case NMEA0183_SCY: Error = NMEA0183_ProcessSBx(pStr, &pData->SCY); break;
#endif
#ifdef NMEA0183_DECODE_SDB
    case NMEA0183_SDB: Error = NMEA0183_ProcessSDB(pStr, &pData->SDB); break;
#endif
#ifdef NMEA0183_DECODE_SFI
    case NMEA0183_SFI: Error = NMEA0183_ProcessSFI(pStr, &pData->SFI); break;
#endif
#ifdef NMEA0183_DECODE_SGD
    case NMEA0183_SGD: Error = NMEA0183_ProcessSGD(pStr, &pData->SGD); break;
#endif
#ifdef NMEA0183_DECODE_SGR
    case NMEA0183_SGR: Error = NMEA0183_ProcessSGR(pStr, &pData->SGR); break;
#endif
#ifdef NMEA0183_DECODE_SIU
    case NMEA0183_SIU: Error = NMEA0183_ProcessSIU(pStr, &pData->SIU); break;
#endif
#ifdef NMEA0183_DECODE_SLC
    case NMEA0183_SLC: Error = NMEA0183_ProcessSLC(pStr, &pData->SLC); break;
#endif
#ifdef NMEA0183_DECODE_SNC
    case NMEA0183_SNC: Error = NMEA0183_ProcessSNC(pStr, &pData->SNC); break;
#endif
#ifdef NMEA0183_DECODE_SNU
    case NMEA0183_SNU: Error = NMEA0183_ProcessSBx(pStr, &pData->SNU); break;
#endif
#ifdef NMEA0183_DECODE_SPS
    case NMEA0183_SPS: Error = NMEA0183_ProcessSDB(pStr, &pData->SPS); break;
#endif
#ifdef NMEA0183_DECODE_SSD
    case NMEA0183_SSD: Error = NMEA0183_ProcessSSD(pStr, &pData->SSD); break;
#endif
#ifdef NMEA0183_DECODE_SSF
    case NMEA0183_SSF: Error = NMEA0183_ProcessSSF(pStr, &pData->SSF); break;
#endif
#ifdef NMEA0183_DECODE_STC
    case NMEA0183_STC: Error = NMEA0183_ProcessSTC(pStr, &pData->STC); break;
#endif
#ifdef NMEA0183_DECODE_STN
    case NMEA0183_STN: Error = NMEA0183_ProcessSTN(pStr, &pData->STN); break;
#endif
#ifdef NMEA0183_DECODE_STR
    case NMEA0183_STR: Error = NMEA0183_ProcessSTR(pStr, &pData->STR); break;
#endif
#ifdef NMEA0183_DECODE_SYS
    case NMEA0183_SYS: Error = NMEA0183_ProcessSYS(pStr, &pData->SYS); break;
#endif
#ifdef NMEA0183_DECODE_TEC
    case NMEA0183_TEC: Error = NMEA0183_ProcessTEC(pStr, &pData->TEC); break;
#endif
#ifdef NMEA0183_DECODE_TEP
    case NMEA0183_TEP: Error = NMEA0183_ProcessTEP(pStr, &pData->TEP); break;
#endif
#ifdef NMEA0183_DECODE_TGA
    case NMEA0183_TGA: Error = NMEA0183_ProcessTGA(pStr, &pData->TGA); break;
#endif
#ifdef NMEA0183_DECODE_THS
    case NMEA0183_THS: Error = NMEA0183_ProcessTHS(pStr, &pData->THS); break;
#endif
#ifdef NMEA0183_DECODE_TIF
    case NMEA0183_TIF: Error = NMEA0183_ProcessTIF(pStr, &pData->TIF); break;
#endif
#ifdef NMEA0183_DECODE_TLB
    case NMEA0183_TLB: Error = NMEA0183_ProcessTLB(pStr, &pData->TLB); break;
#endif
#ifdef NMEA0183_DECODE_TLL
    case NMEA0183_TLL: Error = NMEA0183_ProcessTLL(pStr, &pData->TLL); break;
#endif
#ifdef NMEA0183_DECODE_TRF
    case NMEA0183_TRF: Error = NMEA0183_ProcessTRF(pStr, &pData->TRF); break;
#endif
#ifdef NMEA0183_DECODE_TRP
    case NMEA0183_TRP: Error = NMEA0183_ProcessTRP(pStr, &pData->TRP); break;
#endif
#ifdef NMEA0183_DECODE_TRS
    case NMEA0183_TRS: Error = NMEA0183_ProcessTRS(pStr, &pData->TRS); break;
#endif
#ifdef NMEA0183_DECODE_TTD
    case NMEA0183_TTD: Error = NMEA0183_ProcessTTD(pStr, &pData->TTD); break;
#endif
#ifdef NMEA0183_DECODE_TTM
    case NMEA0183_TTM: Error = NMEA0183_ProcessTTM(pStr, &pData->TTM); break;
#endif
#ifdef NMEA0183_DECODE_TUT
    case NMEA0183_TUT: Error = NMEA0183_ProcessTUT(pStr, &pData->TUT); break;
#endif
#ifdef NMEA0183_DECODE_TXT
    case NMEA0183_TXT: Error = NMEA0183_ProcessTXT(pStr, &pData->TXT); break;
#endif
#ifdef NMEA0183_DECODE_VBW
    case NMEA0183_VBW: Error = NMEA0183_ProcessVBW(pStr, &pData->VBW); break;
#endif
#ifdef NMEA0183_DECODE_VCD
    case NMEA0183_VCD: Error = NMEA0183_ProcessVCD(pStr, &pData->VCD); break;
#endif
#ifdef NMEA0183_DECODE_VDM
    case NMEA0183_VDM: Error = NMEA0183_ProcessVDx(pStr, &pData->VDM); break;
#endif
#ifdef NMEA0183_DECODE_VDO
    case NMEA0183_VDO: Error = NMEA0183_ProcessVDx(pStr, &pData->VDO); break;
#endif
#ifdef NMEA0183_DECODE_VDR
    case NMEA0183_VDR: Error = NMEA0183_ProcessVDR(pStr, &pData->VDR); break;
#endif
#ifdef NMEA0183_DECODE_VHW
    case NMEA0183_VHW: Error = NMEA0183_ProcessVHW(pStr, &pData->VHW); break;
#endif
#ifdef NMEA0183_DECODE_VLW
    case NMEA0183_VLW: Error = NMEA0183_ProcessVLW(pStr, &pData->VLW); break;
#endif
#ifdef NMEA0183_DECODE_VPE
    case NMEA0183_VPE: Error = NMEA0183_ProcessVPE(pStr, &pData->VPE); break;
#endif
#ifdef NMEA0183_DECODE_VPW
    case NMEA0183_VPW: Error = NMEA0183_ProcessVPW(pStr, &pData->VPW); break;
#endif
#ifdef NMEA0183_DECODE_VSD
    case NMEA0183_VSD: Error = NMEA0183_ProcessVSD(pStr, &pData->VSD); break;
#endif
#ifdef NMEA0183_DECODE_VTA
    case NMEA0183_VTA: Error = NMEA0183_ProcessVTx(pStr, &pData->VTA); break;
#endif
#ifdef NMEA0183_DECODE_VTG
    case NMEA0183_VTG: Error = NMEA0183_ProcessVTG(pStr, &pData->VTG); break;
#endif
#ifdef NMEA0183_DECODE_VTI
    case NMEA0183_VTI: Error = NMEA0183_ProcessVTx(pStr, &pData->VTI); break;
#endif
#ifdef NMEA0183_DECODE_VWE
    case NMEA0183_VWE: Error = NMEA0183_ProcessVWE(pStr, &pData->VWE); break;
#endif
#ifdef NMEA0183_DECODE_VWR
    case NMEA0183_VWR: Error = NMEA0183_ProcessVWR(pStr, &pData->VWR); break;
#endif
#ifdef NMEA0183_DECODE_VWT
    case NMEA0183_VWT: Error = NMEA0183_ProcessVWR(pStr, &pData->VWT); break;
#endif
#ifdef NMEA0183_DECODE_WCV
    case NMEA0183_WCV: Error = NMEA0183_ProcessWCV(pStr, &pData->WCV); break;
#endif
#ifdef NMEA0183_DECODE_WDC
    case NMEA0183_WDC: Error = NMEA0183_ProcessWDx(pStr, &pData->WDC); break;
#endif
#ifdef NMEA0183_DECODE_WDR
    case NMEA0183_WDR: Error = NMEA0183_ProcessWDx(pStr, &pData->WDR); break;
#endif
#ifdef NMEA0183_DECODE_WFM
    case NMEA0183_WFM: Error = NMEA0183_ProcessWFM(pStr, &pData->WFM); break;
#endif
#ifdef NMEA0183_DECODE_WNC
    case NMEA0183_WNC: Error = NMEA0183_ProcessWNC(pStr, &pData->WNC); break;
#endif
#ifdef NMEA0183_DECODE_WNR
    case NMEA0183_WNR: Error = NMEA0183_ProcessWNC(pStr, &pData->WNR); break;
#endif
#ifdef NMEA0183_DECODE_WPL
    case NMEA0183_WPL: Error = NMEA0183_ProcessWPL(pStr, &pData->WPL); break;
#endif
#ifdef NMEA0183_DECODE_XDR
    case NMEA0183_XDR: Error = NMEA0183_ProcessXDR(pStr, &pData->XDR); break;
#endif
#ifdef NMEA0183_DECODE_XTE
    case NMEA0183_XTE: Error = NMEA0183_ProcessXTE(pStr, &pData->XTE); break;
#endif
#ifdef NMEA0183_DECODE_XTR
    case NMEA0183_XTR: Error = NMEA0183_ProcessXTR(pStr, &pData->XTR); break;
#endif
#ifdef NMEA0183_DECODE_YWP
    case NMEA0183_YWP: Error = NMEA0183_ProcessYWP(pStr, &pData->YWP); break;
#endif
#ifdef NMEA0183_DECODE_YWS
    case NMEA0183_YWS: Error = NMEA0183_ProcessYWS(pStr, &pData->YWS); break;
#endif
#ifdef NMEA0183_DECODE_ZCD
    case NMEA0183_ZCD: Error = NMEA0183_ProcessZCD(pStr, &pData->ZCD); break;
#endif
#ifdef NMEA0183_DECODE_ZDA
    case NMEA0183_ZDA: Error = NMEA0183_ProcessZDA(pStr, &pData->ZDA); break;
#endif
#ifdef NMEA0183_DECODE_ZDL
    case NMEA0183_ZDL: Error = NMEA0183_ProcessZDL(pStr, &pData->ZDL); break;
#endif
#ifdef NMEA0183_DECODE_ZEV
    case NMEA0183_ZEV: Error = NMEA0183_ProcessZEV(pStr, &pData->ZEV); break;
#endif
#ifdef NMEA0183_DECODE_ZFI
    case NMEA0183_ZFI: Error = NMEA0183_ProcessZTx(pStr, &pData->ZFI); break;
#endif
#ifdef NMEA0183_DECODE_ZFO
    case NMEA0183_ZFO: Error = NMEA0183_ProcessZTx(pStr, &pData->ZFO); break;
#endif
#ifdef NMEA0183_DECODE_ZLZ
    case NMEA0183_ZLZ: Error = NMEA0183_ProcessZLZ(pStr, &pData->ZLZ); break;
#endif
#ifdef NMEA0183_DECODE_ZPI
    case NMEA0183_ZPI: Error = NMEA0183_ProcessZTx(pStr, &pData->ZPI); break;
#endif
#ifdef NMEA0183_DECODE_ZTA
    case NMEA0183_ZTA: Error = NMEA0183_ProcessZTx(pStr, &pData->ZTA); break;
#endif
#ifdef NMEA0183_DECODE_ZTE
    case NMEA0183_ZTE: Error = NMEA0183_ProcessZTx(pStr, &pData->ZTE); break;
#endif
#ifdef NMEA0183_DECODE_ZTG
    case NMEA0183_ZTG: Error = NMEA0183_ProcessZTx(pStr, &pData->ZTG); break;
#endif
#ifdef NMEA0183_DECODE_ZTI
    case NMEA0183_ZTI: Error = NMEA0183_ProcessZTx(pStr, &pData->ZTI); break;
#endif
#ifdef NMEA0183_DECODE_ZWP
    case NMEA0183_ZWP: Error = NMEA0183_ProcessZTx(pStr, &pData->ZWP); break;
#endif
#ifdef NMEA0183_DECODE_ZZU
    case NMEA0183_ZZU: Error = NMEA0183_ProcessZZU(pStr, &pData->ZZU); break;
#endif

    default:
      {                                                           // Copy the unknown frame for the user (never read after the end of the string)
        size_t zChar = 0;
        while ((zChar < (NMEA0183_FRAME_BUFFER_SIZE - 1)) && (pRaw[zChar] != '\0')) { pData->Frame[zChar] = pRaw[zChar]; ++zChar; }
        while (zChar < NMEA0183_FRAME_BUFFER_SIZE) { pData->Frame[zChar] = '\0'; ++zChar; }
      }
      pData->SentenceID = NMEA0183_UNKNOWN;                       // Sentence ID unknown by this library. User needs to parce externaly
      Error = ERR__UNKNOWN_ELEMENT;
  }
  pData->ParseIsValid = (Error == ERR_OK);
  return Error;
}


#ifdef NMEA0183_USE_INPUT_BUFFER
//=============================================================================
// Process the NMEA0183 frame (used with the decode structure)
//=============================================================================
eERRORRESULT NMEA0183_ProcessFrame(NMEA0183_DecodeInput* pDecoder, NMEA0183_DecodedData* pData)
{
#ifdef CHECK_NULL_PARAM
  if ((pDecoder == NULL) || (pData == NULL)) return ERR__PARAMETER_ERROR;
#endif
  eERRORRESULT Error = ERR_OK;
  pData->ParseIsValid = false;
  pDecoder->State = NMEA0183_IN_PROCESS;                                  //Frame is in process

  //--- Frame control ---
  if (pDecoder->Overflow)                                                 // The frame was longer than the buffer
  {
    pDecoder->State = NMEA0183_WAIT_START;                                // Frame is Processed, wait for a new frame
    return ERR__BUFFER_FULL;
  }
  if ((pDecoder->RawFrame[0] != NMEA0183_START_DELIMITER) && (pDecoder->RawFrame[0] != NMEA0183_START_ENCAPSULATION_DELIMITER)) // The frame shall start with '$' or '!'
  {
    pDecoder->State = NMEA0183_WAIT_START;                                // Frame is Processed, wait for a new frame
    return ERR__BAD_FRAME_TYPE;
  }
  uint8_t FrameCRC = 0;
  if ((pDecoder->PosCRC < sizeof(pDecoder->CRCchars)) || (__NMEA0183_ChecksumToValue(&pDecoder->CRCchars[0], &FrameCRC) == false) || (FrameCRC != pDecoder->CurrCalcCRC)) // The frame shall have two hexadecimal digits that correspond to the CRC calculated
  {
    pDecoder->State = NMEA0183_WAIT_START;                                // Frame is Processed, wait for a new frame
    return ERR__CRC_ERROR;
  }

  //--- Parse data ---
  Error = __NMEA0183_DecodeSentence(&pDecoder->RawFrame[0], pData);       // Process string sentence
  pDecoder->State = NMEA0183_WAIT_START;                                  // Frame is Processed, wait for a new frame
  return Error;
}
#endif
//-----------------------------------------------------------------------------



//=============================================================================
// Process the NMEA0183 frame string line
//=============================================================================
eERRORRESULT NMEA0183_ProcessLine(const char* string, NMEA0183_DecodedData* pData)
{
#ifdef CHECK_NULL_PARAM
  if ((string == NULL) || (pData == NULL)) return ERR__PARAMETER_ERROR;
#endif
  pData->ParseIsValid = false;
  char* pStr = (char*)string;

  //--- Frame control ---
  if ((*pStr != NMEA0183_START_DELIMITER) && (*pStr != NMEA0183_START_ENCAPSULATION_DELIMITER)) return ERR__BAD_FRAME_TYPE; // The frame shall start with '$' or '!'
  ++pStr;                                                                                                                   // Parsing: Skip the '$' or '!' (start delimiter)
  uint8_t CurrCalcCRC = 0;
  while ((*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0')) { CurrCalcCRC ^= (uint8_t)*pStr; ++pStr; }              // Calculate CRC of the frame
  if (*pStr == '\0') return ERR__CRC_ERROR;                                                                                 // The frame shall contain a '*' (checksum delimiter)
  ++pStr;                                                                                                                   // Parsing: Skip the '*' (checksum delimiter)
  uint8_t FrameCRC = 0;
  if (__NMEA0183_ChecksumToValue(pStr, &FrameCRC) == false) return ERR__CRC_ERROR;                                          // The frame shall have two hexadecimal digits for the CRC
  if (FrameCRC != CurrCalcCRC) return ERR__CRC_ERROR;                                                                       // The frame CRC shall correspond to the one calculated

  //--- Parse data ---
  return __NMEA0183_DecodeSentence(string, pData);                                                                          // Process string sentence
}

//-----------------------------------------------------------------------------





//********************************************************************************************************************
// NMEA0183 tools API
//********************************************************************************************************************
//=============================================================================
// Convert a year of 2 digits to a full year
//=============================================================================
uint16_t NMEA0183_YearToFullYear(uint16_t year)
{
  if (year >= 100u) return year;                                    // Already a full year (or no value)
  return (uint16_t)(year >= 80u ? (1900u + year) : (2000u + year)); // 80..99 = 1980..1999 (the GPS time began in 1980), 00..79 = 2000..2079
}


#if defined(NMEA0183_DECODE_VDM) || defined(NMEA0183_DECODE_VDO)
//=============================================================================
// Get bits of the payload of a VDM or VDO sentence (AIS message)
//=============================================================================
uint32_t NMEA0183_VDMgetBits(const NMEA0183_VDxdata* pVDx, uint16_t bitOffset, uint8_t bitCount)
{
#ifdef CHECK_NULL_PARAM
  if (pVDx == NULL) return 0;
#endif
  if (bitCount > 32u) bitCount = 32u;
  size_t Length = 0;                                                    // Length of the payload: the characters after the 0 terminal are not part of it
  while ((Length < sizeof(pVDx->Payload)) && (pVDx->Payload[Length] != '\0')) ++Length;
  uint32_t Result = 0;
  for (uint32_t z = 0; z < bitCount; ++z)
  {
    const uint32_t BitPos  = (uint32_t)bitOffset + z;
    const uint32_t CharPos = BitPos / 6u;                               // Each character of the payload gives 6 bits
    uint32_t Bit = 0;                                                   // After the end of the payload: 0
    if (CharPos < Length)
    {
      uint32_t Value = (uint32_t)(uint8_t)pVDx->Payload[CharPos] - 48u; // 6-bit ASCII armoring: '0'..'W' = 0..39, '`'..'w' = 40..63
      if (Value > 40u) Value -= 8u;
      Bit = (Value >> (5u - (BitPos % 6u))) & 1u;
    }
    Result = (Result << 1) | Bit;
  }
  return Result;
}
#endif

//-----------------------------------------------------------------------------



#ifdef NMEA0183_FLOAT_BASED_TOOLS
//=============================================================================
// [STATIC] Sign of the degree minute and degree minute seconds
//=============================================================================
// The sign is on the Degree. If the Degree is 0 (coordinate between -1 and 0 degree) it is on the Minute, and for the degree minute seconds, on the Seconds if the Minute is also 0
static void __NMEA0183_SignDegreeMinute(NMEA0183_DegreeMinute* pDegMinute, bool negative)
{
  if (!negative) return;
  if (pDegMinute->Degree != 0) pDegMinute->Degree = (int16_t)-pDegMinute->Degree;
  else                         pDegMinute->Minute = -pDegMinute->Minute;
}

static void __NMEA0183_SignDegreeMinuteSeconds(NMEA0183_DegreeMinuteSeconds* pDegMinSec, bool negative)
{
  if (!negative) return;
  if (pDegMinSec->Degree != 0)      pDegMinSec->Degree = (int16_t)-pDegMinSec->Degree;
  else if (pDegMinSec->Minute != 0) pDegMinSec->Minute = (int8_t)-pDegMinSec->Minute;
  else                              pDegMinSec->Seconds = -pDegMinSec->Seconds;
}

static bool __NMEA0183_IsDegreeMinuteNegative(const NMEA0183_DegreeMinute* pDegMinute)
{
  return (pDegMinute->Degree < 0) || ((pDegMinute->Degree == 0) && (pDegMinute->Minute < 0.0));
}

static bool __NMEA0183_IsDegreeMinuteSecondsNegative(const NMEA0183_DegreeMinuteSeconds* pDegMinSec)
{
  return (pDegMinSec->Degree < 0) || ((pDegMinSec->Degree == 0) && ((pDegMinSec->Minute < 0) || ((pDegMinSec->Minute == 0) && (pDegMinSec->Seconds < 0.0))));
}

//-----------------------------------------------------------------------------



//=============================================================================
// Convert coordinate to degree (D.d)
//=============================================================================
eERRORRESULT NMEA0183_CoordinateToDegree(NMEA0183_Coordinate* pCoordinate, double* pDegree)
{
#ifdef CHECK_NULL_PARAM
  if ((pCoordinate == NULL) || (pDegree == NULL)) return ERR__PARAMETER_ERROR;
#endif
  if (pCoordinate->Minute == NMEA0183_NO_VALUE) return ERR__NO_DATA_AVAILABLE;
  *pDegree = ((double)pCoordinate->Minute / (10000000.0 * 60.0));                               // Get .d (M.m / 60)
  *pDegree += (double)pCoordinate->Degree;                                                      // Add D
  if ((pCoordinate->Direction == 'S') || (pCoordinate->Direction == 'W')) *pDegree = -*pDegree; // South and west are negative
  return ERR_OK;
}


//=============================================================================
// Convert coordinate to degree minute (D M.m)
//=============================================================================
eERRORRESULT NMEA0183_CoordinateToDegreeMinute(NMEA0183_Coordinate* pCoordinate, NMEA0183_DegreeMinute* pDegMinute)
{
#ifdef CHECK_NULL_PARAM
  if ((pCoordinate == NULL) || (pDegMinute == NULL)) return ERR__PARAMETER_ERROR;
#endif
  if (pCoordinate->Minute == NMEA0183_NO_VALUE) return ERR__NO_DATA_AVAILABLE;
  pDegMinute->Degree = (int16_t)pCoordinate->Degree;                                                           // Get D
  pDegMinute->Minute = (double)pCoordinate->Minute / 10000000.0;                                               // Get M.m
  __NMEA0183_SignDegreeMinute(pDegMinute, (pCoordinate->Direction == 'S') || (pCoordinate->Direction == 'W')); // South and west are negative
  return ERR_OK;
}


//=============================================================================
// Convert coordinate to degree minute seconds (D M S.s)
//=============================================================================
eERRORRESULT NMEA0183_CoordinateToDegreeMinuteSeconds(NMEA0183_Coordinate* pCoordinate, NMEA0183_DegreeMinuteSeconds* pDegMinSec)
{
#ifdef CHECK_NULL_PARAM
  if ((pCoordinate == NULL) || (pDegMinSec == NULL)) return ERR__PARAMETER_ERROR;
#endif
  if (pCoordinate->Minute == NMEA0183_NO_VALUE) return ERR__NO_DATA_AVAILABLE;
  const uint32_t Minute = pCoordinate->Minute / 10000000u;            // Get M
  const uint32_t Value  = pCoordinate->Minute - (Minute * 10000000u); // Get .m
  pDegMinSec->Degree  = (int16_t)pCoordinate->Degree;                 // Get D
  pDegMinSec->Minute  = (int8_t)Minute;
  pDegMinSec->Seconds = (double)Value * (60.0 / 10000000.0);                                                          // Get S.s (.m * 60 = S.s)
  __NMEA0183_SignDegreeMinuteSeconds(pDegMinSec, (pCoordinate->Direction == 'S') || (pCoordinate->Direction == 'W')); // South and west are negative
  return ERR_OK;
}

//-----------------------------------------------------------------------------



//=============================================================================
// Convert degree (D.d) to degree minute (D M.m)
//=============================================================================
eERRORRESULT NMEA0183_DegreeToDegreeMinute(double degree, NMEA0183_DegreeMinute* pDegMinute)
{
#ifdef CHECK_NULL_PARAM
  if (pDegMinute == NULL) return ERR__PARAMETER_ERROR;
#endif
  if (isnan(degree) || (fabs(degree) >= 32768.0)) return ERR__NO_DATA_AVAILABLE;
  const double Value = fabs(degree);
  pDegMinute->Degree = (int16_t)Value;                              // Get D
  pDegMinute->Minute = (Value - (double)pDegMinute->Degree) * 60.0; // Get M.m (.d * 60 = M.m)
  __NMEA0183_SignDegreeMinute(pDegMinute, degree < 0.0);
  return ERR_OK;
}


//=============================================================================
// Convert degree (D.d) to degree minute seconds (D M S.s)
//=============================================================================
eERRORRESULT NMEA0183_DegreeToDegreeMinuteSeconds(double degree, NMEA0183_DegreeMinuteSeconds* pDegMinSec)
{
#ifdef CHECK_NULL_PARAM
  if (pDegMinSec == NULL) return ERR__PARAMETER_ERROR;
#endif
  if (isnan(degree) || (fabs(degree) >= 32768.0)) return ERR__NO_DATA_AVAILABLE;
  double Value = fabs(degree);
  pDegMinSec->Degree  = (int16_t)Value;                         // Get D
  Value = (Value - (double)pDegMinSec->Degree);
  pDegMinSec->Minute  = (int8_t)(Value * 60.0);                 // Get M (.d * 60 = M.m)
  Value = (Value - ((double)pDegMinSec->Minute / 60.0));
  pDegMinSec->Seconds = (Value * 3600.0);                       // Get S.s (.m * 60 = S.s)
  __NMEA0183_SignDegreeMinuteSeconds(pDegMinSec, degree < 0.0);
  return ERR_OK;
}


//=============================================================================
// Convert degree minute (D M.m) to degree (D.d)
//=============================================================================
eERRORRESULT NMEA0183_DegreeMinuteToDegree(NMEA0183_DegreeMinute* pDegMinute, double* pDegree)
{
#ifdef CHECK_NULL_PARAM
  if ((pDegMinute == NULL) || (pDegree == NULL)) return ERR__PARAMETER_ERROR;
#endif
  if (isnan(pDegMinute->Minute)) return ERR__NO_DATA_AVAILABLE;
  *pDegree = fabs((double)pDegMinute->Degree) + (fabs(pDegMinute->Minute) / 60.0); // Get D.d (D + M.m / 60)
  if (__NMEA0183_IsDegreeMinuteNegative(pDegMinute)) *pDegree = -*pDegree;
  return ERR_OK;
}


//=============================================================================
// Convert degree minute (D M.m) to degree minute seconds (D M S.s)
//=============================================================================
eERRORRESULT NMEA0183_DegreeMinuteToDegreeMinuteSeconds(NMEA0183_DegreeMinute* pDegMinute, NMEA0183_DegreeMinuteSeconds* pDegMinSec)
{
#ifdef CHECK_NULL_PARAM
  if ((pDegMinute == NULL) || (pDegMinSec == NULL)) return ERR__PARAMETER_ERROR;
#endif
  if (isnan(pDegMinute->Minute)) return ERR__NO_DATA_AVAILABLE;
  const bool Negative = __NMEA0183_IsDegreeMinuteNegative(pDegMinute);
  const double MinuteValue = fabs(pDegMinute->Minute);
  pDegMinSec->Degree  = (int16_t)fabs((double)pDegMinute->Degree);         // Get D
  pDegMinSec->Minute  = (int8_t)MinuteValue;                               // Get M from M.m
  pDegMinSec->Seconds = (MinuteValue - (double)pDegMinSec->Minute) * 60.0; // Get S.s (.m * 60 = S.s)
  __NMEA0183_SignDegreeMinuteSeconds(pDegMinSec, Negative);
  return ERR_OK;
}


//=============================================================================
// Convert degree minute seconds (D M S.s) to degree (D.d)
//=============================================================================
eERRORRESULT NMEA0183_DegreeMinuteSecondsToDegree(NMEA0183_DegreeMinuteSeconds* pDegMinSec, double* pDegree)
{
#ifdef CHECK_NULL_PARAM
  if ((pDegMinSec == NULL) || (pDegree == NULL)) return ERR__PARAMETER_ERROR;
#endif
  if (isnan(pDegMinSec->Seconds)) return ERR__NO_DATA_AVAILABLE;
  *pDegree = fabs((double)pDegMinSec->Degree) + (fabs((double)pDegMinSec->Minute) / 60.0) + (fabs(pDegMinSec->Seconds) / 3600.0); // Get D.d (D + M/60 + S.s/3600)
  if (__NMEA0183_IsDegreeMinuteSecondsNegative(pDegMinSec)) *pDegree = -*pDegree;
  return ERR_OK;
}


//=============================================================================
// Convert degree minute seconds (D M S.s) to degree minute (D M.m)
//=============================================================================
eERRORRESULT NMEA0183_DegreeMinuteSecondsToDegreeMinute(NMEA0183_DegreeMinuteSeconds* pDegMinSec, NMEA0183_DegreeMinute* pDegMinute)
{
#ifdef CHECK_NULL_PARAM
  if ((pDegMinSec == NULL) || (pDegMinute == NULL)) return ERR__PARAMETER_ERROR;
#endif
  if (isnan(pDegMinSec->Seconds)) return ERR__NO_DATA_AVAILABLE;
  const bool Negative = __NMEA0183_IsDegreeMinuteSecondsNegative(pDegMinSec);
  pDegMinute->Degree = (int16_t)fabs((double)pDegMinSec->Degree);                             // Get D
  pDegMinute->Minute = fabs((double)pDegMinSec->Minute) + (fabs(pDegMinSec->Seconds) / 60.0); // Get M.m (M + S.s / 60)
  __NMEA0183_SignDegreeMinute(pDegMinute, Negative);
  return ERR_OK;
}

//-----------------------------------------------------------------------------
#endif // NMEA0183_FLOAT_BASED_TOOLS
//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
#ifdef NMEA0183_USE_AIS
//********************************************************************************************************************
// AIS messages (option NMEA0183_USE_AIS)
//********************************************************************************************************************
#define NMEA0183_AIS_NA_LONGITUDE        ( 108600000 ) // 181 degrees in 1/10000 minute
#define NMEA0183_AIS_NA_LATITUDE         (  54600000 ) // 91 degrees in 1/10000 minute
#define NMEA0183_AIS_NA_LONGITUDE_TENTH  (    108600 ) // 181 degrees in 1/10 minute
#define NMEA0183_AIS_NA_LATITUDE_TENTH   (     54600 ) // 91 degrees in 1/10 minute

//-----------------------------------------------------------------------------



//=============================================================================
// Prototypes for private functions
//=============================================================================
/*! @brief Value of a character of the 6-bit ASCII armoring
 * @param[in] character Is the character of the payload
 * @return Returns 0 to 63, or 0xFF if the character is not part of the armoring
 */
static uint8_t __NMEA0183_AISarmorValue(char character);
/*! @brief Get a value that can be 'not available'
 * @param[in] *pPayload Is the message
 * @param[in] bitOffset Is the position of the first bit
 * @param[in] bitCount Is the count of bits
 * @param[in] notAvailable Is the value of the message that means 'not available'
 * @return Returns the value, or NMEA0183_NO_VALUE if not available
 */
static uint32_t __NMEA0183_AISgetValue(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount, uint32_t notAvailable);
/*! @brief Get a coordinate that can be 'not available'
 * @param[in] *pPayload Is the message
 * @param[in] bitOffset Is the position of the first bit
 * @param[in] bitCount Is the count of bits
 * @param[in] notAvailable Is the value of the message that means 'not available'
 * @return Returns the value, or NMEA0183_NO_VALUE_S32 if not available
 */
static int32_t __NMEA0183_AISgetCoordinate(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount, int32_t notAvailable);
/*! @brief Decode the position, the course and the heading common to the position reports of the class B (messages 18 and 19)
 * @param[in] *pPayload Is the message
 * @param[out] *pPosition Is the structure of the message 18 to fill
 */
static void __NMEA0183_AISclassBposition(const NMEA0183_AISpayload* const pPayload, NMEA0183_AISpositionB* const pPosition);
/*! @brief Decode the messages 25 and 26
 * @param[in] *pPayload Is the message
 * @param[in] type Is 25 or 26
 * @param[out] *pData Is the structure to fill
 * @return Returns #ERR_OK or #ERR__BAD_DATA_SIZE
 */
static eERRORRESULT __NMEA0183_AISslotBinary(const NMEA0183_AISpayload* const pPayload, uint8_t type, NMEA0183_AISslotBinary* const pData);
//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
//=============================================================================
// Initialize an assembler of AIS messages
//=============================================================================
void NMEA0183_AISinit(NMEA0183_AISassembler* const pAssembler)
{
#ifdef CHECK_NULL_PARAM
  if (pAssembler == NULL) return;
#endif
  (void)memset(pAssembler, 0, sizeof(*pAssembler));
}


//=============================================================================
// [STATIC] Value of a character of the 6-bit ASCII armoring
//=============================================================================
uint8_t __NMEA0183_AISarmorValue(char character)
{
  const uint8_t Code = (uint8_t)character;
  if ((Code >= '0') && (Code <= 'W')) return (uint8_t)(Code - '0');      // 0 to 39
  if ((Code >= '`') && (Code <= 'w')) return (uint8_t)(Code - '0' - 8u); // 40 to 63
  return 0xFFu;
}


//=============================================================================
// Add the sentence VDM or VDO to the message being received
//=============================================================================
eERRORRESULT NMEA0183_AISaddSentence(NMEA0183_AISassembler* const pAssembler, const NMEA0183_VDxdata* const pSentence, bool ownVessel, NMEA0183_AISpayload* const pPayload)
{
#ifdef CHECK_NULL_PARAM
  if ((pAssembler == NULL) || (pSentence == NULL) || (pPayload == NULL)) return ERR__PARAMETER_ERROR;
#endif
  const uint8_t Total = pSentence->TotalFragments;
  const uint8_t Number = pSentence->FragmentNumber;
  if ((Total == 0) || (Total > 9u) || (Number == 0) || (Number > Total)) return ERR__BAD_DATA;
  size_t Length = 0;
  while ((Length < sizeof(pSentence->Payload)) && (pSentence->Payload[Length] != '\0'))
  {
    if (__NMEA0183_AISarmorValue(pSentence->Payload[Length]) == 0xFFu) return ERR__BAD_DATA; // Not a character of the armoring
    ++Length;
  }
  if (Length == 0) return ERR__BAD_DATA;
  const uint8_t FillBits = (Number == Total ? pSentence->FillBits : 0u);                     // The fill bits are only at the end of the message
  if (FillBits > 5u) return ERR__BAD_DATA;

  //--- Search the message being received ---
  NMEA0183_AISassembly* pSlot = NULL;
  for (size_t z = 0; (z < NMEA0183_AIS_ASSEMBLY_COUNT) && (pSlot == NULL); ++z)
  {
    NMEA0183_AISassembly* p = &pAssembler->Slots[z];
    if ((p->TotalFragments != 0) && (p->SequentialID == pSentence->SequentialID) && (p->Channel == pSentence->Channel) && (p->OwnVessel == ownVessel)) pSlot = p;
  }
  if (Total == 1u) pSlot = NULL;                                                             // A complete message does not use the slots

  const char* pData = pSentence->Payload;
  size_t DataLength = Length;
  if (Total > 1u)
  {
    if (Number == 1u)                                                                        // Start of a message: free slot, else the oldest one
    {
      for (size_t z = 0; (z < NMEA0183_AIS_ASSEMBLY_COUNT) && (pSlot == NULL); ++z)
        if (pAssembler->Slots[z].TotalFragments == 0) pSlot = &pAssembler->Slots[z];
      if (pSlot == NULL)
      {
        pSlot = &pAssembler->Slots[0];
        for (size_t z = 1; z < NMEA0183_AIS_ASSEMBLY_COUNT; ++z)
          if ((uint8_t)(pAssembler->Count - pAssembler->Slots[z].Age) > (uint8_t)(pAssembler->Count - pSlot->Age)) pSlot = &pAssembler->Slots[z];
      }
      pSlot->TotalFragments = Total;
      pSlot->NextFragment   = 1u;
      pSlot->SequentialID   = pSentence->SequentialID;
      pSlot->Channel        = pSentence->Channel;
      pSlot->OwnVessel      = ownVessel;
      pSlot->Length         = 0;
      pSlot->Age            = ++pAssembler->Count;
    }
    if (pSlot == NULL) return ERR__BAD_DATA;                                                 // The first sentence of the message has not been received
    if ((pSlot->TotalFragments != Total) || (pSlot->NextFragment != Number))
    {
      pSlot->TotalFragments = 0;                                                             // A sentence is missing: the message is lost
      return ERR__BAD_DATA;
    }
    if (((size_t)pSlot->Length + Length) >= NMEA0183_AIS_PAYLOAD_MAX_SIZE)
    {
      pSlot->TotalFragments = 0;
      return ERR__BAD_DATA_SIZE;
    }
    (void)memcpy(&pSlot->Data[pSlot->Length], pSentence->Payload, Length);
    pSlot->Length = (uint8_t)(pSlot->Length + Length);
    ++pSlot->NextFragment;
    if (Number < Total) return ERR__NOT_READY;                                               // Wait the other sentences
    pData = pSlot->Data;
    DataLength = pSlot->Length;
    pSlot->TotalFragments = 0;                                                               // The slot is free
  }

  //--- Give the complete message ---
  if (((DataLength * 6u) <= FillBits) || (DataLength >= sizeof(pPayload->Data))) return ERR__BAD_DATA_SIZE;
  (void)memmove(pPayload->Data, pData, DataLength);
  pPayload->Data[DataLength] = '\0';
  pPayload->BitCount  = (uint16_t)((DataLength * 6u) - FillBits);
  pPayload->Channel   = pSentence->Channel;
  pPayload->OwnVessel = ownVessel;
  return ERR_OK;
}


//=============================================================================
// Get bits of a message as an unsigned value
//=============================================================================
uint32_t NMEA0183_AISgetBits(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount)
{
#ifdef CHECK_NULL_PARAM
  if (pPayload == NULL) return 0;
#endif
  if (bitCount > 32u) bitCount = 32u;
  uint32_t Result = 0;
  for (uint32_t z = 0; z < bitCount; ++z)
  {
    const uint32_t BitPos = (uint32_t)bitOffset + z;
    uint32_t Bit = 0;                                          // After the end of the message: 0
    if ((BitPos < pPayload->BitCount) && ((BitPos / 6u) < (NMEA0183_AIS_PAYLOAD_MAX_SIZE - 1)))
    {
      const uint32_t Value = __NMEA0183_AISarmorValue(pPayload->Data[BitPos / 6u]);
      Bit = (Value >> (5u - (BitPos % 6u))) & 1u;
    }
    Result = (Result << 1) | Bit;
  }
  return Result;
}


//=============================================================================
// Get bits of a message as a signed value
//=============================================================================
int32_t NMEA0183_AISgetSigned(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount)
{
  if (bitCount > 32u) bitCount = 32u;
  uint32_t Value = NMEA0183_AISgetBits(pPayload, bitOffset, bitCount);
  if ((bitCount < 32u) && (bitCount > 0u) && (((Value >> (bitCount - 1u)) & 1u) > 0u)) Value |= 0xFFFFFFFFu << bitCount; // Sign extension
  return (int32_t)Value;
}


//=============================================================================
// Get a text of a message
//=============================================================================
void NMEA0183_AISgetText(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint16_t charCount, char* const pText, size_t size)
{
#ifdef CHECK_NULL_PARAM
  if ((pPayload == NULL) || (pText == NULL)) return;
#endif
  if (size == 0) return;
  size_t Length = 0;
  for (uint32_t z = 0; (z < charCount) && (Length < (size - 1u)); ++z)
  {
    const uint32_t Offset = (uint32_t)bitOffset + (z * 6u);
    if ((Offset + 6u) > pPayload->BitCount) break;              // No more complete character
    const uint32_t Code = NMEA0183_AISgetBits(pPayload, (uint16_t)Offset, 6);
    if (Code == 0u) break;                                      // '@' ends the text
    pText[Length++] = (char)(Code < 32u ? Code + 64u : Code);   // 0..31 = '@'..'_', 32..63 = ' '..'?'
  }
  while ((Length > 0) && (pText[Length - 1u] == ' ')) --Length; // Remove the spaces at the end
  pText[Length] = '\0';
}


//=============================================================================
// [STATIC] Get a value that can be 'not available'
//=============================================================================
uint32_t __NMEA0183_AISgetValue(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount, uint32_t notAvailable)
{
  const uint32_t Value = NMEA0183_AISgetBits(pPayload, bitOffset, bitCount);
  return (Value == notAvailable ? (uint32_t)NMEA0183_NO_VALUE : Value);
}


//=============================================================================
// [STATIC] Get a coordinate that can be 'not available'
//=============================================================================
int32_t __NMEA0183_AISgetCoordinate(const NMEA0183_AISpayload* const pPayload, uint16_t bitOffset, uint8_t bitCount, int32_t notAvailable)
{
  const int32_t Value = NMEA0183_AISgetSigned(pPayload, bitOffset, bitCount);
  return (Value == notAvailable ? (int32_t)NMEA0183_NO_VALUE_S32 : Value);
}


//=============================================================================
// [STATIC] Position, course and heading of the class B position reports
//=============================================================================
void __NMEA0183_AISclassBposition(const NMEA0183_AISpayload* const pPayload, NMEA0183_AISpositionB* const pPosition)
{
  pPosition->SpeedOverGround  = (uint16_t)__NMEA0183_AISgetValue(pPayload, 46, 10, 1023);
  pPosition->PositionAccuracy = (NMEA0183_AISgetBits(pPayload, 56, 1) > 0);
  pPosition->Longitude        = __NMEA0183_AISgetCoordinate(pPayload, 57, 28, NMEA0183_AIS_NA_LONGITUDE);
  pPosition->Latitude         = __NMEA0183_AISgetCoordinate(pPayload, 85, 27, NMEA0183_AIS_NA_LATITUDE);
  pPosition->CourseOverGround = (uint16_t)__NMEA0183_AISgetValue(pPayload, 112, 12, 3600);
  pPosition->TrueHeading      = (uint16_t)__NMEA0183_AISgetValue(pPayload, 124, 9, 511);
  pPosition->TimeStamp        = (uint8_t)NMEA0183_AISgetBits(pPayload, 133, 6);
  pPosition->LowPower         = (NMEA0183_AISgetBits(pPayload, 139, 1) > 0);
}


//=============================================================================
// [STATIC] Decode the messages 25 and 26
//=============================================================================
eERRORRESULT __NMEA0183_AISslotBinary(const NMEA0183_AISpayload* const pPayload, uint8_t type, NMEA0183_AISslotBinary* const pData)
{
  const uint16_t Radio = (type == 26u ? 20u : 0u);                      // The message 26 ends with the communication state
  if (pPayload->BitCount < (40u + Radio)) return ERR__BAD_DATA_SIZE;
  pData->Addressed  = (NMEA0183_AISgetBits(pPayload, 38, 1) > 0);
  pData->Structured = (NMEA0183_AISgetBits(pPayload, 39, 1) > 0);
  uint16_t Offset = 40;
  pData->DestinationMMSI = (uint32_t)NMEA0183_NO_VALUE;
  if (pData->Addressed)
  {
    pData->DestinationMMSI = NMEA0183_AISgetBits(pPayload, Offset, 30);
    Offset = (uint16_t)(Offset + 30u);
  }
  pData->AreaCode = (uint16_t)NMEA0183_NO_VALUE;
  pData->FunctionID = (uint8_t)NMEA0183_NO_VALUE;
  if (pData->Structured)
  {
    pData->AreaCode = (uint16_t)NMEA0183_AISgetBits(pPayload, Offset, 10);
    pData->FunctionID = (uint8_t)NMEA0183_AISgetBits(pPayload, (uint16_t)(Offset + 10u), 6);
    Offset = (uint16_t)(Offset + 16u);
  }
  if (pPayload->BitCount < (Offset + Radio)) return ERR__BAD_DATA_SIZE;
  pData->DataBitOffset = Offset;
  pData->DataBitCount  = (uint16_t)(pPayload->BitCount - Offset - Radio);
  if ((Radio > 0) && (pData->DataBitCount >= 4u)) pData->DataBitCount = (uint16_t)(pData->DataBitCount - 4u); // 4 spare bits before the communication state
  pData->RadioStatus   = (Radio > 0 ? NMEA0183_AISgetBits(pPayload, (uint16_t)(pPayload->BitCount - Radio), 20) : (uint32_t)NMEA0183_NO_VALUE);
  return ERR_OK;
}


//=============================================================================
// Decode an AIS message
//=============================================================================
eERRORRESULT NMEA0183_AISdecode(const NMEA0183_AISpayload* const pPayload, NMEA0183_AISmessage* const pMessage)
{
#ifdef CHECK_NULL_PARAM
  if ((pPayload == NULL) || (pMessage == NULL)) return ERR__PARAMETER_ERROR;
#endif
  // Minimum count of bits of each message type (index = type)
  static const uint16_t MinimumBits[29] = { 0, 149, 149, 149, 149, 420, 88, 72, 56, 148, 72, 149, 72, 72, 40, 88, 92, 80, 148, 306, 70, 270, 145, 154, 40, 40, 60, 95, 168 };
  (void)memset(pMessage, 0, sizeof(*pMessage));
  if (pPayload->BitCount < 38u) return ERR__BAD_DATA_SIZE;
  const uint8_t Type = (uint8_t)NMEA0183_AISgetBits(pPayload, 0, 6);
  pMessage->Type   = Type;
  pMessage->Repeat = (uint8_t)NMEA0183_AISgetBits(pPayload, 6, 2);
  pMessage->MMSI   = NMEA0183_AISgetBits(pPayload, 8, 30);
  if ((Type == 0u) || (Type > 28u)) return ERR__UNKNOWN_ELEMENT;
  if (pPayload->BitCount < MinimumBits[Type]) return ERR__BAD_DATA_SIZE;
  const uint16_t Bits = pPayload->BitCount;

  switch (Type)
  {
    case 1: case 2: case 3:
    {
      NMEA0183_AISpositionA* p = &pMessage->PositionA;
      p->NavigationStatus = (uint8_t)NMEA0183_AISgetBits(pPayload, 38, 4);
      p->RateOfTurn       = (int8_t)NMEA0183_AISgetSigned(pPayload, 42, 8);
      p->SpeedOverGround  = (uint16_t)__NMEA0183_AISgetValue(pPayload, 50, 10, 1023);
      p->PositionAccuracy = (NMEA0183_AISgetBits(pPayload, 60, 1) > 0);
      p->Longitude        = __NMEA0183_AISgetCoordinate(pPayload, 61, 28, NMEA0183_AIS_NA_LONGITUDE);
      p->Latitude         = __NMEA0183_AISgetCoordinate(pPayload, 89, 27, NMEA0183_AIS_NA_LATITUDE);
      p->CourseOverGround = (uint16_t)__NMEA0183_AISgetValue(pPayload, 116, 12, 3600);
      p->TrueHeading      = (uint16_t)__NMEA0183_AISgetValue(pPayload, 128, 9, 511);
      p->TimeStamp        = (uint8_t)NMEA0183_AISgetBits(pPayload, 137, 6);
      p->Maneuver         = (uint8_t)NMEA0183_AISgetBits(pPayload, 143, 2);
      p->LowPower         = (NMEA0183_AISgetBits(pPayload, 147, 1) > 0);
      p->RAIM             = (NMEA0183_AISgetBits(pPayload, 148, 1) > 0);
      p->RadioStatus      = NMEA0183_AISgetBits(pPayload, 149, 19);
      break;
    }
    case 4: case 11:
    {
      NMEA0183_AISbaseStation* p = &pMessage->BaseStation;
      p->Year             = (uint16_t)__NMEA0183_AISgetValue(pPayload, 38, 14, 0);
      p->Month            = (uint8_t)__NMEA0183_AISgetValue(pPayload, 52, 4, 0);
      p->Day              = (uint8_t)__NMEA0183_AISgetValue(pPayload, 56, 5, 0);
      p->Hour             = (uint8_t)__NMEA0183_AISgetValue(pPayload, 61, 5, 24);
      p->Minute           = (uint8_t)__NMEA0183_AISgetValue(pPayload, 66, 6, 60);
      p->Second           = (uint8_t)__NMEA0183_AISgetValue(pPayload, 72, 6, 60);
      p->PositionAccuracy = (NMEA0183_AISgetBits(pPayload, 78, 1) > 0);
      p->Longitude        = __NMEA0183_AISgetCoordinate(pPayload, 79, 28, NMEA0183_AIS_NA_LONGITUDE);
      p->Latitude         = __NMEA0183_AISgetCoordinate(pPayload, 107, 27, NMEA0183_AIS_NA_LATITUDE);
      p->EPFD             = (uint8_t)NMEA0183_AISgetBits(pPayload, 134, 4);
      p->LongRangeControl = (NMEA0183_AISgetBits(pPayload, 138, 1) > 0);
      p->RAIM             = (NMEA0183_AISgetBits(pPayload, 148, 1) > 0);
      p->RadioStatus      = NMEA0183_AISgetBits(pPayload, 149, 19);
      break;
    }
    case 5:
    {
      NMEA0183_AISstatic* p = &pMessage->Static;
      p->AISversion  = (uint8_t)NMEA0183_AISgetBits(pPayload, 38, 2);
      p->IMOnumber   = NMEA0183_AISgetBits(pPayload, 40, 30);
      NMEA0183_AISgetText(pPayload, 70, 7, p->CallSign, sizeof(p->CallSign));
      NMEA0183_AISgetText(pPayload, 112, 20, p->ShipName, sizeof(p->ShipName));
      p->ShipType    = (uint8_t)NMEA0183_AISgetBits(pPayload, 232, 8);
      p->ToBow       = (uint16_t)NMEA0183_AISgetBits(pPayload, 240, 9);
      p->ToStern     = (uint16_t)NMEA0183_AISgetBits(pPayload, 249, 9);
      p->ToPort      = (uint8_t)NMEA0183_AISgetBits(pPayload, 258, 6);
      p->ToStarboard = (uint8_t)NMEA0183_AISgetBits(pPayload, 264, 6);
      p->EPFD        = (uint8_t)NMEA0183_AISgetBits(pPayload, 270, 4);
      p->ETAmonth    = (uint8_t)__NMEA0183_AISgetValue(pPayload, 274, 4, 0);
      p->ETAday      = (uint8_t)__NMEA0183_AISgetValue(pPayload, 278, 5, 0);
      p->ETAhour     = (uint8_t)__NMEA0183_AISgetValue(pPayload, 283, 5, 24);
      p->ETAminute   = (uint8_t)__NMEA0183_AISgetValue(pPayload, 288, 6, 60);
      p->Draught     = (uint8_t)NMEA0183_AISgetBits(pPayload, 294, 8);
      NMEA0183_AISgetText(pPayload, 302, 20, p->Destination, sizeof(p->Destination));
      p->DTE         = (NMEA0183_AISgetBits(pPayload, 422, 1) > 0);
      break;
    }
    case 6:
    {
      NMEA0183_AISbinary* p = &pMessage->Binary;
      p->SequenceNumber  = (uint8_t)NMEA0183_AISgetBits(pPayload, 38, 2);
      p->DestinationMMSI = NMEA0183_AISgetBits(pPayload, 40, 30);
      p->Retransmit      = (NMEA0183_AISgetBits(pPayload, 70, 1) > 0);
      p->AreaCode        = (uint16_t)NMEA0183_AISgetBits(pPayload, 72, 10);
      p->FunctionID      = (uint8_t)NMEA0183_AISgetBits(pPayload, 82, 6);
      p->DataBitOffset   = 88;
      p->DataBitCount    = (uint16_t)(Bits - 88u);
      break;
    }
    case 8:
    {
      NMEA0183_AISbinary* p = &pMessage->Binary;
      p->DestinationMMSI = (uint32_t)NMEA0183_NO_VALUE;
      p->AreaCode        = (uint16_t)NMEA0183_AISgetBits(pPayload, 40, 10);
      p->FunctionID      = (uint8_t)NMEA0183_AISgetBits(pPayload, 50, 6);
      p->DataBitOffset   = 56;
      p->DataBitCount    = (uint16_t)(Bits - 56u);
      break;
    }
    case 7: case 13:
    {
      NMEA0183_AISacknowledge* p = &pMessage->Acknowledge;
      for (uint32_t z = 0; (z < 4u) && ((72u + (z * 32u)) <= Bits); ++z) // MMSI (30 bits) and sequence (2 bits) from the bit 40
      {
        p->MMSI[z]     = NMEA0183_AISgetBits(pPayload, (uint16_t)(40u + (z * 32u)), 30);
        p->Sequence[z] = (uint8_t)NMEA0183_AISgetBits(pPayload, (uint16_t)(70u + (z * 32u)), 2);
        p->Count       = (uint8_t)(z + 1u);
      }
      break;
    }
    case 9:
    {
      NMEA0183_AISaircraft* p = &pMessage->Aircraft;
      p->Altitude         = (uint16_t)__NMEA0183_AISgetValue(pPayload, 38, 12, 4095);
      p->SpeedOverGround  = (uint16_t)__NMEA0183_AISgetValue(pPayload, 50, 10, 1023);
      p->PositionAccuracy = (NMEA0183_AISgetBits(pPayload, 60, 1) > 0);
      p->Longitude        = __NMEA0183_AISgetCoordinate(pPayload, 61, 28, NMEA0183_AIS_NA_LONGITUDE);
      p->Latitude         = __NMEA0183_AISgetCoordinate(pPayload, 89, 27, NMEA0183_AIS_NA_LATITUDE);
      p->CourseOverGround = (uint16_t)__NMEA0183_AISgetValue(pPayload, 116, 12, 3600);
      p->TimeStamp        = (uint8_t)NMEA0183_AISgetBits(pPayload, 128, 6);
      p->AltitudeBarometric = (NMEA0183_AISgetBits(pPayload, 134, 1) > 0);
      p->DTE              = (NMEA0183_AISgetBits(pPayload, 142, 1) > 0);
      p->Assigned         = (NMEA0183_AISgetBits(pPayload, 146, 1) > 0);
      p->RAIM             = (NMEA0183_AISgetBits(pPayload, 147, 1) > 0);
      p->RadioStatus      = NMEA0183_AISgetBits(pPayload, 148, 20);
      break;
    }
    case 10:
      pMessage->Inquiry.DestinationMMSI = NMEA0183_AISgetBits(pPayload, 40, 30);
      break;
    case 12:
    {
      NMEA0183_AISsafety* p = &pMessage->Safety;
      p->SequenceNumber  = (uint8_t)NMEA0183_AISgetBits(pPayload, 38, 2);
      p->DestinationMMSI = NMEA0183_AISgetBits(pPayload, 40, 30);
      p->Retransmit      = (NMEA0183_AISgetBits(pPayload, 70, 1) > 0);
      NMEA0183_AISgetText(pPayload, 72, (uint16_t)((Bits - 72u) / 6u), p->Text, sizeof(p->Text));
      break;
    }
    case 14:
    {
      NMEA0183_AISsafety* p = &pMessage->Safety;
      p->DestinationMMSI = (uint32_t)NMEA0183_NO_VALUE;
      NMEA0183_AISgetText(pPayload, 40, (uint16_t)((Bits - 40u) / 6u), p->Text, sizeof(p->Text));
      break;
    }
    case 15:
    {
      NMEA0183_AISinterrogation* p = &pMessage->Interrogation;
      p->MMSI1     = NMEA0183_AISgetBits(pPayload, 40, 30);
      p->Type1_1   = (uint8_t)NMEA0183_AISgetBits(pPayload, 70, 6);
      p->Offset1_1 = (uint16_t)NMEA0183_AISgetBits(pPayload, 76, 12);
      if (Bits >= 108u)
      {
        p->Type1_2   = (uint8_t)NMEA0183_AISgetBits(pPayload, 90, 6);
        p->Offset1_2 = (uint16_t)NMEA0183_AISgetBits(pPayload, 96, 12);
      }
      p->MMSI2 = (uint32_t)NMEA0183_NO_VALUE;
      if (Bits >= 158u)
      {
        p->MMSI2     = NMEA0183_AISgetBits(pPayload, 110, 30);
        p->Type2_1   = (uint8_t)NMEA0183_AISgetBits(pPayload, 140, 6);
        p->Offset2_1 = (uint16_t)NMEA0183_AISgetBits(pPayload, 146, 12);
      }
      break;
    }
    case 16:
    {
      NMEA0183_AISassignment* p = &pMessage->Assignment;
      p->Count        = 1;
      p->MMSI[0]      = NMEA0183_AISgetBits(pPayload, 40, 30);
      p->Offset[0]    = (uint16_t)NMEA0183_AISgetBits(pPayload, 70, 12);
      p->Increment[0] = (uint16_t)NMEA0183_AISgetBits(pPayload, 82, 10);
      p->MMSI[1]      = (uint32_t)NMEA0183_NO_VALUE;
      if (Bits >= 144u)
      {
        p->Count        = 2;
        p->MMSI[1]      = NMEA0183_AISgetBits(pPayload, 92, 30);
        p->Offset[1]    = (uint16_t)NMEA0183_AISgetBits(pPayload, 122, 12);
        p->Increment[1] = (uint16_t)NMEA0183_AISgetBits(pPayload, 134, 10);
      }
      break;
    }
    case 17:
    {
      NMEA0183_AISdgnss* p = &pMessage->DGNSS;
      p->Longitude     = __NMEA0183_AISgetCoordinate(pPayload, 40, 18, NMEA0183_AIS_NA_LONGITUDE_TENTH);
      p->Latitude      = __NMEA0183_AISgetCoordinate(pPayload, 58, 17, NMEA0183_AIS_NA_LATITUDE_TENTH);
      p->DataBitOffset = 80;
      p->DataBitCount  = (uint16_t)(Bits - 80u);
      break;
    }
    case 18:
    {
      NMEA0183_AISpositionB* p = &pMessage->PositionB;
      __NMEA0183_AISclassBposition(pPayload, p);
      p->CarrierSenseUnit = (NMEA0183_AISgetBits(pPayload, 141, 1) > 0);
      p->Display          = (NMEA0183_AISgetBits(pPayload, 142, 1) > 0);
      p->DSC              = (NMEA0183_AISgetBits(pPayload, 143, 1) > 0);
      p->Band             = (NMEA0183_AISgetBits(pPayload, 144, 1) > 0);
      p->AcceptsMessage22 = (NMEA0183_AISgetBits(pPayload, 145, 1) > 0);
      p->Assigned         = (NMEA0183_AISgetBits(pPayload, 146, 1) > 0);
      p->RAIM             = (NMEA0183_AISgetBits(pPayload, 147, 1) > 0);
      p->RadioStatus      = NMEA0183_AISgetBits(pPayload, 148, 20);
      break;
    }
    case 19:
    {
      NMEA0183_AISextendedB* p = &pMessage->ExtendedB;
      NMEA0183_AISpositionB Position;
      __NMEA0183_AISclassBposition(pPayload, &Position);
      p->SpeedOverGround  = Position.SpeedOverGround;
      p->PositionAccuracy = Position.PositionAccuracy;
      p->Longitude        = Position.Longitude;
      p->Latitude         = Position.Latitude;
      p->CourseOverGround = Position.CourseOverGround;
      p->TrueHeading      = Position.TrueHeading;
      p->TimeStamp        = Position.TimeStamp;
      NMEA0183_AISgetText(pPayload, 143, 20, p->ShipName, sizeof(p->ShipName));
      p->ShipType    = (uint8_t)NMEA0183_AISgetBits(pPayload, 263, 8);
      p->ToBow       = (uint16_t)NMEA0183_AISgetBits(pPayload, 271, 9);
      p->ToStern     = (uint16_t)NMEA0183_AISgetBits(pPayload, 280, 9);
      p->ToPort      = (uint8_t)NMEA0183_AISgetBits(pPayload, 289, 6);
      p->ToStarboard = (uint8_t)NMEA0183_AISgetBits(pPayload, 295, 6);
      p->EPFD        = (uint8_t)NMEA0183_AISgetBits(pPayload, 301, 4);
      p->RAIM        = (NMEA0183_AISgetBits(pPayload, 305, 1) > 0);
      p->DTE         = (NMEA0183_AISgetBits(pPayload, 306, 1) > 0);
      p->Assigned    = (NMEA0183_AISgetBits(pPayload, 307, 1) > 0);
      break;
    }
    case 20:
    {
      NMEA0183_AISdataLink* p = &pMessage->DataLink;
      for (uint32_t z = 0; (z < 4u) && ((70u + (z * 30u)) <= Bits); ++z) // Reservations of 30 bits from the bit 40
      {
        const uint16_t Offset = (uint16_t)(40u + (z * 30u));
        p->Offset[z]    = (uint16_t)NMEA0183_AISgetBits(pPayload, Offset, 12);
        p->Slots[z]     = (uint8_t)NMEA0183_AISgetBits(pPayload, (uint16_t)(Offset + 12u), 4);
        p->Timeout[z]   = (uint8_t)NMEA0183_AISgetBits(pPayload, (uint16_t)(Offset + 16u), 3);
        p->Increment[z] = (uint16_t)NMEA0183_AISgetBits(pPayload, (uint16_t)(Offset + 19u), 11);
        p->Count        = (uint8_t)(z + 1u);
      }
      break;
    }
    case 21:
    {
      NMEA0183_AISaidToNavigation* p = &pMessage->AidToNavigation;
      p->AidType = (uint8_t)NMEA0183_AISgetBits(pPayload, 38, 5);
      NMEA0183_AISgetText(pPayload, 43, 20, p->Name, sizeof(p->Name));
      p->PositionAccuracy = (NMEA0183_AISgetBits(pPayload, 163, 1) > 0);
      p->Longitude        = __NMEA0183_AISgetCoordinate(pPayload, 164, 28, NMEA0183_AIS_NA_LONGITUDE);
      p->Latitude         = __NMEA0183_AISgetCoordinate(pPayload, 192, 27, NMEA0183_AIS_NA_LATITUDE);
      p->ToBow            = (uint16_t)NMEA0183_AISgetBits(pPayload, 219, 9);
      p->ToStern          = (uint16_t)NMEA0183_AISgetBits(pPayload, 228, 9);
      p->ToPort           = (uint8_t)NMEA0183_AISgetBits(pPayload, 237, 6);
      p->ToStarboard      = (uint8_t)NMEA0183_AISgetBits(pPayload, 243, 6);
      p->EPFD             = (uint8_t)NMEA0183_AISgetBits(pPayload, 249, 4);
      p->TimeStamp        = (uint8_t)NMEA0183_AISgetBits(pPayload, 253, 6);
      p->OffPosition      = (NMEA0183_AISgetBits(pPayload, 259, 1) > 0);
      p->AtoNstatus       = (uint8_t)NMEA0183_AISgetBits(pPayload, 260, 8);
      p->RAIM             = (NMEA0183_AISgetBits(pPayload, 268, 1) > 0);
      p->Virtual          = (NMEA0183_AISgetBits(pPayload, 269, 1) > 0);
      p->Assigned         = (NMEA0183_AISgetBits(pPayload, 270, 1) > 0);
      const size_t NameLength = strlen(p->Name);
      if (Bits > 272u)                                                      // Name extension (14 characters at most)
      {
        uint16_t Chars = (uint16_t)((Bits - 272u) / 6u);
        if (Chars > 14u) Chars = 14u;
        if ((Chars > 3u) && (NMEA0183_AISgetBits(pPayload, 272, 18) == 0u)) // Preceded by '@@@': a label (M.1371-6)
          NMEA0183_AISgetText(pPayload, 290, (uint16_t)(Chars - 3u), p->Label, sizeof(p->Label));
        else if (NameLength == 20u)                                         // End of a name of more than 20 characters
          NMEA0183_AISgetText(pPayload, 272, Chars, &p->Name[NameLength], sizeof(p->Name) - NameLength);
        else                                                                // Designator after a shorter name
          NMEA0183_AISgetText(pPayload, 272, Chars, p->Label, sizeof(p->Label));
      }
      break;
    }
    case 22:
    {
      NMEA0183_AISchannelManagement* p = &pMessage->ChannelManagement;
      p->ChannelA   = (uint16_t)NMEA0183_AISgetBits(pPayload, 40, 12);
      p->ChannelB   = (uint16_t)NMEA0183_AISgetBits(pPayload, 52, 12);
      p->TxRxMode   = (uint8_t)NMEA0183_AISgetBits(pPayload, 64, 4);
      p->HighPower  = (NMEA0183_AISgetBits(pPayload, 68, 1) > 0);
      p->Addressed  = (NMEA0183_AISgetBits(pPayload, 139, 1) > 0);
      p->NElongitude = p->NElatitude = p->SWlongitude = p->SWlatitude = NMEA0183_NO_VALUE_S32;
      p->MMSI[0] = p->MMSI[1] = (uint32_t)NMEA0183_NO_VALUE;
      if (p->Addressed)
      {
        p->MMSI[0] = NMEA0183_AISgetBits(pPayload, 69, 30);
        p->MMSI[1] = NMEA0183_AISgetBits(pPayload, 104, 30);
      }
      else
      {
        p->NElongitude = __NMEA0183_AISgetCoordinate(pPayload, 69, 18, NMEA0183_AIS_NA_LONGITUDE_TENTH);
        p->NElatitude  = __NMEA0183_AISgetCoordinate(pPayload, 87, 17, NMEA0183_AIS_NA_LATITUDE_TENTH);
        p->SWlongitude = __NMEA0183_AISgetCoordinate(pPayload, 104, 18, NMEA0183_AIS_NA_LONGITUDE_TENTH);
        p->SWlatitude  = __NMEA0183_AISgetCoordinate(pPayload, 122, 17, NMEA0183_AIS_NA_LATITUDE_TENTH);
      }
      p->NarrowBandA = (NMEA0183_AISgetBits(pPayload, 140, 1) > 0);
      p->NarrowBandB = (NMEA0183_AISgetBits(pPayload, 141, 1) > 0);
      p->ZoneSize    = (uint8_t)NMEA0183_AISgetBits(pPayload, 142, 3);
      break;
    }
    case 23:
    {
      NMEA0183_AISgroupAssignment* p = &pMessage->GroupAssignment;
      p->NElongitude    = __NMEA0183_AISgetCoordinate(pPayload, 40, 18, NMEA0183_AIS_NA_LONGITUDE_TENTH);
      p->NElatitude     = __NMEA0183_AISgetCoordinate(pPayload, 58, 17, NMEA0183_AIS_NA_LATITUDE_TENTH);
      p->SWlongitude    = __NMEA0183_AISgetCoordinate(pPayload, 75, 18, NMEA0183_AIS_NA_LONGITUDE_TENTH);
      p->SWlatitude     = __NMEA0183_AISgetCoordinate(pPayload, 93, 17, NMEA0183_AIS_NA_LATITUDE_TENTH);
      p->StationType    = (uint8_t)NMEA0183_AISgetBits(pPayload, 110, 4);
      p->ShipType       = (uint8_t)NMEA0183_AISgetBits(pPayload, 114, 8);
      p->TxRxMode       = (uint8_t)NMEA0183_AISgetBits(pPayload, 144, 2);
      p->ReportInterval = (uint8_t)NMEA0183_AISgetBits(pPayload, 146, 4);
      p->QuietTime      = (uint8_t)NMEA0183_AISgetBits(pPayload, 150, 4);
      break;
    }
    case 24:
    {
      NMEA0183_AISstaticReport* p = &pMessage->StaticReport;
      p->PartNumber = (uint8_t)NMEA0183_AISgetBits(pPayload, 38, 2);
      p->MothershipMMSI = (uint32_t)NMEA0183_NO_VALUE;
      if (p->PartNumber == 0u)
      {
        if (Bits < 160u) return ERR__BAD_DATA_SIZE;
        NMEA0183_AISgetText(pPayload, 40, 20, p->ShipName, sizeof(p->ShipName));
        break;
      }
      if (p->PartNumber != 1u) return ERR__UNKNOWN_ELEMENT;
      if (Bits < 162u) return ERR__BAD_DATA_SIZE;
      p->ShipType     = (uint8_t)NMEA0183_AISgetBits(pPayload, 40, 8);
      NMEA0183_AISgetText(pPayload, 48, 3, p->VendorID, sizeof(p->VendorID));
      p->UnitModel    = (uint8_t)NMEA0183_AISgetBits(pPayload, 66, 4);
      p->SerialNumber = NMEA0183_AISgetBits(pPayload, 70, 20);
      NMEA0183_AISgetText(pPayload, 90, 7, p->CallSign, sizeof(p->CallSign));
      p->ToBow       = (uint16_t)NMEA0183_AISgetBits(pPayload, 132, 9);
      p->ToStern     = (uint16_t)NMEA0183_AISgetBits(pPayload, 141, 9);
      p->ToPort      = (uint8_t)NMEA0183_AISgetBits(pPayload, 150, 6);
      p->ToStarboard = (uint8_t)NMEA0183_AISgetBits(pPayload, 156, 6);
      if ((pMessage->MMSI / 10000000u) == 98u) p->MothershipMMSI = NMEA0183_AISgetBits(pPayload, 132, 30); // Auxiliary craft before M.1371-5: same bits as the dimensions
      p->EPFD             = (uint8_t)NMEA0183_AISgetBits(pPayload, 162, 4);
      p->VDEScapabilities = (uint8_t)NMEA0183_AISgetBits(pPayload, 166, 2);
      break;
    }
    case 25: case 26:
      return __NMEA0183_AISslotBinary(pPayload, Type, &pMessage->SlotBinary);
    case 27:
    {
      NMEA0183_AISlongRange* p = &pMessage->LongRange;
      p->PositionAccuracy = (NMEA0183_AISgetBits(pPayload, 38, 1) > 0);
      p->RAIM             = (NMEA0183_AISgetBits(pPayload, 39, 1) > 0);
      p->NavigationStatus = (uint8_t)NMEA0183_AISgetBits(pPayload, 40, 4);
      p->Longitude        = __NMEA0183_AISgetCoordinate(pPayload, 44, 18, NMEA0183_AIS_NA_LONGITUDE_TENTH);
      p->Latitude         = __NMEA0183_AISgetCoordinate(pPayload, 62, 17, NMEA0183_AIS_NA_LATITUDE_TENTH);
      p->SpeedOverGround  = (uint8_t)__NMEA0183_AISgetValue(pPayload, 79, 6, 63);
      p->CourseOverGround = (uint16_t)__NMEA0183_AISgetValue(pPayload, 85, 9, 511);
      p->PositionLatency  = (NMEA0183_AISgetBits(pPayload, 94, 1) > 0);
      break;
    }
    case 28:
    {
      NMEA0183_AISaidSingleSlot* p = &pMessage->AidSingleSlot;
      p->TimeStamp          = (uint8_t)NMEA0183_AISgetBits(pPayload, 38, 6);
      p->Longitude          = __NMEA0183_AISgetCoordinate(pPayload, 44, 28, NMEA0183_AIS_NA_LONGITUDE);
      p->Latitude           = __NMEA0183_AISgetCoordinate(pPayload, 72, 27, NMEA0183_AIS_NA_LATITUDE);
      p->RestrictedUse      = (uint8_t)NMEA0183_AISgetBits(pPayload, 99, 2);
      p->StationType        = (uint8_t)NMEA0183_AISgetBits(pPayload, 101, 3);
      p->AidType            = (uint8_t)NMEA0183_AISgetBits(pPayload, 104, 7);
      p->MRN                = __NMEA0183_AISgetValue(pPayload, 111, 17, 0);
      p->DimensionType      = (uint8_t)NMEA0183_AISgetBits(pPayload, 128, 4);
      p->DimensionA         = (uint16_t)NMEA0183_AISgetBits(pPayload, 132, 9);
      p->DimensionB         = (uint16_t)NMEA0183_AISgetBits(pPayload, 141, 11);
      p->MultipleDimensions = (NMEA0183_AISgetBits(pPayload, 152, 1) > 0);
      p->Charted            = (NMEA0183_AISgetBits(pPayload, 153, 1) > 0);
      p->OnStationStatus    = (uint8_t)NMEA0183_AISgetBits(pPayload, 154, 4);
      p->AtoNstatus         = (uint8_t)NMEA0183_AISgetBits(pPayload, 158, 8);
      p->Authenticated      = (NMEA0183_AISgetBits(pPayload, 167, 1) > 0);
      break;
    }
    default:
      return ERR__UNKNOWN_ELEMENT;
  }
  return ERR_OK;
}


#ifdef NMEA0183_FLOAT_BASED_TOOLS
//=============================================================================
// Convert a coordinate in 1/10000 minute in degrees
//=============================================================================
double NMEA0183_AISdegrees(int32_t coordinate)
{
  if (coordinate == NMEA0183_NO_VALUE_S32) return NAN;
  return (double)coordinate / 600000.0;
}


//=============================================================================
// Convert a coordinate in 1/10 minute in degrees
//=============================================================================
double NMEA0183_AISdegreesFromTenthMinute(int32_t coordinate)
{
  if (coordinate == NMEA0183_NO_VALUE_S32) return NAN;
  return (double)coordinate / 600.0;
}


//=============================================================================
// Convert the rate of turn of a position report in degrees per minute
//=============================================================================
float NMEA0183_AISrateOfTurn(int8_t rateOfTurn)
{
  if (rateOfTurn == NMEA0183_NO_VALUE_S8) return NAN;
  if (rateOfTurn >= 127) return 10.0f;                      // Turning right more than 5 degrees in 30 s, no turn indicator
  if (rateOfTurn <= -127) return -10.0f;                    // Turning left
  const float Root = (float)rateOfTurn / 4.733f;
  return (rateOfTurn < 0 ? -(Root * Root) : (Root * Root));
}
#endif
//-----------------------------------------------------------------------------
#endif // NMEA0183_USE_AIS
//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif





//-----------------------------------------------------------------------------
#ifdef __cplusplus
//********************************************************************************************************************
// NMEA0183 decoder Class
//********************************************************************************************************************
//=============================================================================
// Process the NMEA0183 frame string line
//=============================================================================
eERRORRESULT NMEA0183decoder::ProcessLine(const char* string, NMEA0183_DecodedData* pData)
{
    return NMEA0183_ProcessLine(string, pData); // The line is decoded alone: the frame in progress in the decoder is not changed
}
#endif





//-----------------------------------------------------------------------------
#if defined(NMEA0183_GPS_DECODER_CLASS) && defined(NMEA0183_FLOAT_BASED_TOOLS) && defined(__cplusplus)
//********************************************************************************************************************
// GPS decoder Class
//********************************************************************************************************************
//=============================================================================
// Constructor of the GPS decoder class
//=============================================================================
GPSdecoder::GPSdecoder() :
    _Time{ 0xFF, 0xFF, 0xFF, 0xFFFF },     _NewTimeAvailable(false),      // Time
    _Date{ 0xFF, 0xFF, 0xFFFF },           _NewDateAvailable(false),      // Date
    _Latitude(NAN),                        _NewLatitudeAvailable(false),  // Latitude in degrees
    _Longitude(NAN),                       _NewLongitudeAvailable(false), // Longitude in degrees
    _Altitude(NMEA0183_NO_VALUE_S32),      _NewAltitudeAvailable(false),  // Altitude mean-sea-level (geoid) in meters
    _Speed((uint32_t)NMEA0183_NO_VALUE),   _NewSpeedAvailable(false),     // Speed over the ground in knots
    _Track((uint32_t)NMEA0183_NO_VALUE),   _NewTrackAvailable(false),     // Track angle in degrees (True)
    _HDOP((uint16_t)NMEA0183_NO_VALUE),    _NewHDOPAvailable(false)       // Horizontal Dilution of Precision
{
    (void)Init_NMEA0183(&InputData);
}


//=============================================================================
// Set the time of the GPS decoder
//=============================================================================
void GPSdecoder::SetTime(const NMEA0183_Time& time)
{
    _Time = time;
    _NewTimeAvailable = (time.Hour != 0xFF); // No time in the frame: not available
}


//=============================================================================
// Set the date of the GPS decoder
//=============================================================================
void GPSdecoder::SetDate(const NMEA0183_Date& date)
{
    _Date = date;
    _NewDateAvailable = (date.Day != 0xFF);                                  // No date in the frame: not available
    if (_NewDateAvailable) _Date.Year = NMEA0183_YearToFullYear(_Date.Year); // The year of the RMC sentence has 2 digits
}


//=============================================================================
// Set the position of the GPS decoder
//=============================================================================
void GPSdecoder::SetPosition(const NMEA0183_Coordinate& latitude, const NMEA0183_Coordinate& longitude)
{
    NMEA0183_Coordinate Coordinate = latitude;
    _NewLatitudeAvailable = (NMEA0183_CoordinateToDegree(&Coordinate, &_Latitude) == ERR_OK);
    if (!_NewLatitudeAvailable) _Latitude = NAN;
    Coordinate = longitude;
    _NewLongitudeAvailable = (NMEA0183_CoordinateToDegree(&Coordinate, &_Longitude) == ERR_OK);
    if (!_NewLongitudeAvailable) _Longitude = NAN;
}


//=============================================================================
// Process the received GPS frame character data
//=============================================================================
eERRORRESULT GPSdecoder::ProcessCharacter(const char data)
{
    // The new data flags are for the character processed: they are cleared at each character
    _NewTimeAvailable      = false;
    _NewDateAvailable      = false;
    _NewLatitudeAvailable  = false;
    _NewLongitudeAvailable = false;
    _NewAltitudeAvailable  = false;
    _NewSpeedAvailable     = false;
    _NewTrackAvailable     = false;
    _NewHDOPAvailable      = false;

    eERRORRESULT Error = NMEA0183_AddReceivedCharacter(&InputData, data);
    if (Error != ERR_OK) return Error;
    if (NMEA0183_IsFrameReadyToProcess(&InputData))
    {
        NMEA0183_DecodedData DecodedData;
        DecodedData.SentenceID = NMEA0183_UNKNOWN;
        Error = NMEA0183_ProcessFrame(&InputData, &DecodedData);
        if (Error != ERR_OK) return Error; // A frame in error is not used
        switch (DecodedData.SentenceID)
        {
# ifdef NMEA0183_DECODE_GGA
            case NMEA0183_GGA:
                SetTime(DecodedData.GGA.Time);
                SetPosition(DecodedData.GGA.Latitude, DecodedData.GGA.Longitude);
                _Altitude = DecodedData.GGA.Altitude; _NewAltitudeAvailable = (_Altitude != NMEA0183_NO_VALUE_S32);       // Get new altitude data
                _HDOP     = DecodedData.GGA.HDOP;     _NewHDOPAvailable     = (_HDOP     != (uint16_t)NMEA0183_NO_VALUE); // Get new HDOP data
                break;
# endif
# ifdef NMEA0183_DECODE_GLL
            case NMEA0183_GLL:
                SetTime(DecodedData.GLL.Time);
                SetPosition(DecodedData.GLL.Latitude, DecodedData.GLL.Longitude);
                break;
# endif
# ifdef NMEA0183_DECODE_GNS
            case NMEA0183_GNS:
                SetTime(DecodedData.GNS.Time);
                SetPosition(DecodedData.GNS.Latitude, DecodedData.GNS.Longitude);
                _Altitude = DecodedData.GNS.Altitude; _NewAltitudeAvailable = (_Altitude != NMEA0183_NO_VALUE_S32);       // Get new altitude data
                _HDOP     = DecodedData.GNS.HDOP;     _NewHDOPAvailable     = (_HDOP     != (uint16_t)NMEA0183_NO_VALUE); // Get new HDOP data
                break;
# endif
# ifdef NMEA0183_DECODE_GSA
            case NMEA0183_GSA:
                _HDOP = DecodedData.GSA.HDOP; _NewHDOPAvailable = (_HDOP != (uint16_t)NMEA0183_NO_VALUE); // Get new HDOP data
                break;
# endif
# ifdef NMEA0183_DECODE_RMC
            case NMEA0183_RMC:
                SetTime(DecodedData.RMC.Time);
                SetDate(DecodedData.RMC.Date);
                SetPosition(DecodedData.RMC.Latitude, DecodedData.RMC.Longitude);
                _Speed = DecodedData.RMC.Speed; _NewSpeedAvailable = (_Speed != (uint32_t)NMEA0183_NO_VALUE); // Get new speed data
                _Track = DecodedData.RMC.Track; _NewTrackAvailable = (_Track != (uint32_t)NMEA0183_NO_VALUE); // Get new track data
                break;
# endif
# ifdef NMEA0183_DECODE_ZDA
            case NMEA0183_ZDA:
                SetTime(DecodedData.ZDA.Time);
                SetDate(DecodedData.ZDA.Date);
                break;
# endif
            default:
                break;
        }
    }
    return Error;
}


//=============================================================================
// Convert track/course to cardinal direction
//=============================================================================
const char* GPSdecoder::TrackToCardinal(double track) const
{
    static const char* const _DIRECTIONS[] = { "N", "NNE", "NE", "ENE", "E", "ESE", "SE", "SSE", "S", "SSW", "SW", "WSW", "W", "WNW", "NW", "NNW", "" };
    if (!isfinite(track) || (fabs(track) > 1.0e9)) return _DIRECTIONS[16]; // Return nothing
    const long Direction = (long)floor((track + 11.25) / 22.5);            // Sector of 22.5 degrees centered on each direction
    return _DIRECTIONS[Direction & 0xF];
}
//-----------------------------------------------------------------------------
#endif // defined(NMEA0183_GPS_DECODER_CLASS) && defined(NMEA0183_FLOAT_BASED_TOOLS) && defined(__cplusplus)