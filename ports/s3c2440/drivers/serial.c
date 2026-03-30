#include "serial.h"
#include "io.h"

#define GPHCON      (0x56000070)
#define GPHUP       (0x56000078)

#define ULCON0      (0x50000000)
#define UCON0       (0x50000004)
#define UFCON0      (0x50000008)
#define UMCON0      (0x5000000c)
#define UTRSTAT0    (0x50000010)
#define UTXH0       (0x50000020)
#define URXH0       (0x50000024)
#define UBRDIV0     (0x50000028)

#define TXD0READY   (1<<2)
#define RXD0READY   (1)

#define PCLK            50000000
#define UART_CLK        PCLK
#define UART_BAUD_RATE  115200
#define UART_BRD        ((UART_CLK  / (UART_BAUD_RATE * 16)) - 1)

void uart0_init(void)
{
    write32(read32(GPHCON) | 0xa0, GPHCON);
    write32(0xc, GPHUP);

    write32(0x3, ULCON0);
    write32(0x5, UCON0);
    write32(0x0, UFCON0);
    write32(0x0, UMCON0);
    write32(UART_BRD, UBRDIV0);
}

void uart0_putc(char c)
{
    while(!(read32(UTRSTAT0) & TXD0READY));

    write8(c, UTXH0);
}

char uart0_getc(void)
{
    while (!(read32(UTRSTAT0)  & RXD0READY));

    return (char)read8(URXH0);
}

