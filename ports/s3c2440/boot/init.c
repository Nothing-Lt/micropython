#include <stdint.h>
#include "io.h"

#define	MEM_CTL_BASE            (0x48000000)

#define INTMOD                  (0x4A000004)
#define INTMSK                  (0x4A000008)

#define	MPLLCON                 (0x4c000004)
#define	CLKDIVN                 (0x4c000014)

#define	WTCON                   (0x53000000)

#define	GSTATUS1                (0x560000B0)

#define BIT_ALLMSK              (0xffffffff)

#define FCLK                    200000000
#define HCLK                    100000000
#define PCLK                    50000000
#define S3C2410_MPLL_200MHZ     ((0x5c<<12)|(0x04<<4)|(0x00))
#define S3C2440_MPLL_200MHZ     ((0x5c<<12)|(0x01<<4)|(0x02))

void __attribute__((section("._boot"))) _boot_disable_watch_dog(void)
{
    write32(0, WTCON);
}

void __attribute__((section("._boot"))) _boot_clock_init(void)
{
    uint32_t val;

    write32(0x3, CLKDIVN);

    __asm__(
        "mrc    p15, 0, r1, c1, c0, 0\n"
        "orr    r1, r1, #0xc0000000\n"
        "mcr    p15, 0, r1, c1, c0, 0\n"
    );

    val = read32(GSTATUS1);
    if ((val == 0x32410000) || (val == 0x32410002))
        write32(S3C2410_MPLL_200MHZ, MPLLCON);
    else
        write32(S3C2440_MPLL_200MHZ, MPLLCON);     
}

void __attribute__((section("._boot"))) _boot_mem_setup(void)
{
    write32(0x22011110, MEM_CTL_BASE);
    write32(0x00000700, MEM_CTL_BASE + 4);
    write32(0x00000700, MEM_CTL_BASE + 8);
    write32(0x00000700, MEM_CTL_BASE + 12);
    write32(0x00000700, MEM_CTL_BASE + 16);
    write32(0x00000700, MEM_CTL_BASE + 20);
    write32(0x00000700, MEM_CTL_BASE + 24);
    write32(0x00018005, MEM_CTL_BASE + 28);
    write32(0x00018005, MEM_CTL_BASE + 32);
    write32(0x008C04F4, MEM_CTL_BASE + 36);
    write32(0x000000B1, MEM_CTL_BASE + 40);
    write32(0x00000030, MEM_CTL_BASE + 44);
    write32(0x00000030, MEM_CTL_BASE + 48);
}

extern unsigned long __bss_start, __bss_end;
void __attribute__((section("._boot"))) _boot_clean_bss(void)
{
    volatile uint32_t *p = (volatile uint32_t*)__bss_start;

    for (; (unsigned long)p < (unsigned long)(__bss_end); p++)
        *p = 0;
}

void __attribute__((section("._boot"))) _boot_initirq(void)
{
    write32(0, INTMOD);
    write32(BIT_ALLMSK, INTMSK);
}

extern void _boot_nand_read(unsigned char *buf, unsigned long start_addr, int size);
void __attribute__((section("._boot"))) _boot_copy_code_2_sdram(void)
{
    _boot_nand_read((unsigned char*)0x30000000, 0x1000, 200 * 1024);
}
