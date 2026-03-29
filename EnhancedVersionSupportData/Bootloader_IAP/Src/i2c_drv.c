#include "i2c_drv.h"
#include "gpio_drv.h"



#ifdef V94XX
#include "V94XX_I2C.h"
#else
#include "lib_i2c.h"
#endif



void i2c_init(uint8_t Slave_Address)
{
  
  I2C_InitType InitStruct ;
  
   /* Initialize the AssertAcknowledge member */  
  InitStruct.AssertAcknowledge = I2C_ASSERTACKNOWLEDGE_DISABLE;
  /* Initialize the ClockSource member */  
  InitStruct.ClockSource = I2C_CLOCKSOURCE_APBD60; 
  /* Initialize the GeneralCallAck member */  
  InitStruct.GeneralCallAck = I2C_GENERALCALLACK_DISABLE;
  /* Initialize the SlaveAddr member */  
  InitStruct.SlaveAddr = Slave_Address;  
  
  //I2C_StructInit(&InitStruct);
  
  I2C_DeInit();
  I2C_Init(&InitStruct);
  I2C_Cmd(ENABLE);
  
  
  
}

uint16_t i2c_write_eeprom(uint16_t slave_address , uint32 location, uint8_t* data_buffer,uint16_t data_size   )
{
  uint16_t ret_val ;
  uint16_t page_size = 255 ;
  
    /* to access EEPROM addresses > 0xFFFF, set bit no.1 in slave_address */
  if(location > 0xFFFF)
      slave_address |= 0x02;
  
  I2C_WRType I2C_WRInitStruct ;
  
  I2C_WRInitStruct.SubAddrType = I2C_SUBADDR_2BYTE;
  I2C_WRInitStruct.SlaveAddr = slave_address;
  I2C_WRInitStruct.PageRange = page_size;
  I2C_WRInitStruct.Length = data_size;
  I2C_WRInitStruct.pBuffer = data_buffer;
  I2C_WRInitStruct.SubAddress = location;
  I2C_WRInitStruct.device_type=1;
  i2c_init(slave_address);
  ret_val =  I2C_MasterWriteBytes(&I2C_WRInitStruct);
    I2C_GenerateSTOP(ENABLE);
  I2C_ClearINTStatus();
  I2C_GenerateSTOP(DISABLE);
  if(ret_val)
  {
    return FAIL ;
  }
  
  else
  {
    return SUCCESS ;
  }
  
  
}

uint16_t i2c_read_eeprom(uint16_t slave_address , uint32 location, uint8_t* data_buffer,uint16_t data_size   )
{
  uint16_t ret_val ;
  uint16_t page_size = 255 ;
  
    /* to access EEPROM addresses > 0xFFFF, set bit no.1 in slave_address */
  if(location > 0xFFFF)
      slave_address |= 0x02;
  
  I2C_WRType I2C_WRInitStruct ;
  
  I2C_WRInitStruct.SubAddrType = I2C_SUBADDR_2BYTE;
  I2C_WRInitStruct.SlaveAddr = slave_address;
  I2C_WRInitStruct.PageRange = page_size;
  I2C_WRInitStruct.Length = data_size;
  I2C_WRInitStruct.pBuffer = data_buffer;
  I2C_WRInitStruct.SubAddress = location;
  I2C_WRInitStruct.device_type=1;
  i2c_init(slave_address);
  ret_val =  I2C_MasterReadBytes(&I2C_WRInitStruct);
    I2C_GenerateSTOP(ENABLE);
  I2C_ClearINTStatus();
  I2C_GenerateSTOP(DISABLE);
  if(ret_val)
  {
    return FAIL ;
  }
  
  else
  {
    return SUCCESS ;
  }
  
  
}
