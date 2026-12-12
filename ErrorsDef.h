/*!****************************************************************************
 * @file    ErrorsDef.h
 * @author  Fabien MAILLY
 * @version 1.1.0
 * @date    13/11/2026
 * @brief   Errors definitions
 *
 * @details These errors definitions are compatibles with all the libraries
 * realized by the author
 *****************************************************************************/
 /* @page License
 *
 * Copyright (c) 2020-2025 Fabien MAILLY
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
 * 1.1.0    Add the generic packed structures and enums macros (PACKITEM, UNPACKITEM, PACKENUM, UNPACKENUM, __PACKED__, ENUM_NOT_PACKED) and CONTROL_ITEM_SIZE,
 *          they replace the copies with the name of the driver as a prefix
 * 1.0.1    Update error management to add context
 * 1.0.0    Release version
 *****************************************************************************/
#ifndef ERRORSDEF_H_
#define ERRORSDEF_H_
//=============================================================================

//-----------------------------------------------------------------------------
#include <stddef.h>
//-----------------------------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif
//-----------------------------------------------------------------------------
// Packed structures and enums definitions
//-----------------------------------------------------------------------------
/* Usage:
 *   PACKITEM
 *   typedef union __PACKED__ MyRegister { ... } MyRegister;
 *   UNPACKITEM;
 *   CONTROL_ITEM_SIZE(MyRegister, 2);
 *
 *   PACKENUM(eMyEnum, uint8_t) { ... } UNPACKENUM(eMyEnum);
 * ENUM_NOT_PACKED is defined if the compiler cannot pack the enums (MSVC in C): the size of the enums is then not checked
 */
#if !defined(PACKITEM)
#if defined(_MSC_VER) && !defined(__clang__) // clang-cl is handled by the GCC/Clang branch: it supports the packed attribute on structures and enums
  // Microsoft Visual C++
#  define __PACKED__
#  define PACKITEM               __pragma(pack(push, 1))
#  define UNPACKITEM             __pragma(pack(pop))
#  if defined(__cplusplus) // MSVC accepts an enum with an underlying type only in C++ (not in C, even in C23 mode)
#    define PACKENUM(name,type)  typedef enum name : type
#    define UNPACKENUM(name)     name
#  else
#    define PACKENUM(name,type)  typedef enum
#    define ENUM_NOT_PACKED
#    define UNPACKENUM(name)     name
#  endif

#elif defined(__IAR_SYSTEMS_ICC__)
  // IAR Embedded Workbench
#  define __PACKED__             __attribute__((__packed__))
#  define PACKITEM               _Pragma("pack(push, 1)")
#  define UNPACKITEM             _Pragma("pack(pop)")
#  if defined(__cplusplus) && (__cplusplus >= 201103L)
#    define PACKENUM(name,type)  typedef enum name : type
#    define UNPACKENUM(name)     name
#  else
#    define PACKENUM(name,type)  typedef enum __PACKED__
#    define UNPACKENUM(name)     name
#  endif

#else
  // GCC, Clang, ARM Compiler (armclang/armcc), Microchip XC32/XC16, and others
#  define __PACKED__             __attribute__((__packed__))
#  define PACKITEM
#  define UNPACKITEM
#  if (defined(__cplusplus) && (__cplusplus >= 201103L)) || (defined(__clang__) && defined(_MSC_VER)) // clang with the MSVC ABI (clang-cl) ignores the packed attribute on enums but accepts an underlying type
#    define PACKENUM(name,type)  typedef enum name : type
#    define UNPACKENUM(name)     name
#  else
#    define PACKENUM(name,type)  typedef enum __PACKED__
#    define UNPACKENUM(name)     name
#  endif
#endif
#endif // PACKITEM

//! This macro is used to check the size of an object. If not, it will raise a "negative array size" error at compile time
#if !defined(CONTROL_ITEM_SIZE)
#  define CONTROL_ITEM_SIZE(item, size)  typedef char item##_size_must_be_##size##_bytes[(sizeof(item) == (size_t)(size)) ? 1 : -1]
#endif
//-----------------------------------------------------------------------------





