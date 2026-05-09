/*
 * File:   view_logs.c
 * Author: LENOVO
 *
 * Created on 16 March, 2026, 12:17 AM
 */
#include "clcd.h"
#include <xc.h>
#include "view_logs.h"
#include "dashboard.h"
unsigned char view_logs(void)
{
    unsigned char log, i;
    unsigned char data;
    unsigned char addr;
    
      if(log_count == 0)
    {
        clcd_print("NO LOGS", LINE1(0));
        clcd_print("TO DISPLAY", LINE2(0));
        __delay_ms(2000);
        return 2;
    }

    for(log = 0; log < log_count; log++)
    {
        addr = log * 10;

        clcd_print("LOG:", LINE1(0));
        clcd_putch(log + '0', LINE1(4));

       unsigned char log_data[10];

for(i = 0; i < 10; i++)
{
    log_data[i] = eeprom_read(addr + i);
}
clcd_putch(log_data[0], LINE2(0));
clcd_putch(log_data[1], LINE2(1));
clcd_putch(':', LINE2(2));

clcd_putch(log_data[2], LINE2(3));
clcd_putch(log_data[3], LINE2(4));
clcd_putch(':', LINE2(5));

clcd_putch(log_data[4], LINE2(6));
clcd_putch(log_data[5], LINE2(7));

clcd_putch(' ', LINE2(8));
clcd_putch(' ', LINE2(9));

clcd_putch(log_data[6], LINE2(10));
clcd_putch(log_data[7], LINE2(11));

clcd_putch(' ', LINE2(12));
clcd_putch(' ', LINE2(13));

clcd_putch(log_data[8], LINE2(14));
clcd_putch(log_data[9], LINE2(15));  
        __delay_ms(3000);   // wait 2 seconds
    }
    return 2;
}