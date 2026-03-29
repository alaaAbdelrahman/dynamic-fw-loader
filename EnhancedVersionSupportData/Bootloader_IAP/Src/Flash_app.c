/*
* flash_app.h
*
* Created: 29/12/2019 01:12:04 م
*  Author: ibrahem mostafa
*/ 
/*============================================================================================
*         Include Files
* ===========================================================================================*/
#include "Flash_app.h"
#include "string.h"
#include "module_config.h"
#include "V94XX_FLASH.h"  /* FLASH_ProgramWord */
#include "lib_flash.h"    /* or lib_clk.h for Delay_ms */
#include "common.h"

/*============================================================================================
*         Local new types declaration
* ===========================================================================================*/
/*-------------------------------------------------------------------------------------
Constants and Definitions
------------------------------------------------------------------------------------------*/

/* array of page index for id for images ,every id was put in one page and the remaining bytes in the page was reserved, page index can be from 0 to 15*/
const uint8_t Info_Image_Page_Index_arr[FLASH_IMAGE_MAX_TYPES] =  {
  PRV_IMAGE_INFO_PAGE_INDEX,
  CURRENT_IMAGE_INFO_PAGE_INDEX,
  FUTURE_IMAGE_INFO_PAGE_INDEX,
  CURRENT_BOOTLOADER_INFO_PAGE_INDEX,
  NEW_BOOTLOADER_INFO_PAGE_INDEX,
};

Flash_Image_Info_str Flash_Image_Info_arr[FLASH_IMAGE_MAX_TYPES];

const uint16_t Images_Sector_Start_arr[FLASH_IMAGE_MAX_TYPES] =  {
  PRV_IMAGE_SECTOR_START_ADD ,
  CURRENT_IMAGE_SECTOR_START_ADD ,
  NEW_IMAGE_SECTOR_START_ADD ,
};
enum
{
  checksum,
  CRC
};

#define WIDTH 8
#define TOPBIT (1 << (WIDTH - 1))
#define POLYNOMIAL 0x131
uint8_t BS_check_all_zeros (uint8_t* buff , uint16_t len)
{
  uint16_t i = 0;
  for (i=0;i<len;i++)
  {
    if (buff[i] != 0)
      return FALSE;
  }
  // Set_PIN(BUZZER_PORT_OUT, BUZZER_PIN);
  return TRUE;
} 

/*!
* @brief Return the CRC of system variables structure
*
* @par Description:
* Return the CRC of system variables structure
*
* @return uint8_t CRC of system variables structure\n
*
* @note CRC is the XOR of all memory bytes of configuration structure.\n
* To distinguish the first case of EEPROM usage from the case the all data are zeros,
* we assign value 0x55 to the CRC when it is calculated to be zeros or ones.
*/
uint8_t calc_crc(uint8_t* data_ptr, uint16_t size,uint8_t calc_type)
{
  /*!@par Pseudo Code:*/
  uint8_t remainder=0;
  switch(calc_type) 
  {  
  case checksum:
    {
      uint16_t i;
      for(i = 0 ; i < size; i++)
      {
        remainder ^= data_ptr[i];
      }
      break;
    }
  case CRC:
    {
      uint16_t byte=0;
      uint8_t bit = 8;
      /*
      * Perform modulo-2 division, a byte at a time.
      */
      for ( byte = 0; byte < size; byte++)
      {
        /*
        * Bring the next byte into the remainder.
        */
        remainder ^= (data_ptr[byte]<< (WIDTH - 8));
        
        /*
        * Perform modulo-2 division, a bit at a time.
        */
        for (bit = 8; bit > 0; bit--)
        {
          /*
          * Try to divide the current data bit.
          */
          if (remainder & TOPBIT)
          {
            remainder = (remainder << 1) ^ POLYNOMIAL;
          }
          else
          {
            remainder = (remainder << 1);
          }
        }
      }  
      
      break;  
    }
    
  }  
  if (remainder == 0)
  {
    if (BS_check_all_zeros (data_ptr, size))
      return 0x55;
  }
  return remainder; 
}

