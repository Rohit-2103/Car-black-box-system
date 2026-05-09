/*
 * File:   main.c
 * Author: LENOVO
 *
 * Created on 12 March, 2026, 8:57 PM
 */



#include <xc.h>
#include "adc.h"
#include "clcd.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"
#include "dashboard.h"
#include "eeprom.h"
#include "login_screen.h"
#include "timer.h"
#include "lock_screen.h"
#include "menu_screen.h"
#include "view_logs.h"
#include "clear_logs.h"
#include "set_time.h"
#include "password_change.h"
#include "download_logs.h"
#include "uart.h"
#pragma config WDTE = OFF
void init_config(void)
{
 init_adc();
 init_timer0();
 init_digital_keypad();

init_i2c(100000);
init_ds1307();
init_clcd(); 
init_uart();
}

extern unsigned char log_request;
extern unsigned char log_event_id;

void main(void) {
    
    init_config();
    
    unsigned char key, operation=0;

    
    while(1)
    {
       

        key=read_digital_keypad(STATE); //state previously
        
        
        if(operation==0)
        {
           operation = dashboard(key);
        }
        else if(operation ==1)
        {
              operation = login_screen(key);
        }
         else if(operation == 2)
        {
                operation = menu_screen(key);
        }

         else if(operation == 3)
        {
            operation = lock_screen();
        }
        
         else if(operation == 10)
         {
             operation= view_logs();
         }
        else if(operation == 11)
         {
             operation= clear_logs();
         }
        else if(operation==12)
        {
            clcd_clear();
    clcd_print("DOWNLOADING...", LINE1(0));

    download_logs();

    __delay_ms(1500);

    
            operation=2;
        }
        else if(operation==13)
        {
            operation=set_time(key);
        }
        else if(operation==14)
        {
            operation=change_password(key);
        }
        
        
        if(log_request)
        {
           store_event(log_event_id);
           log_request = 0;
        }
    }
    
//while(1)
//{
//    key = read_digital_keypad(STATE);
//
//    if(key == SW4)
//    {
//        view_logs();
//    }
//    else
//    {
//        dashboard(key);
//    }
//}  
}

