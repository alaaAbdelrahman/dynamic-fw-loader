/**
  ******************************************************************************
  * @file    lib_conf.c 
  * @author  Application Team
  * @version V4.3.0
  * @date    2018-09-04
  * @brief   Dirver configuration.
  ******************************************************************************
  * @attention
  *
  ******************************************************************************
  */

#ifndef __V94XX_LIB_CONF_H
#define __V94XX_LIB_CONF_H
    
#include "config.h"
#ifdef V94XX



/* ########################## Assert Selection ############################## */

//#define ASSERT_NDEBUG    1

/* Includes ------------------------------------------------------------------*/
/**
  * @brief Include module's header file 
  */

#include "V94XX_CLK.h"

#include "V94XX_FLASH.h"
#include "V94XX_GPIO.h"
#include "V94XX_I2C.h"

#include "V94XX_PMU.h"
#include "V94XX_RTC.h"
#include "V94XX_SPI.h"

#include "V94XX_LoadNVR.h"
#include "V94XX_CodeRAM.h"
#include "V94XX_CORTEX.h"

/* Exported macro ------------------------------------------------------------*/
#if 0//ndef  ASSERT_NDEBUG
  #define assert_parameters(expr) ((expr) ? (void)0U : assert_errhandler((uint8_t *)__FILE__, __LINE__))
/* Exported functions ------------------------------------------------------- */
  void assert_errhandler(uint8_t* file, uint32_t line);
#else
  #define assert_parameters(expr) ((void)0U)
#endif /* ASSERT_NDEBUG */ 

#endif


#endif

/*********************************** END OF FILE ******************************/
