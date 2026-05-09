/*
 * File:   menu_screen.c
 * Author: LENOVO
 *
 * Created on 15 March, 2026, 1:45 AM
 */


#include <xc.h>
#include "menu_screen.h"
#include "clcd.h"
#include "login_screen.h"
#include "timer.h"
#include "digital_keypad.h"
#include <string.h>
unsigned char menu_screen(unsigned char key) {
    
    static const char *menu[]={"VL","CL","DL","ST","CP"};
    static unsigned char menu_index=0;
    static unsigned char screen_start=0;
    static unsigned char screen_flag=0;
    
    if(screen_flag==0)
    {
        clcd_clear();
        screen_flag=1;
    }
    
    if(key==SW2)
    {
        if(menu_index<4)
        {
            menu_index++;
        }
        if(menu_index> screen_start+1)
        {
            screen_start++;
        }
    }
    
    if(key==SW1)
    {
        if(menu_index>0)
            menu_index--;
        if(menu_index<screen_start)
        {
            screen_start--;
        }
    }
    
    if(menu_index==screen_start)
        clcd_print("*",LINE1(0));
    else
        clcd_print(" ",LINE1(0));
    
    clcd_print(menu[screen_start], LINE1(2));
    
    if(menu_index==screen_start+1)
        clcd_print("*",LINE2(0));
    else
        clcd_print(" ",LINE2(0));
    
    clcd_print(menu[screen_start+1], LINE2(2));
    
      if(key == SW4)
    {
        screen_flag = 0;
        return menu_index + 10;   
    }
     if(key == SW5)
    {
        screen_flag = 0;
        return 0;
    }
    
    return 2;
}