/*============================================================================================
*         Global Functions Prototype
* ===========================================================================================*/

uint8_t BS_check_all_with_Value (uint8_t* buff ,uint8_t value_compared,  uint16_t len)
{
  uint16_t i = 0;
  for (i=0;i<len;i++)
  {
    if (buff[i] != value_compared)
      return FALSE;
  }
  return TRUE;
} 
uint8_t Flash_app_init()
{
  uint8_t i = 0 , status = 0 ; 

  for ( i = 0 ; i < FLASH_IMAGE_MAX_TYPES  ; i ++)
  {
    status = Flash_app_Get_Image_Info(i,&Flash_Image_Info_arr[i]);
  }
  return status;
}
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
uint8_t Flash_app_Get_Image_Info(uint8_t ImageType, Flash_Image_Info_str* Info_data_ptr)
{
  uint8_t status = 0;
  
  status = FLASH_gRead_ByIndex ( 0, Info_Image_Page_Index_arr[ImageType] , ID_SECTOR_ADD, (uint8_t*)Info_data_ptr, sizeof(Flash_Image_Info_str));  
  if (Info_data_ptr->Crc != calc_crc((uint8_t*)Info_data_ptr , sizeof(Flash_Image_Info_str) - 1 , CRC))
  {
    status = FLASH_APP_CRC_CORRUPT;
    memset ((uint8_t*)Info_data_ptr , 0 , sizeof(Flash_Image_Info_str));
  }
  return(status);
}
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
uint8_t Flash_app_Save_Bytes_To_Image( uint8_t ImageType, uint8_t* data_ptr, uint16_t data_size, uint32_t shift_add, uint8_t is_last_Bytes)
{
   uint16_t byte_index = 0;
   uint16_t start_page_index = 0;
   uint16_t sector_number = 0;
   uint8_t status = 0,counter = 0 ;
   if ( (uint32_t)(shift_add + data_size) >= 256*1024UL)
     return FLASH_EXCEED_TYPE;
   
   sector_number = Images_Sector_Start_arr[ImageType] + shift_add/FLASH_SECTOR_SIZE;
   if (shift_add >= FLASH_SECTOR_SIZE)
   {
     start_page_index = (shift_add%FLASH_SECTOR_SIZE)/NUM_BYTES_PER_PAGE;
     byte_index = (shift_add%FLASH_SECTOR_SIZE)%NUM_BYTES_PER_PAGE;
   }
   else
   {
     start_page_index = (shift_add)/NUM_BYTES_PER_PAGE;
     byte_index = shift_add%NUM_BYTES_PER_PAGE;
   }
   if (is_last_Bytes != 0xaa)
  status = FLASH_gWrite_ByIndex (  byte_index,  start_page_index,  sector_number, data_ptr , data_size);
  else
  {
    do{
      status = FLASH_gRead_ByIndex (  byte_index,  start_page_index,  sector_number, data_ptr ,  data_size);
      if( status == NO_ERROR && data_ptr[data_size-1]== calc_crc( data_ptr,  data_size-1 ,CRC )  )
      {
        status =NO_ERROR;
      }
      else
        status = FLASH_READ_ERROR;
    }while (++counter<3 && status == FLASH_READ_ERROR);
  }
    //just for test
   /* uint8_t read_arr[512];
    status = FLASH_gRead_ByIndex (  byte_index,  start_page_index,  sector_number, read_arr ,  data_size);
   if (memcmp(read_arr ,data_ptr ,  data_size ) !=0 )
   {
   return 11; //todo do it or not? to check as ramsource?
   }*/
   return status;
}


