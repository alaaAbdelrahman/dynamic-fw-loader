#include "loader.h"
#include "V94XX_FLASH.h"
#include "Flash.h"
#include <string.h>

/*=========================================================
  PRIVATE DEFINITIONS
=========================================================*/

#define MODULE_MAGIC   0x4D4D

/*=========================================================
  PRIVATE TYPES
=========================================================*/

typedef struct
{
    module_id_t current;
    uint8_t func_count;
    void* funcs[MAX_FUNCTIONS];
} loader_state_t;

/*=========================================================
  PRIVATE STATE
=========================================================*/

static loader_state_t g_loader =
{
    .current = MODULE_COUNT,
    .func_count = 0
};

static const uint32_t g_module_addresses[MODULE_COUNT] =
{
    ADDR_MODULE_KEYPAD,
    ADDR_MODULE_DISPLAY,
    ADDR_MODULE_PRINTER
};

static uint32_t g_total_loads = 0;

/* Static buffers (no heap) */
static uint8_t g_chunk_buffer[EXTERNAL_FLASH_PAGE_SIZE];
static uint32_t g_func_addresses[MAX_FUNCTIONS];

/*=========================================================
  CRC16
=========================================================*/

static uint16_t crc16_update(uint16_t crc, const uint8_t* data, uint32_t length)
{
    while (length--)
    {
        crc ^= (uint16_t)(*data++) << 8;

        for (uint8_t i = 0; i < 8; i++)
        {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }

    return crc;
}

/*=========================================================
  ADDRESS CONVERSION (LSB first for your driver)
=========================================================*/

static void convert_address(uint8_t* out, uint32_t addr)
{
    out[0] = (uint8_t)(addr);
    out[1] = (uint8_t)(addr >> 8);
    out[2] = (uint8_t)(addr >> 16);
}

/*=========================================================
  EXTERNAL FLASH READ
=========================================================*/

static loader_status_t ext_flash_read(uint32_t addr,
                                      uint8_t* buffer,
                                      uint32_t length)
{
    uint8_t a[3];

   // convert_address(a, addr);

  //  if (FLASH_gReadPage(a, buffer, length) == NO_ERROR)
    //    return LOADER_OK;
    if (FlashRead(addr, buffer, length) != NO_ERROR)
        return LOADER_ERR_FLASH_READ;

    return LOADER_OK;

}

/*=========================================================
  INTERNAL FLASH ERASE
=========================================================*/

static loader_status_t int_flash_erase(uint32_t addr)
{
    __disable_irq();

    FLASH_SectorErase(addr);

    __enable_irq();

    volatile uint8_t* p = (volatile uint8_t*)addr;

    for (uint32_t i = 0; i < INTERNAL_FLASH_PAGE_SIZE; i++)
    {
        if (p[i] != 0xFF)
            return LOADER_ERR_FLASH_WRITE;
    }

    return LOADER_OK;
}

/*=========================================================
  INTERNAL FLASH WRITE
=========================================================*/

static loader_status_t int_flash_write(uint32_t addr,
                                       const uint8_t* data,
                                       uint32_t length)
{
    __disable_irq();

    FLASH_ProgramByte(addr, (uint8_t*)data, length);

    __enable_irq();

    while (FLASH_GetWriteStatus() == FLASH_WSTA_BUSY);

    volatile uint8_t* p = (volatile uint8_t*)addr;

    for (uint32_t i = 0; i < length; i++)
    {
        if (p[i] != data[i])
            return LOADER_ERR_FLASH_WRITE;
    }

    return LOADER_OK;
}

/*=========================================================
  INIT
=========================================================*/

loader_status_t loader_init(void)
{
   // FLASH_Init(FLASH_CSMODE_DISABLE);

   // FLASH_CycleInit();

   /* if (FLASH_gInit() != 1)
        return LOADER_ERR_FLASH_READ;*/

    g_loader.current = MODULE_COUNT;

    g_loader.func_count = 0;

    memset(g_loader.funcs, 0, sizeof(g_loader.funcs));

    g_total_loads = 0;

    return LOADER_OK;
}

/*=========================================================
  LOAD MODULE
=========================================================*/

loader_status_t loader_load_module(module_id_t id)
{
    if (id >= MODULE_COUNT)
        return LOADER_ERR_INVALID_MODULE;

    if (g_loader.current == id)
        return LOADER_OK;

    uint32_t base = g_module_addresses[id];

    module_header_t header;

    if (ext_flash_read(base,
                       (uint8_t*)&header,
                       sizeof(header)) != LOADER_OK)
        return LOADER_ERR_FLASH_READ;

    if (header.magic != MODULE_MAGIC)
        return LOADER_ERR_BAD_MAGIC;

    if (header.module_id != id)
        return LOADER_ERR_INVALID_MODULE;

    if (header.code_size == 0 ||
        header.code_size > MODULE_MAX_SIZE)
        return LOADER_ERR_TOO_LARGE;

    if (header.func_count > MAX_FUNCTIONS)
        return LOADER_ERR_INVALID_MODULE;

    /* erase internal flash */

    uint32_t pages =
        (header.code_size + INTERNAL_FLASH_PAGE_SIZE - 1)
        / INTERNAL_FLASH_PAGE_SIZE;

    for (uint32_t i = 0; i < pages; i++)
    {
        loader_status_t s =
            int_flash_erase(MODULE_EXEC_BUFFER +
                            i * INTERNAL_FLASH_PAGE_SIZE);

        if (s != LOADER_OK)
            return s;
    }

    /* copy code */

    uint32_t copied = 0;

    uint32_t code_addr = base + sizeof(header);

    uint16_t crc = 0xFFFF;

    while (copied < header.code_size)
    {
        uint32_t chunk =
            (header.code_size - copied > EXTERNAL_FLASH_PAGE_SIZE)
            ? EXTERNAL_FLASH_PAGE_SIZE
            : header.code_size - copied;

        if (ext_flash_read(code_addr + copied,
                           g_chunk_buffer,
                           chunk) != LOADER_OK)
            return LOADER_ERR_FLASH_READ;

        crc = crc16_update(crc, g_chunk_buffer, chunk);

        loader_status_t s =
            int_flash_write(MODULE_EXEC_BUFFER + copied,
                            g_chunk_buffer,
                            chunk);

        if (s != LOADER_OK)
            return s;

        copied += chunk;
    }

   // if (crc != header.crc16)
      //  return LOADER_ERR_CRC_FAIL;


   /* ---------- Read function table safely ---------- */

//uint32_t table_addr =
//    base + sizeof(module_header_t) + header.code_size;
    
    uint32_t table_addr =60;
    

uint8_t table_buf[MAX_FUNCTIONS * 4];

for (uint32_t i = 0; i < header.func_count * 4; i++)
{
    if (FlashRead(table_addr + i, &table_buf[i], 1) != NO_ERROR)
        return LOADER_ERR_FLASH_READ;
}
/* ---------- Build function pointer table ---------- */

for (uint8_t i = 0; i < header.func_count; i++)
{
    uint32_t addr =
        ((uint32_t)table_buf[i*4 + 0]) |
        ((uint32_t)table_buf[i*4 + 1] << 8) |
        ((uint32_t)table_buf[i*4 + 2] << 16) |
        ((uint32_t)table_buf[i*4 + 3] << 24);

    if (addr < MODULE_EXEC_BUFFER ||
        addr >= MODULE_EXEC_BUFFER + MODULE_MAX_SIZE)
        return LOADER_ERR_INVALID_MODULE;

    addr |= 1U;

    g_loader.funcs[i] = (void*)addr;
}
     g_loader.current = id;

    g_loader.func_count = header.func_count;

    g_total_loads++;

    return LOADER_OK;
}

/*=========================================================
  UNLOAD
=========================================================*/

loader_status_t loader_unload_current(void)
{
    memset(g_loader.funcs, 0, sizeof(g_loader.funcs));

    g_loader.current = MODULE_COUNT;

    g_loader.func_count = 0;

    return LOADER_OK;
}

/*=========================================================
  GET FUNCTION
=========================================================*/

void* loader_get_function(module_id_t id,
                          uint16_t func_id)
{
    if (g_loader.current != id)
        return NULL;

    if (func_id >= g_loader.func_count)
        return NULL;

    return g_loader.funcs[func_id];
}

/*=========================================================
  STATE
=========================================================*/

bool loader_is_loaded(module_id_t id)
{
    return (g_loader.current == id);
}

module_id_t loader_get_current_module(void)
{
    return g_loader.current;
}

void loader_get_stats(uint32_t* total_loads,
                      module_id_t* current_module)
{
    if (total_loads)
        *total_loads = g_total_loads;

    if (current_module)
        *current_module = g_loader.current;
}
