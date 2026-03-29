#ifndef GPIO_DRV_H_
#define GPIO_DRV_H_


#include "config.h"
#ifdef V94XX
#include "V94XX.h"
#else
#include "target.h"
#endif


void gpio_init();


void S_GPIO_Set_Bits(void *Port,uint16_t PIN);
void S_GPIO_Clear_Bits(void *Port,uint16_t PIN);
uint8_t S_GPIO_Get_Bits(void *Port,uint16_t PIN);
void S_GPIO_Toggle_Bits(void *Port,uint16_t PIN);

void S_GpioInit_PIN(void *Port,uint16_t PIN,uint16_t Mode );


  /*************************************************************
  **************************************************************
  **                   GPIO Read&write config                 **
  **************************************************************
  *************************************************************/
#define S_GPIO_SetBits(Port, PIN) 					GPIOBToF_SetBits(Port, PIN)
#define S_GPIO_ClearBits(Port, PIN)	 			GPIOBToF_ResetBits(Port, PIN)
#define S_GPIOA_SetBits(Port, PIN) 			     GPIOA_SetBits(Port,PIN)
#define S_GPIOA_ClearBits(Port, PIN)	 			GPIOA_ResetBits(Port, PIN)
#define S_GPIO_GetBit(Port, PIN)                       GPIOBToF_ReadInputDataBit(Port, PIN)
#define S_GPIOA_GetBit(Port, PIN)	                    GPIOA_ReadInputDataBit(Port, PIN)




/*************************************************************
**************************************************************
**                  Ports Config Section                    **
**************************************************************
*************************************************************/
#define S_PORT_A                      GPIOA           
#define S_PORT_B                      GPIOB
#define S_PORT_C                      GPIOC
#define S_PORT_D                      GPIOD
#define S_PORT_E                      GPIOE
#define S_PORT_F                      GPIOF


/*************************************************************
**************************************************************
**                  PIN Config Section                      **
**************************************************************
*************************************************************/
#define S_GPIO_Pin_0                  GPIO_Pin_0
#define S_GPIO_Pin_1                  GPIO_Pin_1
#define S_GPIO_Pin_2                  GPIO_Pin_2
#define S_GPIO_Pin_3                  GPIO_Pin_3
#define S_GPIO_Pin_4                  GPIO_Pin_4
#define S_GPIO_Pin_5                  GPIO_Pin_5
#define S_GPIO_Pin_6                  GPIO_Pin_6
#define S_GPIO_Pin_7                  GPIO_Pin_7
#define S_GPIO_Pin_8                  GPIO_Pin_8
#define S_GPIO_Pin_9                  GPIO_Pin_9
#define S_GPIO_Pin_10                 GPIO_Pin_10
#define S_GPIO_Pin_11                 GPIO_Pin_11
#define S_GPIO_Pin_12                 GPIO_Pin_12
#define S_GPIO_Pin_13                 GPIO_Pin_13
#define S_GPIO_Pin_14                 GPIO_Pin_14
#define S_GPIO_Pin_15                 GPIO_Pin_15
#define S_GPIO_Pin_All                GPIO_Pin_All

/*************************************************************
**************************************************************
**                  PIN_Mode Config Section                 **
**************************************************************
*************************************************************/

 #define S_GPIO_Mode_INPUT            GPIO_Mode_INPUT      
 #define S_GPIO_Mode_OUTPUT_CMOS      GPIO_Mode_OUTPUT_CMOS
 #define S_GPIO_Mode_OUTPUT_OD        GPIO_Mode_OUTPUT_OD    
 #define S_GPIO_Mode_INOUT_OD         GPIO_Mode_INOUT_OD   
 #define S_GPIO_Mode_INOUT_CMOS       GPIO_Mode_INOUT_CMOS 
 #define S_GPIO_Mode_FORBIDDEN        GPIO_Mode_FORBIDDEN  



#define CALIB_JUMBER_PORT  GPIOA
#define CALIB_JUMBER_PIN   GPIO_Pin_2

#define RELAY_PORT        GPIOE
#define RELAY_CONNECT     GPIO_Pin_8//relay close
#define RELAY_DISCONNECT  GPIO_Pin_9/// relay open


#define BUZZER_PORT      GPIOE
#define BUZZER_PIN       GPIO_Pin_15

