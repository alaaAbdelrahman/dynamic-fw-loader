/*
 * loader.c — corrected for real V94XX driver signatures:
 *
 *   FLASH_gEraseSector_ByIndex(uint16_t sector_number) — 1 param
 *   FLASH_gInit(void) — returns void
 *   FLASH_gRead_ByIndex(byte_idx, page_idx, sector, buf, len) — ext read
 *   FLASH_ProgramByte(addr, buf, len) — returns void
 *   FLASH_SectorErase(uint32_t addr) — raw address, returns void
 */

#include "loader.h"
#include "V94XX_FLASH.h"
#include "Flash.h"
#include <string.h>

/* ---- private state (unchanged from previous version) ---- */
typedef struct {
    module_id_t current;
    uint8_t     func_count;
    void*       funcs[MAX_FUNCTIONS];
} loader_state_t;

static loader_state_t g_loader = { .current = MODULE_COUNT, .func_count = 0 };

static const uint32_t g_module_addresses[MODULE_COUNT] = {
    ADDR_MODULE_KEYPAD,
    ADDR_MODULE_DISPLAY,
    ADDR_MODULE_PRINTER,
    ADDR_MODULE_BOOTLOADER,
};

static uint32_t g_total_loads = 0;
static uint8_t  g_chunk_buffer[EXTERNAL_FLASH_PAGE_SIZE];
static uint8_t  g_module_ram[MODULE_RAM_SIZE];

/* ---- CRC16-CCITT (unchanged) ---- */
static uint16_t crc16_update(uint16_t crc, const uint8_t* d, uint32_t n)
{
    while (n--)
    {
        crc ^= (uint16_t)(*d++) << 8;
        for (uint8_t i = 0; i < 8; i++)
            crc = (crc & 0x8000U)
                  ? (uint16_t)((crc << 1U) ^ 0x1021U)
                  : (uint16_t)(crc << 1U);
    }
    return crc;
}

/* ============================================================
   EXTERNAL FLASH READ
   Uses FLASH_gRead_ByIndex — the real indexed API from Flash.c.

   FLASH_gRead_ByIndex(byte_index, page_index, sector, buf, len)
     byte_index  : 0..255  byte within a page
     page_index  : 0..15   page within a sector
     sector      : 0..4095 sector number
     len         : uint16_t

   We convert our linear address into these three components.
   Module address is stored in g_module_addresses[] as a
   sector-based address: sector_number * 4096 bytes per sector.
   ============================================================ */
static loader_status_t ext_flash_read(uint32_t  linear_addr,
                                       uint8_t*  buf,
                                       uint32_t  len)
{
    if (len > 0xFFFFU || len == 0U)
        return LOADER_ERR_FLASH_READ;

    /*
     * Convert linear byte address to (sector, page, byte) triple.
     * External flash: sector=4096B, page=256B, 16 pages per sector.
     */
    uint32_t sector     = linear_addr / 4096U;
    uint32_t within_sec = linear_addr % 4096U;
    uint8_t  page_idx   = (uint8_t)(within_sec / 256U);
    uint8_t  byte_idx   = (uint8_t)(within_sec % 256U);

    if (FLASH_gRead_ByIndex(byte_idx, page_idx,
                             (uint16_t)sector,
                             buf,
                             (uint16_t)len) != NO_ERROR)
        return LOADER_ERR_FLASH_READ;

    return LOADER_OK;
}

/* ============================================================
   INTERNAL FLASH ERASE
   FLASH_SectorErase(uint32_t SectorAddr) — raw byte address.
   V94XX sector = 512 bytes.
   Verify all 512 bytes == 0xFF after erase.
   ============================================================ */
static loader_status_t int_flash_erase(uint32_t addr)
{
    __disable_irq();
    FLASH_SectorErase(addr);   /* blocks internally (polls SERASE) */
    __enable_irq();

    const volatile uint8_t* p = (const volatile uint8_t*)addr;
    for (uint32_t i = 0; i < INTERNAL_FLASH_SECTOR_SIZE; i++)
        if (p[i] != 0xFFU) return LOADER_ERR_FLASH_WRITE;

    return LOADER_OK;
}