void Flash_app_Erase_Image( uint8_t ImageType, uint32_t byte_numbers)
{
  int32_t i       = byte_numbers/FLASH_SECTOR_SIZE;

  for ( ; i >= 0 ; i--)
  {
    FLASH_gEraseSector_ByIndex ( Images_Sector_Start_arr[ImageType] + i );
  }
}

void Flash_app_Set_Flag_to_load_Prv()
{
  uint8_t Flags[3];
  FLASH_gEraseSector_ByIndex ( FLAG_SECTOR_ADD );
  Flags[0] = 0;
  Flags[1] = 2;
  Flags[2] = calc_crc( Flags,  2 ,CRC )  ;
  FLASH_gWrite_ByIndex  ( 0 , FLAG_IMAGE_INDICATION_PAGE_INDEX , FLAG_SECTOR_ADD , (uint8_t*)&Flags , 3);
}
#define SIZE_ARR_GENERIC       257
#define SIZE_ARR_GENERIC_4     64
  uint8_t generic_array[257];

uint8_t Flash_app_From_External_TO_Internal (uint32_t Address , uint8_t ImageType , uint32_t size)
{
  uint32_t i, internal_add = 0 ,pure_size=0,image_crc=0,index=0,predicated_size = size ,timeout=0;
  uint16_t Page_Size=0;
  uint8_t counter=0,status=0,prv_crc=0,next_crc=0;
  uint8_t App_Flag[2]={1},retry=0;
  if ( size > FLASH_APP_MAX_SIZE)
    return 0;
  
  for ( i = 0 ; i < size ; i+= SIZE_ARR_GENERIC)
  {
    if(size>(i+257))
    {
      Page_Size =SIZE_ARR_GENERIC;
    }
    else
    {
      Page_Size =(size-i);
    }
    retry = 0 ;
    //read 257 from external 
    do{
      if(Flash_app_Save_Bytes_To_Image ( ImageType , generic_array , Page_Size, i , 0xaa )==0)//0xaa to get bytes not save
      {
        retry = 4;
      }
      else
      {
        if (ImageType == PRV_APPLICATION)
        {
          retry = 4;
          if (BS_check_all_with_Value (generic_array ,0xff,  256) == true)
          {
            predicated_size = i;
            break;
          }
        }
        else
          retry++;
      }
    }while (retry < 3);
    if (retry == 3)
      return 0;
  }
  size = predicated_size;
  //read last page to know pure size and image crc 
  memcpy((uint8_t*)&pure_size,&generic_array[252],4);
  image_crc = generic_array[250];
  /* save App flag*/
  if (ImageType != PRV_APPLICATION)
  {
    FLASH_gEraseSector_ByIndex ( FLAG_APP_SECTOR_ADD );
    do{
      App_Flag[0]= 1 ;
      App_Flag[1]= calc_crc( App_Flag,  1 ,CRC );
      FLASH_gWrite_ByIndex ( 0 , 0 , FLAG_APP_SECTOR_ADD , (uint8_t*)&App_Flag , 2);
      FLASH_gRead_ByIndex  ( 0 , 0 , FLAG_APP_SECTOR_ADD , (uint8_t*)&App_Flag , 1);
    }while (App_Flag[0] != 1 && ++retry<3);
    if (App_Flag[0] != 1)
      NVIC_SystemReset();
  }
  /* ensure that unlock internal Flash + init external flash*/
  for (i =0 ; i<=size ; i+=512)
  {
    // FLASH_SectorErase(Address + i );                     //erase Address
    FLASH->PGADDR = Address + i;
    FLASH->SERASE = FLASH_SERASE_KEY;
    timeout = 0 ; 
    while (FLASH->SERASE != 0 && ++timeout<10000);
  }
  
  for ( i = 0 ; i < size ; i+= SIZE_ARR_GENERIC)
  {
    if(size>(i+257))
    {
      Page_Size =SIZE_ARR_GENERIC;
    }
    else
    {
      Page_Size =(size-i);
    }
    retry = 0 ;
    //read 257 from external 
    do{
      if(Flash_app_Save_Bytes_To_Image ( ImageType , generic_array , Page_Size/*SIZE_ARR_GENERIC */, i , 0xaa )==0)//0xaa to get bytes not save
      {
        retry = 4 ; 
        if (ImageType != PRV_APPLICATION)
        {
          if(pure_size> (internal_add +256 ))
          {
            index = 256;
          }
          else
          {
            index = pure_size - internal_add;
          }
          if(internal_add<=pure_size)
          {
            generic_array[index] = prv_crc;
            next_crc = calc_crc( generic_array,  index + 1 ,CRC );
            prv_crc = next_crc;
          }
          else
            break;
        }
        //then write 256 to internal
        do{
          status = FLASH_ProgramWord ( (Address + internal_add) , (uint32_t *)generic_array, SIZE_ARR_GENERIC_4 ) ;     //Word program
        }while( status ==0 && counter++<3);
        
        if (counter > 3 && (ImageType != PRV_APPLICATION))
          return 0;
        internal_add += 256;
      }
      else
      {
        retry++;
      }
    }while (retry < 3);
    if (retry == 3)
      return 0;
  }
  if (prv_crc != image_crc && (ImageType != PRV_APPLICATION) )
    return 0;
  return 1;
}