#define LED_PORT         GPIOF
#define LED_ERROR_PIN    GPIO_Pin_0
#define LED2_PIN         GPIO_Pin_1

#define LED_3_PORT       GPIOE
#define LED_3_PIN         GPIO_Pin_1

/*
#define LED_REACTIVE_PORT       GPIOA
#define LED_REACTIVE_PIN    GPIO_Pin_4
*/

#define EEPROM_WP_PORT   GPIOB
#define EEPROM_WP_PIN    GPIO_Pin_15

#define BACK_LIGHT_PORT   GPIOE
#define BACK_LIGHT_PIN    GPIO_Pin_4

#define V9203_CS_PORT   V9203_PORT
 #define RF_CTL_PORT    GPIOE
#define V9203_PORT      GPIOB
#define RF_CTL_PORT    GPIOE
#define RF_CTL1_PIN    GPIO_Pin_14
#define RF_CTL2_PIN    GPIO_Pin_13

#define VDCIN_PORT    GPIOE// power fail
#define VDCIN_PIN     GPIO_Pin_5

#define COM_PORT      GPIOD
#define COM_0_PIN     GPIO_Pin_0
#define COM_1_PIN     GPIO_Pin_1
#define COM_2_PIN     GPIO_Pin_2
#define COM_3_PIN     GPIO_Pin_3
#define COM_4_PIN     GPIO_Pin_4
#define COM_5_PIN     GPIO_Pin_5
#define COM_6_PIN     GPIO_Pin_6
#define COM_7_PIN     GPIO_Pin_7
#define SEG_PART_1_PORT   GPIOC
#define SEG_28_PIN     GPIO_Pin_12
#define SEG_27_PIN     GPIO_Pin_11
#define SEG_26_PIN     GPIO_Pin_10
#define SEG_25_PIN     GPIO_Pin_9
#define SEG_24_PIN     GPIO_Pin_8
#define SEG_23_PIN     GPIO_Pin_7
#define SEG_22_PIN     GPIO_Pin_6
#define SEG_21_PIN     GPIO_Pin_5
#define SEG_20_PIN     GPIO_Pin_4
#define SEG_19_PIN     GPIO_Pin_3
#define SEG_18_PIN     GPIO_Pin_2
#define SEG_17_PIN     GPIO_Pin_1
#define SEG_16_PIN     GPIO_Pin_0
#define SEG_PART_2_PORT   GPIOA
#define SEG_15_PIN     GPIO_Pin_15
#define SEG_13_PIN     GPIO_Pin_14

#define SEG_PART_3_PORT   GPIOB
#define SEG_12_PIN     GPIO_Pin_4
#define SEG_14_PIN     GPIO_Pin_5

#define SEG_PART_4_PORT   GPIOD
#define SEG_11_PIN     GPIO_Pin_15
#define SEG_10_PIN     GPIO_Pin_14
#define SEG_9_PIN      GPIO_Pin_13


#define V9203_MOSI_PIN  GPIO_Pin_12


#define SW_PORT                  GPIOA
#define SW_SCROLL_UP_PIN         GPIO_Pin_6
#define SW_SCROLL_DOWN_PIN       GPIO_Pin_4
#define MD_SW_PIN                GPIO_Pin_3
#define MAG_SW_PIN               GPIO_Pin_8
#define TELT_SW_PIN              GPIO_Pin_9
#define TERMINAL_SW_PIN          GPIO_Pin_10



     /****************ENCLOSER Section******************/
#if defined(MTR_THREE_PH) && !defined(EM370_BOARD)
#define ENCLOSER_COVER_PORT           S_PORT_E
#define ENCLOSER_COVER_PIN           S_GPIO_Pin_0
#define ENCLOSER_SW_PORT              S_PORT_B
#define ENCLOSER_SW_PIN               S_GPIO_Pin_3
#endif
#if defined(MTR_THREE_PH) && defined(EM370_BOARD)
#define ENCLOSER_COVER_PORT           S_PORT_A
#define ENCLOSER_COVER_PIN           S_GPIO_Pin_11
#define ENCLOSER_SW_PORT              S_PORT_B
#define ENCLOSER_SW_PIN               S_GPIO_Pin_3
#endif




#define V9203_MISO_PIN           GPIO_Pin_11
#define V9203_CS_PIN    GPIO_Pin_9
#define V9203_CLK_PIN   GPIO_Pin_10