/* ============================================================
   INTERNAL FLASH WRITE
   FLASH_ProgramByte — void return. Verify by read-back.
   DSB+ISB barriers before reading back.
   ============================================================ */
static loader_status_t int_flash_write(uint32_t       addr,
                                        const uint8_t* src,
                                        uint32_t       len)
{
    __disable_irq();
    FLASH_ProgramByte(addr, (uint8_t*)src, len);
    __enable_irq();

    /* poll STS as safety net */
    uint32_t guard = 100000UL;
    while (FLASH_GetWriteStatus() == FLASH_WSTA_BUSY && --guard);
    if (!guard) return LOADER_ERR_FLASH_WRITE;

    __DSB();
    __ISB();

    const volatile uint8_t* p = (const volatile uint8_t*)addr;
    for (uint32_t i = 0; i < len; i++)
        if (p[i] != src[i]) return LOADER_ERR_FLASH_WRITE;

    return LOADER_OK;
}

/* ============================================================
   loader_init
   ============================================================ */
loader_status_t loader_init(void)
{
    g_loader.current    = MODULE_COUNT;
    g_loader.func_count = 0;
    memset(g_loader.funcs, 0, sizeof(g_loader.funcs));
    memset(g_module_ram,   0, MODULE_RAM_SIZE);
    g_total_loads = 0;
    return LOADER_OK;
}

/* ============================================================
   loader_load_module — 7-step PIC loader
   ============================================================ */