void Flash_app_From_Internal_TO_External (uint32_t Address , uint8_t ImageType , uint32_t size)
{
  uint32_t i=0,write_add=0,Page_Size=0;
  Flash_app_Erase_Image(ImageType, size);
   /* ensure that unlock internal Flash + init external flash*/
  for (i = 0; i < size  ; i+= 256 )
  {    
    memcpy(generic_array , (uint8_t*)(i + Address) , 256);//read 256 from internal flash
    if(size>(i+256))
    {
      Page_Size =SIZE_ARR_GENERIC;
    }
    else
    {
      Page_Size =size-i+1;
    }
    if (BS_check_all_with_Value (generic_array ,0xff,  256) == true)
    {
      break;
    }
    generic_array[Page_Size-1]=calc_crc( generic_array,  Page_Size-1 ,CRC );
    Flash_app_Save_Bytes_To_Image ( ImageType , generic_array, Page_Size , write_add , 0 );//write 257 in external with crc
    write_add += 257;
  }
}
uint8_t Flash_app_Save_Image_Info(uint8_t ImageType)
{
  uint8_t status = 0;
  if ( ImageType >= FLASH_IMAGE_MAX_TYPES )
    return FLASH_EXCEED_TYPE;
  
  Flash_Image_Info_arr[ImageType].Crc = calc_crc((uint8_t*)&Flash_Image_Info_arr[ImageType] , sizeof(Flash_Image_Info_str) - 1 , CRC); 
  status = FLASH_gWrite_ByIndex ( 0, Info_Image_Page_Index_arr[ImageType], ID_SECTOR_ADD, (uint8_t*)&Flash_Image_Info_arr[ImageType], sizeof(Flash_Image_Info_str));
  return(status);
}
uint8_t is_App_Flag_rasied = 0;
uint8_t flash_check_flags()
{
  uint8_t App_Flag[2] ,  counter_retry = 0  ,flags[3], counter = 0;
  
  FLASH_gRead_ByIndex  ( 0 , 0 , FLAG_APP_SECTOR_ADD , (uint8_t*)&App_Flag , 2);
  
  if (App_Flag[0] == 1 && App_Flag[1]== calc_crc( App_Flag,  1 ,CRC ))
  {
    is_App_Flag_rasied = 1 ;
    do{/* ensure the crc is ok 10 times */
      FLASH_gRead_ByIndex  ( 0 , FLAG_IMAGE_INDICATION_PAGE_INDEX , FLAG_SECTOR_ADD , (uint8_t*)&flags , 3);
    } while ( flags[2] == calc_crc( flags, 2 ,CRC ) && (flags[0] == CURRENT_APPLICATION || flags[0] == FUTURE_APPLICATION || flags[1] == 2) && ++counter<10);
    if ( counter < 10 )
    {
      FLASH_gRead_ByIndex  ( 0 , 0 , COUNTER_SECTOR_ADD , (uint8_t*)&counter_retry , 1);
      if (counter_retry < 10 || counter_retry == 0xff)
      {
        counter_retry++;
        FLASH_gEraseSector_ByIndex ( COUNTER_SECTOR_ADD );
        FLASH_gWrite_ByIndex  ( 0 , 0 , COUNTER_SECTOR_ADD , (uint8_t*)&counter_retry , 1);
      }
      else
      {
        counter_retry = 0 ;
        //write flag to get prv to App
        Flash_app_Set_Flag_to_load_Prv();
        //write App flag =0
        FLASH_gEraseSector_ByIndex ( FLAG_APP_SECTOR_ADD );
        FLASH_gEraseSector_ByIndex ( COUNTER_SECTOR_ADD );
        FLASH_gWrite_ByIndex  ( 0 , 0 , COUNTER_SECTOR_ADD , (uint8_t*)&counter_retry , 1);
        //FLASH_gRead_ByIndex  ( 0 , 0 , COUNTER_SECTOR_ADD , (uint8_t*)&counter_retry , 1);
      }
      return 2;
    }
  }
  
  return 1;
}
  
