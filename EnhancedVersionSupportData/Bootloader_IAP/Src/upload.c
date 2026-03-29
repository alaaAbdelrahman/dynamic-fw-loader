/**
  ******************************************************************************
  * @file    upload.c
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
//#ifdef YMODEM_FEATURE

/**
  * @brief  Upload file via Serial.
  * @param  None.
  * @retval None.
**/
void SerialUpload(void)
{
  uint32_t status = 0;
  SerialPutString("S\n\r");

//GetKey();
  if ( GetKey()== CRC16)
  {
    //Ymodem_Transmit's return value is 0, function successed
    status = Ymodem_Transmit((uint8_t*)ApplicationAddress, (const uint8_t*)"UploadedFlashImage.bin", FLASH_IMAGE_SIZE);

    if (status != 0)
    {
      SerialPutString("E");
    }
    else
    {
      SerialPutString("F");
    }
  }
  else
  {
    SerialPutString("A");
  }
}
//#endif