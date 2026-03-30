#ifndef _SERIAL_H_
#define _SERIAL_H_

#include <stdint.h>

void uart0_init(void);

void uart0_putc(char c);

char uart0_getc(void);

#endif
