/*!*****************************************************************************
 * @file    NMEA0183.c
 * @author  Fabien 'Emandhal' MAILLY
 * @version 1.1.0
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
#if defined(NMEA0183_DECODE_ACK) || \
    defined(NMEA0183_DECODE_ALR) || \
    defined(NMEA0183_DECODE_BWC) || \
    defined(NMEA0183_DECODE_BWR) || \
    defined(NMEA0183_DECODE_DTM) || \
    defined(NMEA0183_DECODE_GBS) || \
    defined(NMEA0183_DECODE_GNS) || \
    defined(NMEA0183_DECODE_GRS) || \
    defined(NMEA0183_DECODE_GST) || \
    defined(NMEA0183_DECODE_HSC) || \
    defined(NMEA0183_DECODE_MDA) || \
    defined(NMEA0183_DECODE_MWD) || \
    defined(NMEA0183_DECODE_RMB) || \
    defined(NMEA0183_DECODE_ROT) || \
    defined(NMEA0183_DECODE_RPM) || \
    defined(NMEA0183_DECODE_RSA) || \
    defined(NMEA0183_DECODE_THS) || \
    defined(NMEA0183_DECODE_VBW) || \
    defined(NMEA0183_DECODE_VDM) || \
    defined(NMEA0183_DECODE_VDO) || \
    defined(NMEA0183_DECODE_VDR) || \
    defined(NMEA0183_DECODE_VLW) || \
    defined(NMEA0183_DECODE_VPW) || \
    defined(NMEA0183_DECODE_VWR) || \
    defined(NMEA0183_DECODE_WPL) || \
    defined(NMEA0183_DECODE_XDR) || \
    defined(NMEA0183_DECODE_XTE) || \
    defined(NMEA0183_DECODE_XTR) || \
    defined(NMEA0183_DECODE_ZFO) || \
    defined(NMEA0183_DECODE_ZTG)
#  define NMEA0183_NEED_EXT // At least one sentence added in the version 1.2.0 is decoded
#endif
#if defined(NMEA0183_DECODE_BEC) || defined(NMEA0183_DECODE_GGA) || defined(NMEA0183_DECODE_GLL) || defined(NMEA0183_DECODE_RMC) || defined(NMEA0183_DECODE_BWC) || defined(NMEA0183_DECODE_BWR) || defined(NMEA0183_DECODE_GNS) || defined(NMEA0183_DECODE_RMB) || defined(NMEA0183_DECODE_WPL)
#  define NMEA0183_NEED_COORDINATE
#endif
#if defined(NMEA0183_DECODE_BEC) || defined(NMEA0183_DECODE_GGA) || defined(NMEA0183_DECODE_GLL) || defined(NMEA0183_DECODE_RMC) || defined(NMEA0183_DECODE_BWC) || defined(NMEA0183_DECODE_BWR) || defined(NMEA0183_DECODE_GNS) || defined(NMEA0183_DECODE_ZDA) || defined(NMEA0183_DECODE_ALR) || defined(NMEA0183_DECODE_GBS) || defined(NMEA0183_DECODE_GRS) || defined(NMEA0183_DECODE_GST) || defined(NMEA0183_DECODE_ZFO) || defined(NMEA0183_DECODE_ZTG)
#  define NMEA0183_NEED_TIME
#endif
#if defined(NMEA0183_DECODE_ALM) || defined(NMEA0183_DECODE_GSA) || defined(NMEA0183_DECODE_GSV) || defined(NMEA0183_DECODE_TXT) || defined(NMEA0183_DECODE_GBS) || defined(NMEA0183_DECODE_GRS)
#  define NMEA0183_NEED_HEX
#endif
#if defined(NMEA0183_NEED_TIME)   || defined(NMEA0183_NEED_EXT) || defined(NMEA0183_DECODE_AAM) || defined(NMEA0183_DECODE_ALM) || defined(NMEA0183_DECODE_APB) || defined(NMEA0183_DECODE_BOD) || defined(NMEA0183_DECODE_BWW) || \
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
/*! @brief Convert a string to int float
 * This function will stop parsing at first char not in '0'..'9', '.'
 * @param[in/out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or the end of the string
 * @param[in] max Is the max count of digit to extract. Set to 0 if no limit wanted. If >20 then it is the stop character
 * @param[in] digits Is the digit count to extract from the string after the decimal separator '.'
 * @return Returns the value extracted from string
 */
#ifdef NMEA0183_NEED_INT
static bool __NMEA0183_ParseInt(char** pStr, size_t max, size_t digits, int32_t* pValue);
static NMEA0183_MAYBE_UNUSED int32_t __NMEA0183_StringToInt(char** pStr, size_t max, size_t digits);
/*! @brief Convert a string to a signed int, with its own value for an empty field
 * The value of an empty field is 'noValue': a signed value of -1 is then different from an empty field
 * @param[in/out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or the end of the string
 * @param[in] digits Is the digit count to extract from the string after the decimal separator '.'
 * @param[in] noValue Is the value returned when the field is empty (NMEA0183_NO_VALUE_S32, NMEA0183_NO_VALUE_S16 or NMEA0183_NO_VALUE_S8)
 * @return Returns the value extracted from string
 */
static NMEA0183_MAYBE_UNUSED int32_t __NMEA0183_StringToSigned(char** pStr, size_t digits, int32_t noValue);
#endif
#ifdef NMEA0183_NEED_EXT
/*! @brief Get a field of one character
 * @param[in/out] **pStr Is the string to parse (the original pointer will be advanced by one if the field is not empty)
 * @return Returns the character, or ' ' if the field is empty
 */
static NMEA0183_MAYBE_UNUSED char __NMEA0183_GetChar(char** pStr);
/*! @brief Get a field of text (until the next ',' or '*')
 * @param[in/out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or '*', or the end of the string
 * @param[out] *pBuffer Is the buffer where the text is copied, with a 0 terminal. A text longer than the buffer is truncated
 * @param[in] size Is the size of the buffer
 */
static NMEA0183_MAYBE_UNUSED void __NMEA0183_GetString(char** pStr, char* pBuffer, size_t size);
#endif
//-----------------------------------------------------------------------------
/*! @brief Hex string to value
 * This function will stop parsing at first char not in '0'..'9', 'a'..'f', 'A'..'F'
 * @param[in/out] **pStr Is the string to parse (the original pointer will be advanced) and returns the new position in the string, the field separator ',' or the end of the string
 * @param[in] max Is the max count of digit to extract. Set to 0 if no limit wanted. If >20 then it is the stop character
 * @return Returns the value extracted
 */
#ifdef NMEA0183_NEED_HEX
static uint32_t __NMEA0183_HexStringToUint(char** pStr, size_t max);
#endif
//-----------------------------------------------------------------------------
/*! @brief Extract coordinate from string
 * This function will stop parsing at first parsing error
 * @param[in] **pStr Is the string to parse (the original pointer will be advanced)
 * @param[out] *pData Is the coordinate extracted
 * @return Returns 'true' if the parse is successful else 'false'
 */
#ifdef NMEA0183_NEED_COORDINATE
static bool __NMEA0183_ExtractCoordinate(char** pStr, NMEA0183_Coordinate* pData);
#endif
/*! @brief Extract time from string
 * This function will stop parsing at first parsing error
 * @param[in] **pStr Is the string to parse (the original pointer will be advanced)
 * @param[out] *pData Is the time extracted
 * @return Returns 'true' if the parse is successful else 'false'
 */
#ifdef NMEA0183_NEED_TIME
static bool __NMEA0183_ExtractTime(char** pStr, NMEA0183_Time* pData);
#endif
//-----------------------------------------------------------------------------
/*! @brief Convert the two hexadecimal characters of a checksum
 * @param[in] *chars Is the two characters of the checksum
 * @param[out] *pCRC Is the checksum extracted
 * @return Returns 'true' if the two characters are hexadecimal digits else 'false'
 */
