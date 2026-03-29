#include "gpio_drv.h"
#include "config.h"


#ifdef V94XX
#include "V94XX_GPIO.h"
#else
#include "lib_gpio.h"
#endif




/*************************************************************
**************************************************************
**      Function Name  : S_GPIO_Set_Bits                    **
**      Author         :                                    **
**      Edit by        : Ahmed Mustafa                      **
**      Date           : 22/3/2023                          **
**      Reentrancy     : Reentrant                          **
**      Sync/Async     : Synchronous                        **
**      Parameters (in): void *  &&   uint16_t              **
**      Return value   : None                               **
**      Description    : Function to set spcific bit        **
**************************************************************
*************************************************************/
void S_GPIO_Set_Bits(void *Port,uint16_t PIN)
{  
  if(Port == S_PORT_A)
  {
    S_GPIOA_SetBits(Port, PIN);
  }
  else if ( (Port == S_PORT_B) || (Port == S_PORT_C) || (Port == S_PORT_D) || (Port == S_PORT_E) || (Port == S_PORT_F) ) 
  {
    S_GPIO_SetBits(Port, PIN);
  }
  else
  {
    /* DO Nothing MSRA_c*/
  }

}
/////////////////////////////-_E_-///////////////////////////////////////
/////////////////////////////-_N_-///////////////////////////////////////
/////////////////////////////-_D_-///////////////////////////////////////



/*************************************************************
**************************************************************
**      Function Name  : S_GPIO_Clear_Bits                  **
**      Author         :                                    **
**      Edit by        : Ahmed Mustafa                      **
**      Date           : 22/3/2023                          **
**      Reentrancy     : Reentrant                          **
**      Sync/Async     : Synchronous                        **
**      Parameters (in): void *  &&   uint16_t              **
**      Return value   : None                               **
**      Description    : Function to Clear spcific  bit     **
**************************************************************
*************************************************************/
void S_GPIO_Clear_Bits(void *Port,uint16_t PIN)
{
  if(Port == S_PORT_A)
  {
    S_GPIOA_ClearBits(Port, PIN);
  }
  else if ( (Port == S_PORT_B) || (Port == S_PORT_C) || (Port == S_PORT_D) || (Port == S_PORT_E) || (Port == S_PORT_F) ) 
  {
    S_GPIO_ClearBits(Port, PIN);
  }
  else
  {
    /* DO Nothing MSRA_c*/
  }

}
/////////////////////////////-_E_-///////////////////////////////////////
/////////////////////////////-_N_-///////////////////////////////////////
/////////////////////////////-_D_-///////////////////////////////////////



/*************************************************************
**************************************************************
**      Function Name  : S_GPIO_Get_Bits                    **
**      Author         :                                    **
**      Edit by        : Ahmed Mustafa                      **
**      Date           : 22/3/2023                          **
**      Reentrancy     : Reentrant                          **
**      Sync/Async     : Synchronous                        **
**      Parameters (in): void *  &&   uint16_t              **
**      Return value   : uint8_t                            **
**      Description    : Function to retrun value of the bit**
**************************************************************
*************************************************************/
uint8_t S_GPIO_Get_Bits(void *Port,uint16_t PIN)
{
  if(Port == S_PORT_A)
  {
    return S_GPIOA_GetBit(Port, PIN);
  }
  else if ( (Port == S_PORT_B) || (Port == S_PORT_C) || (Port == S_PORT_D) || (Port == S_PORT_E) || (Port == S_PORT_F) ) 
  {
    return S_GPIO_GetBit(Port, PIN);
  }
  else
  {
    /* DO Nothing MSRA_c*/
  }

return 0;
}
/////////////////////////////-_E_-///////////////////////////////////////
/////////////////////////////-_N_-///////////////////////////////////////
/////////////////////////////-_D_-///////////////////////////////////////





/*************************************************************
**************************************************************
**      Function Name  : S_GpioInit_PIN                     **
**      Author         :                                    **
**      Edit by        : Ahmed Mustafa                      **
**      Date           : 22/3/2023                          **
**      Reentrancy     : Reentrant                          **
**      Sync/Async     : Synchronous                        **
**      Parameters (in): void *  &&  uint16_t  &&  uint16_t **
**      Return value   : None                               **
**      Description    : Function to init PIN               **
**************************************************************
*************************************************************/
void S_GpioInit_PIN(void *Port,uint16_t PIN,uint16_t Mode )
{
      GPIO_InitType GPIO_InitStruct;
      
    if(Port == S_PORT_A)
    {
      GPIO_InitStruct.GPIO_Mode = Mode;
      GPIO_InitStruct.GPIO_Pin = PIN;
      GPIOA_Init(Port, &GPIO_InitStruct);
      }


  else if ( (Port == S_PORT_B) || (Port == S_PORT_C) || (Port == S_PORT_D) || (Port == S_PORT_E) || (Port == S_PORT_F) ) 
  {
    GPIO_InitStruct.GPIO_Mode = Mode;
    GPIO_InitStruct.GPIO_Pin = PIN;
    GPIOBToF_Init(Port, &GPIO_InitStruct);
    }

  else
  {
    /* DO Nothing MSRA_c*/
  }

}
/////////////////////////////-_E_-///////////////////////////////////////
/////////////////////////////-_N_-///////////////////////////////////////
/////////////////////////////-_D_-///////////////////////////////////////