loader_status_t loader_load_module(module_id_t id)
{
    if (id >= MODULE_COUNT)          return LOADER_ERR_INVALID_MODULE;
    if (g_loader.current == id)      return LOADER_OK;   /* fast path */

    uint32_t base = g_module_addresses[id];

    /* --- Step 1: read + validate header --- */
    module_header_t hdr;
    if (ext_flash_read(base, (uint8_t*)&hdr,
                       (uint32_t)sizeof(module_header_t)) != LOADER_OK)
        return LOADER_ERR_FLASH_READ;

    if (hdr.magic      != MODULE_MAGIC)   return LOADER_ERR_BAD_MAGIC;
    if (hdr.reserved   != 0U)             return LOADER_ERR_BAD_MAGIC;
    if (hdr.module_id  != (uint8_t)id)    return LOADER_ERR_INVALID_MODULE;
    if (hdr.func_count == 0U ||
        hdr.func_count  > MAX_FUNCTIONS)  return LOADER_ERR_INVALID_MODULE;
    if (hdr.code_size  == 0U ||
        hdr.code_size   > MODULE_MAX_SIZE) return LOADER_ERR_TOO_LARGE;
    if ((hdr.data_size + hdr.bss_size) > MODULE_RAM_SIZE)
        return LOADER_ERR_RAM_TOO_LARGE;
    if (hdr.got_count > 0U) {
        if (hdr.got_offset >= hdr.code_size) return LOADER_ERR_GOT_INVALID;
        if (hdr.got_offset + (uint32_t)hdr.got_count * 4U > hdr.code_size)
            return LOADER_ERR_GOT_INVALID;
    }
    if (hdr.data_var_count > hdr.got_count) return LOADER_ERR_GOT_INVALID;

    /* --- Step 2: erase internal flash sectors --- */
    uint32_t sectors = (hdr.code_size + INTERNAL_FLASH_SECTOR_SIZE - 1U)
                       / INTERNAL_FLASH_SECTOR_SIZE;
    for (uint32_t i = 0; i < sectors; i++) {
        loader_status_t s =
            int_flash_erase(MODULE_EXEC_BUFFER + i * INTERNAL_FLASH_SECTOR_SIZE);
        if (s != LOADER_OK) return s;
    }

    /* --- Step 3: copy .text from ext flash to exec buffer + CRC --- */
    uint32_t code_base = base + (uint32_t)sizeof(module_header_t);
    uint32_t copied    = 0U;
    uint16_t crc       = 0xFFFFU;

    while (copied < hdr.code_size) {
        uint32_t chunk = hdr.code_size - copied;
        if (chunk > EXTERNAL_FLASH_PAGE_SIZE) chunk = EXTERNAL_FLASH_PAGE_SIZE;

        if (ext_flash_read(code_base + copied,
                           g_chunk_buffer, chunk) != LOADER_OK)
            return LOADER_ERR_FLASH_READ;

        crc = crc16_update(crc, g_chunk_buffer, chunk);

        loader_status_t s =
            int_flash_write(MODULE_EXEC_BUFFER + copied,
                            g_chunk_buffer, chunk);
        if (s != LOADER_OK) return s;

        copied += chunk;
    }

    if (crc != hdr.crc16) return LOADER_ERR_CRC_FAIL;

    /* --- Step 4: copy .data_init to module RAM --- */
    uint8_t* data_ptr = g_module_ram;
    uint8_t* bss_ptr  = g_module_ram + hdr.data_size;

    if (hdr.data_size > 0U) {
        uint32_t data_base   = code_base + hdr.code_size;
        uint32_t data_copied = 0U;
        while (data_copied < hdr.data_size) {
            uint32_t chunk = hdr.data_size - data_copied;
            if (chunk > EXTERNAL_FLASH_PAGE_SIZE) chunk = EXTERNAL_FLASH_PAGE_SIZE;
            if (ext_flash_read(data_base + data_copied,
                               g_chunk_buffer, chunk) != LOADER_OK)
                return LOADER_ERR_FLASH_READ;
            memcpy(data_ptr + data_copied, g_chunk_buffer, chunk);
            data_copied += chunk;
        }
    }

    /* --- Step 5: zero .bss --- */
    if (hdr.bss_size > 0U) memset(bss_ptr, 0, hdr.bss_size);

    /* --- Step 6: fill GOT slots --- */
    if (hdr.got_count > 0U) {
        uint32_t* got = (uint32_t*)(MODULE_EXEC_BUFFER + hdr.got_offset);
        for (uint16_t i = 0; i < hdr.got_count; i++) {
            uint32_t offset = got[i];
            got[i] = (i < hdr.data_var_count)
                     ? (uint32_t)(data_ptr + offset)
                     : (uint32_t)(bss_ptr  + offset);
        }
        __DSB(); __ISB();
    }

    /* --- Step 7: build function pointers from exec buffer --- */
    uint32_t ftable = MODULE_EXEC_BUFFER + hdr.code_size
                      - ((uint32_t)hdr.func_count * 4U);
    for (uint8_t i = 0; i < hdr.func_count; i++) {
        uint32_t addr = *(const volatile uint32_t*)(ftable + i * 4U);
        if (addr < MODULE_EXEC_BUFFER ||
            addr >= MODULE_EXEC_BUFFER + MODULE_MAX_SIZE)
            return LOADER_ERR_INVALID_MODULE;
        g_loader.funcs[i] = (void*)(addr | 1U);   /* Thumb bit */
    }

    g_loader.current    = id;
    g_loader.func_count = hdr.func_count;
    g_total_loads++;
    return LOADER_OK;
}

/* ---- remaining public functions (unchanged) ---- */
loader_status_t loader_unload_current(void)
{
    memset(g_loader.funcs, 0, sizeof(g_loader.funcs));
    memset(g_module_ram,   0, MODULE_RAM_SIZE);
    g_loader.current    = MODULE_COUNT;
    g_loader.func_count = 0;
    return LOADER_OK;
}

void* loader_get_function(module_id_t id, uint16_t func_id)
{
    if (g_loader.current != id)         return NULL;
    if (func_id >= g_loader.func_count) return NULL;
    return g_loader.funcs[func_id];
}

bool        loader_is_loaded(module_id_t id)  { return g_loader.current == id; }
module_id_t loader_get_current_module(void)   { return g_loader.current; }

void loader_get_stats(uint32_t* total_loads, module_id_t* current_module)
{
    if (total_loads)    *total_loads    = g_total_loads;
    if (current_module) *current_module = g_loader.current;
}