static bool __NMEA0183_ChecksumToValue(const char* chars, uint8_t* pCRC);
//-----------------------------------------------------------------------------
#define NMEA0183_CHECK_FIELD_DELIMITER  do{ if (*pStr != NMEA0183_FIELD_DELIMITER) return ERR__PARSE_ERROR; ++pStr; } while(0) // Should be a ',' and go to the next character of the string
#define NMEA0183_CHECK_END              do{ if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; } while(0)       // Should be a '*'
#define NMEA0183_CHECK_UNIT(unit)       do{ if (*pStr == (unit)) ++pStr; else if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER)) return ERR__PARSE_ERROR; } while(0) // The unit field is the character 'unit' or empty
#define NMEA0183_GET_OPTIONAL_CHAR(var) do{ (var) = ' '; if (*pStr == NMEA0183_FIELD_DELIMITER) { ++pStr; (var) = __NMEA0183_GetChar(&pStr); } } while(0) // An optional field of one character at the end of the sentence (' ' if it is not in the frame)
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
  pDecoder->PosCRC = sizeof(pDecoder->CRC);          // Set that this is not the CRC for now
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
  if (pDecoder->State == NMEA0183_IN_PROCESS) return ERR__BUSY; // The previous frame is being parced

  //--- Process character ---
  char Character = data;                                // Character to process
  if ((data == NMEA0183_START_ENCAPSULATION_DELIMITER) && (pDecoder->State != NMEA0183_ACCUMULATE)) Character = NMEA0183_START_DELIMITER; // A '!' starts a frame (encapsulation sentence), but in a frame that is being received it is a character of the frame
  switch (Character) // Do something with the current character received
  {
    case NMEA0183_START_DELIMITER: // Start a new frame
      pDecoder->BufferPos = 0;                            // Initialize buffer position
      pDecoder->PosCRC    = sizeof(pDecoder->CRC);        // Initialize to current char is for frame input
      pDecoder->CurrCalcCRC = 0;                          // Initialize the current CRC calculus
      pDecoder->Overflow  = false;
      if (pDecoder->State == NMEA0183_TO_PROCESS) Error = ERR__BUFFER_OVERRIDE; // The previous buffer does not have been processed but new data available
      pDecoder->State = NMEA0183_ACCUMULATE;
      break;

    case NMEA0183_CHECKSUM_DELIMITER: // Next characters will be for CRC
      if (pDecoder->State == NMEA0183_TO_PROCESS) break;  // A frame is waiting to be processed: it shall not be changed
      pDecoder->PosCRC = 0;                               // Next will be the CRC value
      break;

    case NMEA0183_END_CR_DELIMITER:
    case NMEA0183_END_LF_DELIMITER:
      if (pDecoder->State == NMEA0183_ACCUMULATE)
      {
        if (pDecoder->BufferPos < NMEA0183_FRAME_BUFFER_SIZE)
             pDecoder->RawFrame[pDecoder->BufferPos] = '\0'; // End of the frame string
        else pDecoder->Overflow = true;                      // No room for the end of the string: the frame is too long
        pDecoder->State = NMEA0183_TO_PROCESS;            // Frame have to be processed as soon as possible (in the main loop). Not now, in case we are in an interrupt...
      }
      return Error;                                       // The terminator is not added to the frame

    default:
      if (pDecoder->State == NMEA0183_TO_PROCESS) return Error; // A frame is waiting to be processed: it shall not be changed
      if (pDecoder->PosCRC < sizeof(pDecoder->CRC))       // In CRC?
      {
        pDecoder->CRC[pDecoder->PosCRC] = (char)data;     // Set CRC char
        ++pDecoder->PosCRC;                               // Select next char
      }
      else pDecoder->CurrCalcCRC ^= (uint8_t)data;        // Else compute CRC
      break;
  }

  //--- Add char to raw frame buffer ---
  if (pDecoder->BufferPos < NMEA0183_FRAME_BUFFER_SIZE)
  {
    pDecoder->RawFrame[pDecoder->BufferPos] = (char)data; // Set Frame char
    pDecoder->BufferPos++;                                // Select next char
  }
  else if (pDecoder->State != NMEA0183_WAIT_START) Error = ERR__BUFFER_FULL; // The frame is too long: it will be refused at its end (the buffer is full)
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
  if (**pStr == '\0') return false;                 // Empty string: no value
  bool Sign = (**pStr == '-');                     // Minus character? Save it
  if (Sign || (**pStr == '+')) ++(*pStr);          // Minus character or Plus character? Go to next one
  if (**pStr == '\0') return false;                 // Empty string: no value
  if ((**pStr == NMEA0183_FIELD_DELIMITER) || (**pStr == NMEA0183_CHECKSUM_DELIMITER)) return false; // If the field is empty, no value
  size_t CharCount = (max == 0 ? NMEA0183_FRAME_BUFFER_SIZE : max); // If max = 0, then extract until ',', '*', or '\0'
  uint32_t Result = 0;                             // Unsigned: a number too long wraps around without undefined behavior

  //--- Extract value ---
  bool PointFound = false;
  while (CharCount > 0)
  {
    if (**pStr == (char)max) break;                // Stop char found
    if (**pStr != '.')
    {
      if ((uint_fast8_t)(**pStr - '0') > 9) break; // If pStr[0] = '\0' or other char, the result should be > 9 then break the while...
      if (PointFound)                              // Decrement digit only if the char '.' have been found
      {
        if (digits == 0) break;
        --digits;
      }
      Result *= 10u;                               // Multiply the int part by 10
      Result += (uint32_t)(**pStr - '0');          // Add the unit value
    }
    else PointFound = true;
    --CharCount;
    ++(*pStr);                                     // Next char
  }
  while (digits > 0) { Result *= 10u; --digits; }  // Force multiplier to digits
  if (max == 0)
    while ((**pStr != NMEA0183_FIELD_DELIMITER) && (**pStr != NMEA0183_CHECKSUM_DELIMITER) && (**pStr != 0)) ++(*pStr); // Go to the end of the field or the end of the string
  if (Sign) Result = 0u - Result;                  // If negative value, then set negative IntPart as result
  *pValue = (int32_t)Result;
  return true;
}


//=============================================================================
// [STATIC] Convert a string to int
//=============================================================================
int32_t __NMEA0183_StringToInt(char** pStr, size_t max, size_t digits)
{
  int32_t Value = (int32_t)NMEA0183_NO_VALUE;                // Empty field: no value
  (void)__NMEA0183_ParseInt(pStr, max, digits, &Value);
  return Value;
}


