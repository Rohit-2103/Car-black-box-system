/*
 * File:   lock_screen.c
 * Author: LENOVO
 *
 * Created on 15 March, 2026, 1:13 AM
 */


#include <xc.h>
#include "clcd.h"
#include "login_screen.h"
#include "timer.h"
#include "digital_keypad.h"
#include <string.h>

unsigned char lock_screen(void)
{
    static unsigned char screen_flag = 0;
    static unsigned long lock_start = 0;
    
    unsigned int remaining;
    
    if(screen_flag == 0)
    {
        clcd_clear();
        clcd_print("SYSTEM LOCKED", LINE1(0));

        lock_start = sys_time;
        screen_flag = 1;
    }
    
    remaining = 60 - ((sys_time - lock_start) / 1000);
    clcd_putch((remaining / 10) + '0', LINE2(0));
    clcd_putch((remaining % 10) + '0', LINE2(1));
    clcd_print(" SEC", LINE2(3));
    
   
     if(sys_time - lock_start >= 60000)
    {
        screen_flag = 0;
        clcd_clear();
        return 0;   // go back to dashboard
    }
   return 3;    
}
