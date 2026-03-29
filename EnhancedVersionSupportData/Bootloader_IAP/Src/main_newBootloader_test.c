/**
* @file    main.c
* @author  Application Team
* @version V4.3.0
* @date    2018-09-04
* @brief   Main program body.
******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "main.h"/*
#include "EEPROM.h"
#include "gpio_drv.h"
#include "i2c_drv.h"*/
#define FLASH_PASS_KEY
extern pFunction Jump_To_Application; 
extern uint32_t JumpAddress;
volatile uint32_t g_bAppRun;

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Error_Handle.
  * @param  None
  * @retval None
  */
void Error_Handle(void)
{
  while (1);
}

/**
  * @brief  Clock_Init:
              - PLLL input clock    : External 32K crystal
              - PLLL frequency      : 26M
              - AHB Clock source    : PLLL
              - AHB Clock frequency : 26M (PLLL divided by 1)
              - APB Clock frequency : 13M (AHB Clock divided by 2)
  * @param  None
  * @retval None
  */
void Clock_Init(void)
{
  CLK_InitTypeDef CLK_Struct;

  CLK_Struct.ClockType = CLK_TYPE_AHBSRC \
                        |CLK_TYPE_PLLL   \
                        |CLK_TYPE_HCLK   \
                        |CLK_TYPE_PCLK;
  CLK_Struct.AHBSource      = CLK_AHBSEL_LSPLL;
  CLK_Struct.PLLL.Frequency = CLK_PLLL_13_1072MHz;
  CLK_Struct.PLLL.Source    = CLK_PLLLSRC_XTALL;
  CLK_Struct.PLLL.State     = CLK_PLLL_ON;
  CLK_Struct.HCLK.Divider   = 1;
  CLK_Struct.PCLK.Divider   = 2;
  CLK_ClockConfig(&CLK_Struct);
}

/**
  * @brief  Main program.
  * @param  None
  * @retval None
  */
int main(void)
{
  
  __disable_irq();
  WDT_Disable();
  
  Clock_Init();/*
  gpio_init();
  i2c_init(0xa0);*/
  while (!(CLK_GetPLLLockStatus(CLK_STATUS_LOCKL)));
  PMU_MainPowerConfig();
 /*unlock Flash*/
  FLASH_Unlock();
  
  /*Configure UART5*/
 // Stdio_Init();
  WDT_Disable();
  
 // Clock_Init();
  /*
  gpio_init();
  i2c_init(0xa0);*/
 // while (!(CLK_GetPLLLockStatus(CLK_STATUS_LOCKL)));
 // PMU_MainPowerConfig();
 /*unlock Flash*/
 // FLASH_Unlock();
  
  /*Configure UART5*/
 // Stdio_Init();
  /* uart configuration the same as the application */
  //uart1_init(UART_PARITY_EVEN);
  uart1_init(UART_PARITY_NONE);//todo make it to even

  uart1_init(UART_PARITY_EVEN);
  uint8_t byte=0;
  uint32_t timeout = 20000;
  Delay_ms_(1);
  SerialPutString("B");
Delay_ms(10);
/*
  uint8 xx = 0, yy = 9,rr=0;
  rr = EEPROM_write (0,  &yy, 511*256+10, 1);
  rr = EEPROM_read (0,  &xx, 511*256+10, 1);
    if (xx == 9)
  {
    SerialPutString("write eeprom ok\r\n\n");
  }
  else
  {
    SerialPutString("write eeprom fail\r\n\n");
  }
*/
  Delay_ms(500);    
  Delay_ms_(1);

  while (SerialKeyPressed(&byte) == 0 && timeout-->0)
  {};
  if (byte == 0x35)
  {
     /* uart configuration to fit YMODEM protocol */
    uart1_init(UART_PARITY_NONE);
   SerialDownload();
  }

 // uart1_init(UART_PARITY_NONE);//todo make it to even
//Delay_ms_(10);
/*
  uint8 xx = 0, yy = 9,rr=0;
  rr = EEPROM_write (0,  &yy, 511*256+10, 1);
  rr = EEPROM_read (0,  &xx, 511*256+10, 1);
    if (xx == 9)
  {
    SerialPutString("write eeprom ok\r\n\n");
  }
  else
  {
    SerialPutString("write eeprom fail\r\n\n");
  }
*/
 // Delay_ms_(1000);    
  /*If UART receive '5', excute IAP program*/
  
  
    g_bAppRun = 1;
    /*Jump to user code*/
    JumpToApp();    
  
  
    /*Jump to user code*/
    JumpToApp();    

  
  while (1)
  {
     WDT_Clear();
    
  }
}


/**
  * @brief  Jump to APP.
  * @param  None.
  * @retval None.
**/
static void JumpToApp(void)
{
    /*Jedge the stack address£º0x200000000~0x20007FFF*/
    if (((*(__IO uint32_t*)ApplicationAddress) & 0x2FFF80000 ) == 0x20000000) 
    {
      SerialPutString("E");
      Delay_ms(10);
      /*Jump to the user code*/
      JumpAddress = *(__IO uint32_t*) (ApplicationAddress + 4);
      Jump_To_Application = (pFunction) JumpAddress;
      
      /*Set stack top value of user code as current stack top value */
      __set_MSP(*(__IO uint32_t*) ApplicationAddress);
      
      Jump_To_Application();
    }
    else
    {
    SerialPutString("no user Program\r\n\n");
    Main_Menu();
    }
}


/**
  * @brief  Jump to APP.
  * @param  None.
  * @retval None.
**/
static void JumpToApp(void)
{
    /*Jedge the stack address£º0x200000000~0x20007FFF*/
    if (((*(__IO uint32_t*)ApplicationAddress) & 0x2FFF80000 ) == 0x20000000) 
    {
      SerialPutString("E");
     // Delay_ms_(10);
      /*Jump to the user code*/
      JumpAddress = *(__IO uint32_t*) (ApplicationAddress + 4);
      Jump_To_Application = (pFunction) JumpAddress;
      
      UART_INTConfig (UART_OPTICAL, UART_INT_RX , DISABLE );
      UART_Cmd(UART_OPTICAL,UART_MODE_TX|UART_MODE_RX ,DISABLE);
      g_bAppRun = 1;

      /*Set stack top value of user code as current stack top value */
      __set_MSP(*(__IO uint32_t*) ApplicationAddress);

      Jump_To_Application();
    }
    else
    {
    SerialPutString("no user Program\r\n\n");
    Main_Menu();
    }
}


#ifndef  ASSERT_NDEBUG
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_errhandler error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_errhandler error line source number
  * @retval None
  */
void assert_errhandler(uint8_t* file, uint32_t line)
{ 
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif

/*********************************** END OF FILE ******************************/