//=============================================================================
// [STATIC] Convert a string to a signed int
//=============================================================================
int32_t __NMEA0183_StringToSigned(char** pStr, size_t digits, int32_t noValue)
{
  int32_t Value = noValue;                                   // Empty field: the value given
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
  if (**pStr == '\0') return NMEA0183_NO_VALUE;                     // Empty string? return error value
  if ((**pStr == NMEA0183_FIELD_DELIMITER) || (**pStr == NMEA0183_CHECKSUM_DELIMITER)) return NMEA0183_NO_VALUE; // If the field is empty, set no data
  size_t CharCount = (max == 0 ? NMEA0183_FRAME_BUFFER_SIZE : max); // If max = 0, then extract until ',', '*', or '\0'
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



#ifdef NMEA0183_NEED_EXT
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
  size_t Pos = 0;
  while ((**pStr != NMEA0183_FIELD_DELIMITER) && (**pStr != NMEA0183_CHECKSUM_DELIMITER) && (**pStr != '\0'))
  {
    if ((Pos + 1) < size) { pBuffer[Pos] = **pStr; ++Pos; } // Keep the room for the 0 terminal: the characters after are skipped
    ++(*pStr);
  }
  pBuffer[Pos] = '\0';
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
    if ((Char - 0x30u) <= 9u) Digit = Char - 0x30u;                    // '0'..'9'
    else if (((Char & 0xDFu) - 0x41u) <= 5u) Digit = (Char & 0xDFu) - 0x41u + 10u; // 'A'..'F' and 'a'..'f'
    else return false;                                                 // Not an hexadecimal digit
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
bool __NMEA0183_ExtractCoordinate(char** pStr, NMEA0183_Coordinate* pData)
{
  if (**pStr != NMEA0183_FIELD_DELIMITER)                         // Value found?
  {
    int32_t Value = __NMEA0183_StringToInt(pStr, '.', 0);         //*** Get degree and minute <(d)ddmm>
    //--- Get Degree ---
    pData->Degree = (uint8_t)(Value / 100);                       //    And save degree
    //--- Get Minute ---
    if (**pStr == '.') pData->Minute = (uint32_t)__NMEA0183_StringToInt(pStr, 0, 7); //*** Get and save decimal minute <.mmmm[m][m][m]> (divide by 10^7 to get the real minute)
    else               pData->Minute = 0;                         //    No decimal minute
    pData->Minute += (uint32_t)((Value % 100) * 10000000);        //    And save minute with decimal minute
    if (**pStr != NMEA0183_FIELD_DELIMITER) return false;         // Parsing: Should be a ','
    ++(*pStr);                                                    // Parsing: Skip ','
  }
  else                                                            // else no value found
  {
    pData->Degree = (uint8_t)NMEA0183_NO_VALUE;
    pData->Minute = (uint32_t)NMEA0183_NO_VALUE;
    ++(*pStr);                                                    // Parsing: Skip ','
  }
  //--- Get Direction ---
  if (**pStr != NMEA0183_FIELD_DELIMITER)                         // Value found?
  {
    pData->Direction = **pStr;                                    //*** Get coordinate direction <N/S or E/W>
    ++(*pStr);                                                    // Parsing: Skip <N/S or E/W>
  }
  else pData->Direction = ' ';                                    // Else no direction
  if (**pStr != NMEA0183_FIELD_DELIMITER) return false;           // Parsing: Should be a ','
  ++(*pStr);                                                      // Parsing: Skip ','
  return true;
}
#endif


#ifdef NMEA0183_NEED_TIME
//=============================================================================
// [STATIC] Extract time
//=============================================================================
bool __NMEA0183_ExtractTime(char** pStr, NMEA0183_Time* pData)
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
  eERRORRESULT Error = ERR_OK;

  //--- Get Status ---
  pData->ArrivalStatus = *pStr;                                        //*** Get status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  ++pStr;                                                              // Parsing: Skip <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PassedWaypoint = *pStr;                                       //*** Get status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  ++pStr;                                                              // Parsing: Skip <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Arrival circle radius ---
  pData->CircleRadius = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** Get and save Arrival circle radius <Circle:r.rr[r][r]> (divide by 10^4 to get the circle radius in nautical miles)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'N') return ERR__PARSE_ERROR;                           // Parsing: Should be 'N'
  ++pStr;                                                              // Parsing: Skip 'N'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Waypoint ID ---
  size_t TxtPos = 0;
  while (TxtPos < (NMEA0183_AAM_WAYPOINT_ID_MAX_SIZE-1))
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
    pData->WaypointID[TxtPos] = *pStr;                                 //*** Get char
    ++TxtPos;
    ++pStr;
  }
  pData->WaypointID[TxtPos] = '\0';
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) Error = ERR__PARSE_ERROR;  // Should be a '*'
  return Error;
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
  pData->SV_NAVhealth = (uint8_t)__NMEA0183_HexStringToUint(&pStr, ',');   //*** Get and save NAV+SV health <vv>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->e        = (uint16_t)__NMEA0183_HexStringToUint(&pStr, ',');      //*** Get and save inclination eccentricity <eeee>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->toa      =  (uint8_t)__NMEA0183_HexStringToUint(&pStr, ',');      //*** Get and save almanac reference time in seconds <yy>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Sigma_i  =  (int16_t)__NMEA0183_HexStringToUint(&pStr, ',');      //*** Get and save inclination angle <iiii>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OMEGADOT =  (int16_t)__NMEA0183_HexStringToUint(&pStr, ',');      //*** Get and save rate of right ascension <dddd>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Root_A   = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');      //*** Get and save root of semi-major axis <rrrrrr>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                //*** Get 24-bit signed longitude of ascension node <oooooo>
  pData->OMEGA = NMEA0183_DATA_EXTRACT_TO_SIGNED(int32_t, Value, 0, 24);   //*** Save 32-bit signed longitude of ascension node <oooooo>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                //*** Get 24-bit signed argument of perigee <aaaaaa>
  pData->OMEGA_0 = NMEA0183_DATA_EXTRACT_TO_SIGNED(int32_t, Value, 0, 24); //*** Save 32-bit signed argument of perigee <aaaaaa>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                //*** Get 24-bit signed mean anomaly <mmmmmm>
  pData->Mo = NMEA0183_DATA_EXTRACT_TO_SIGNED(int32_t, Value, 0, 24);      //*** Save 32-bit signed mean anomaly <mmmmmm>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                //*** Get 11-bit clock parameter <aaa>
  pData->af0 = NMEA0183_DATA_EXTRACT_TO_SIGNED(int16_t, Value, 0, 11);     //*** Save 16-bit clock parameter <aaa>
  NMEA0183_CHECK_FIELD_DELIMITER;
  Value = (uint32_t)__NMEA0183_HexStringToUint(&pStr, ',');                //*** Get 11-bit clock parameter <bbb>
  pData->af1 = NMEA0183_DATA_EXTRACT_TO_SIGNED(int16_t, Value, 0, 11);     //*** Save 16-bit clock parameter <bbb>

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;       // Should be a '*'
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
  pData->Status1 = *pStr;                                             //*** Get status1 <A/V>
  ++pStr;                                                             // Parsing: Skip <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status2 = *pStr;                                             //*** Get status2 <A/V>
  ++pStr;                                                             // Parsing: Skip <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get magnitude of XTE ---
  pData->MagnitudeXTE = __NMEA0183_StringToSigned(&pStr, 4, NMEA0183_NO_VALUE_S32); //*** Get magnitude of XTE (cross-track-error) <m.m[m][m][m]> (divide by 10^4 to get the real magnitude of XTE)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionSteer = *pStr;                                      //*** Get direction to steer <L/R>
  ++pStr;                                                             // Parsing: Skip <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->XTEunit = *pStr;                                             //*** Get XTE unit <N/K>
  ++pStr;                                                             // Parsing: Skip <N/K>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Status ---
  pData->ArrivalStatus = *pStr;                                       //*** Get status of arrival: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  ++pStr;                                                             // Parsing: Skip <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PassedWaypoint = *pStr;                                      //*** Get status of the passed waypoint: 'A' = arrival circle entered ; 'V' = arrival circle not entered
  ++pStr;                                                             // Parsing: Skip <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing origin ---
  pData->BearingOriginToDest = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get bearing origin to destination <b[.b][b]> (divide by 10^2 to get the real bearing origin to destination)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingOtoDunit = *pStr;                                     //*** Get bearing origin to destination unit: 'M' = magnetic ; 'T' = true
  ++pStr;                                                             // Parsing: Skip <M/T>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Waypoint ID ---
  size_t TxtPos = 0;
  while (TxtPos < (NMEA0183_APB_WAYPOINT_ID_MAX_SIZE - 1))
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_FIELD_DELIMITER)) break;
    pData->WaypointID[TxtPos] = *pStr;                               //*** Get char
    ++TxtPos;
    ++pStr;
  }
  pData->WaypointID[TxtPos] = '\0';
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing current position ---
  pData->BearingCurPosToDest = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get bearing present position to destination <c[.c][c]> (divide by 10^2 to get the real bearing origin to destination)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingCPtoDunit = *pStr;                                   //*** Get bearing present position to destination unit: 'M' = magnetic ; 'T' = true
  ++pStr;                                                            // Parsing: Skip <M/T>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Heading to steer ---
  pData->HeadingToSteerToDest = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get heading-to-steer to destination waypoint <h[.h][h]> (divide by 10^2 to get the real bearing origin to destination)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->H2StoDunit = *pStr;                                         //*** Get heading-to-steer to destination waypoint unit: 'M' = magnetic ; 'T' = true
  ++pStr;                                                            // Parsing: Skip <M/T>

  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    //--- Get FAA mode (if available) ---
    ++pStr;                                                          // Parsing: Skip ','
    pData->FAAmode = *pStr;                                          //*** Get FAA mode <A/D/E/M/S/N>
    ++pStr;                                                          // Parsing: Skip <A/D/E/M/S/N>
  }
  else pData->FAAmode = ' ';                                         //*** Set FAA mode not specified
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time

  //--- Get Latitude and Longitude ---
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLat ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLong) == false) return ERR__PARSE_ERROR; //*** Get longitude

  //--- Get Bearing True ---
  pData->BearingTrue     = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing True)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR;                              // Parsing: Should be 'T'
  ++pStr;                                                                 // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing Magntic ---
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get bearing Magntic <m[.m][m]> (divide by 10^2 to get the real bearing Magntic)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                              // Parsing: Should be 'M'
  ++pStr;                                                                 // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Distance ---
  pData->Distance        = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** Get distance <sss.ss[s][s]> (divide by 10^4 to get the real distance)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'N') return ERR__PARSE_ERROR;                              // Parsing: Should be 'N'
  ++pStr;                                                                 // Parsing: Skip 'N'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Waypoint ID ---
  size_t TxtPos = 0;
  while (TxtPos < (NMEA0183_BEC_WAYPOINT_ID_MAX_SIZE - 1))
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
    pData->WaypointID[TxtPos] = *pStr;                               //*** Get char
    ++TxtPos;
    ++pStr;
  }
  pData->WaypointID[TxtPos] = '\0';
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->BearingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing True)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR;                              // Parsing: Should be 'T'
  ++pStr;                                                                 // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing Magntic ---
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get bearing Magntic <m[.m][m]> (divide by 10^2 to get the real bearing Magntic)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                              // Parsing: Should be 'M'
  ++pStr;                                                                 // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Destination Waypoint ID ---
  size_t TxtPos = 0;
  while (TxtPos < (NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE - 1))
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_FIELD_DELIMITER) || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
    pData->DestWaypointID[TxtPos] = *pStr;                           //*** Get char
    ++TxtPos;
    ++pStr;
  }
  pData->DestWaypointID[TxtPos] = '\0';

  //--- Get Origin Waypoint ID ---
  TxtPos = 0;
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;
    while (TxtPos < (NMEA0183_BOD_WAYPOINT_ID_MAX_SIZE - 1))
    {
      if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
      pData->OriginWaypointID[TxtPos] = *pStr;                       //*** Get char
      ++TxtPos;
      ++pStr;
    }
  }
  pData->OriginWaypointID[TxtPos] = '\0';
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->BearingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing True)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR;                              // Parsing: Should be 'T'
  ++pStr;                                                                 // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Bearing Magntic ---
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get bearing Magntic <m[.m][m]> (divide by 10^2 to get the real bearing Magntic)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                              // Parsing: Should be 'M'
  ++pStr;                                                                 // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Destination Waypoint ID ---
  size_t TxtPos = 0;
  while (TxtPos < (NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE - 1))
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_FIELD_DELIMITER) || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
    pData->FromWaypointID[TxtPos] = *pStr;                           //*** Get char
    ++TxtPos;
    ++pStr;
  }
  pData->FromWaypointID[TxtPos] = '\0';
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Origin Waypoint ID ---
  TxtPos = 0;
  while (TxtPos < (NMEA0183_BWW_WAYPOINT_ID_MAX_SIZE - 1))
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
    pData->ToWaypointID[TxtPos] = *pStr;                             //*** Get char
    ++TxtPos;
    ++pStr;
  }
  pData->ToWaypointID[TxtPos] = '\0';
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;  // Should be a '*'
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

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;   // Should be a '*'
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_FSI
//=============================================================================
// [STATIC] Process the FSI (Frequency Set Information) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessFSI(const char* pSentence, NMEA0183_FSIdata* pData)
{ // Format: $--FSI,<TxFreq:tttttt>,<RxFreq:rrrrrr>,<Mode:d/e/m/o/q/s/t/w/x/{/|>,<PowerLevel:0/1..9>*<CheckSum>
  char* pStr = (char*)pSentence;

  //--- Get Tx Frequency ---
  pData->TxFrequency = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** Get and save transmitting frequency <tttttt>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Rx Frequency ---
  pData->RxFrequency = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3); //*** Get and save receiving frequency <rrrrrr>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Mode of Operation ---
  pData->Mode = *pStr;                                                //*** Get mode of Operation
  ++pStr;                                                             // Parsing: Skip <d/e/m/o/q/s/t/w/x/{/|>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Power Level ---
  pData->PowerLevel = *pStr;                                          //*** Get power level: '0' = Standby ; '1' = Lowest ; ... ; '9' = Highest
  ++pStr;                                                             // Parsing: Skip <0/1..9>

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;  // Should be a '*'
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
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time

  //--- Get Latitude and Longitude ---
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude

  //--- Get GPS Quality Indicator ---
  pData->GPSquality = *pStr;                                            //*** Get GPS quality indicator <0/1/2/3/4/5/6/7/8>
  ++pStr;                                                               // Parsing: Skip <0/1/2/3/4/5/6/7/8>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Satellite Used ---
  pData->SatellitesUsed = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save satellite used <ss>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get HDOP ---
  pData->HDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);          //*** Get and save HDOP <h.h(h)> (divide by 100 to get the real HDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Altitude ---
  pData->Altitude = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);                //*** Get and save altitude <(-)aaa.a[a]> (divide by 10^2 to get the real altitude)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == 'M') ++pStr;                                             // Parsing: Skip 'M' (the unit is empty when there is no fix)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Geoid Separation ---
  pData->GeoidSeparation = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);         //*** Get and save geoid separation <(-)gg.g[g]> (divide by 10^2 to get the real geoid separation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr == 'M') ++pStr;                                             // Parsing: Skip 'M' (the unit is empty when there is no fix)

  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    //--- Get Age of differential GPS data (if available) ---
    ++pStr;                                                             // Parsing: Skip ','
    pData->AgeOfDiffCorr = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get age of differential GPS data <cc.c[c]> (divide by 10^2 to get the real age of differential GPS data)

    if (*pStr == NMEA0183_FIELD_DELIMITER)
    {
      //--- Get Differential reference station ID (if available) ---
      ++pStr;                                                           // Parsing: Skip ','
      pData->DiffRefStationID = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save differential reference station ID <rrrr>
    }
    else pData->DiffRefStationID = (uint16_t)NMEA0183_NO_VALUE;         //*** Set age of differential GPS data not specified
  }
  else                                                                  //*** Set age of differential GPS data and reference station not specified
  {
    pData->AgeOfDiffCorr    = (uint16_t)NMEA0183_NO_VALUE;
    pData->DiffRefStationID = (uint16_t)NMEA0183_NO_VALUE;
  }

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;    // Should be a '*'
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
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time

  //--- Get Status ---
  pData->Status = *pStr;                                             //*** Get status: A=Active=Good ; V=Void=NotGood
  ++pStr;                                                            // Parsing: Skip <A/V>

  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    //--- Get FAA mode (if available) ---
    ++pStr;                                                          // Parsing: Skip ','
    pData->FAAmode = *pStr;                                          //*** Get FAA mode <A/D/E/M/S/N>
    ++pStr;                                                          // Parsing: Skip <A/D/E/M/S/N>
  }
  else pData->FAAmode = ' ';                                         //*** Set FAA mode not specified
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->Mode1 = *pStr;                                              //*** Get mode <A/M>
  ++pStr;                                                            // Parsing: Skip <A/M>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Mode 2 ---
  pData->Mode2 = *pStr;                                              //*** Get mode <1/2/3>
  ++pStr;                                                            // Parsing: Skip <1/2/3>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Satellite IDs ---
  for (size_t zSat = 0; zSat < NMEA0183_SATELLITE_ID_COUNT; ++zSat)
  {
    //--- Get Satellite ID ---
    pData->SatelliteIDs[zSat] = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save satellite ID <xx>
    NMEA0183_CHECK_FIELD_DELIMITER;
  }

  //--- Get DOPs ---
  pData->PDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get PDOP <p.p> (divide by 100 to get the real PDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get HDOP <h.h> (divide by 100 to get the real HDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->VDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);       //*** Get VDOP <v.v> (divide by 100 to get the real VDOP)

  //--- Get System ID (NMEA 4.10 and later, if available) ---
  pData->SystemID = 0xFF;
  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    ++pStr;                                                          // Parsing: Skip ','
    pData->SystemID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1); //*** Get and save the system ID <h>
  }

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->TotalSentence  = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save total sentence <t>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save sequence number <c>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TotalSatellite = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save total satellite <ss>

  size_t zSat = 0;
  pData->SignalID = 0xFF;                                               // No signal ID for now
  while ((zSat < NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES) && (*pStr == NMEA0183_FIELD_DELIMITER))
  {
    ++pStr;                                                             // Parsing: Skip ','
    //--- Get Satellite informations ---
    pData->SatView[zSat].SatelliteID =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save satellite ID <nn>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SatView[zSat].Elevation   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save elevation <ee>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SatView[zSat].Azimuth     = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save azimuth <aaa>
    NMEA0183_CHECK_FIELD_DELIMITER;
    pData->SatView[zSat].SNR         =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save SNR <rr>
    ++zSat;
    if (*pStr == NMEA0183_FIELD_DELIMITER)                              // Another field: a satellite or the signal ID (NMEA 4.10 and later) that is the last field
    {
      const char* pNext = pStr + 1;
      while ((*pNext != NMEA0183_FIELD_DELIMITER) && (*pNext != NMEA0183_CHECKSUM_DELIMITER) && (*pNext != '\0')) ++pNext;
      if (*pNext != NMEA0183_FIELD_DELIMITER)                           // The next field is the last: it is the signal ID
      {
        ++pStr;                                                         // Parsing: Skip ','
        pData->SignalID = (uint8_t)__NMEA0183_HexStringToUint(&pStr, 1); //*** Get and save the signal ID <h>
        break;
      }
    }
  }
  for (size_t z = zSat; z < NMEA0183_SAT_VIEW_COUNT_PER_MESSAGES; ++z)
    memset(&pData->SatView[z], 0xFF, sizeof(NMEA0183_SatelliteView)); // Clear data of satellite in view not setted

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;    // Should be a '*'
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
  pData->Heading = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get and save heading <hh.h[h]> (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Magnetic Deviation ---
  pData->Deviation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get track <dd.d[d]> (divide by 10^2 to get the real magnetic deviation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != NMEA0183_FIELD_DELIMITER)
  {
    pData->Deviation.Direction = *pStr;                              //*** Get magnetic deviation direction <E/W>
    ++pStr;                                                          // Parsing: Skip <E/W>
  }
  else pData->Deviation.Direction = ' ';                             //*** Set magnetic deviation direction not specified
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Magnetic Variation ---
  pData->Variation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get track <vv.v[v]> (divide by 10^2 to get the real magnetic variation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != NMEA0183_FIELD_DELIMITER)
  {
    pData->Variation.Direction = *pStr;                              //*** Get magnetic variation direction <E/W>
    ++pStr;                                                          // Parsing: Skip <E/W>
  }
  else pData->Variation.Direction = ' ';                             //*** Set magnetic variation direction not specified

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->Heading = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get and save heading <hh.h[h]> (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                         // Parsing: Should be 'M'
  ++pStr;

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->Heading = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get and save heading <hh.h[h]> (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'T') return ERR__PARSE_ERROR;                         // Parsing: Should be 'T'
  ++pStr;

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->WaterTemp = (int16_t)__NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S16);   //*** Get and save water temperature <hh.h[h]> (divide by 10^2 to get the real temperature)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'C') return ERR__PARSE_ERROR;                         // Parsing: Should be 'C'
  ++pStr;

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->WindAngle = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get and save wind angle <www[.w][w]> (divide by 10^2 to get the real angle)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Reference = *pStr;                                          //*** Get reference: 'R' = relative ; 'T' = true
  ++pStr;                                                            // Parsing: Skip <R/T>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Wind Speed ---
  pData->WindSpeed = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get and save wind speed <ss[.s][s]> (divide by 10^2 to get the real angle)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindSpeedUnit = *pStr;                                      //*** Get wind speed unit: 'K' = Kilometres per hour ; 'M' = Meter per second ; 'N' = Knots ; 'S' = ?
  ++pStr;                                                            // Parsing: Skip <K/M/N/S>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Status ---
  pData->Status = *pStr;                                             //*** Get status: A=Active=Good ; V=Void=NotGood
  ++pStr;                                                            // Parsing: Skip <A/V>

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->FAAmode = ' ';                                              // FAA mode and navigation status not specified for now
  pData->NavigationStatus = ' ';

  //--- Get Time ---
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time

  //--- Get Status ---
  pData->Status = *pStr;                                             //*** Get status: A=Active=Good ; V=Void=NotGood
  ++pStr;                                                            // Parsing: Skip <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Latitude and Longitude ---
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR; //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR; //*** Get longitude

  //--- Get Speed ---
  pData->Speed = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);      //*** Get speed <sss.ss[s][s]> (divide by 10^4 to get the real minute)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Track ---
  pData->Track = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);      //*** Get track <ttt.tt[t][t]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Date ---
  pData->Date.Day   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0); //*** Get and save day <dd>
  pData->Date.Month =  (uint8_t)__NMEA0183_StringToInt(&pStr, 2, 0); //*** Get and save month <mm>
  pData->Date.Year  = (uint16_t)__NMEA0183_StringToInt(&pStr, 2, 0); //*** Get and save year <yy>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Magnetic Variation ---
  pData->Variation.Value = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get track <vv.v[v]> (divide by 10^2 to get the real magnetic variation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != NMEA0183_FIELD_DELIMITER)
  {
    pData->Variation.Direction = *pStr;                              //*** Get magnetic variation direction <E/W>
    ++pStr;                                                          // Parsing: Skip <E/W>
  } else pData->Variation.Direction = ' ';                           //*** Set magnetic variation direction not specified

  if (*pStr == NMEA0183_FIELD_DELIMITER)
  {
    //--- Get FAA mode (if available) ---
    ++pStr;                                                          // Parsing: Skip ','
    if ((*pStr != NMEA0183_FIELD_DELIMITER) && (*pStr != NMEA0183_CHECKSUM_DELIMITER))
    {
      pData->FAAmode = *pStr;                                        //*** Get FAA mode <A/D/E/M/S/N>
      ++pStr;                                                        // Parsing: Skip <A/D/E/M/S/N>
    }
    if (*pStr == NMEA0183_FIELD_DELIMITER)
    {
      //--- Get Navigation Status (if available) ---
      ++pStr;                                                        // Parsing: Skip ','
      pData->NavigationStatus = *pStr;                               //*** Get Navigation Status <S/C/U/V>
      ++pStr;                                                        // Parsing: Skip <S/C/U/V>
    }
  }
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR; // Should be a '*'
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
  pData->TotalSentence  = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save total sentence <tt>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SentenceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save sequence number <cc>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TextIdentifier = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0); //*** Get and save text identifier <ii>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get text of the message ---
  size_t TxtPos = 0;
  while (TxtPos < NMEA0183_TXT_MESSAGE_MAX_SIZE)
  {
    if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER)) break;
    if (*pStr != NMEA0183_CHAR_HEX_DELIMITER)
    {
      pData->TextMessage[TxtPos] = *pStr; //*** Get char
      ++pStr;
    }
    else                                  // '^' detected
    {
      ++pStr;
      if ((*pStr == '\0') || (*pStr == NMEA0183_CHECKSUM_DELIMITER))
      { Error = ERR__PARSE_ERROR; break; }
      pData->TextMessage[TxtPos] = (char)__NMEA0183_HexStringToUint(&pStr, 2); //*** Get hex encoded char (2 hex chars to decode)
    }
    ++TxtPos;
  }
  pData->TextMessage[TxtPos] = '\0';
  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) Error = ERR__PARSE_ERROR; // Should be a '*'
  return Error;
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
  if (*pStr != 'T') return ERR__PARSE_ERROR;                              // Parsing: Should be 'T'
  ++pStr;                                                                 // Parsing: Skip 'T'
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingMagnetic = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4); //*** Get heading in degrees Magnetic <mmm.m[m][m][m]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'M') return ERR__PARSE_ERROR;                              // Parsing: Should be 'M'
  ++pStr;                                                                 // Parsing: Skip 'M'
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Speed ---
  pData->SpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);      //*** Get speed over the ground in knots <kkk.k[k][k][k]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'N') return ERR__PARSE_ERROR;                              // Parsing: Should be 'N'
  ++pStr;                                                                 // Parsing: Skip 'N'
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SpeedKmHr = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);       //*** Get speed over the ground in km/hr <hhh.h[h][h][h]> (divide by 10^4 to get the real track)
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (*pStr != 'K') return ERR__PARSE_ERROR;                              // Parsing: Should be 'K'
  ++pStr;                                                                 // Parsing: Skip 'K'

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;      // Should be a '*'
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
      pData->FAAmode = *pStr;                                            //*** Get FAA mode <A/D/E/M/S/N>
      ++pStr;                                                            // Parsing: Skip <A/D/E/M/S/N>
    }
  }

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;     // Should be a '*'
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
  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR; //*** Get time

  //--- Get Date ---
  pData->Date.Day   =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** Get and save day <dd>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Month =  (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** Get and save month <mm>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Date.Year  = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);     //*** Get and save year <yyyy>
  NMEA0183_CHECK_FIELD_DELIMITER;

  //--- Get Local Zone Time ---
  const bool IsNegativeLocalTime = (*pStr == '-');
  pData->LocalZoneHour   =  (int8_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S8); //*** Get and save local zone hour <(-)hh>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LocalZoneMinute =  (int8_t)__NMEA0183_StringToSigned(&pStr, 0, NMEA0183_NO_VALUE_S8); //*** Get and save local zone minute <mm>
  if (IsNegativeLocalTime && (pData->LocalZoneHour == 0) && (pData->LocalZoneMinute != NMEA0183_NO_VALUE_S8))
    pData->LocalZoneMinute = (int8_t)-pData->LocalZoneMinute;                    // Set LocalZoneMinute negative in case of -00 of LocalZoneHour

  if (*pStr != NMEA0183_CHECKSUM_DELIMITER) return ERR__PARSE_ERROR;     // Should be a '*'
  return ERR_OK;
}
#endif