void Flash_app_task ()
{
  uint8_t flags[3] , counter = 0 ;
  Flash_app_init();
  flash_check_flags();
  do{/* ensure the crc is ok 10 times */
    //FLASH_gEraseSector_ByIndex(FLAG_SECTOR_ADD);
    FLASH_gRead_ByIndex  ( 0 , FLAG_IMAGE_INDICATION_PAGE_INDEX , FLAG_SECTOR_ADD , (uint8_t*)&flags , 3);
  } while ( flags[2] == calc_crc( flags, 2 ,CRC ) && ++counter<10);
  
  if ( counter >= 10 )
  {
    if ( (flags[0] == CURRENT_APPLICATION || flags[0] == FUTURE_APPLICATION) &&
        Flash_Image_Info_arr[ flags[0] ].Image_Size_Bytes!=0 )
    {
      if (is_App_Flag_rasied == 0)
        Flash_app_From_Internal_TO_External ( ApplicationAddress , PRV_APPLICATION , FLASH_IMAGE_SIZE);
      if ( Flash_app_From_External_TO_Internal ( ApplicationAddress , flags[0]       , Flash_Image_Info_arr[ flags[0] ].Image_Size_Bytes )== 0)
      {
        Flash_app_Set_Flag_to_load_Prv();
        NVIC_SystemReset();
      }
      FLASH_gEraseSector_ByIndex ( FLAG_SECTOR_ADD );
    }
    else if ( flags[1] == 2)//self test flag 
    {
      Flash_app_From_External_TO_Internal ( ApplicationAddress , PRV_APPLICATION  , FLASH_IMAGE_SIZE );//FLASH_IMAGE_SIZE/2 + FLASH_IMAGE_SIZE/256//todo find a way to save the correctly size
      FLASH_gEraseSector_ByIndex ( FLAG_SECTOR_ADD );
    }
  }
}
  uint8_t j = 0 ; 

