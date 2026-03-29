/*
 * soft_spi_drv.h
 *
 * Created: 03/05/2018 09:59:59 ص
 *  Author: reda.abdelhameid
 */ 
#ifndef SOFT_SPI_DRV_H_
#define SOFT_SPI_DRV_H_
#include "config.h" 
#include "V94XX_GPIO.h"
#include "lib_gpio.h"

#define S_SPI_FAIL                                0x01
#define S_SPI_SUCCESS                             0x00


#ifdef V94XX
#define S_SPI1                                SPI
#define S_SPI2                                SPI
#else
#define S_SPI1                                SPI1
#define S_SPI2                                SPI2
#endif

#ifdef V94XX
#define S_SPI1_tx_byte(data)                  SPI->TXDAT = data
#define S_SPI1_rx_byte()                      SPI->RXDAT
#else
#define S_SPI1_tx_byte(data)                  SPI1->TXDAT = data
#define S_SPI1_rx_byte()                      SPI1->RXDAT
#endif

#define S_SPI_Init(Device,SPIStructINIT)      SPI_Init(Device,SPIStructINIT)
#define S_SPI_Cmd(Device,State)               SPI_Cmd(Device,State)
#define S_SPI_GetStatus(Device,STATE)         SPI_GetStatus(Device,STATE)

#define S_SPI_DeviceInit(DEVICE)              SPI_DeviceInit(DEVICE)
#define S_SPI_CLKDIV_128                      SPI_CLKDIV_128
#define S_SPI_MODE_MASTER                     SPI_MODE_MASTER
#define S_SPI_CSNSOFT_ENABLE                  SPI_CSNSOFT_ENABLE
#define S_SPI_SPH_1                           SPI_SPH_1
#define S_SPI_SPO_1                           SPI_SPO_1
#define S_SPI_SWAP_DISABLE                    SPI_SWAP_DISABLE
#define S_SPI_STS_BSY                         SPI_STS_BSY


//these macros used for any SW usage like SW SPI to expand speed
#define Set_bit_GPIO(GPIOx ,GPIO_Pin)  (GPIOx->DAT |= GPIO_Pin)
#define Reset_bit_GPIO(GPIOx ,GPIO_Pin)  (GPIOx->DAT &= ~GPIO_Pin)
#define Read_bit_GPIO(GPIOx ,GPIO_Pin)	((GPIOx->STS&GPIO_Pin)?1:0)

/* default pins */
/*************************************************************
**************************************************************
**               Software SPI Pins Section                  **
**************************************************************
*************************************************************/
#if ( ( defined(MTR_THREE_PH) ||  defined (V94XX) ) &&  (!defined (EM370_BOARD)) )

#if (defined (EM210_BOARD) || defined (EM130_BOARD))

#ifdef EM130_BOARD
#define SOFTSPI_CS_PORT        S_PORT_C
#define SOFTSPI_CS_PIN	     S_GPIO_Pin_0
#define SOFTSPI_WP_PORT        S_PORT_E
#define SOFTSPI_WP_PIN	     S_GPIO_Pin_11
#else

#define SOFTSPI_WP_PORT        S_PORT_C
#define SOFTSPI_WP_PIN	     S_GPIO_Pin_0
#define SOFTSPI_CS_PORT        S_PORT_A
#define SOFTSPI_CS_PIN	     S_GPIO_Pin_15
#endif
#define SOFTSPI_CLK_PORT       S_PORT_C
#define SOFTSPI_CLK_PIN       S_GPIO_Pin_1
#define SOFTSPI_MISO_PORT     S_PORT_C
#define SOFTSPI_MISO_PIN      S_GPIO_Pin_2
#define SOFTSPI_MOSI_PORT      S_PORT_C
#define SOFTSPI_MOSI_PIN      S_GPIO_Pin_3

#else

#define SOFTSPI_WP_PORT    S_PORT_C
#define SOFTSPI_WP_PIN	S_GPIO_Pin_15

#define SOFTSPI_MISO_PORT  S_PORT_C
#define SOFTSPI_MISO_PIN  S_GPIO_Pin_14

#define SOFTSPI_CS_PORT    S_PORT_C
#define SOFTSPI_CS_PIN	S_GPIO_Pin_13

#define SOFTSPI_CLK_PORT   S_PORT_E
#define SOFTSPI_CLK_PIN  S_GPIO_Pin_10


#define SOFTSPI_MOSI_PORT  S_PORT_E
#define SOFTSPI_MOSI_PIN  S_GPIO_Pin_11
#endif




#else

#define SOFTSPI_WP_PORT    S_PORT_B
#define SOFTSPI_WP_PIN	   S_GPIO_Pin_8

#define SOFTSPI_CS_PORT    S_PORT_B
#define SOFTSPI_CS_PIN	   S_GPIO_Pin_9

#define SOFTSPI_CLK_PORT   S_PORT_B
#define SOFTSPI_CLK_PIN    S_GPIO_Pin_10


#define SOFTSPI_MOSI_PORT  S_PORT_B
#define SOFTSPI_MOSI_PIN   S_GPIO_Pin_12


#define SOFTSPI_MISO_PORT  S_PORT_B
#define SOFTSPI_MISO_PIN   S_GPIO_Pin_11

#endif
void spi_soft_init_master(void);
uint8_t spi_soft_read_byte(void);
void spi_soft_write_byte(uint8_t byte);

void S_SPI1_INIT();
uint8_t S_SPI1_TX_FRAME(uint8_t* data_buf, uint16_t size);
uint8_t SPI1_rx_frame(uint8_t* data_buf, uint16_t size);


/**
  * @}
  */
#endif /* SOFT_SPI_DRV_H_ */