//-----------------------------------------------------------------------------





//**********************************************************************************************************************************************************
// Sentences added in the version 1.2.0
//**********************************************************************************************************************************************************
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



#if defined(NMEA0183_DECODE_BWC) || defined(NMEA0183_DECODE_BWR)
//=============================================================================
// [STATIC] Process the BWC (Bearing and Distance to Waypoint - Great Circle) or BWR (Bearing and Distance to Waypoint - Rhumb Line) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessBWx(const char* pSentence, NMEA0183_BWxdata* pData)
{ // Format: $--BWx,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<BearingTrue:t[.t][t]>,T,<BearingMag:m[.m][m]>,M,<Distance:sss.ss[s][s]>,N,<WaypointID>[,<FAA:A/D/E/M/S/N>]*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;                     //*** Get time
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLat ) == false) return ERR__PARSE_ERROR;       //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->WaypointLong) == false) return ERR__PARSE_ERROR;       //*** Get longitude
  pData->BearingTrue     = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                //*** Get bearing True <t[.t][t]> (divide by 10^2 to get the real bearing)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                //*** Get bearing Magnetic <m[.m][m]> (divide by 10^2 to get the real bearing)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Distance        = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                //*** Get distance <sss.ss[s][s]> (divide by 10^2 to get the real distance)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->WaypointID, sizeof(pData->WaypointID));                             //*** Get waypoint ID
  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                                                            //*** Get FAA mode (if available)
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

  __NMEA0183_GetString(&pStr, pData->LocalDatum, sizeof(pData->LocalDatum));       //*** Get the local datum code
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LocalDatumSubdivision = __NMEA0183_GetChar(&pStr);                        //*** Get the local datum subdivision code
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LatitudeOffset = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 7);           //*** Get the latitude offset in minutes (divide by 10^7 to get the real offset)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LatitudeDirection = __NMEA0183_GetChar(&pStr);                            //*** Get the latitude offset direction <N/S>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LongitudeOffset = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 7);          //*** Get the longitude offset in minutes (divide by 10^7 to get the real offset)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->LongitudeDirection = __NMEA0183_GetChar(&pStr);                           //*** Get the longitude offset direction <E/W>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AltitudeOffset = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32); //*** Get the altitude offset in meters (divide by 10^2 to get the real offset)
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->ReferenceDatum, sizeof(pData->ReferenceDatum)); //*** Get the reference datum code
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



