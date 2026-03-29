/**
* @file    v_stdio.h
* @author  Application Team
* @version V4.3.0
* @date    2018-09-04
* @brief   standard printf.
******************************************************************************/

#include "v_stdio.h"


#ifdef V94XX
#include "V94XX.h"
#else
#include "target.h"
#endif
#include <stdio.h>
#include "ymodem.h"
/**
  * @brief  printf init.
  * @param  None
  * @retval None
  */
#if 0    
void uart1_init (uint32_t parity)
{

   UART_InitType InitStruct ;
   
   UART_DeInit(UART5);
 
  /* Initialize the Baudrate member */
  InitStruct.Baudrate = 19200;
  /* Initialize the FirstBit member */
  InitStruct.FirstBit = UART_FIRSTBIT_LSB; 
  /* Initialize the Mode member */
  InitStruct.Mode = UART_MODE_TX|UART_MODE_RX; 
  /* Initialize the Parity member */
  InitStruct.Parity = parity;
  /* Initialize the WordLen member */
  if(parity == UART_PARITY_EVEN)  
  InitStruct.WordLen = UART_WORDLEN_9B; 
  else 
  InitStruct.WordLen = UART_WORDLEN_8B; 

  
  UART_Init(UART5, &InitStruct);
  
  UART_INTConfig (UART5, UART_INT_RX , ENABLE );
  
  UART_Cmd(UART5,UART_MODE_TX|UART_MODE_RX ,ENABLE);
  
  CORTEX_SetPriority_ClearPending_EnableIRQ(UART5_IRQn, 0);
  
  
}


void Stdio_Init(void)
{
  UART5->BAUDDIV = CLK_GetPCLKFreq()/9600;
  UART5->CTRL = UART_CTRL_TXEN|UART_CTRL_RXEN;
}
#endif
/**
  * @brief  fputc.
  * @param  None
  * @retval None
  */
    /*
int fputc(int ch, FILE *f)
{
  UART5->DATA = ch;
  while (!(UART5->STATE&UART_STATE_TXDONE)); 
  UART5->STATE = UART_STATE_TXDONE;
  return ch;
}*/

void Delay_us(volatile uint32_t n)
{
  while (n--)
  {
    __NOP();__NOP();__NOP();
    __NOP();__NOP();__NOP();
    __NOP();__NOP();__NOP();
    __NOP();__NOP();__NOP();
    __NOP();__NOP();__NOP();
    __NOP();__NOP();
  }
}

void Delay_ms(volatile uint32_t n)
{
  while (n--)
  {
    Delay_us(971);
  }
}

/*********************************** END OF FILE ******************************/
