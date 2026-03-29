#ifndef CONFIG_H_ 
#define CONFIG_H_
//#include "main.h"
/*!
 * @file config.h
 * @brief This file contains common configuration for project code.
 * @details This file contains the required definitions to select required features for
 * certain project.\n
 *
 * <b>Edit History For File</b>\n
 *  This section contains comments describing changes made to this file.\n
 *  Notice that changes are listed in reverse chronological order.\n
 * <table border>
 * <tr>
 *   <td><b> when </b></td>
 *   <td><b> who </b></td>
 *   <td><b> what, where, why </b></td>
 * </tr>
 * <tr>
 *   <td> 03/03/2013 </td>
 *   <td> mohamed.essa  </td>
 *   <td> Modified to fit with doxygen tool. </td>
 * </tr>
 * </table>\n
 */
/*!
 * @defgroup METER Meter
 * @brief Meter modules documentation.
 */


      

#undef  V85XX       
#define   V94XX 

#include "stdint.h"

#define  DEVELOPMENT 0
#define  RELEASE     1
/******************************************************************************/

typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus, BitStatus, BitAction;



//typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;

#define U8_MAX     (255)
#define S8_MAX     (127)
#define S8_MIN     (-128)
#define U16_MAX    (65535u)
#define S16_MAX    (32767)
#define S16_MIN    (-32768)
#define U32_MAX    (4294967295uL)
#define S32_MAX    (2147483647)
#define S32_MIN    (-2147483648uL)

/*******************************************************************************
                                Types definitions
 ******************************************************************************/

#define ASHANTI_CRC  /*This feature adds CRC and backup.*/
#define __MSP430_HAS_EUSCI_Bx__
#define Dlms_NoParity    0
#define Dlms_EvenParity  1

#define HW_SPI

/*!< STM8Lx Standard Peripheral Library old types (maintained for legacy purpose) */

typedef int16_t s16;
typedef int8_t  s8;

typedef uint16_t u16;
typedef uint8_t  u8;

/* Unsigned types */
typedef unsigned char      uint8;
typedef unsigned int       uint16;
typedef unsigned long int  uint32;

/* Signed types */
typedef signed char        int8;
typedef signed int         int16;
typedef signed long int    int32;
/* Declares an enumeration data type called BOOLEAN */
typedef unsigned char bool;
typedef unsigned char bool_t;
enum
{
  FALSE,     /* false = 0, true = 1 */
  TRUE
};
enum
{
  false,     /* false = 0, true = 1 */
  true
};
enum
{
  WRITE,
  READ
};

#undef NULL
#define NULL        (0)
/* Return functions codes */
#define iSUCCESS            (0)
#define iERROR              (-1)

typedef unsigned char       TU08;
typedef signed char         TS08;
typedef unsigned short int  TU16;
typedef signed short int    TS16;
typedef unsigned long int   TU32;
typedef signed long  int    TS32;
typedef unsigned long long  TU64;
typedef signed long long    TS64;

typedef signed char         TBOOL;
#define SET_BIT(a,b)  ((a)|=(b))
#define CLR_BIT(a,b)  ((a)&=~(b))
#define GET_BIT(a,b)  ((((a) & (b)) == (b)) ? (1): (0))



/******************************************************************************/

/*******************************************************************************
                           Meter Configuration
*******************************************************************************/
#undef MTR_ACCRA
#undef EM370_BOARD
#define EM130_BOARD
#undef MTR_THREE_PH
//#define MTR_THREE_PH
#define SAG_ZXTO_FLAGS
#define LITTLE_ENDIAN
#define SHARED_I2C			1
#define SEPARATE_I2C		2
#ifdef MTR_ACCRA
#define I2C_STATUS		SEPARATE_I2C
#else
#define I2C_STATUS		SEPARATE_I2C
#endif
#define HWREG32(x)                                                              \
    (*((volatile uint32_t *)((uint16_t)x)))
#define HWREG16(x)                                                             \
    (*((volatile uint16_t *)((uint16_t)x)))
#define HWREG8(x)                                                             \
    (*((volatile uint8_t *)((uint16_t)x)))
      
      
      


#endif /*end 0f #ifndef METER_CONFIG_H_ defined */