/*! @defgroup ErrorsContexts Errors and contexts
 * @details These defines sets contexts on errors
 * To do this, create a file named 'Specific_Target.c' and 'Specific_Target.h' with a name relevant to the target platform (example 'Specific_MC_STM32G4.c' and 'Specific_MC_STM32G4.h')
 *
 * Use in a '.c' file like this:
 * @code {.c}
 * #include "ErrorsDef.h"
 * //------------------------------------------------------------------------------
 * #define UNIT_ERR_CONTEXT  ERRCONTEXT__TIMERTICKS // Error context of this unit
 * //------------------------------------------------------------------------------
 *
 * eERRORRESULT ExampleFunction(void)
 * {
 *   // Do stuff
 *   if (a != b) return ERR_GENERATE(ERR__BAD_DATA); // This will combine the ERRCONTEXT__TIMERTICKS context with the ERR__BAD_DATA error
 *   return ERR_NONE;                                // This one have an optional a context
 * }
 * @endcode
 *
 * If the error and context need to be show on, for example a console log, use this:
 * @code {.c}
 * //==============================================================================
 * // Show the current error on console
 * //==============================================================================
 * void ShowErrorOnConsole(eERRORRESULT error)
 * {
 *   char* pErrStr = NULL;
 *   char* pContextStr = NULL;
 * 
 *   //--- Get error ---
 *   eERRORRESULT ErrorDef = ERR_ERROR_Get(error);
 *   if (ErrorDef == ERR_NONE) return; // No error? Exit
 *   if (ErrorDef < ERR__ERRORS_MAX) pErrStr = (char*)ERR_ErrorStrings[ErrorDef];
 *   //--- Get context ---
 *   eERRORCONTEXTS ErrorContext = ERR_ERROR_CONTEXT_Get(error);
 *   if (ErrorContext < ERRCONTEXT__CONTEXTS_MAX) pContextStr = (char*)ERRCONTEXT_ContextStrings[ErrorContext];
 *   //--- Show error ---
 *   if (pErrStr != NULL)
 *   {
 *       if ((pContextStr != NULL) && (ErrorContext != ERRCONTEXT_NO_CONTEXT))
 *            LOGERROR("%s: %s", pContextStr, pErrStr);
 *       else LOGERROR("%s", pErrStr);
 *   }
 *   else LOGERROR("Unknown error: %u", error);
 * }
 * @endcode
 *
 * @{
 */
#ifdef USE_ERROR_CONTEXT

// Contextualize the error
#define ERR_ERROR_CONTEXT_Pos             8
#define ERR_ERROR_CONTEXT_Mask            (0xFF << ERR_ERROR_CONTEXT_Pos)
#define ERR_ERROR_CONTEXT_Get(error)      (eERRORRESULT)(((uint32_t)(error) & ERR_ERROR_CONTEXT_Mask) >> ERR_ERROR_CONTEXT_Pos)                      //!< Get the context of the error
#define ERR_ERROR_CONTEXT_Set(context)    (((uint32_t)(context) << ERR_ERROR_CONTEXT_Pos) & ERR_ERROR_CONTEXT_Mask)                                  //!< Set the context of the error
#define ERR_ERROR_Get(error)              (eERRORRESULT)((uint32_t)(error) & ~ERR_ERROR_CONTEXT_Mask)                                                //!< Get the error (ie. isolate the error from the context)
#define ERR_ERROR_Set(error)              ((uint32_t)(error) & ~ERR_ERROR_CONTEXT_Mask)                                                              //!< Set the error
#define ERR_CONTEXTUALIZE(context,error)  ( (error) != ERR_NONE ? (eERRORRESULT)(ERR_ERROR_CONTEXT_Set(context) | ERR_ERROR_Set(error)) : ERR_NONE ) //!< Combine the context and the error. Will be simplified at compile time if error is fixed
#define ERR_GENERATE(error)               ERR_CONTEXTUALIZE(UNIT_ERR_CONTEXT,(error))                                                                //!< UNIT_ERR_CONTEXT is set on the .c file and is specific to a .c file. It will contain an eERRORCONTEXTS

