/*
 * flash_app.h
 *
 * Created: 29/12/2019 01:12:04 م
 *  Author: ibrahem mostafa
 */ 
#ifndef FLASH_APP_H_
#define FLASH_APP_H_
/* ===========================================================================================
 *         Include files
 * ===========================================================================================*/
#include "config.h" 
#include "Flash.h"
#include "FLASH_Addresses.h"
   
/*============================================================================================
 *         Local new types declaration
 * ===========================================================================================*/

/*------------------------------------------------------------------------------------------
                                         Data Types
------------------------------------------------------------------------------------------*/
enum ImageTypeEnum{
  PRV_APPLICATION      = (uint8_t)0,
  CURRENT_APPLICATION  = (uint8_t)1,
  FUTURE_APPLICATION   = (uint8_t)2,
  YMODEM_FLAG          = (uint8_t)5,
  FLASH_IMAGE_MAX_TYPES
};
__packed typedef struct 
{
  uint32_t Image_Size_Bytes;
  uint8_t  Version[10];
  uint8_t  OverWrite_Times;
  uint8_t  Crc;
}Flash_Image_Info_str;
/*============================================================================================
*         Global Functions Prototype
* ===========================================================================================*/
/*============================================================================================
* Function Name  FLASH_gFastRead
* ===========================================================================================*/
/*!
* @brief Flash_app_Get_Image_Info.
*
* @par Description:
* This function is used to get Image Information of of the required record to it's appropriate place in flash.
*
* @param [out] ID_data_ptr : data pointer of the required image information .
* @param [in] ImageType: type of ImageTypeEnum.
*
* @return
* - NO_ERROR if ok, else get one of Flash_errors_Enmt.
*/
uint8_t Flash_app_Get_Image_Info(uint8_t ImageType, Flash_Image_Info_str* ID_data_ptr);

void Flash_app_From_Internal_TO_External (uint32_t Address , uint8_t ImageType , uint32_t size);

void Flash_app_task ();

uint8_t Flash_app_From_External_TO_Internal (uint32_t Address , uint8_t ImageType , uint32_t size);

void Flash_app_Image_Test();

void Flash_app_Erase_Image( uint8_t ImageType, uint32_t byte_numbers);

void flash_app_test ();
uint8_t flash_check_flags();
void Flash_app_Set_Flag_to_load_Prv();

/*!
* @brief .
*
* @par Description:
* This function is used to save bytes to wanted image place in external flash.
*
* @param [in] data_ptr       : data pointer of the data sent to be saved in wanted image place .
* @param [in] ImageType      : type of ImageTypeEnum.
* @param [in] data_size      : data size to be saved with this length.
* @param [in] shift_add      : shift address.
* @param [in] is_last_Bytes  : flag to indicate it is a last sending bytes to update Flash_Image_Info_str .
*
* @return
* - NO_ERROR if ok, else get one of Flash_errors_Enmt.
*/
uint8_t Flash_app_Save_Bytes_To_Image( uint8_t ImageType, uint8_t* data_ptr, uint16_t data_size, uint32_t shift_add, uint8_t is_last_Bytes);
#endif /* FLASH_APP_H_ */