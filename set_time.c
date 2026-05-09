/*
 * File:   set_time.c
 * Author: LENOVO
 *
 * Created on 17 March, 2026, 10:31 PM
 */


//#include <xc.h>
//#include "clcd.h"
//#include "digital_keypad.h"
//#include "ds1307.h"
//unsigned char set_time(unsigned char key)
//{
//    static unsigned char hour, min, sec;
//    static unsigned char field = 0;
//    static unsigned char init_flag = 0;
//    
//    if(init_flag==0)
//    {
//        init_flag=1;
//        clcd_clear();
//         hour=((read_ds1307(HOUR_ADDR)>>4)*10)+(read_ds1307(HOUR_ADDR) & 0x0F);
//    min=((read_ds1307(MIN_ADDR)>>4)*10)+(read_ds1307(MIN_ADDR) & 0x0F);
//    sec=((read_ds1307(SEC_ADDR)>>4)*10)+(read_ds1307(SEC_ADDR) & 0x0F);
//    }
//    
//   
//    
//    clcd_putch((hour/10)+'0', LINE2(0));
//   clcd_putch((hour%10)+'0', LINE2(1));
//
//    clcd_putch(':', LINE2(2));
//
//    clcd_putch((min/10)+'0', LINE2(3));
//    clcd_putch((min%10)+'0', LINE2(4));
//
//    clcd_putch(':', LINE2(5));
//
//    clcd_putch((sec/10)+'0', LINE2(6));
//    clcd_putch((sec%10)+'0', LINE2(7));
//    
//    
//    if(field == 0)
//    clcd_putch('_', LINE2(1)); 
//else if(field == 1)
//    clcd_putch('_', LINE2(4));   
//else
//    clcd_putch('_', LINE2(7));  
//    
//    if(key==SW1)
//    {
//        if(field==0)
//            hour=(hour+1)%24;
//        else if(field==1)
//            min=(min+1)%60;
//        else 
//            sec=(sec+1)%60;
//    }
//    
//    if(key==SW2)
//    {
//        if(field==0)
//            hour=(hour==0)?23:hour-1;
//        else if(field==1)
//            min=(min==0)?59:min-1;
//        else
//            sec=(sec==0)?59:sec-1;
//    }
//    
//    if(key==SW3)
//    {
//        field++;
//        if(field==3)
//            field=0;
//    }
//    
//    if(key==SW4)
//    {
//    write_ds1307(HOUR_ADDR,((hour/10)<<4)|(hour%10));
//    write_ds1307(MIN_ADDR,((hour/10)<<4)|(hour%10));
//    write_ds1307(SEC_ADDR,((hour/10)<<4)|(hour%10));
//    return 0;
//    }
//    
//    if(key==SW5)
//    {
//        return 2;
//    }
//    
//    
//    return 13;
//     
//    
//}


#include <xc.h>
#include "clcd.h"
#include "digital_keypad.h"
#include "ds1307.h"

unsigned char set_time(unsigned char key)
{
    static unsigned char hour, min, sec;
    static unsigned char field = 0;
    static unsigned char init_flag = 0;
    static unsigned char prev_key = ALL_RELEASED;

    /* Initialization: read RTC only once */
    if(init_flag == 0)
    {
        init_flag = 1;
        clcd_clear();

        hour = ((read_ds1307(HOUR_ADDR) >> 4) * 10) + (read_ds1307(HOUR_ADDR) & 0x0F);
        min  = ((read_ds1307(MIN_ADDR)  >> 4) * 10) + (read_ds1307(MIN_ADDR)  & 0x0F);
        sec  = ((read_ds1307(SEC_ADDR)  >> 4) * 10) + (read_ds1307(SEC_ADDR)  & 0x0F);
    }

    /* Display time */
    clcd_putch((hour/10)+'0', LINE2(0));
    clcd_putch((hour%10)+'0', LINE2(1));

    clcd_putch(':', LINE2(2));

    clcd_putch((min/10)+'0', LINE2(3));
    clcd_putch((min%10)+'0', LINE2(4));

    clcd_putch(':', LINE2(5));

    clcd_putch((sec/10)+'0', LINE2(6));
    clcd_putch((sec%10)+'0', LINE2(7));

    /* Cursor indication */
    if(field == 0)
        clcd_putch('_', LINE2(1));
    else if(field == 1)
        clcd_putch('_', LINE2(4));
    else
        clcd_putch('_', LINE2(7));

    /* Edge detection */
    if(key != ALL_RELEASED && prev_key == ALL_RELEASED)
    {
        if(key == SW1)   // Increment
        {
            if(field == 0)
                hour = (hour + 1) % 24;
            else if(field == 1)
                min = (min + 1) % 60;
            else
                sec = (sec + 1) % 60;
        }
        else if(key == SW2)  // Decrement
        {
            if(field == 0)
                hour = (hour == 0) ? 23 : hour - 1;
            else if(field == 1)
                min = (min == 0) ? 59 : min - 1;
            else
                sec = (sec == 0) ? 59 : sec - 1;
        }
        else if(key == SW3)  // Change field
        {
            field = (field + 1) % 3;
        }
        else if(key == SW4)  // Save time
        {
            write_ds1307(HOUR_ADDR, ((hour/10)<<4) | (hour%10));
            write_ds1307(MIN_ADDR,  ((min/10)<<4)  | (min%10));
            write_ds1307(SEC_ADDR,  ((sec/10)<<4)  | (sec%10));

            init_flag = 0;   // reset for next entry
            return 0;        // go back to dashboard
        }
        else if(key == SW5)  // Exit without saving
        {
            init_flag = 0;   // reset
            return 2;        // go back to menu
        }
    }

    prev_key = key;

    return 13;  // stay in set_time screen
}