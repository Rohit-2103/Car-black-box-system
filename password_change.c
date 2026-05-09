/*
 * File:   password_change.c
 * Author: LENOVO
 *
 * Created on 19 March, 2026, 9:55 PM
 */


#include <xc.h>
#include "login_screen.h"
#include "clcd.h"
#include "digital_keypad.h"
#include "timer.h"
#include <string.h>
#include "password_change.h"
unsigned char change_password(unsigned char key)
{
    static unsigned char state = ENTER_PASS;
    static unsigned char index = 0;
    static unsigned char screen_flag = 0;
    static unsigned char cursor_flag = 0;

    static unsigned long blink_time = 0;

    static char entered_new_password[PASSWORD_LENGTH];
    static char reentered_new_password[PASSWORD_LENGTH];
    if(screen_flag == 0)
    {
         clcd_clear();
        clcd_print("ENTER NEW PASS", LINE1(0));
        blink_time = sys_time;
        screen_flag = 1;
        index = 0;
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
     
    if(state==ENTER_PASS)
    {
        if(key==SW1 || key==SW2)
        {
             entered_new_password[index] = (key == SW1) ? '0' : '1';
             clcd_putch('*', LINE2(index));
            index++;
        }
         if(index == PASSWORD_LENGTH)
        {
            index = 0;
            state = REENTER_PASS;

            clcd_clear();
            clcd_print("REENTER PASSWORD", LINE1(0));
        }
    }
    else if(state==REENTER_PASS)
    {
        if(key==SW1 || key==SW2)
        {
            reentered_new_password[index] = (key == SW1) ? '0' : '1';
            clcd_putch('*', LINE2(index));
            index++;
        }
        if(index==PASSWORD_LENGTH)
        {
            if(strncmp(reentered_new_password,entered_new_password,PASSWORD_LENGTH)==0)
            {
                clcd_clear();
                clcd_print("PASSWORD CHANGED", LINE1(0));
                __delay_ms(1500);
            
            
             strncpy(password, entered_new_password, PASSWORD_LENGTH);
              state = ENTER_PASS;
                screen_flag = 0;
                index = 0;
                  return 2;
            }
             else
        {
               clcd_clear();
                clcd_print("WRONG PASSWORD", LINE1(0));
                clcd_print("TRY AGAIN", LINE2(0));
                __delay_ms(1500);
                
                 state = ENTER_PASS;
                screen_flag = 0;
                index = 0;
                
                 return 14;
        }
        }
       
    }
    
    return 14;
}