#define MTR_IRQ_PORT             GPIOA
#define MTR_IRQ_PIN              GPIO_Pin_11


#define MTR_SLEEP_PORT             GPIOB
#define MTR_SLEEP_PIN              GPIO_Pin_8

#define UN_USED_PORTA             GPIOA
#define UN_USED_PORTB             GPIOB

#define UN_USED_PORTE            GPIOE
#define UN_USED_PIN0             GPIO_Pin_0
#define UN_USED_PIN1             GPIO_Pin_1
#define UN_USED_PIN2             GPIO_Pin_2
#define UN_USED_PIN3             GPIO_Pin_3
#define UN_USED_PIN11            GPIO_Pin_11
#define UN_USED_PIN10            GPIO_Pin_10

#define UN_USED_PORTC            GPIOC
#define UN_USED_PIN15             GPIO_Pin_15
#define UN_USED_PIN14             GPIO_Pin_14
#define UN_USED_PIN13             GPIO_Pin_13


#define UN_USED_PORTD             GPIOD
#define UN_USED_PIN10             GPIO_Pin_10
#define UN_USED_PIN8              GPIO_Pin_8
#define UN_USED_PIN9              GPIO_Pin_9

#define UN_USED_PORTA             GPIOA
#define UN_USED_PIN4             GPIO_Pin_4
#define UN_USED_PIN5             GPIO_Pin_5
#define UN_USED_PIN6             GPIO_Pin_6
#define UN_USED_PIN7             GPIO_Pin_7
#define UN_USED_PIN12            GPIO_Pin_12
#define UN_USED_PIN13            GPIO_Pin_13


#define UN_USED_PORTB            GPIOB
#define UN_USED_PIN2             GPIO_Pin_2
#define UN_USED_PIN3             GPIO_Pin_3


#define GPIO_SetBits(Port, PIN) 		GPIOBToF_SetBits(Port, PIN)
#define GPIO_ResetBits(Port, PIN)	 	GPIOBToF_ResetBits(Port, PIN)
#define GPIOA_SetBits(Port, PIN) 		GPIOA_SetBits(Port, PIN)
#define GPIOA_ResetBits(Port, PIN)	 	GPIOA_ResetBits(Port, PIN) 

#define GPIO_GetBit(Port, PIN)                  GPIOBToF_ReadInputDataBit(Port, PIN)         
#define GPIOA_GetBit(Port, PIN)	                GPIOA_ReadInputDataBit(Port, PIN)   

#define GPIO_ToggleBits(Port, PIN) 		
#define RS485_PORT_OUT          GPIOA
#define RS485_PIN               GPIO_Pin_7






#define RF_CTL_PORT    GPIOE
#define RF_CTL1_PIN    GPIO_Pin_14
#define RF_CTL2_PIN    GPIO_Pin_13
#ifdef MTR_THREE_PH
#define RF_RX_PORT    GPIOB //uart2
#define MCU_RX_RF_RX    GPIO_Pin_4
#define RF_TX_PORT    GPIOA
#define MCU_TX_RF_TX    GPIO_Pin_14
#endif
#define CALIB_JUMBER_PORT  GPIOA
#define CALIB_JUMBER_PIN   GPIO_Pin_2

#define RELAY_PORT        GPIOE
#define RELAY_CONNECT     GPIO_Pin_8//relay close
#define RELAY_DISCONNECT  GPIO_Pin_9/// relay open

#ifndef MTR_THREE_PH
#define CF_REACTIVE_PORT         GPIOB
#define CF_REACTIVE_PIN          GPIO_Pin_0
#endif
/*
#ifdef MTR_THREE_PH
#define BUZZER_PORT      GPIOE
#define BUZZER_PIN       GPIO_Pin_15
#else*/
//#define BUZZER_PORT      GPIOB
//#define BUZZER_PIN       GPIO_Pin_6
//#endif

#define LED_PORT         GPIOF
//#define LED_ERROR_PIN    GPIO_Pin_1
//#define LED2_PIN         GPIO_Pin_0

#define LED_3_PORT       GPIOE
#define LED_3_PIN         GPIO_Pin_1