//------------------------------------------------------------------------------



//**********************************************************************************************************************************************************
//********************************************************************************************************************
// Contexts definitions
//********************************************************************************************************************
// WARNING! Here after use the X-Macros. See on Internet how it works before modifying something
#define CONTEXTS_TABLE                                    \
/*  //--- No specific context ---                       */\
    X(ERRCONTEXT_NO_CONTEXT    , =   0, "No context"    ) \
/*  //--- Contexts list ---                             */\
    X(ERRCONTEXT__23LCxxx      ,      , "23LCxxx"       ) \
    X(ERRCONTEXT__47x04        ,      , "47x04"         ) \
    X(ERRCONTEXT__47x16        ,      , "47x16"         ) \
    X(ERRCONTEXT__48L512       ,      , "48L512"        ) \
    X(ERRCONTEXT__48LM01       ,      , "48LM01"        ) \
    X(ERRCONTEXT__ADS101X      ,      , "ADS101X"       ) \
    X(ERRCONTEXT__ADS122C04    ,      , "ADS122C04"     ) \
    X(ERRCONTEXT__AS3935       ,      , "AS3935"        ) \
    X(ERRCONTEXT__AS726X       ,      , "AS726X"        ) \
    X(ERRCONTEXT__AS7341       ,      , "AS7341"        ) \
    X(ERRCONTEXT__AT24MAC402   ,      , "AT24MAC402"    ) \
    X(ERRCONTEXT__AT24MAC602   ,      , "AT24MAC602"    ) \
    X(ERRCONTEXT__ATA65XX      ,      , "ATA65XX"       ) \
    X(ERRCONTEXT__ATM90E36A    ,      , "ATM90E36A"     ) \
    X(ERRCONTEXT__BME280       ,      , "BME280"        ) \
    X(ERRCONTEXT__CONSOLE      ,      , "Console"       ) \
    X(ERRCONTEXT__DIGIPOT      ,      , "DigiPot"       ) \
    X(ERRCONTEXT__DMA          ,      , "DMA"           ) \
    X(ERRCONTEXT__EEPROM       ,      , "EEPROM"        ) \
    X(ERRCONTEXT__EEPROM_1WIRE ,      , "EEPROM 1-Wire" ) \
    X(ERRCONTEXT__EEPROM_I2C   ,      , "EEPROM I2C"    ) \
    X(ERRCONTEXT__EEPROM_SPI   ,      , "EEPROM SPI"    ) \
    X(ERRCONTEXT__ENC28J60     ,      , "ENC28J60"      ) \
    X(ERRCONTEXT__FT8XX        ,      , "FT8XX"         ) \
    X(ERRCONTEXT__GC9A01       ,      , "GC9A01"        ) \
    X(ERRCONTEXT__GUVBC31SM    ,      , "GUVBC31SM"     ) \
    X(ERRCONTEXT__HI311X       ,      , "HI311X"        ) \
    X(ERRCONTEXT__HTU21DX      ,      , "HTU21DX"       ) \
    X(ERRCONTEXT__I2C          ,      , "I2C"           ) \
    X(ERRCONTEXT__I82527       ,      , "I82527"        ) \
    X(ERRCONTEXT__INTERNALSTATE,      , "InternalState" ) \
    X(ERRCONTEXT__LSM9DS1      ,      , "LSM9DS1"       ) \
    X(ERRCONTEXT__LTC2945      ,      , "LTC2945"       ) \
    X(ERRCONTEXT__LTC6903      ,      , "LTC6903"       ) \
    X(ERRCONTEXT__LTC6904      ,      , "LTC6904"       ) \
    X(ERRCONTEXT__MAX5402      ,      , "MAX5402"       ) \
    X(ERRCONTEXT__MC33989      ,      , "MC33989"       ) \
    X(ERRCONTEXT__MCANV71      ,      , "MCANV71"       ) \
    X(ERRCONTEXT__MCP230XX     ,      , "MCP230XX"      ) \
    X(ERRCONTEXT__MCP23SXX     ,      , "MCP23SXX"      ) \
    X(ERRCONTEXT__MCP251X      ,      , "MCP251X"       ) \
    X(ERRCONTEXT__MCP251XFD    ,      , "MCP251XFD"     ) \
    X(ERRCONTEXT__MCP3221      ,      , "MCP3221"       ) \
    X(ERRCONTEXT__MCP401X      ,      , "MCP401X"       ) \
    X(ERRCONTEXT__MLX90640     ,      , "MLX90640"      ) \
    X(ERRCONTEXT__MiCS6814     ,      , "MiCS6814"      ) \
    X(ERRCONTEXT__NCV7462      ,      , "NCV7462"       ) \
    X(ERRCONTEXT__PCF8583      ,      , "PCF8583"       ) \
    X(ERRCONTEXT__RTD          ,      , "RTD"           ) \
    X(ERRCONTEXT__SAE81C9X     ,      , "SAE81C9X"      ) \
    X(ERRCONTEXT__SAK82C900    ,      , "SAK82C900"     ) \
    X(ERRCONTEXT__SC16IS7XX    ,      , "SC16IS7XX"     ) \
    X(ERRCONTEXT__SC18IS60I    ,      , "SC18IS60I"     ) \
    X(ERRCONTEXT__SC18IS60S    ,      , "SC18IS60S"     ) \
    X(ERRCONTEXT__SDcard       ,      , "SDcard"        ) \
    X(ERRCONTEXT__SJA1000      ,      , "SJA1000"       ) \
    X(ERRCONTEXT__SPI          ,      , "SPI"           ) \
    X(ERRCONTEXT__Si5351       ,      , "Si5351"        ) \
    X(ERRCONTEXT__TCA9543A     ,      , "TCA9543A"      ) \
    X(ERRCONTEXT__TCAN1XXX     ,      , "TCAN1XXX"      ) \
    X(ERRCONTEXT__TCAN24XX     ,      , "TCAN24XX"      ) \
    X(ERRCONTEXT__TCAN28XX     ,      , "TCAN28XX"      ) \
    X(ERRCONTEXT__TCAN455X     ,      , "TCAN455X"      ) \
    X(ERRCONTEXT__TIMERTICKS   ,      , "TimerTicks"    ) \
    X(ERRCONTEXT__TJA1145      ,      , "TJA1145"       ) \
    X(ERRCONTEXT__TJA144X      ,      , "TJA144X"       ) \
    X(ERRCONTEXT__TLE9255W     ,      , "TLE9255W"      ) \
    X(ERRCONTEXT__TLE926X      ,      , "TLE926X"       ) \
    X(ERRCONTEXT__TLE9278      ,      , "TLE9278"       ) \
    X(ERRCONTEXT__TLE946X      ,      , "TLE946X"       ) \
    X(ERRCONTEXT__TPT1145      ,      , "TPT1145"       ) \
    X(ERRCONTEXT__UJA106X      ,      , "UJA106X"       ) \
    X(ERRCONTEXT__UJA113XA     ,      , "UJA113XA"      ) \
    X(ERRCONTEXT__UJA116X      ,      , "UJA116X"       ) \
    X(ERRCONTEXT__VEML6075     ,      , "VEML6075"      ) \
    X(ERRCONTEXT__WM8960       ,      , "WM8960"        )

