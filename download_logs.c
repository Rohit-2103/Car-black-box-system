#include <xc.h>
#include "uart.h"
#include "eeprom.h"

#define LOG_SIZE   10
#define MAX_LOGS   10

void download_logs(void)
{
    unsigned char address = 0;
    unsigned char i, j;

    puts_uart("\r\n----LOGS START----\r\n");

    for(i = 0; i < MAX_LOGS; i++)
    {
        puts_uart("Log ");
        putch(i + '0');
        puts_uart(": ");

        for(j = 0; j < LOG_SIZE; j++)
        {
            unsigned char data = eeprom_read(address++);
            putch(data);
        }

        puts_uart("\r\n");
    }

    puts_uart("----LOGS END----\r\n");
}