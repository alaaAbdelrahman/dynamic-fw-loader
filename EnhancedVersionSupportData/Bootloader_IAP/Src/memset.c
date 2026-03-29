/*
 * module_mem.c
 * Provides memset/memcpy/memcmp AND the AEABI helper names
 * the ARM compiler emits when library is disabled.
 */
#include <stddef.h>

void* memset(void* dst, int val, size_t len)
{
    unsigned char* p = (unsigned char*)dst;
    while (len--)
        *p++ = (unsigned char)val;
    return dst;
}

void* memcpy(void* dst, const void* src, size_t len)
{
    unsigned char*       d = (unsigned char*)dst;
    const unsigned char* s = (const unsigned char*)src;
    while (len--)
        *d++ = *s++;
    return dst;
}

int memcmp(const void* a, const void* b, size_t len)
{
    const unsigned char* pa = (const unsigned char*)a;
    const unsigned char* pb = (const unsigned char*)b;
    while (len--)
    {
        if (*pa != *pb)
            return (int)*pa - (int)*pb;
        pa++; pb++;
    }
    return 0;
}

/* AEABI aliases — ARM compiler calls these instead of memcpy/memset
   when data is 4-byte aligned. Must have identical signatures.      */