void flash_app_test ()
{
  uint8_t i = 0 ; 
  /*Flash_app_init();
  FLASH_gEraseSector_ByIndex ( ID_SECTOR_ADD );
  Flash_Image_Info_arr[1].Image_Size_Bytes = 94 * 1024;
  for (i = 0 ; i < FLASH_IMAGE_MAX_TYPES ; i++)
  {
    Flash_app_Save_Image_Info (i);
  }
  Flash_Image_Info_arr[1].Image_Size_Bytes = 0;*/
  Flash_app_init();
  i=9;
  FLASH_gEraseSector_ByIndex ( ID_SECTOR_ADD );
  FLASH_gWrite_ByIndex  ( 0 , FLAG_IMAGE_INDICATION_PAGE_INDEX , ID_SECTOR_ADD , (uint8_t*)&i , 1);
  //uint8_t flags[2] ;
  
  FLASH_gRead_ByIndex  ( 0 , FLAG_IMAGE_INDICATION_PAGE_INDEX , ID_SECTOR_ADD , (uint8_t*)&j , 1);

 // if ( flags[1] == 2)//self test flag 
  {
    /*FLASH_gEraseSector_ByIndex ( ID_SECTOR_ADD );
    for (i = 0 ; i < FLASH_IMAGE_MAX_TYPES ; i++)
    {
      Flash_app_Save_Image_Info (i);
    }*/
   // Flash_app_From_Internal_TO_External ( ApplicationAddress , PRV_APPLICATION  , FLASH_IMAGE_SIZE);
    // Flash_app_From_Internal_TO_External ( ApplicationAddress , CURRENT_APPLICATION  , FLASH_IMAGE_SIZE);
   // Flash_app_From_Internal_TO_External ( ApplicationAddress , FUTURE_APPLICATION  , FLASH_IMAGE_SIZE);

    // Flash_app_From_External_TO_Internal ( ApplicationAddress , PRV_APPLICATION  , FLASH_IMAGE_SIZE);//todo find a way to save the correctly size
  }
}
/*
#define ADDRESS_TEST   (0x3000)//200,000
#define NUM_SECTORS     200 // 90*512 = 46,000
#define VALUE_SET       0x12345678
#define APP_CODE_SIZE   (1024*100UL)

void test_flash()
{

  uint32_t i = 0, xx=VALUE_SET ;
  
    FLASH_Init(FLASH_CSMODE_DISABLE);
  FLASH_CycleInit();
  Flash_app_init();
  FLASH_Unlock();
  Flash_app_Erase_Image(PRV_APPLICATION, NUM_SECTORS*512);
  for (i = 0; i < 512 * NUM_SECTORS ; i+=4)
  {    
    if (*(uint32_t*)(i +ADDRESS_TEST) != VALUE_SET)
    {
      //SerialPutString("B");
    }
    else
    {
      Flash_app_Save_Bytes_To_Image ( PRV_APPLICATION , (uint8_t* )&xx , 4 , i , 0 );
    }
  }
  
    Flash_app_init();
  
  //Flash_app_Erase_Image(PRV_APPLICATION, NUM_SECTORS*512);
  for (i = 0; i < 512 * NUM_SECTORS ; i+=128)
  {    
      Flash_app_Save_Bytes_To_Image ( PRV_APPLICATION , (uint8_t* )(i +ADDRESS_TEST) , 128 , i , 0 );
  }
  
  for (i = 0; i < APP_CODE_SIZE-128 ; i+=128)
  {  
    Flash_app_Save_Bytes_To_Image ( PRV_APPLICATION , (uint8_t*)(i +ADDRESS_TEST)  , 128 , i , 0 );
  }
  Flash_app_Save_Bytes_To_Image ( PRV_APPLICATION , (uint8_t*)(i +ADDRESS_TEST)  , 128 , i , 1 );

  //  for (i =0 ; i<APP_CODE_SIZE ; i+=512)
 //  FLASH_SectorErase(ADDRESS_TEST + i );                     //erase ADDRESS_TEST~0x10200
  
 for (i = 0; i < 512*NUM_SECTORS; i+=4)
  {
  //  uart_send_byte(UART5 ,  *((__IO uint8_t *)(i +ADDRESS_TEST)));
    if (*(uint32_t*)(i +ADDRESS_TEST) != 0xffffffff)
    {
      SerialPutString("B");
    }
  }
}
*/
