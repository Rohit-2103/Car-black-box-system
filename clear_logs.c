/*
 * File:   clear_logs.c
 * Author: LENOVO
 *
 * Created on 16 March, 2026, 6:30 PM
 */


#include <xc.h>
#include "clcd.h"
#include "dashboard.h"
unsigned char clear_logs(void)
{
      log_count = 0;
      clcd_print("Clearing all the logs", LINE1(0));
       
      clcd_print("All the logs are cleared", LINE2(0));
       __delay_ms(3000);
       return 2;
}