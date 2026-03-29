
#ifndef I2C_DRV_H_
#define I2C_DRV_H_
#include "config.h"      /* Header file contains the standard types used */
/********************************** Headers ***********************************/
#define FAIL 0x00
#define SUCCESS 0x01
#define I2C_RFID_ADDRESS7  0x28   /* RFID_ADDRESS*/

void i2c_init(uint8_t Slave_Address) ;
uint16_t i2c_write_eeprom(uint16_t slave_address , uint32 location, uint8_t* data_buffer,uint16_t data_size   );
uint16_t i2c_read_eeprom(uint16_t slave_address , uint32 location, uint8_t* data_buffer,uint16_t data_size   );
uint8_t I2C_Inf_TX_frame(uint8_t device_address, uint8_t data_len, uint8_t * data_buf);
uint8_t I2C_Inf_RX_frame(uint8_t device_address, uint8_t data_len, uint8_t * data_buf);
uint8_t I2C_Key_TX_frame(uint8_t device_address, uint8_t data_len, uint8_t * data_buf);
uint8_t I2C_Key_RX_frame(uint8_t device_address, uint8_t data_len, uint8_t * data_buf);
#endif