#ifdef NMEA0183_DECODE_GNS
//=============================================================================
// [STATIC] Process the GNS (GNSS Fix Data) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGNS(const char* pSentence, NMEA0183_GNSdata* pData)
{ // Format: $--GNS,<hhmmss.zzz>,<Latitude:ddmm.mmmm[m][m][m]>,<N/S>,<Longitude:dddmm.mmmm[m][m][m]>,<E/W>,<Mode:c--c>,<SatUsed:ss>,<HDOP:h.h>,<Altitude:(-)aaa.a>,<GeoidSep:(-)gg.g>,<AgeDiff:cc.c>,<DiffRef:rrrr>[,<NavStatus:S/C/U/V>]*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;                  //*** Get time
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Latitude ) == false) return ERR__PARSE_ERROR;       //*** Get latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->Longitude) == false) return ERR__PARSE_ERROR;       //*** Get longitude
  __NMEA0183_GetString(&pStr, pData->ModeIndicator, sizeof(pData->ModeIndicator));                    //*** Get the mode indicators
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SatellitesUsed = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                               //*** Get the number of satellites used <ss>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HDOP = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                                        //*** Get HDOP <h.h> (divide by 100 to get the real HDOP)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Altitude = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);                       //*** Get altitude <(-)aaa.a> (divide by 10^2 to get the real altitude)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->GeoidSeparation = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);                //*** Get geoid separation <(-)gg.g> (divide by 10^2 to get the real geoid separation)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AgeOfDiffCorr = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                               //*** Get age of differential data <cc.c> (divide by 10^2 to get the real age)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DiffRefStationID = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 0);                            //*** Get differential reference station ID <rrrr>
  NMEA0183_GET_OPTIONAL_CHAR(pData->NavigationStatus);                                                //*** Get navigational status (NMEA 4.1 and later, if available)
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



