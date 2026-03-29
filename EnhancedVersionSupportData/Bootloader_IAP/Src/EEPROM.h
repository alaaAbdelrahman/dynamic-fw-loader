#ifndef _EEPROM_H_
#define _EEPROM_H_

#include "config.h"
#include "main.h"
#ifdef EEPROM_FEATURE

#define EEPROM_SIZE_IN_BYTES 131072uL
/*!
 * @addtogroup EEPROM_CMD
 * @{
 */
/*! EEPROM page size in Bytes.*/
#define EEPROM_PAGE_SIZE 256L
#define DATA_EEPROM       0
#define Data_eeprom_address  0
#define BOALOADER_EEPROM  1

extern volatile uint16_t eeprom_load_errors_register; // indicate if we load wrong data from the eeprom 
__packed struct Eeprom_check_t
{
  uint8_t eeprom_check_arr[30];
  uint8_t eeprom_crc;

};

void EEPROM_Initialize(void);
void EEPROM_PowerDown(void);
TBOOL EEPROM_write(uint8_t EEPROM_Add ,  uint8_t* TxData,uint32 Address, uint32_t numBytes);
TBOOL EEPROM_read(uint8_t EEPROM_Add ,uint8_t* RxData, uint32_t Address ,  uint32_t numBytes);
void EEPROM_Failure_Handler(void);
uint8_t EEPROM_Erease(uint8_t EEPROM_Add);
uint8_t EEPROM_test(uint8_t EEPROM_Add);
void eeprom_check_init(void);
void check_Eeprom_Fail(void);
#endif

#endif
