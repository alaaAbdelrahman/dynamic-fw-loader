
/**
  ******************************************************************************
  * @file    system_target.c 
  * @author  Application Team
  * @version V4.0.0
  * @date    2024-01-29
  * @brief   system source file.
  ******************************************************************************
  * @attention
  *
  ******************************************************************************
  */
#ifndef __SYSTEM_TARGET_H
#define __SYSTEM_TARGET_H

#include "config.h"
#include "System_V94XX.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "type_def.h"

#define NVR_REGINFOCOUNT1        (0x40000)
#define NVR_REGINFOBAKOFFSET     (0x100)

/* ########################### System Configuration ######################### */         

extern void SystemInit(void);
extern void SystemUpdate(void);

#ifdef USE_TARGET_DRIVER
    #include "V94XX_Conf.h"
#endif /* USE_TARGET_DRIVER */

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEM_TARGET_H */

/*********************************** END OF FILE ******************************/
