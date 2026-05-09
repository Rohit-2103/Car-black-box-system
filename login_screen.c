/*
 * File:   login_screen.c
 * Author: LENOVO
 *
 * Created on 14 March, 2026, 6:29 PM
 */
#include "clcd.h"
#include "login_screen.h"
#include "timer.h"
#include "digital_keypad.h"
#include <string.h>
char password[PASSWORD_LENGTH] = "0000";
unsigned char login_screen(unsigned char key)
{
   static unsigned char cursor_flag = 0;
    static unsigned char index = 0;
    static unsigned char screen_flag = 0;
    static unsigned char attempt=3;
    static unsigned long blink_time = 0;
    static unsigned long login_start = 0;

    static char entered_password[PASSWORD_LENGTH];
   
    
   if(screen_flag == 0)
    {
        clcd_clear();
        clcd_print("ENTER PASSWORD", LINE1(0));
        login_start = sys_time;   // record login start time
        blink_time = sys_time;
        screen_flag = 1;
       // clcd_putch((sys_time % 10) + '0', LINE2(15));
    }
    
       if(sys_time - blink_time >= 500)
    {
        blink_time = sys_time;

        if(cursor_flag)
        {
            clcd_putch('_', LINE2(index));
            cursor_flag = 0;
        }
        else
        {
            clcd_putch(' ', LINE2(index));
            cursor_flag = 1;
        }
    }

       if(sys_time - login_start >= 10000)
    {
        clcd_clear();
        screen_flag = 0;
        index = 0;
        return 0;   // go back to dashboard
    }
    
    if(key != ALL_RELEASED)
    {
        login_start = sys_time;
    }
    
    if(key == SW1)
    {
        clcd_putch('*', LINE2(index));
        entered_password[index++] = '0';
    }
    else if(key == SW2)
    {
        clcd_putch('*', LINE2(index));
        entered_password[index++] = '1';
    }
    
    if(index==PASSWORD_LENGTH)
    {
        index=0;
        if(strncmp(entered_password, password, PASSWORD_LENGTH)==0)
        {
            clcd_clear();
            return 2;
        }
         else
        {
           attempt--;

        clcd_clear();
        clcd_print("WRONG PASSWORD", LINE1(0));

        clcd_putch(attempt + '0', LINE2(0));
        clcd_print(" Attempts left", LINE2(1));

        __delay_ms(1500);
        clcd_clear();
        screen_flag=0;
        
        if(attempt==0)
        {
            attempt=3;
            screen_flag=0;
            return 3;
        }
        
        }
    }
   
    return 1;  

}