#ifdef NMEA0183_DECODE_GST
//=============================================================================
// [STATIC] Process the GST (GNSS Pseudorange Error Statistics) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessGST(const char* pSentence, NMEA0183_GSTdata* pData)
{ // Format: $--GST,<hhmmss.zzz>,<RMS:x.x>,<StdDevMajor:x.x>,<StdDevMinor:x.x>,<Orientation:x.x>,<StdDevLat:x.x>,<StdDevLon:x.x>,<StdDevAlt:x.x>*<CheckSum>
  char* pStr = (char*)pSentence;

  if (__NMEA0183_ExtractTime(&pStr, &pData->Time) == false) return ERR__PARSE_ERROR;          //*** Get time
  pData->TotalRMS             = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                //*** Get the RMS value of the standard deviation of the range inputs (divide by 10^3 to get the real value)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevSemiMajor      = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                //*** Get the standard deviation of semi-major axis
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevSemiMinor      = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                //*** Get the standard deviation of semi-minor axis
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->OrientationSemiMajor = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get the orientation of semi-major axis (divide by 10^2 to get the real value)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevLatitude       = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                //*** Get the standard deviation of latitude error
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevLongitude      = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                //*** Get the standard deviation of longitude error
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->StdDevAltitude       = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 3);                //*** Get the standard deviation of altitude error
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#ifdef NMEA0183_DECODE_HSC
//=============================================================================
// [STATIC] Process the HSC (Heading Steering Command) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessHSC(const char* pSentence, NMEA0183_HSCdata* pData)
{ // Format: $--HSC,<HeadingTrue:h.h>,T,<HeadingMag:h.h>,M*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->HeadingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);     //*** Get the heading to steer, degrees True (divide by 10^2 to get the real heading)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->HeadingMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the heading to steer, degrees Magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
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

  pData->PressureInches = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                   //*** Get the barometric pressure in inches of mercury (divide by 10^4 to get the real pressure)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('I');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->PressureBars = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 4);                     //*** Get the barometric pressure in bars (divide by 10^4 to get the real pressure)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('B');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AirTemperature = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);      //*** Get the air temperature (divide by 10^2 to get the real temperature)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WaterTemperature = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);    //*** Get the water temperature
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->RelativeHumidity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                 //*** Get the relative humidity (divide by 10^2 to get the real humidity)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->AbsoluteHumidity = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                 //*** Get the absolute humidity
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DewPoint = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);            //*** Get the dew point
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('C');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindDirectionTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                //*** Get the wind direction, degrees True (divide by 10^2 to get the real direction)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('T');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindDirectionMagnetic = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);            //*** Get the wind direction, degrees Magnetic
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindSpeedKnots = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                   //*** Get the wind speed in knots (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->WindSpeedMS = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                      //*** Get the wind speed in meters per second
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('M');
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



#ifdef NMEA0183_DECODE_RMB
//=============================================================================
// [STATIC] Process the RMB (Recommended Minimum Navigation Information) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessRMB(const char* pSentence, NMEA0183_RMBdata* pData)
{ // Format: $--RMB,<Status:A/V>,<XTE:x.x>,<L/R>,<OriginID>,<DestID>,<Latitude:llll.ll>,<N/S>,<Longitude:yyyyy.yy>,<E/W>,<Range:x.x>,<Bearing:x.x>,<Closing:x.x>,<Arrival:A/V>[,<FAA:A/D/E/M/S/N>]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->Status = __NMEA0183_GetChar(&pStr);                                                //*** Get the data status <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->CrossTrackError = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                   //*** Get the cross track error (divide by 10^2 to get the real error)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionToSteer = __NMEA0183_GetChar(&pStr);                                      //*** Get the direction to steer <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->OriginWaypointID, sizeof(pData->OriginWaypointID));    //*** Get the origin waypoint ID
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->DestWaypointID, sizeof(pData->DestWaypointID));        //*** Get the destination waypoint ID
  NMEA0183_CHECK_FIELD_DELIMITER;
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->DestLatitude ) == false) return ERR__PARSE_ERROR; //*** Get the destination latitude
  if (__NMEA0183_ExtractCoordinate(&pStr, &pData->DestLongitude) == false) return ERR__PARSE_ERROR; //*** Get the destination longitude
  pData->Range = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);                             //*** Get the range to the destination (divide by 10^2 to get the real range)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->BearingTrue = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2);                       //*** Get the bearing to the destination (divide by 10^2 to get the real bearing)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ClosingVelocity = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);      //*** Get the destination closing velocity (divide by 10^2 to get the real velocity)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->ArrivalStatus = __NMEA0183_GetChar(&pStr);                                         //*** Get the arrival status <A/V>
  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                                               //*** Get FAA mode (if available)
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

  pData->Source = __NMEA0183_GetChar(&pStr);                                      //*** Get the source <S/E>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SourceNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);             //*** Get the engine or shaft number
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Speed = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);      //*** Get the speed in RPM (divide by 10^2 to get the real speed)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Pitch = __NMEA0183_StringToSigned(&pStr, 2, NMEA0183_NO_VALUE_S32);      //*** Get the propeller pitch in percent (divide by 10^2 to get the real pitch)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status = __NMEA0183_GetChar(&pStr);                                      //*** Get the status <A/V>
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