//------------------------------------------------------------------------------

//! Function's return errors context enumerator
typedef enum
{
#ifdef USE_REDUCED_ERRORS_VALUE
#  define X(eName, val, str) eName,
#else
#  define X(eName, val, str) eName val, //eName = val,
#endif
  CONTEXTS_TABLE
#undef X
  ERRCONTEXT__CONTEXTS_MAX,             // Keep here
  ERRCONTEXT__ENUM_MAX_16BITS = 0xFFFF, // Here to force 16-bit enum
} eERRORCONTEXTS;

#define X(eName, val, str) +1
#define ERRCONTEXT__CONTEXTS_COUNT  ( 0 CONTEXTS_TABLE )
#undef X

//------------------------------------------------------------------------------

//! Errors context string table
#ifdef USE_ERRORS_STRING
//! Errors string table
static const char* const ERRCONTEXT_ContextStrings[] =
{
#define X(eName, val, str) [eName] = str,
  CONTEXTS_TABLE
#undef X
};
#endif

//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------



//**********************************************************************************************************************************************************
//********************************************************************************************************************
// Errors definitions
//********************************************************************************************************************
// WARNING! Here after use the X-Macros. See on Internet how it works before modifying something
#define ERRORS_TABLE                                                                                 \
/*  //--- Success ---                                                                              */\
    X(ERR_NONE                    , =   0, "Succeeded"                                             ) \
