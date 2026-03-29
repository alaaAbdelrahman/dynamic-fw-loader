/**
* @file    main.h
* @author  Application Team
* @version V4.3.0
* @date    2018-09-04
* @brief   Main program body.
******************************************************************************/

#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
 extern "C" {
#endif 

/* Includes ------------------------------------------------------------------*/
#include "target.h"
#include "v_stdio.h"
#include <stdio.h>
#include "common.h"

//#ifndef YMODEM_FEATURE
#define FLASH_FM25W32_ENABLE
//#endif
#define UART_OPTICAL        UART5
#define UART_OPTICAL_IRQn    UART5_IRQn

void uart1_init();

#ifdef __cplusplus
}
#endif     

#endif /* __MAIN_H */

/*********************************** END OF FILE ******************************/