#define BAT_SENCE_PORT  GPIOE
#define BAT_SENCE_PIN  GPIO_Pin_6
/*
#define LED_REACTIVE_PORT       GPIOA
#define LED_REACTIVE_PIN    GPIO_Pin_4
*/

#define EEPROM_WP_PORT   GPIOB
#define EEPROM_WP_PIN    GPIO_Pin_15
#if defined MTR_THREE_PH || defined V94XX
#define FLASH_WP_PORT   GPIOC
#define FLASH_WP_PIN    GPIO_Pin_15
#else
#define FLASH_WP_PORT   GPIOB
#define FLASH_WP_PIN    GPIO_Pin_8
#endif

#define BACK_LIGHT_PORT   GPIOE
#define BACK_LIGHT_PIN    GPIO_Pin_4
#ifdef MTR_THREE_PH
#define V9203_CS_PORT   V9203_PORT
#define RF_CTL_PORT    GPIOE
#define V9203_PORT      GPIOB
#endif

#define VDCIN_PORT    GPIOE// power fail
#define VDCIN_PIN     GPIO_Pin_5

#define COM_PORT      GPIOD
#define COM_0_PIN     GPIO_Pin_0
#define COM_1_PIN     GPIO_Pin_1
#define COM_2_PIN     GPIO_Pin_2
#define COM_3_PIN     GPIO_Pin_3
#define COM_4_PIN     GPIO_Pin_4
#define COM_5_PIN     GPIO_Pin_5
#define COM_6_PIN     GPIO_Pin_6
#define COM_7_PIN     GPIO_Pin_7
#ifdef MTR_THREE_PH
#define SEG_PART_C_PORT   GPIOC
//#define SEG_11_PIN     GPIO_Pin_0
//#define SEG_12_PIN     GPIO_Pin_1
//#define SEG_13_PIN     GPIO_Pin_2
//#define SEG_14_PIN     GPIO_Pin_3
//#define SEG_15_PIN     GPIO_Pin_4
//#define SEG_16_PIN     GPIO_Pin_5
//#define SEG_17_PIN     GPIO_Pin_6
//#define SEG_18_PIN     GPIO_Pin_7
//#define SEG_19_PIN     GPIO_Pin_8
//#define SEG_20_PIN     GPIO_Pin_9
//#define SEG_21_PIN     GPIO_Pin_10
//#define SEG_22_PIN     GPIO_Pin_11
//#define SEG_23_PIN     GPIO_Pin_12

#define SEG_PART_A_PORT   GPIOA
//#define SEG_10_PIN     GPIO_Pin_15
//#define SEG_13_PIN     GPIO_Pin_14

#define SEG_PART_B_PORT   GPIOB
//#define SEG_12_PIN     GPIO_Pin_4
//#define SEG_14_PIN     GPIO_Pin_5
//#define SEG_9_PIN     GPIO_Pin_5
//#define SEG_24_PIN     GPIO_Pin_0

#define SEG_PART_D_PORT   GPIOD
#define SEG_0_PIN     GPIO_Pin_8
#define SEG_1_PIN      GPIO_Pin_10

#define SEG_4_PIN     GPIO_Pin_11
#define SEG_5_PIN     GPIO_Pin_12
#define SEG_6_PIN      GPIO_Pin_13
#define SEG_7_PIN      GPIO_Pin_14
#define SEG_8_PIN      GPIO_Pin_15

#define SEG_PART_E_PORT   GPIOE
#define SEG_2_PIN     GPIO_Pin_7
#define SEG_3_PIN     GPIO_Pin_15
#else
#define SEG_PART_C_PORT   GPIOC
//#define SEG_11_PIN     GPIO_Pin_4
//#define SEG_12_PIN     GPIO_Pin_5
//#define SEG_13_PIN     GPIO_Pin_6
//#define SEG_14_PIN     GPIO_Pin_7
//#define SEG_15_PIN     GPIO_Pin_8
//#define SEG_16_PIN     GPIO_Pin_9
//#define SEG_17_PIN     GPIO_Pin_10
//#define SEG_18_PIN     GPIO_Pin_11
//#define SEG_19_PIN     GPIO_Pin_12
//#define SEG_20_PIN     GPIO_Pin_13
//#define SEG_21_PIN     GPIO_Pin_14
//#define SEG_22_PIN     GPIO_Pin_15

#define SEG_PART_A_PORT   GPIOA

