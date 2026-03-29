/**
  * @file    v_stdio.h
  * @author  Application Team
  * @version V4.3.0
  * @date    2018-09-04
  * @brief   standard printf.
******************************************************************************/

#ifndef __V_STDIO_H
#define __V_STDIO_H

#include <stdint.h>

#include "config.h"

#ifdef V94XX
#include "V94XX_CLK.h"
#else
#include "lib_clk.h"
#endif



void Stdio_Init(void);

void uart1_init(uint32_t parity);

void Delay_us(volatile uint32_t n);
void Delay_ms(volatile uint32_t n);
void uarttest_init (uint32_t parity);

#endif

/*********************************** END OF FILE ******************************/
