/**
  ******************************************************************************
  * @file    V94XX_CORTEX.h 
  * @author  Application Team
  * @version V4.0.0
  * @date    2024-01-29
  * @brief   Cortex module driver.
  ******************************************************************************
  * @attention
  *
  ******************************************************************************
  */

#ifndef __V94XX_CORTEX_H
#define __V94XX_CORTEX_H
    
#include "config.h"
#ifdef V94XX


#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "V94XX.h"   


#define IS_CORTEX_NVIC_DEVICE_IRQ(IRQ)  ((IRQ) >= 0x00)
   
#define IS_CORTEX_NVIC_PREEMPTION_PRIORITY(PRIORITY)  ((PRIORITY) < 0x4)
   
/* Exported Functions ------------------------------------------------------- */
void     CORTEX_SetPriority_ClearPending_EnableIRQ(IRQn_Type IRQn, uint32_t Priority);
   
void     CORTEX_NVIC_EnableIRQ(IRQn_Type IRQn);
void     CORTEX_NVIC_DisableIRQ(IRQn_Type IRQn);
uint32_t CORTEX_NVIC_GetPendingIRQ(IRQn_Type IRQn);
void     CORTEX_NVIC_SetPendingIRQ(IRQn_Type IRQn);
void     CORTEX_NVIC_ClearPendingIRQ(IRQn_Type IRQn);
uint32_t CORTEX_NVIC_GetPriority(IRQn_Type IRQn);
void     CORTEX_NVIC_SetPriority(IRQn_Type IRQn, uint32_t Priority);
void     CORTEX_NVIC_SystemReset(void);
uint32_t CORTEX_SystemTick_Config(uint32_t TicksNum);

#ifdef __cplusplus
}
#endif

#endif /* __V94XX_CORTEX_H */


#endif

/*********************************** END OF FILE ******************************/
