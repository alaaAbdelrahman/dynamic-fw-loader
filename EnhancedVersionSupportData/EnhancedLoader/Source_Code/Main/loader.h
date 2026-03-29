#ifndef LOADER_H
#define LOADER_H

#include <stdint.h>
#include <stdbool.h>

/* ================= CONFIG ================= */

#define MAX_FUNCTIONS              16
#define MODULE_RAM_SIZE            1024
#define MODULE_MAX_SIZE            4096

#define EXTERNAL_FLASH_PAGE_SIZE   256
#define INTERNAL_FLASH_SECTOR_SIZE 512

#define MODULE_EXEC_BUFFER         0x20002000UL   /* adjust for your MCU */

/* Example module addresses (external flash) */
#define ADDR_MODULE_KEYPAD         (0x00000000UL)
#define ADDR_MODULE_DISPLAY        (0x00010000UL)
#define ADDR_MODULE_PRINTER        (0x00020000UL)
#define ADDR_MODULE_BOOTLOADER     (0x00030000UL)

/* Magic number for validation */
#define MODULE_MAGIC               0x4D4F4455UL   /* 'MODU' */

/* ================= TYPES ================= */

typedef enum {
    MODULE_KEYPAD = 0,
    MODULE_DISPLAY,
    MODULE_PRINTER,
    MODULE_BOOTLOADER,
    MODULE_COUNT
} module_id_t;

/* Loader status */
typedef enum {
    LOADER_OK = 0,
    LOADER_ERR_INVALID_MODULE,
    LOADER_ERR_FLASH_READ,
    LOADER_ERR_FLASH_WRITE,
    LOADER_ERR_BAD_MAGIC,
    LOADER_ERR_TOO_LARGE,
    LOADER_ERR_RAM_TOO_LARGE,
    LOADER_ERR_GOT_INVALID,
    LOADER_ERR_CRC_FAIL
} loader_status_t;

/* ================= MODULE HEADER ================= */
/*
 * This MUST match exactly what your module generator produces
 */
typedef struct {
    uint32_t magic;
    uint8_t  module_id;
    uint8_t  func_count;
    uint16_t reserved;

    uint32_t code_size;
    uint32_t data_size;
    uint32_t bss_size;

    uint32_t got_offset;
    uint16_t got_count;
    uint16_t data_var_count;

    uint16_t crc16;
} module_header_t;

/* ================= API ================= */

loader_status_t loader_init(void);

loader_status_t loader_load_module(module_id_t id);

loader_status_t loader_unload_current(void);

void* loader_get_function(module_id_t id, uint16_t func_id);

bool loader_is_loaded(module_id_t id);

module_id_t loader_get_current_module(void);

void loader_get_stats(uint32_t* total_loads,
                      module_id_t* current_module);

#endif /* LOADER_H */