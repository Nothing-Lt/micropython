#include <stdio.h>
#include "io.h"

#define SRCPND          (0x4A000000)
#define INTMOD          (0x4A000004)
#define INTMSK          (0x4A000008)
#define INTPND          (0x4A000010)
#define INTOFFSET       (0x4A000014)
#define EINTPEND        (0x560000a8)

#define BIT_ALLMSK		(0xffffffff)

void (*isr_handle_array[50])(void);

void dummy_isr(void)
{
    printf("dummy_isr\n\r");
    while(1);
}

void init_irq(void)
{
    int i = 0;
    for (i = 0; i < sizeof(isr_handle_array) / sizeof(isr_handle_array[0]); i++)
    {
        isr_handle_array[i] = dummy_isr;
    }
    write32(0, INTMOD);
    write32(BIT_ALLMSK, INTMSK);
}

void irq_handle(void)
{
    unsigned long oft = read32(INTOFFSET);

    if (oft == 4)
        write32(1 << 7, EINTPEND);

    write32(1 << oft, SRCPND);
    write32(read32(INTPND), INTPND);

    isr_handle_array[oft]();
}

