#include "stub_engine.h"
#include "loader.h"

void bootloader_run_stub(void)
{
    stub_call(MODULE_BOOTLOADER, 0);   /* index 0 = bootloader_run */
}

void bootloader_jump_to_app_stub(void)
{
    stub_call(MODULE_BOOTLOADER, 1);   /* index 1 = bootloader_jump_to_app */
}