/*  //--- General errors ---                                                                       */\
    X(ERR__NO_DEVICE_DETECTED     ,      , "No device detected"                                    ) \
    X(ERR__OUT_OF_RANGE           ,      , "Value out of range"                                    ) \
    X(ERR__UNKNOWN_ELEMENT        ,      , "Unknown element (type or value)"                       ) \
    X(ERR__CONFIGURATION          ,      , "Configuration error"                                   ) \
    X(ERR__NOT_SUPPORTED          ,      , "Not supported"                                         ) \
    X(ERR__OUT_OF_MEMORY          ,      , "Out of memory"                                         ) \
    X(ERR__NOT_AVAILABLE          ,      , "Function not available"                                ) \
    X(ERR__DEVICE_TIMEOUT         ,      , "Device timeout"                                        ) \
    X(ERR__PARAMETER_ERROR        ,      , "Parameter error"                                       ) \
    X(ERR__NOT_READY              ,      , "Device not ready"                                      ) \
    X(ERR__NO_DATA_AVAILABLE      ,      , "No data available"                                     ) \
    X(ERR__FREQUENCY_ERROR        ,      , "Frequency error"                                       ) \
    X(ERR__CRC_ERROR              ,      , "CRC mismatch error"                                    ) \
    X(ERR__BAUDRATE_ERROR         ,      , "Baudrate error"                                        ) \
    X(ERR__UNKNOWN                ,      , "Unknown error"                                         ) \
    X(ERR__NO_AUTHORIZATION       ,      , "No authorization to execute the command received"      ) \
    X(ERR__NULL_POINTER           ,      , "Null pointer"                                          ) \
    X(ERR__VERSION                ,      , "Version error"                                         ) \
    X(ERR__NOT_IMPLEMENTED        ,      , "Not implemented"                                       ) \
    X(ERR__DATA_NOT_INITIALIZED   ,      , "Data not initialized"                                  ) \
    X(ERR__PERIPHERAL_NOT_VALID   ,      , "Peripheral not valid"                                  ) \
    X(ERR__UNKNOWN_COMMAND        ,      , "Unknown command"                                       ) \
    X(ERR__BAD_ADDRESS            ,      , "Bad start address or end address"                      ) \
    X(ERR__BAD_RECIPIENT          ,      , "Bad recipient of the frame"                            ) \
    X(ERR__BAD_DATA_SIZE          ,      , "Bad data size"                                         ) \
    X(ERR__BAD_FRAME_TYPE         ,      , "Bad frame type"                                        ) \
    X(ERR__NO_RESPONSE            ,      , "No response"                                           ) \
    X(ERR__TIMEOUT                ,      , "General timeout"                                       ) \
    X(ERR__BUFFER_FULL            ,      , "Buffer full"                                           ) \
    X(ERR__UNKNOWN_DEVICE         ,      , "Unknown device error"                                  ) \
    X(ERR__NULL_BUFFER            ,      , "Null buffer parameter"                                 ) \
    X(ERR__TOO_MANY_BAD           ,      , "Too many bad things"                                   ) \
    X(ERR__TWO_BAD_SIDE_BY_SIDE   ,      , "Two bad things side by side"                           ) \
    X(ERR__TRANSMIT_ERROR         ,      , "Transmit error"                                        ) \
    X(ERR__RECEIVE_ERROR          ,      , "Receive error"                                         ) \
    X(ERR__UNKNOWN_CHANNEL        ,      , "Unknown channel error"                                 ) \
    X(ERR__BAD_DATA               ,      , "Bad data"                                              ) \
    X(ERR__BUSY                   ,      , "Busy"                                                  ) \
    X(ERR__EMPTY_DATA             ,      , "Empty data"                                            ) \
    X(ERR__NOT_FOUND              ,      , "Not found"                                             ) \
    X(ERR__INVALID_HANDLE         ,      , "Invalid handle"                                        ) \
    X(ERR__ADDRESS_ALIGNMENT      ,      , "Address alignment error"                               ) \
    X(ERR__READ_ERROR             ,      , "Read error"                                            ) \
    X(ERR__WRITE_ERROR            ,      , "Write error"                                           ) \
    X(ERR__DATA_MODULO            ,      , "Wrong data modulo for the operation"                   ) \
    X(ERR__BUFFER_OVERRIDE        ,      , "Buffer data override"                                  ) \
    X(ERR__PARSE_ERROR            ,      , "Error while parsing data"                              ) \
    X(ERR__OLD_DATA               ,      , "Old data"                                              ) \
    X(ERR__CANCELED               ,      , "Canceled"                                              ) \
    X(ERR__NO_SYNC                ,      , "No synchronization"                                    ) \
    X(ERR__NOT_INITIALIZED        ,      , "Not initialized"                                       ) \
    X(ERR__BAD_ENDIANNESS         ,      , "Bad endianness"                                        ) \
    X(ERR__INVALID_DATA           ,      , "Invalid data"                                          ) \
    X(ERR__NOT_ENOUGH_SPACE       ,      , "Not enough free space"                                 ) \
    X(ERR__GENERAL_ERROR          ,      , "General error"                                         ) \
    X(ERR__COPROCESSOR_ERROR      ,      , "Co-processor error"                                    ) \
    X(ERR__READ_ONLY_ERROR        ,      , "Read only"                                             ) \
    X(ERR__UNKNOWN_INTERFACE      ,      , "Unknown interface error"                               ) \
    X(ERR__INVALID_CHANNEL_CONFIG ,      , "Invalid channel configuration"                         ) \
    X(ERR__TOO_TRUNC_DATA         ,      , "Too truncated data"                                    ) \
    X(ERR__OVERFLOW               ,      , "Overflow"                                              ) \
    X(ERR__CALIBRATION_ERROR      ,      , "Calibration error"                                     ) \
    X(ERR__INVALID_COEFFICIENT    ,      , "Invalid coefficient"                                   ) \
    X(ERR__SAMPLE_OVERFLOW        ,      , "Sample overflow"                                       ) \
    X(ERR__COMPUTATION_ERROR      ,      , "Computation error"                                     ) \
