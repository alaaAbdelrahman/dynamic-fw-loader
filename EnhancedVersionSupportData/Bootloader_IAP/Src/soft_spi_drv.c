/*
 * soft_spi_drv.c
 *
 * Created: 03/05/2018 09:58:30 ص
 *  Author: reda.abdelhameid
 */ 
//#include <compiler.h>
//#include "pio.h"
#include "gpio_drv.h"
//#include "pmc.h"
#include "soft_spi_drv.h"




void softspi_delay (void)
{
	//__NOP();
	//__NOP();
	/*__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();*/
}



static void softspi_write_bit(uint8_t x, uint8_t m)
{
	Reset_bit_GPIO(SOFTSPI_CLK_PORT, SOFTSPI_CLK_PIN);
	if (x & m) Set_bit_GPIO(SOFTSPI_MOSI_PORT, SOFTSPI_MOSI_PIN); else Reset_bit_GPIO(SOFTSPI_MOSI_PORT, SOFTSPI_MOSI_PIN);
	Set_bit_GPIO(SOFTSPI_CLK_PORT, SOFTSPI_CLK_PIN);
}


static void softspi_read_bit(uint8_t* x, uint8_t i)
{
	Reset_bit_GPIO(SOFTSPI_CLK_PORT, SOFTSPI_CLK_PIN);
	Set_bit_GPIO(SOFTSPI_CLK_PORT, SOFTSPI_CLK_PIN);
	
	
	//if (SOFTSPI_MISO_PIN & SOFTSPI_MISO_MASK) *x |= 1 << i;
	if(Read_bit_GPIO(SOFTSPI_MISO_PORT/*, PIO_TYPE_PIO_INPUT*/, SOFTSPI_MISO_PIN))
	{
				*x |= (1 << i);
	}
	
	
}

void spi_soft_init_master(void)
{	
    /* cs*/
  
  S_GPIO_Clear_Bits(SOFTSPI_CS_PORT,SOFTSPI_CS_PIN);
  S_GpioInit_PIN(SOFTSPI_CS_PORT, SOFTSPI_CS_PIN , S_GPIO_Mode_OUTPUT_CMOS);
  S_GPIO_Set_Bits(SOFTSPI_CS_PORT, SOFTSPI_CS_PIN);   
  /* MISO*/
  
  S_GPIO_Clear_Bits(SOFTSPI_MISO_PORT, SOFTSPI_MISO_PIN);
  S_GpioInit_PIN(SOFTSPI_MISO_PORT, SOFTSPI_MISO_PIN ,S_GPIO_Mode_INPUT ); 
  /* MOSI ,CLk */

  S_GPIO_Clear_Bits(SOFTSPI_MOSI_PORT, SOFTSPI_MOSI_PIN|SOFTSPI_CLK_PIN);
  S_GpioInit_PIN(SOFTSPI_MOSI_PORT, SOFTSPI_MOSI_PIN|SOFTSPI_CLK_PIN , S_GPIO_Mode_OUTPUT_CMOS);
  S_GPIO_Set_Bits(SOFTSPI_MOSI_PORT, SOFTSPI_MOSI_PIN|SOFTSPI_CLK_PIN); 
        // pmc_enable_periph_clk(ID_PIOA);	
	// pio_set_output(SOFTSPI_CS_PORT, SOFTSPI_CS_PIN, HIGH, DISABLE, DISABLE);
	 //pio_set_output(SOFTSPI_CLK_PORT, SOFTSPI_CLK_PIN, HIGH, DISABLE, ENABLE);			/*SPI_SCL*/
	 //pio_set_output(SOFTSPI_MOSI_PORT, SOFTSPI_MOSI_PIN, HIGH, DISABLE, ENABLE);			/*SPI MOSI */
	 //pio_set_input(SOFTSPI_MISO_PORT, SOFTSPI_MISO_PIN, PIO_DEFAULT);					/*SPI MISO */

}


void spi_soft_write_byte(uint8_t byte)
{
	uint8_t index;
	for(index=8;index>0;index--)
	{
		softspi_write_bit(byte, (1 << (index-1)));
	}
}

uint8_t spi_soft_read_byte(void)
{
	uint8_t byte = 0,index;
	for(index=8;index>0;index--)
	{
		softspi_read_bit(&byte, index-1);
	}
	return byte;
}



void S_SPI1_INIT()
{
  
  SPI_InitType SPI_InitStruct;
  
  /* S_SPI1 initialization, master mode */
  
  S_SPI_DeviceInit(S_SPI1);
  SPI_InitStruct.ClockDivision = SPI_CLKDIV_2;//S_SPI_CLKDIV_128;
  SPI_InitStruct.Mode = S_SPI_MODE_MASTER;
  SPI_InitStruct.CSNSoft = S_SPI_CSNSOFT_ENABLE;
  SPI_InitStruct.SPH = S_SPI_SPH_1;
  SPI_InitStruct.SPO = S_SPI_SPO_1;
  SPI_InitStruct.SWAP = S_SPI_SWAP_DISABLE;
  S_SPI_Init(S_SPI1, &SPI_InitStruct);
  
  S_SPI_Cmd(S_SPI1, ENABLE);
  
}




uint8_t S_SPI1_TX_FRAME(uint8_t* data_buf, uint16_t size)
{
  uint16_t loop ;
  uint32_t timeout = 0 ;
  for (loop = 0 ; loop < size ; loop ++) 
  {
    S_SPI1_tx_byte(data_buf[loop]) ;
    while ((S_SPI_GetStatus(S_SPI1,S_SPI_STS_BSY )) &&((timeout++) <100));
    if(timeout >= 100)
    {
      return S_SPI_FAIL ;
    }
    timeout =  S_SPI1_rx_byte() ;timeout = 0;
    timeout = 0;
    while ((S_SPI_GetStatus(S_SPI1,S_SPI_STS_BSY )) &&((timeout++) <100));
    if(timeout >= 100)
    {
      return S_SPI_FAIL ;
    }
  }
  
  return S_SPI_SUCCESS ;
}

uint8_t SPI1_rx_frame(uint8_t* data_buf, uint16_t size)
{
  uint16_t loop ;
  uint32_t timeout = 0 ;
  uint8_t dummy_data = 0x11;
  for (loop = 0 ; loop < size ; loop ++)    
  {
    S_SPI1_tx_byte(dummy_data) ;
    while ((S_SPI_GetStatus(S_SPI1,S_SPI_STS_BSY )) &&(timeout <1000)) //TTODO
    {
      timeout++ ;

    }
    if(timeout >= 10000)
    {
      return S_SPI_FAIL ;
    }
    timeout = 0;
    data_buf[loop] =  S_SPI1_rx_byte() ;
    while ((S_SPI_GetStatus(S_SPI1,S_SPI_STS_BSY )) &&(timeout <1000))//TTODO
    {
      timeout++ ;

    }
    if(timeout >= 10000)
    {
      return S_SPI_FAIL ;
    }
    
    
    /* for debug only*/
    
  }
  
  return S_SPI_SUCCESS ;
}