#define SEG_PART_B_PORT   GPIOB

#define SEG_PART_D_PORT   GPIOD
#define SEG_2_PIN     GPIO_Pin_8
#define SEG_3_PIN     GPIO_Pin_10
#define SEG_6_PIN     GPIO_Pin_11
#define SEG_7_PIN     GPIO_Pin_12
#define SEG_8_PIN     GPIO_Pin_13
//#define SEG_9_PIN     GPIO_Pin_14
//#define SEG_10_PIN     GPIO_Pin_15

#define SEG_PART_E_PORT   GPIOE
#define SEG_0_PIN     GPIO_Pin_2
#define SEG_1_PIN     GPIO_Pin_3
#define SEG_4_PIN     GPIO_Pin_15//GPIO_Pin_6
#define SEG_5_PIN     GPIO_Pin_7
//#define SEG_23_PIN     GPIO_Pin_10
//#define SEG_24_PIN     GPIO_Pin_11
#define SEG_PART_F_PORT   GPIOF
#endif
#define I2C_PORT        GPIOB

#define I2C_DTA_PIN     GPIO_Pin_14
#define I2C_CLK_PIN     GPIO_Pin_13

#ifdef V94XX
#define I2C_EXTRA_PORT   		   S_PORT_B
#define I2C_EXTRA_PIN    		   S_GPIO_Pin_9
#else
#define I2C_EXTRA_PORT   		   S_PORT_E
#define I2C_EXTRA_PIN    		   S_GPIO_Pin_12
#endif

#define SW_PORT                  GPIOA
#define SW_SCROLL_UP_PIN         GPIO_Pin_6
#define SW_SCROLL_DOWN_PIN       GPIO_Pin_4
#define MD_SW_PIN                GPIO_Pin_3
#define MAG_SW_PIN               GPIO_Pin_8
#ifdef SPAIN_BOARD
#define TELT_SW_PIN              GPIO_Pin_10
#define TERMINAL_SW_PIN          GPIO_Pin_9
#else
#define TELT_SW_PIN              GPIO_Pin_9
#define TERMINAL_SW_PIN          GPIO_Pin_10
#endif



     /****************ENCLOSER Section******************/
#if defined(MTR_THREE_PH) && !defined(EM370_BOARD)
#define ENCLOSER_COVER_PORT           S_PORT_E
#define ENCLOSER_COVER_PIN           S_GPIO_Pin_0
#define ENCLOSER_SW_PORT              S_PORT_B
#define ENCLOSER_SW_PIN               S_GPIO_Pin_3
#endif
#if defined(MTR_THREE_PH) && defined(EM370_BOARD)
#define ENCLOSER_COVER_PORT           S_PORT_A
#define ENCLOSER_COVER_PIN           S_GPIO_Pin_11
#define ENCLOSER_SW_PORT              S_PORT_B
#define ENCLOSER_SW_PIN               S_GPIO_Pin_3
#endif

// c14 c15 must be high to not measusr the battery and 0 andwait 100ms to measure 
#define Security_Chip_ENABLE_PORT       S_PORT_C//IRQ_FCS_PORT
#define Security_Chip_ENABLE_PIN        S_GPIO_Pin_10

#ifdef MTR_THREE_PH
#define RFID_MODULE_ENABLE_PORT       S_PORT_D //IRQ_FCS_PORT
#define RFID_MODULE_ENABLE_PIN        S_GPIO_Pin_9
#else
#ifdef V94XX
#define RFID_MODULE_ENABLE_PORT       S_PORT_C//IRQ_FCS_PORT
#define RFID_MODULE_ENABLE_PIN        S_GPIO_Pin_9
#else 
#define RFID_MODULE_ENABLE_PORT       S_PORT_D//IRQ_FCS_PORT
#define RFID_MODULE_ENABLE_PIN        S_GPIO_Pin_9
#endif

#endif
#ifdef MTR_THREE_PH
#define V9203_MISO_PORT           GPIOB
#define V9203_MISO_PIN           GPIO_Pin_11
#define V9203_MOSI_PORT           GPIOB
#define V9203_MOSI_PIN  GPIO_Pin_12
#define V9203_CS_PIN    GPIO_Pin_9
#define V9203_CLK_PIN   GPIO_Pin_10
#endif
#define MTR_IRQ_PORT             GPIOA
#define MTR_IRQ_PIN              GPIO_Pin_11