/*  // Device mode                                                                                 */\
    X(ERR__NOT_IN_SLEEP_MODE      , =  90, "Operation impossible in sleep mode"                    ) \
    X(ERR__ALREADY_IN_SLEEP       ,      , "Already in sleep mode"                                 ) \
    X(ERR__NOT_CONFIG_MODE        ,      , "Operation impossible in configuration mode"            ) \
    X(ERR__NEED_CONFIG_MODE       ,      , "Device not in configuration mode"                      ) \
    X(ERR__CANNOT_GO_IDLE_STATE   ,      , "Cannot go in idle state"                               ) \
    X(ERR__DATA_TRUNCATED         ,      , "Data truncated"                                        ) \
                                                                                                     \
/*  //--- Devices errors ---                                                                       */\
/*  // CAN errors                                                                                  */\
    X(ERR__RAM_TEST_FAIL          , = 100, "RAM test fail"                                         ) \
    X(ERR__BITTIME_ERROR          ,      , "Can't calculate a good Bit Time"                       ) \
    X(ERR__TOO_MANY_TEF           ,      , "Too many TEF to configure"                             ) \
    X(ERR__TOO_MANY_TXQ           ,      , "Too many TXQ to configure"                             ) \
    X(ERR__TOO_MANY_FIFO          ,      , "Too many FIFO to configure"                            ) \
    X(ERR__TOO_MANY_BUFFER        ,      , "Too many Buffer to configure"                          ) \
    X(ERR__SID11_NOT_AVAILABLE    ,      , "SID11 not available in CAN2.0 mode"                    ) \
    X(ERR__FILTER_CONSISTENCY     ,      , "Filter inconsistency between Mask and filter"          ) \
    X(ERR__FILTER_TOO_LARGE       ,      , "Filter too large between filter and config"            ) \
    X(ERR__BYTE_COUNT_MODULO_4    ,      , "Byte count should be modulo 4"                         ) \
