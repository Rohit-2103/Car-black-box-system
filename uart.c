#include <xc.h>
#include "uart.h"

void init_uart(void)
{
    TRISC6 = 0;  // TX
    TRISC7 = 1;  // RX

    SPBRG = 129; // 9600 baud for 20MHz
    BRGH = 1;

    SYNC = 0;
    SPEN = 1;

    TXEN = 1;
}

void putch(unsigned char data)
{
    while(!TXIF);
    TXREG = data;
}

void puts_uart(const char *str)
{
    while(*str)
    {
        putch(*str++);
    }
}