#define MTR_SLEEP_PORT             GPIOB
#define MTR_SLEEP_PIN              GPIO_Pin_8

#define UN_USED_PORTA             GPIOA
#define UN_USED_PORTB             GPIOB

#define UN_USED_PORTE            GPIOE
#define UN_USED_PIN0             GPIO_Pin_0
#define UN_USED_PIN1             GPIO_Pin_1
#ifdef MTR_THREE_PH
#define UN_USED_PIN2             GPIO_Pin_2
#define UN_USED_PIN3             GPIO_Pin_3
#define UN_USED_PIN11            GPIO_Pin_11
#define UN_USED_PIN10            GPIO_Pin_10

#define UN_USED_PORTC            GPIOC
#define UN_USED_PIN15             GPIO_Pin_15
#define UN_USED_PIN14             GPIO_Pin_14
#define UN_USED_PIN13             GPIO_Pin_13
#endif

#define UN_USED_PORTD             GPIOD
#ifdef MTR_THREE_PH
#define UN_USED_PIN10             GPIO_Pin_10
#endif
#define UN_USED_PIN8              GPIO_Pin_8
#define UN_USED_PIN9              GPIO_Pin_9

#ifdef MTR_SINGLE_PH
#define UN_USED_PIN4             GPIO_Pin_4
#define UN_USED_PIN5             GPIO_Pin_5
#define UN_USED_PIN6             GPIO_Pin_6
#define UN_USED_PIN7             GPIO_Pin_7
#define UN_USED_PIN12            GPIO_Pin_12
#define UN_USED_PIN13            GPIO_Pin_13
#endif
#ifdef MTR_THREE_PH
#define UN_USED_PORTA             GPIOA
#define UN_USED_PIN4             GPIO_Pin_4
#define UN_USED_PIN5             GPIO_Pin_5
#define UN_USED_PIN6             GPIO_Pin_6
#define UN_USED_PIN7             GPIO_Pin_7
#define UN_USED_PIN12            GPIO_Pin_12
#define UN_USED_PIN13            GPIO_Pin_13


#define UN_USED_PORTB            GPIOB
#define UN_USED_PIN2             GPIO_Pin_2
#define UN_USED_PIN3             GPIO_Pin_3
#endif
#ifdef GPRS_FEATURE
#define GPRS_PORT   GPIOB
#ifdef MTR_THREE_PH 
#define GPRS_POWER_PIN  GPIO_Pin_3///////cmntcmntcmnt es2al eslam
#else
#define GPRS_POWER_PIN  GPIO_Pin_0
#endif
#endif
#define GPIO_SetBits(Port, PIN) 		GPIOBToF_SetBits(Port, PIN)
#define GPIO_ResetBits(Port, PIN)	 	GPIOBToF_ResetBits(Port, PIN)
#define GPIOA_SetBits(Port, PIN) 		GPIOA_SetBits(Port, PIN)
#define GPIOA_ResetBits(Port, PIN)	 	GPIOA_ResetBits(Port, PIN) 

#define GPIO_GetBit(Port, PIN)                  GPIOBToF_ReadInputDataBit(Port, PIN)         
#define GPIOA_GetBit(Port, PIN)	                GPIOA_ReadInputDataBit(Port, PIN)   

//#define GPIO_ToggleBits(Port, PIN) 	       toggle_pin(Port, PIN)
#define RS485_PORT_OUT          GPIOA
#define RS485_PIN               GPIO_Pin_7
#ifndef MTR_THREE_PH
#define PLC_RESET_PORT          GPIOE
#define PLC_RESET_PIN           GPIO_Pin_15

#endif
#define MCU_RX_AMR_TX_PORT          GPIOA
#define MCU_RX_AMR_TX_PIN           GPIO_Pin_12
#define MCU_TX_AMR_RX_PORT          GPIOB
#define MCU_TX_AMR_RX_PIN           GPIO_Pin_2

#define MCU_RX_OP_TXD_PORT          GPIOB
#define MCU_RX_OP_TXD_PIN           GPIO_Pin_1
#define MCU_RX_OP_RXD_PORT          GPIOB
#define MCU_RX_OP_RXD_PIN           GPIO_Pin_7

#endif