/*  // SD card errors                                                                              */\
    X(ERR__NO_CARD                ,      , "No card present"                                       ) \
    X(ERR__UNUSABLE_CARD          ,      , "Unusable SD card"                                      ) \
    X(ERR__CARD_ERROR             ,      , "SD card error"                                         ) \
    X(ERR__CARD_COMMAND_ERROR     ,      , "SD card command error"                                 ) \
    X(ERR__CARD_WRITE_PROTECTED   ,      , "SD card is write protected"                            ) \
    X(ERR__CARD_ECC_FAIL          ,      , "SD card ECC fail"                                      ) \
    X(ERR__CARD_OUT_OF_RANGE      ,      , "SD card out of range argument"                         ) \
    X(ERR__CARD_STUCK_BUSY        ,      , "SD card busy for too long time"                        ) \
/*  // ADC errors                                                                                  */\
    X(ERR__INVALID_MULTIPLEXER    ,      , "Invalid multiplexer"                                   ) \
    X(ERR__INVALID_AINP_CHANNEL   ,      , "Invalid AINP channel"                                  ) \
    X(ERR__INVALID_AINN_CHANNEL   ,      , "Invalid AINN channel"                                  ) \
    X(ERR__INVALID_GAIN           ,      , "Invalid gain"                                          ) \
    X(ERR__MISS_A_CONVERSION      ,      , "Miss a ADC conversion"                                 ) \
    X(ERR__SENSOR_FAULT           ,      , "Sensor fault"                                          ) \
                                                                                                     \
/*  //--- Interfaces errors ---                                                                    */\
/*  // SPI errors                                                                                  */\
    X(ERR__SPI_PARAMETER_ERROR    , = 200, "SPI parameter error"                                   ) \
    X(ERR__SPI_COMM_ERROR         ,      , "SPI communication error"                               ) \
    X(ERR__SPI_CONFIG_ERROR       ,      , "SPI configuration error"                               ) \
    X(ERR__SPI_TIMEOUT            ,      , "SPI communication timeout"                             ) \
    X(ERR__SPI_INVALID_DATA       ,      , "SPI invalid data"                                      ) \
    X(ERR__SPI_FREQUENCY_ERROR    ,      , "SPI frequency error"                                   ) \
    X(ERR__SPI_OVERFLOW_ERROR     ,      , "SPI overflow error"                                    ) \
    X(ERR__SPI_UNDERFLOW_ERROR    ,      , "SPI underflow error"                                   ) \
    X(ERR__SPI_BUSY               ,      , "SPI busy"                                              ) \
    X(ERR__SPI_OTHER_BUSY         ,      , "SPI busy by other transfer"                            ) \
