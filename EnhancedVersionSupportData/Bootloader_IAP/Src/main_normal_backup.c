/**
* @file    main.c
* @author  Application Team
* @version V4.3.0
* @date    2018-09-04
* @brief   Main program body.
******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#ifndef YMODEM_FEATURE
#include "Flash_app.h"
#endif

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
  * @brief  Jump to APP.
  * @param  None.
  * @retval None.
**/
 void JumpToApp(void)
{
    /*Jedge the stack address£º0x200000000~0x20007FFF*/
    if (((*(__IO uint32_t*)ApplicationAddress) & 0x2FFF80000 ) == 0x20000000) 
    {
#ifdef YMODEM_FEATURE
      SerialPutString("E");
      Delay_ms(10);
#endif
      /*Jump to the user code*/
      JumpAddress = *(__IO uint32_t*) (ApplicationAddress + 4);
      Jump_To_Application = (pFunction) JumpAddress;
      g_bAppRun = 1;

      /*Set stack top value of user code as current stack top value */
      __set_MSP(*(__IO uint32_t*) ApplicationAddress);

      Jump_To_Application();
    }
#ifdef YMODEM_FEATURE
    else
    {
      SerialPutString("no user Program\r\n\n");
      Main_Menu();
    }
#endif
}

/**
  * @brief  Main program.
  * @param  None
  * @retval None
  */
int main(void)
{
  /**
  - PLLL input clock    : External 32K crystal
  - PLLL frequency      : 26M
  - AHB Clock source    : PLLL
  - AHB Clock frequency : 26M (PLLL divided by 1)
  - APB Clock frequency : 13M (AHB Clock divided by 2)
  */
  CLK_InitTypeDef CLK_Struct;
  //disable watch dog
  PMU->WDTPASS = 0xAA5555AA;
  PMU->WDTEN &= ~PMU_WDTEN_WDTEN;
  
  PMU->WDTPASS = 0xAA5555AA;
  PMU->WDTEN &= ~PMU_WDTEN_WDTEN;
  
  //clock init
  CLK_Struct.ClockType = CLK_TYPE_AHBSRC \
    |CLK_TYPE_PLLL   \
      |CLK_TYPE_HCLK   \
        |CLK_TYPE_PCLK;
  CLK_Struct.AHBSource      = CLK_AHBSEL_LSPLL;
#ifdef YMODEM_FEATURE
  CLK_Struct.PLLL.Frequency = CLK_PLLL_13_1072MHz;
#else
  CLK_Struct.PLLL.Frequency = CLK_PLLL_26_2144MHz;
#endif
  CLK_Struct.PLLL.Source    = CLK_PLLLSRC_XTALL;
  CLK_Struct.PLLL.State     = CLK_PLLL_ON;
  CLK_Struct.HCLK.Divider   = 1;
  CLK_Struct.PCLK.Divider   = 2;

  CLK_ClockConfig(&CLK_Struct);//check this define if you change in the parameters (#define CUSTOMIZIE_CLOCK_CODE)
 
  // while (!(CLK_GetPLLLockStatus(CLK_STATUS_LOCKL)));
  while (  ANA->COMPOUT & CLK_STATUS_LOCKL == 0);
  //PMU_MainPowerConfig();
  ANA->REG7 &= ~ANA_REG7_SWT2VDD;
  ANA->REGA &= ~ANA_REGA_SWT2BAT1;
  /*unlock Flash*/
  FLASH->PASS = 0x55AAAA55;
  
  /* uart configuration the same as the application */
  //uart1_init(UART_PARITY_EVEN);
#ifdef YMODEM_FEATURE
  uart1_init(UART_PARITY_EVEN);//todo make it to even
  SerialPutString("B");
  Delay_ms(1000);
#else
  FLASH_gInit();
  Flash_app_task ();
#endif
  /*If UART receive '5', excute IAP program*/
  /*Jump to user code*/
  JumpToApp();    

  while (1)
  {
    PMU->WDTCLR = 0x55AAAA55;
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
