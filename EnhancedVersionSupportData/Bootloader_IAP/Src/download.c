/**
  ******************************************************************************
  * @file    download.c
  * @author  Application Team
  * @version V4.3.0
  * @date    2018-09-04
  * @brief   
  ******************************************************************************
  * @attention
  *
  *
  ******************************************************************************
  */

#include "common.h"
#include "Flash.h"
extern uint8_t file_name[FILE_NAME_LENGTH];
uint8_t tab_1024[1024] =
{
  0
};
//#ifdef YMODEM_FEATURE

/**
  * @brief  Receive file via Serial.
  * @inparam   None.
  * @outparam  None.
  * @retval None.
**/
void SerialDownload(void)
{
  int32_t Size = 0;

  SerialPutString("W or a\n\r");
  Size = Ymodem_Receive(&tab_1024[0]);
  if (Size > 0)
  {
    SerialPutString("1\r\n");
      FLASH_gEraseSector_ByIndex ( FLAG_SECTOR_ADD );
  }
  else if (Size == -1)
  {
    SerialPutString("2\n\r");
  }
  else if (Size == -2)
  {
    SerialPutString("3\n\r");
  }
  else if (Size == -3)
  {
    SerialPutString("4\n\r");
  }
  else
  {
    SerialPutString("\n5\n\r");
  }
  /* system soft reset to execute the application*/
  NVIC_SystemReset();
}
//#endif