/*  // I2C errors                                                                                  */\
    X(ERR__I2C_NACK               , = 210, "Received a I2C not acknowledge"                        ) \
    X(ERR__I2C_NACK_ADDR          ,      , "Received a I2C not acknowledge while transferring addr") \
    X(ERR__I2C_NACK_DATA          ,      , "Received a I2C not acknowledge while transferring data") \
    X(ERR__I2C_PARAMETER_ERROR    ,      , "I2C parameter error"                                   ) \
    X(ERR__I2C_COMM_ERROR         ,      , "I2C communication error"                               ) \
    X(ERR__I2C_CONFIG_ERROR       ,      , "I2C configuration error"                               ) \
    X(ERR__I2C_TIMEOUT            ,      , "I2C communication timeout"                             ) \
    X(ERR__I2C_DEVICE_NOT_READY   ,      , "I2C device not ready"                                  ) \
    X(ERR__I2C_INVALID_ADDRESS    ,      , "I2C invalid address"                                   ) \
    X(ERR__I2C_INVALID_COMMAND    ,      , "I2C invalid command"                                   ) \
    X(ERR__I2C_FREQUENCY_ERROR    ,      , "I2C frequency error"                                   ) \
    X(ERR__I2C_OVERFLOW_ERROR     ,      , "I2C overflow error"                                    ) \
    X(ERR__I2C_UNDERFLOW_ERROR    ,      , "I2C underflow error"                                   ) \
    X(ERR__I2C_BUSY               ,      , "I2C busy"                                              ) \
    X(ERR__I2C_OTHER_BUSY         ,      , "I2C busy by other transfer"                            ) \
/*  // 1-Wire errors                                                                               */\
    X(ERR__ONEWIRE_NO_PRESENCE    , = 225, "No presence pulse received on the 1-Wire bus"          ) \
    X(ERR__ONEWIRE_PARAMETER_ERROR,      , "1-Wire parameter error"                                ) \
    X(ERR__ONEWIRE_SHORT_CIRCUIT  ,      , "Short circuit detected on 1-Wire bus"                  ) \
    X(ERR__ONEWIRE_DEVICE_ERROR   ,      , "Device error on 1-Wire bus"                            ) \
    X(ERR__ONEWIRE_CRC_ERROR      ,      , "CRC error in 1-Wire communication"                     ) \
    X(ERR__ONEWIRE_TOO_MANY_DEVS  ,      , "Too many devices on 1-Wire bus"                        ) \
    X(ERR__ONEWIRE_SEARCH_ERROR   ,      , "Error during 1-Wire ROM search"                        ) \
    X(ERR__ONEWIRE_OTHER_ERROR    ,      , "1-Wire other error"                                    ) \
/*  // DMA errors                                                                                  */\
    X(ERR__DMA_NOT_CONFIGURED     , = 245, "DMA not configured"                                    ) \
    X(ERR__DMA_PARAMETER_ERROR    ,      , "DMA parameter error"                                   ) \
    X(ERR__DMA_ERROR              ,      , "DMA error"                                             ) \
    X(ERR__DMA_OVERFLOW_ERROR     ,      , "DMA overflow error"                                    ) \
    X(ERR__DMA_UNDERFLOW_ERROR    ,      , "DMA underflow error"                                   ) \
    X(ERR__DMA_WRITE_BUS_ERROR    ,      , "DMA write bus error"                                   ) \
    X(ERR__DMA_READ_BUS_ERROR     ,      , "DMA read bus error"                                    ) \
/*  // Test error                                                                                  */\
    X(ERR__SELF_TEST_FAILED       , = 254, "Self test failed"                                      ) \
    X(ERR__TEST_ERROR             ,      , "Test error"                                            )

#define ERR_OK  ERR_NONE //!< For backward compatibility

//------------------------------------------------------------------------------

//! Function's return error enumerator
typedef enum
{
#ifdef USE_REDUCED_ERRORS_VALUE
#  define X(eName, val, str) eName,
#else
#  define X(eName, val, str) eName val,
#endif
  ERRORS_TABLE
#undef X
  ERR__ERRORS_MAX, // Keep last
} eERRORRESULT;

#define X(eName, val, str) +1
#define ERR__ERRORS_COUNT  ( 0 ERRORS_TABLE )
#undef X

//------------------------------------------------------------------------------

#ifdef USE_ERRORS_STRING
//! Errors string table
static const char* const ERR_ErrorStrings[] =
{
#define X(a, b, c) [a]=c,
  ERRORS_TABLE
#undef X
};
#endif

//------------------------------------------------------------------------------
//! @}
//------------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif
//------------------------------------------------------------------------------
#endif /* ERRORSDEF_H_ */
