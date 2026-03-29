/*
 * bootloader_module.c
 * ============================================================
 * Version 1 — all driver .c files compiled into this project.
 *
 * WHAT CHANGED FROM main.c:
 *   - int main() split into bootloader_run() + bootloader_jump_to_app()
 *   - __root + section attributes added so linker places them correctly
 *   - No startup code, no while(1), no watchdog at file scope
 *   - func_table added at bottom — the only new addition
 *   - Everything else inside the functions is IDENTICAL to main.c
 * ============================================================
 */

#include "Flash_app.h"
#include "gpio_drv.h"
#include "V94XX_GPIO.h"
#include "V94XX_PMU.h"
#include "lib_gpio.h"
#include "lib_pmu.h"
#include "lib_clk.h"
#include "soft_spi_drv.h"
#include "V94XX_FLASH.h"
#include "common.h"


/* These are defined in the firmware linker script — the module
   binary links against them at module build time. They resolve
   to the firmware's own variables for jump address storage.    */
extern pFunction Jump_To_Application;
extern uint32_t  JumpAddress;



/* ============================================================
   FUNCTION 0 — bootloader_run
   Corresponds 1:1 with original main() body up to JumpToApp().
   Called by stub when firmware needs OTA/bootload operation.
   ============================================================ */
__root __attribute__((section(".module_code")))
void bootloader_run(void)
{
    Delay_ms(50);
    __disable_irq();

    /* disable watchdog — identical to main.c */
    PMU->WDTPASS = 0xAA5555AA;
    PMU->WDTEN  &= ~PMU_WDTEN_WDTEN;
    PMU->WDTPASS = 0xAA5555AA;
    PMU->WDTEN  &= ~PMU_WDTEN_WDTEN;
    ANA->REG7 = 0;
    ANA->REGA = 0;
    clk_drv_init(1);

    /* GPIO init — identical to main.c */
    S_GpioInit_PIN(RFID_MODULE_ENABLE_PORT,
                   RFID_MODULE_ENABLE_PIN,
                   GPIO_Mode_OUTPUT_CMOS);

    S_GPIO_Set_Bits(I2C_EXTRA_PORT, I2C_EXTRA_PIN);
    S_GPIO_Set_Bits(I2C_PORT, I2C_DTA_PIN);
    S_GPIO_Set_Bits(I2C_PORT, I2C_CLK_PIN);

    S_GpioInit_PIN(Security_Chip_ENABLE_PORT,
                   Security_Chip_ENABLE_PIN,
                   S_GPIO_Mode_INPUT);

    S_GPIO_Set_Bits(RFID_MODULE_ENABLE_PORT, RFID_MODULE_ENABLE_PIN);
    Delay_ms(50);
    S_GPIO_Clear_Bits(RFID_MODULE_ENABLE_PORT, RFID_MODULE_ENABLE_PIN);

    S_GpioInit_PIN(I2C_EXTRA_PORT,
                   I2C_EXTRA_PIN,
                   GPIO_Mode_OUTPUT_CMOS);

    I2C_Cmd(DISABLE);

    S_GpioInit_PIN(I2C_PORT,
                   (I2C_DTA_PIN | I2C_CLK_PIN),
                   GPIO_Mode_OUTPUT_CMOS);

    S_GPIO_Set_Bits(I2C_EXTRA_PORT, I2C_EXTRA_PIN);
    Delay_ms(50);
    S_GPIO_Clear_Bits(I2C_EXTRA_PORT, I2C_EXTRA_PIN);

    S_GPIO_Set_Bits(I2C_PORT, I2C_DTA_PIN);
    S_GPIO_Set_Bits(I2C_PORT, I2C_CLK_PIN);
    Delay_ms(50);
    S_GPIO_Clear_Bits(I2C_PORT, I2C_DTA_PIN);
    S_GPIO_Clear_Bits(I2C_PORT, I2C_CLK_PIN);
    Delay_ms(50);
    S_GPIO_Set_Bits(I2C_PORT, I2C_DTA_PIN);
    S_GPIO_Set_Bits(I2C_PORT, I2C_CLK_PIN);

    S_GpioInit_PIN(SOFTSPI_CS_PORT,
                   SOFTSPI_CS_PIN,
                   S_GPIO_Mode_OUTPUT_CMOS);
    S_GPIO_Clear_Bits(SOFTSPI_CS_PORT, SOFTSPI_CS_PIN);
    S_GPIO_Set_Bits(SOFTSPI_CS_PORT,  SOFTSPI_CS_PIN);

    /* unlock internal flash — identical to main.c */
    FLASH->PASS = 0x55AAAA55;

    if (!PMU_GetPowerStatus(PMU_PWRSTS_VDCINDROP))
    {
        FLASH_gInit();        /* init external flash (void return) */
        Flash_app_task();     /* perform OTA update logic          */
        RTC_init();
    }

    /*
     * NOTE: bootloader_run does NOT call JumpToApp here.
     * Jump is a separate exported function (index 1).
     * Firmware calls them in sequence:
     *   bootloader_run_stub()      → updates firmware if needed
     *   bootloader_jump_to_app_stub() → jumps to application
     */
}

/* ============================================================
   FUNCTION 1 — bootloader_jump_to_app
   Identical to JumpToApp() in original main.c.
   Called by stub after bootloader_run completes.
   ============================================================ */
__root __attribute__((section(".module_code")))
void bootloader_jump_to_app(void)
{
    /*
     * Stack check: application vector table must be at
     * ApplicationAddress and stack pointer must be in SRAM range.
     * Identical condition to original JumpToApp().
     */
    if (((*(__IO uint32_t*)ApplicationAddress) & 0x2FFF80000U)
         == 0x20000000U)
    {
        JumpAddress = *(__IO uint32_t*)(ApplicationAddress + 4U);
        Jump_To_Application = (pFunction)JumpAddress;
        __set_MSP(*(__IO uint32_t*)ApplicationAddress);
        Jump_To_Application();   /* does not return */
    }
    else
    {
        /*
         * Application image invalid — set flag so next boot
         * loads previous known-good image, then reset.
         * Identical to original else branch in JumpToApp().
         */
        Flash_app_Set_Flag_to_load_Prv();
        NVIC_SystemReset();
    }
}

/* ============================================================
   FUNCTION TABLE
   Order MUST match stub indices:
     [0] bootloader_run         → stub_call(MODULE_BOOTLOADER, 0)
     [1] bootloader_jump_to_app → stub_call(MODULE_BOOTLOADER, 1)
   ============================================================ */
typedef struct { uint32_t addr; } func_entry_t;

__root __attribute__((section(".module_func_table")))
const func_entry_t module_func_table[] =
{
    { (uint32_t)bootloader_run        },   /* index 0 */
    { (uint32_t)bootloader_jump_to_app },  /* index 1 */
};