void gpio_init()
{ 
  /* Configure i2c extra, output low  mode */
  
  S_GPIO_Clear_Bits(I2C_EXTRA_PORT,I2C_EXTRA_PIN);
  S_GpioInit_PIN(I2C_EXTRA_PORT,I2C_EXTRA_PIN,GPIO_Mode_OUTPUT_CMOS);
  
  
  /* Configure COMs , SEGs pins .... For Each COM and SEG, before enable the corresponding 
     pin�s LCD function, programmer should disable corresponding IO input and output 
     function manually, and also disable all special function of the corresponding IO 
     to ensure LCD function work correctly.*/
  
 S_GpioInit_PIN(COM_PORT,COM_0_PIN|COM_1_PIN|COM_2_PIN|COM_3_PIN|COM_4_PIN|COM_5_PIN|COM_6_PIN|COM_7_PIN|UN_USED_PIN11|UN_USED_PIN12,GPIO_Mode_FORBIDDEN);
 S_GpioInit_PIN(SEG_PART_1_PORT,SEG_28_PIN|SEG_27_PIN|SEG_26_PIN|SEG_25_PIN|SEG_24_PIN|SEG_23_PIN|SEG_22_PIN|SEG_21_PIN|SEG_20_PIN|SEG_19_PIN|SEG_18_PIN|SEG_17_PIN|SEG_16_PIN,GPIO_Mode_FORBIDDEN);//GPIOC
 S_GpioInit_PIN(SEG_PART_2_PORT,SEG_15_PIN|SEG_13_PIN,GPIO_Mode_FORBIDDEN);   //GPIOA
 S_GpioInit_PIN(SEG_PART_3_PORT,SEG_12_PIN|SEG_14_PIN,GPIO_Mode_FORBIDDEN);   //GPIOB
 S_GpioInit_PIN(SEG_PART_4_PORT,SEG_11_PIN|SEG_10_PIN|SEG_9_PIN,GPIO_Mode_FORBIDDEN);   //GPIOD
 
 S_GPIO_Clear_Bits(UN_USED_PORTE,UN_USED_PIN2|UN_USED_PIN3|UN_USED_PIN10|UN_USED_PIN11|UN_USED_PIN6|UN_USED_PIN7); 
 S_GpioInit_PIN(UN_USED_PORTE,UN_USED_PIN2|UN_USED_PIN3|UN_USED_PIN10|UN_USED_PIN11|UN_USED_PIN6|UN_USED_PIN7,GPIO_Mode_OUTPUT_CMOS);   
 /* Unused Pins as output low */
 S_GPIO_Clear_Bits(UN_USED_PORTC,UN_USED_PIN15|UN_USED_PIN14|UN_USED_PIN13);
 S_GpioInit_PIN(UN_USED_PORTC,UN_USED_PIN15|UN_USED_PIN14|UN_USED_PIN13,GPIO_Mode_OUTPUT_CMOS);   
 
 S_GPIO_Clear_Bits(UN_USED_PORTD,UN_USED_PIN10);
 S_GpioInit_PIN(UN_USED_PORTD,UN_USED_PIN10,GPIO_Mode_OUTPUT_CMOS);   
  
 S_GPIO_Clear_Bits(UN_USED_PORTA,UN_USED_PIN0|UN_USED_PIN1|UN_USED_PIN12|UN_USED_PIN13);
 S_GpioInit_PIN(UN_USED_PORTA,UN_USED_PIN0|UN_USED_PIN1|UN_USED_PIN12|UN_USED_PIN13,GPIO_Mode_OUTPUT_CMOS);   
  
 S_GPIO_Clear_Bits(UN_USED_PORTB,UN_USED_PIN2);
 S_GpioInit_PIN(UN_USED_PORTB,UN_USED_PIN2,GPIO_Mode_OUTPUT_CMOS);   
    
}