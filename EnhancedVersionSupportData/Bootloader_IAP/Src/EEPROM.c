//=============================================================================
//
//                       FILE NAME : EEPROM_AT24C1024.c
//
//                       MODULE    : H/W Drivers
//
//                       PROJECT   : 3P_Meter
//
//=============================================================================
//
//    This is a SEWEDY's document. Reproduction and Disclosure are forbidden
//
//=============================================================================

//=============================================================================
//                 IMPORT
//=============================================================================
#include "EEPROM.h"
//#include "GPIODefinition.h"
#include "intrinsics.h"
#include <string.h>
#include "config.h"
#include "gpio_drv.h"
#include "i2c_drv.h"
#ifdef EEPROM_FEATURE
//=============================================================================
//              DEFINITIONS
//=============================================================================
#define EEPROM_AT24C256_I2C_ADDRESS   0xa0    //0x50
#define EEPROM_M24M02_I2C_ADDRESS     0xa0    //0x54

#define EEPROM_WRITE(slave_add , Address,TxData,numBytes)   i2c_write_eeprom(slave_add ,  Address,TxData,numBytes)
#define EEPROM_READ(slave_add , Address,RxData,numBytes)    i2c_read_eeprom (slave_add ,  Address,RxData,numBytes)
#define EEPROM_PUBLISH_EVENT(event)                         ctrl_event(event)   


#define INDICATE_EEPROM_FAIL()   ctrl_event(CTRL_DATA_CRPT_FILE_SYS)
#define MAX_EEPROM_DRIV_INIT    10
#define CLR_EEPROM_FAIL_FLAG()     ctrl_sys_var.basic.meter_status[0] &= (~(1 << (CTRL_DATA_CRPT_FILE_SYS_MASK-1)));
/*! - Publish metering event.*/
#define MTR_PUBLISH_EVENT(event) ctrl_event(event)


//=============================================================================
//                 GLOBAL FUNCTIONS
//=============================================================================

//=============================================================================
// FUNCTION
//=============================================================================
// Name           : EEPROM_AT24C1024_Initialize
// Description    : Initialize EEPROM AT24C256 I2C link
//-----------------------------------------------------------------------------
// Author         : HB
// Date           : 22/03/2011
//=============================================================================
void EEPROM_Initialize(void)
{
  /* Enable EEPROM WP to disable writing */
 GPIOBToF_SetBits(EEPROM_WP_PORT , EEPROM_WP_PIN) ;
}

//=============================================================================
// FUNCTION
//=============================================================================
// Name           : EEPROM_AT24C1024_PowerDown
// Description    : Disable EEPROM AT24C256 I2C link
//-----------------------------------------------------------------------------
// Author         : HB
// Date           : 10/01/2012
//=============================================================================
void EEPROM_PowerDown(void)
{
  //* Enable EEPROM WP to disable writing */
   GPIOBToF_SetBits(EEPROM_WP_PORT , EEPROM_WP_PIN) ;
}


//=============================================================================
// FUNCTION
//=============================================================================
// Name           : WriteInEEPROM
// Description    : Write data to EEPROM using I2C
//-----------------------------------------------------------------------------
// Author         : HB
// Modified       : Mohamed H.Elsaidy
// Date           : 22/03/2011
//=============================================================================
TBOOL EEPROM_write  (uint8_t EEPROM_Add ,  uint8_t* TxData,uint32 Address, uint32_t numBytes)
{
  uint16_t page_size ;

  uint8_t u8Page_Number;
  uint32_t start_loc, lengthPartially;
  uint8_t u8Page_Counter;
  uint8_t EEprom_STATUS;
  
  page_size = EEPROM_PAGE_SIZE;
  EEPROM_Add = EEPROM_AT24C256_I2C_ADDRESS;


  /* Reset EEPROM WP to enable writing */
  GPIOBToF_ResetBits(EEPROM_WP_PORT , EEPROM_WP_PIN) ;

  start_loc = ((uint32_t)Address) % page_size;
  u8Page_Number = (numBytes + start_loc) / page_size;  
  for(u8Page_Counter = 0; u8Page_Counter <= u8Page_Number; u8Page_Counter++)
  {
    if((u8Page_Counter == 0) && (u8Page_Number == 0))
      lengthPartially = numBytes;
    else if(u8Page_Counter == 0)
      lengthPartially = page_size - start_loc;
    else if(u8Page_Counter == u8Page_Number)
      lengthPartially = (numBytes + start_loc) % EEPROM_PAGE_SIZE;
    else
      lengthPartially = page_size;
	
    EEprom_STATUS = EEPROM_WRITE(EEPROM_Add,Address, TxData, lengthPartially);
    if(EEprom_STATUS == FALSE)
    {
     
        EEPROM_Failure_Handler();
	  return FALSE;
    }
      
    TxData += lengthPartially;
    Address += lengthPartially;
    Delay_ms(10); // 10 milli seconds delay 
  }

 return TRUE;
}

