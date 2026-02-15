#include "Flash.h"
#include "V94XX_FLASH.h"

#include "GPIO_Interface.h"
#include "basic_srv.h"

#include "loader.h"

/* include stub header */
#include "keypad.h"

#include <stdint.h>
#include <stdbool.h>

/* =====================================================
   Script-generated module image
   ===================================================== */

const uint8_t module_data[] =
{
    0x4D, 0x4D, 0x30, 0x00, 0x9C, 0xE9, 0x04, 0x00,
    0x00, 0x00, 0x00, 0x00,

    0x01, 0x20, 0x70, 0x47,
    0x70, 0x47,
    0x80, 0xB5, 0xFF, 0xF7, 0xFA, 0xFF,
    0x00, 0x28, 0x01, 0xD1,
    0xFF, 0x20,
    0x00, 0xE0,
    0x01, 0x20,
    0x02, 0xBD,

    0x10, 0xB5,
    0xFF, 0xF7, 0xF4, 0xFF,
    0x04, 0x00,
    0x20, 0x00,
    0xC0, 0xB2,
    0xFF, 0x28,
    0xF8, 0xD0,
    0x20, 0x00,
    0xC0, 0xB2,
    0x10, 0xBD,

    0x00, 0x00,

    /* function table */
    0x01, 0xC0, 0x03, 0x00,
    0x05, 0xC0, 0x03, 0x00,
    0x07, 0xC0, 0x03, 0x00,
    0x19, 0xC0, 0x03, 0x00
};


#define MODULE_SIZE   sizeof(module_data)
#define MODULE_EXT_ADDR   0x000000


/* =====================================================
   Program module into external flash
   ===================================================== */

static void Program_Module_To_ExternalFlash(void)
{
    /* erase external flash sector */
    Flash_erase_sector_by_address(MODULE_EXT_ADDR);

    Delay_ms(10);

    /* write module image */
    FlashWrite(MODULE_EXT_ADDR,
               (uint8_t*)module_data,
               MODULE_SIZE);

    Delay_ms(10);
}


/* =====================================================
   MAIN
   ===================================================== */

int main(void)
{
    /* ---------------- System init ---------------- */

    S_CLK_Init(1);

    vMC_DriversInit();

    S_GpioInit_ALL_Modules();

    S_SPI1_INIT();

    Delay_ms(50);


    /* ---------------- Flash init ---------------- */

    /* Internal flash */
    FLASH_Init(FLASH_CSMODE_DISABLE);
    FLASH_CycleInit();

    /* External flash */
    if (FLASH_gInit() != NO_ERROR)
    {
        while(1);
    }


    /* ---------------- Loader init ---------------- */

    if (loader_init() != LOADER_OK)
    {
        while(1);
    }


    /* ---------------- Program module ---------------- */

    Program_Module_To_ExternalFlash();


    /* ---------------- Use module via stub ---------------- */

    /* Stub will automatically call loader */
    Keypad_Init();


    /* Example usage */
    while (1)
    {
        uint8_t key;

        key = Keypad_GetKey();

        Delay_ms(500);
    }

}
