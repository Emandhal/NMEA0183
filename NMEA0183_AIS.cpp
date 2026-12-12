/*!*****************************************************************************
 * @file    NMEA0183_AIS.cpp
 * @author  Fabien 'Emandhal' MAILLY
 * @version 1.3.0
 * @date    05/12/2026
 * @brief   AIS messages of the NMEA0183 library: assembly of the VDM and VDO sentences and decoding of the messages 1 to 27
 * @details See NMEA0183_AIS.h. This source is built in C++ or, renamed NMEA0183_AIS.c, in C
 ******************************************************************************/

//-----------------------------------------------------------------------------
#include "NMEA0183_AIS.h"
//-----------------------------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif
//-----------------------------------------------------------------------------

#define NMEA0183_AIS_NA_LONGITUDE        ( 108600000 ) // 181 degrees in 1/10000 minute
#define NMEA0183_AIS_NA_LATITUDE         (  54600000 ) // 91 degrees in 1/10000 minute
#define NMEA0183_AIS_NA_LONGITUDE_TENTH  (    181000 ) // 181 degrees in 1/10 minute
#define NMEA0183_AIS_NA_LATITUDE_TENTH   (     91000 ) // 91 degrees in 1/10 minute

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
  if ((Code >= '0') && (Code <= 'W')) return (uint8_t)(Code - '0');        // 0 to 39
  if ((Code >= '`') && (Code <= 'w')) return (uint8_t)(Code - '0' - 8u);   // 40 to 63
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
  const uint8_t FillBits = (Number == Total ? pSentence->FillBits : 0u);                    // The fill bits are only at the end of the message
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
    if ((Offset + 6u) > pPayload->BitCount) break;            // No more complete character
    const uint32_t Code = NMEA0183_AISgetBits(pPayload, (uint16_t)Offset, 6);
    if (Code == 0u) break;                                    // '@' ends the text
    pText[Length++] = (char)(Code < 32u ? Code + 64u : Code); // 0..31 = '@'..'_', 32..63 = ' '..'?'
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
  static const uint16_t MinimumBits[28] = { 0, 149, 149, 149, 149, 420, 88, 72, 56, 148, 72, 149, 72, 72, 40, 88, 92, 80, 148, 306, 70, 270, 145, 154, 40, 40, 60, 95 };
  (void)memset(pMessage, 0, sizeof(*pMessage));
  if (pPayload->BitCount < 38u) return ERR__BAD_DATA_SIZE;
  const uint8_t Type = (uint8_t)NMEA0183_AISgetBits(pPayload, 0, 6);
  pMessage->Type   = Type;
  pMessage->Repeat = (uint8_t)NMEA0183_AISgetBits(pPayload, 6, 2);
  pMessage->MMSI   = NMEA0183_AISgetBits(pPayload, 8, 30);
  if ((Type == 0u) || (Type > 27u)) return ERR__UNKNOWN_ELEMENT;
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
      p->RAIM             = (NMEA0183_AISgetBits(pPayload, 268, 1) > 0);
      p->Virtual          = (NMEA0183_AISgetBits(pPayload, 269, 1) > 0);
      p->Assigned         = (NMEA0183_AISgetBits(pPayload, 270, 1) > 0);
      const size_t NameLength = strlen(p->Name);
      if ((NameLength == 20u) && (Bits > 272u))                           // Name extension, only after a full name
      {
        const uint16_t Chars = (uint16_t)((Bits - 272u) / 6u);
        NMEA0183_AISgetText(pPayload, 272, (Chars > 14u ? 14u : Chars), &p->Name[NameLength], sizeof(p->Name) - NameLength);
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
      if ((pMessage->MMSI / 10000000u) == 98u) p->MothershipMMSI = NMEA0183_AISgetBits(pPayload, 132, 30); // Auxiliary craft
      else
      {
        p->ToBow       = (uint16_t)NMEA0183_AISgetBits(pPayload, 132, 9);
        p->ToStern     = (uint16_t)NMEA0183_AISgetBits(pPayload, 141, 9);
        p->ToPort      = (uint8_t)NMEA0183_AISgetBits(pPayload, 150, 6);
        p->ToStarboard = (uint8_t)NMEA0183_AISgetBits(pPayload, 156, 6);
      }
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
      p->NotGNSSposition  = (NMEA0183_AISgetBits(pPayload, 94, 1) > 0);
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
#ifdef __cplusplus
}
#endif
//-----------------------------------------------------------------------------