//=============================================================================
// FUNCTION
//=============================================================================
// Name           : ReadFromEEPROM
// Description    : Read data from EEPROM using I2C
//-----------------------------------------------------------------------------
// Author         : HB
// Modified       : Mohamed H.Elsaidy
// Date           : 22/03/2011
//=============================================================================
TBOOL EEPROM_read(uint8_t EEPROM_Add ,uint8_t* RxData, uint32_t Address ,  uint32_t numBytes)
{
  TBOOL Status;
 ///////// uint8_t SVMStatus;
	  EEPROM_Add = EEPROM_AT24C256_I2C_ADDRESS;

  
 ////////// SVMStatus = Get_SVM_Interrupt_Status();
//#ifndef POWER_FAIL_PIN_FEATURE
//  Disable_SVM_Interrupt();
//#endif
  
  if(numBytes==0)
    return FALSE;
    
  
 /* Disable EEPROM WP to enable writing */
  
  
  GPIOBToF_ResetBits(EEPROM_WP_PORT , EEPROM_WP_PIN) ;

  Status = EEPROM_READ(EEPROM_Add , Address ,RxData,numBytes);
  if(Status != 1)
    {
	 /* Enable EEPROM WP to disable writing */ 
     //    GPIOBToF_SetBits(EEPROM_WP_PORT , EEPROM_WP_PIN) ;
	  EEPROM_Failure_Handler();
      return FALSE;
    }
  /* Enable EEPROM WP to disable writing */ 
//  GPIOBToF_SetBits(EEPROM_WP_PORT , EEPROM_WP_PIN) ;
  
  return TRUE;
}





//=============================================================================
// FUNCTION
//=============================================================================
// Name            : EEPROM_Failure_Handler
// Description    : Make An Action when the EEPROM is Failed and we cannot read/write to it.
//-----------------------------------------------------------------------------
// Author         : Moustafa Saied.
// Date           : 15/06/2011.
//=============================================================================
void EEPROM_Failure_Handler(void)
{
  EEPROM_Initialize();
}
//=============================================================================
// FUNCTION
//=============================================================================
// Name            : EEPROM_Erease
// Description     : Erease the EEPROM
//-----------------------------------------------------------------------------
// Author          : Mohamed H. Elsaidy
// Date            : 11/3/2012
//=============================================================================
uint8_t EEPROM_Erease(uint8_t EEPROM_Add )
{
  uint8_t page_size ;
  uint8_t retVal = 1;
  uint8_t ClearedArray [255] = {0};
  uint32_t i  = 0x00;


	  page_size = 255;
	  EEPROM_Add = EEPROM_M24M02_I2C_ADDRESS;

  for(i = 0x00; i < EEPROM_SIZE_IN_BYTES; i += page_size)
  {
    if(EEPROM_write(EEPROM_Add , ClearedArray, i,  sizeof(ClearedArray) ) == FALSE)
    {
      retVal = 0;
      break;
    }
  }
  return retVal;
}


#endif