#if defined(NMEA0183_DECODE_VDM) || defined(NMEA0183_DECODE_VDO)
//=============================================================================
// [STATIC] Process the VDM (AIS VHF Data-Link Message) or VDO (AIS VHF Data-Link Own-Vessel Report) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVDx(const char* pSentence, NMEA0183_VDxdata* pData)
{ // Format: !--VDx,<Total:x>,<Number:x>,<SeqID:x>,<Channel:A/B>,<Payload:s--s>,<FillBits:x>*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalFragments = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** Get the total count of sentences <x>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FragmentNumber = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** Get the sentence number <x>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->SequentialID   = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** Get the sequential message ID <x>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Channel        = __NMEA0183_GetChar(&pStr);                                   //*** Get the AIS channel <A/B>
  NMEA0183_CHECK_FIELD_DELIMITER;
  __NMEA0183_GetString(&pStr, pData->Payload, sizeof(pData->Payload));                 //*** Get the payload
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->FillBits       = (uint8_t)__NMEA0183_StringToInt(&pStr, 0, 0);                //*** Get the count of fill bits <x>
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



#ifdef NMEA0183_DECODE_VLW
//=============================================================================
// [STATIC] Process the VLW (Distance Traveled through Water) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVLW(const char* pSentence, NMEA0183_VLWdata* pData)
{ // Format: $--VLW,<TotalWater:x.x>,N,<TripWater:x.x>,N[,<TotalGround:x.x>,N,<TripGround:x.x>,N]*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->TotalWaterDistance = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get the total cumulative water distance (divide by 10^2 to get the real distance)
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->TripWaterDistance  = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);  //*** Get the water distance since reset
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');

  pData->TotalGroundDistance = (uint32_t)NMEA0183_NO_VALUE;                   // No ground distances for now
  pData->TripGroundDistance  = (uint32_t)NMEA0183_NO_VALUE;
  if (*pStr == NMEA0183_FIELD_DELIMITER)                                      // NMEA 3.0 and later
  {
    ++pStr;                                                                   // Parsing: Skip ','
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



#ifdef NMEA0183_DECODE_VWR
//=============================================================================
// [STATIC] Process the VWR (Relative Wind Speed and Angle) sentence
//=============================================================================
static eERRORRESULT NMEA0183_ProcessVWR(const char* pSentence, NMEA0183_VWRdata* pData)
{ // Format: $--VWR,<Angle:x.x>,<L/R>,<Knots:x.x>,N,<MS:x.x>,M,<KmHr:x.x>,K*<CheckSum>
  char* pStr = (char*)pSentence;

  pData->WindAngle = (uint16_t)__NMEA0183_StringToInt(&pStr, 0, 2); //*** Get the wind angle (divide by 10^2 to get the real angle)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Side = __NMEA0183_GetChar(&pStr);                          //*** Get the side of the bow <L/R>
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
    pMeasure->Type = __NMEA0183_GetChar(&pStr);                                       //*** Get the transducer type
    NMEA0183_CHECK_FIELD_DELIMITER;
    pMeasure->Value = __NMEA0183_StringToSigned(&pStr, 3, NMEA0183_NO_VALUE_S32);     //*** Get the measurement value (divide by 10^3 to get the real value)
    NMEA0183_CHECK_FIELD_DELIMITER;
    pMeasure->Unit = __NMEA0183_GetChar(&pStr);                                       //*** Get the unit of the measurement
    NMEA0183_CHECK_FIELD_DELIMITER;
    __NMEA0183_GetString(&pStr, pMeasure->Name, sizeof(pMeasure->Name));              //*** Get the transducer ID
    ++pData->Count;
    if (*pStr == NMEA0183_FIELD_DELIMITER) ++pStr;                                    // Parsing: Skip ',' and go to the next measurement
  }
  while ((*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0')) ++pStr;           // The measurements after the maximum count are ignored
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

  pData->Status1 = __NMEA0183_GetChar(&pStr);                          //*** Get the status <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Status2 = __NMEA0183_GetChar(&pStr);                          //*** Get the status <A/V>
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->Magnitude = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get the magnitude of the cross-track error (divide by 10^2 to get the real error)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionToSteer = __NMEA0183_GetChar(&pStr);                 //*** Get the direction to steer <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_GET_OPTIONAL_CHAR(pData->FAAmode);                          //*** Get FAA mode (if available)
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

  pData->Magnitude = (uint32_t)__NMEA0183_StringToInt(&pStr, 0, 2);    //*** Get the magnitude of the cross-track error (divide by 10^2 to get the real error)
  NMEA0183_CHECK_FIELD_DELIMITER;
  pData->DirectionToSteer = __NMEA0183_GetChar(&pStr);                 //*** Get the direction to steer <L/R>
  NMEA0183_CHECK_FIELD_DELIMITER;
  NMEA0183_CHECK_UNIT('N');
  NMEA0183_CHECK_END;
  return ERR_OK;
}
#endif



#if defined(NMEA0183_DECODE_ZFO) || defined(NMEA0183_DECODE_ZTG)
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
  char* pStr = (char*)&pRaw[1];                                                               // Parsing: Skip the '$' or '!' (start delimiter)
  size_t AddressLength = 0;                                                                   // Length of the address field (talker ID + sentence ID)
  while ((pStr[AddressLength] != NMEA0183_FIELD_DELIMITER) && (pStr[AddressLength] != NMEA0183_CHECKSUM_DELIMITER) && (pStr[AddressLength] != '\0')) ++AddressLength; // Never read after the end of the string
  uint32_t SentenceID = (AddressLength == 5 ? NMEA0183_SENTENCE_ID(pStr[2], pStr[3], pStr[4]) : (uint32_t)NMEA0183_UNKNOWN); // Extract sentence ID (if not 3 characters, it is unknown by this library. User needs to parce externaly)
  const bool IsEncapsulationSentence = (SentenceID == NMEA0183_SENTENCE_ID('V', 'D', 'M')) || (SentenceID == NMEA0183_SENTENCE_ID('V', 'D', 'O')); // VDM and VDO are the encapsulation sentences ('!') that are known, all the other sentences start with '$'
  if ((pRaw[0] == NMEA0183_START_ENCAPSULATION_DELIMITER) != IsEncapsulationSentence) SentenceID = (uint32_t)NMEA0183_UNKNOWN;
  pData->TalkerID   = (eNMEA0183_TalkerID)(AddressLength >= 2 ? NMEA0183_TALKER_ID(pStr[0], pStr[1]) : 0); // Extract talker ID
  pData->SentenceID = (eNMEA0183_SentencesID)SentenceID;
  pStr += AddressLength;                                                                      // Skip Talker and Sentence IDs
  if (*pStr != NMEA0183_FIELD_DELIMITER) return ERR__PARSE_ERROR;                             // Check field delimiter
  ++pStr;

  //--- Parse sentence ---
  switch (pData->SentenceID)
  {
#ifdef NMEA0183_DECODE_AAM
    case NMEA0183_AAM: Error = NMEA0183_ProcessAAM(pStr, &pData->AAM); break;
#endif
#ifdef NMEA0183_DECODE_ACK
    case NMEA0183_ACK: Error = NMEA0183_ProcessACK(pStr, &pData->ACK); break;
#endif
#ifdef NMEA0183_DECODE_ALM
    case NMEA0183_ALM: Error = NMEA0183_ProcessALM(pStr, &pData->ALM); break;
#endif
#ifdef NMEA0183_DECODE_ALR
    case NMEA0183_ALR: Error = NMEA0183_ProcessALR(pStr, &pData->ALR); break;
#endif
#ifdef NMEA0183_DECODE_APB
    case NMEA0183_APB: Error = NMEA0183_ProcessAPB(pStr, &pData->APB); break;
#endif
#ifdef NMEA0183_DECODE_BEC
    case NMEA0183_BEC: Error = NMEA0183_ProcessBEC(pStr, &pData->BEC); break;
#endif
#ifdef NMEA0183_DECODE_BOD
    case NMEA0183_BOD: Error = NMEA0183_ProcessBOD(pStr, &pData->BOD); break;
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
#ifdef NMEA0183_DECODE_DBK
    case NMEA0183_DBK: Error = NMEA0183_ProcessDBx(pStr, &pData->DBK); break;
#endif
#ifdef NMEA0183_DECODE_DBS
    case NMEA0183_DBS: Error = NMEA0183_ProcessDBx(pStr, &pData->DBS); break;
#endif
#ifdef NMEA0183_DECODE_DBT
    case NMEA0183_DBT: Error = NMEA0183_ProcessDBx(pStr, &pData->DBT); break;
#endif
#ifdef NMEA0183_DECODE_DPT
    case NMEA0183_DPT: Error = NMEA0183_ProcessDPT(pStr, &pData->DPT); break;
#endif
#ifdef NMEA0183_DECODE_DTM
    case NMEA0183_DTM: Error = NMEA0183_ProcessDTM(pStr, &pData->DTM); break;
#endif
#ifdef NMEA0183_DECODE_FSI
    case NMEA0183_FSI: Error = NMEA0183_ProcessFSI(pStr, &pData->FSI); break;
#endif
#ifdef NMEA0183_DECODE_GBS
    case NMEA0183_GBS: Error = NMEA0183_ProcessGBS(pStr, &pData->GBS); break;
#endif
#ifdef NMEA0183_DECODE_GGA
    case NMEA0183_GGA: Error = NMEA0183_ProcessGGA(pStr, &pData->GGA); break;
#endif
#ifdef NMEA0183_DECODE_GLL
    case NMEA0183_GLL: Error = NMEA0183_ProcessGLL(pStr, &pData->GLL); break;
#endif
#ifdef NMEA0183_DECODE_GNS
    case NMEA0183_GNS: Error = NMEA0183_ProcessGNS(pStr, &pData->GNS); break;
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
#ifdef NMEA0183_DECODE_HDG
    case NMEA0183_HDG: Error = NMEA0183_ProcessHDG(pStr, &pData->HDG); break;
#endif
#ifdef NMEA0183_DECODE_HDM
    case NMEA0183_HDM: Error = NMEA0183_ProcessHDM(pStr, &pData->HDM); break;
#endif
#ifdef NMEA0183_DECODE_HDT
    case NMEA0183_HDT: Error = NMEA0183_ProcessHDT(pStr, &pData->HDT); break;
#endif
#ifdef NMEA0183_DECODE_HSC
    case NMEA0183_HSC: Error = NMEA0183_ProcessHSC(pStr, &pData->HSC); break;
#endif
#ifdef NMEA0183_DECODE_MDA
    case NMEA0183_MDA: Error = NMEA0183_ProcessMDA(pStr, &pData->MDA); break;
#endif
#ifdef NMEA0183_DECODE_MTW
    case NMEA0183_MTW: Error = NMEA0183_ProcessMTW(pStr, &pData->MTW); break;
#endif
#ifdef NMEA0183_DECODE_MWD
    case NMEA0183_MWD: Error = NMEA0183_ProcessMWD(pStr, &pData->MWD); break;
#endif
#ifdef NMEA0183_DECODE_MWV
    case NMEA0183_MWV: Error = NMEA0183_ProcessMWV(pStr, &pData->MWV); break;
#endif
#ifdef NMEA0183_DECODE_RMB
    case NMEA0183_RMB: Error = NMEA0183_ProcessRMB(pStr, &pData->RMB); break;
#endif
#ifdef NMEA0183_DECODE_RMC
    case NMEA0183_RMC: Error = NMEA0183_ProcessRMC(pStr, &pData->RMC); break;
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
#ifdef NMEA0183_DECODE_THS
    case NMEA0183_THS: Error = NMEA0183_ProcessTHS(pStr, &pData->THS); break;
#endif
#ifdef NMEA0183_DECODE_TXT
    case NMEA0183_TXT: Error = NMEA0183_ProcessTXT(pStr, &pData->TXT); break;
#endif
#ifdef NMEA0183_DECODE_VBW
    case NMEA0183_VBW: Error = NMEA0183_ProcessVBW(pStr, &pData->VBW); break;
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
#ifdef NMEA0183_DECODE_VPW
    case NMEA0183_VPW: Error = NMEA0183_ProcessVPW(pStr, &pData->VPW); break;
#endif
#ifdef NMEA0183_DECODE_VTG
    case NMEA0183_VTG: Error = NMEA0183_ProcessVTG(pStr, &pData->VTG); break;
#endif
#ifdef NMEA0183_DECODE_VWR
    case NMEA0183_VWR: Error = NMEA0183_ProcessVWR(pStr, &pData->VWR); break;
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
#ifdef NMEA0183_DECODE_ZDA
    case NMEA0183_ZDA: Error = NMEA0183_ProcessZDA(pStr, &pData->ZDA); break;
#endif
#ifdef NMEA0183_DECODE_ZFO
    case NMEA0183_ZFO: Error = NMEA0183_ProcessZTx(pStr, &pData->ZFO); break;
#endif
#ifdef NMEA0183_DECODE_ZTG
    case NMEA0183_ZTG: Error = NMEA0183_ProcessZTx(pStr, &pData->ZTG); break;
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
  if ((pDecoder->RawFrame[0] != NMEA0183_START_DELIMITER) && (pDecoder->RawFrame[0] != NMEA0183_START_ENCAPSULATION_DELIMITER))                  // The frame shall start with '$' or '!'
  {
    pDecoder->State = NMEA0183_WAIT_START;                                // Frame is Processed, wait for a new frame
    return ERR__BAD_FRAME_TYPE;
  }
  uint8_t FrameCRC = 0;
  if ((pDecoder->PosCRC < sizeof(pDecoder->CRC)) || (__NMEA0183_ChecksumToValue(&pDecoder->CRC[0], &FrameCRC) == false) || (FrameCRC != pDecoder->CurrCalcCRC)) // The frame shall have two hexadecimal digits that correspond to the CRC calculated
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
  if ((*pStr != NMEA0183_START_DELIMITER) && (*pStr != NMEA0183_START_ENCAPSULATION_DELIMITER)) return ERR__BAD_FRAME_TYPE;      // The frame shall start with '$' or '!'
  ++pStr;                                                                 // Parsing: Skip the '$' or '!' (start delimiter)
  uint8_t CurrCalcCRC = 0;
  while ((*pStr != NMEA0183_CHECKSUM_DELIMITER) && (*pStr != '\0')) { CurrCalcCRC ^= (uint8_t)*pStr; ++pStr; } // Calculate CRC of the frame
  if (*pStr == '\0') return ERR__CRC_ERROR;                               // The frame shall contain a '*' (checksum delimiter)
  ++pStr;                                                                 // Parsing: Skip the '*' (checksum delimiter)
  uint8_t FrameCRC = 0;
  if (__NMEA0183_ChecksumToValue(pStr, &FrameCRC) == false) return ERR__CRC_ERROR; // The frame shall have two hexadecimal digits for the CRC
  if (FrameCRC != CurrCalcCRC) return ERR__CRC_ERROR;                     // The frame CRC shall correspond to the one calculated

  //--- Parse data ---
  return __NMEA0183_DecodeSentence(string, pData);                        // Process string sentence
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
  if (year >= 100u) return year;                                            // Already a full year (or no value)
  return (uint16_t)(year >= 80u ? (1900u + year) : (2000u + year));         // 80..99 = 1980..1999 (the GPS time began in 1980), 00..79 = 2000..2079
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
  size_t Length = 0;                                                        // Length of the payload: the characters after the 0 terminal are not part of it
  while ((Length < sizeof(pVDx->Payload)) && (pVDx->Payload[Length] != '\0')) ++Length;
  uint32_t Result = 0;
  for (uint32_t z = 0; z < bitCount; ++z)
  {
    const uint32_t BitPos  = (uint32_t)bitOffset + z;
    const uint32_t CharPos = BitPos / 6u;                                   // Each character of the payload gives 6 bits
    uint32_t Bit = 0;                                                       // After the end of the payload: 0
    if (CharPos < Length)
    {
      uint32_t Value = (uint32_t)(uint8_t)pVDx->Payload[CharPos] - 48u;     // 6-bit ASCII armoring: '0'..'W' = 0..39, '`'..'w' = 40..63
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
  *pDegree = ((double)pCoordinate->Minute / (10000000.0 * 60.0)); // Get .d (M.m / 60)
  *pDegree += (double)pCoordinate->Degree;                        // Add D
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
  pDegMinute->Degree = (int16_t)pCoordinate->Degree;             // Get D
  pDegMinute->Minute = (double)pCoordinate->Minute / 10000000.0; // Get M.m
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
  const uint32_t Minute = pCoordinate->Minute / 10000000u;                           // Get M
  const uint32_t Value  = pCoordinate->Minute - (Minute * 10000000u);                // Get .m
  pDegMinSec->Degree  = (int16_t)pCoordinate->Degree;                                // Get D
  pDegMinSec->Minute  = (int8_t)Minute;
  pDegMinSec->Seconds = (double)Value * (60.0 / 10000000.0);                         // Get S.s (.m * 60 = S.s)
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
  pDegMinute->Degree = (int16_t)Value;                               // Get D
  pDegMinute->Minute = (Value - (double)pDegMinute->Degree) * 60.0;  // Get M.m (.d * 60 = M.m)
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
  pDegMinSec->Degree  = (int16_t)Value;                       // Get D
  Value = (Value - (double)pDegMinSec->Degree);
  pDegMinSec->Minute  = (int8_t)(Value * 60.0);               // Get M (.d * 60 = M.m)
  Value = (Value - ((double)pDegMinSec->Minute / 60.0));
  pDegMinSec->Seconds = (Value * 3600.0);                     // Get S.s (.m * 60 = S.s)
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
  pDegMinSec->Degree  = (int16_t)fabs((double)pDegMinute->Degree); // Get D
  pDegMinSec->Minute  = (int8_t)MinuteValue;                       // Get M from M.m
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
  pDegMinute->Degree = (int16_t)fabs((double)pDegMinSec->Degree);                                   // Get D
  pDegMinute->Minute = fabs((double)pDegMinSec->Minute) + (fabs(pDegMinSec->Seconds) / 60.0);       // Get M.m (M + S.s / 60)
  __NMEA0183_SignDegreeMinute(pDegMinute, Negative);
  return ERR_OK;
}

//-----------------------------------------------------------------------------
#endif // NMEA0183_FLOAT_BASED_TOOLS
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
    _NewDateAvailable = (date.Day != 0xFF);  // No date in the frame: not available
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
                _Altitude = DecodedData.GGA.Altitude; _NewAltitudeAvailable = (_Altitude != NMEA0183_NO_VALUE_S32); // Get new altitude data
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
                _Altitude = DecodedData.GNS.Altitude; _NewAltitudeAvailable = (_Altitude != NMEA0183_NO_VALUE_S32); // Get new altitude data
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