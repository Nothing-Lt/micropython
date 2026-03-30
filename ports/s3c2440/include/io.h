#ifndef _IO_H_
#define _IO_H_

#include <stdint.h>

uint8_t inline read8(unsigned long a)
{
    return *((volatile uint8_t*)a);
}

void inline write8(uint8_t v, unsigned long a)
{
    volatile uint8_t *p = (volatile uint8_t*)a;
    *p = v;
}

uint32_t inline read32(unsigned long a)
{
    return *(volatile uint32_t*)a;
}

void inline write32(uint32_t v, unsigned long a)
{
    volatile uint32_t *p = (volatile uint32_t*)a;
    *p = v;
}

#endif
