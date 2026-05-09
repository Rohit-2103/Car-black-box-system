
#include "dashboard.h"
#include "ds1307.h"
#include "i2c.h"
#include "clcd.h"
#include "digital_keypad.h"
#include "adc.h"
#include "eeprom.h"
 
static unsigned char clock_reg[3];
static const char *event[]={"ON","GN","G1","G2","G3","G4","GR","CR"};
static int pos = 2;
static int prev_pos = -1;
//unsigned char address = 0;
volatile unsigned char log_request = 0;
volatile unsigned char log_event_id = 0;
unsigned char log_index = 0;
unsigned char log_count = 0;
 

static void display_time(unsigned char *clock_reg)
{
    //BCD Format 
    //clock_reg[0] = HH
    //clock_reg[1] = MM
    //clock_reg[2] = SS
   
    /* To store the time in HH:MM:SS format */
    char time[9];  // "HH:MM:SS"
    // HH -> 
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    
    time[2] = ':';
    // MM 
    time[3] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[4] = (clock_reg[1] & 0x0F) + '0';
    
    time[5] = ':';
    // SS
    time[6] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[7] = (clock_reg[2] & 0x0F) + '0';
    time[8] = '\0';
    
    clcd_print(time, LINE2(0)); // HH:MM:SS 
}



static void get_time(unsigned char *clock_reg)
{
    clock_reg[0] = read_ds1307(HOUR_ADDR); // HH -> BCD 
    clock_reg[1] = read_ds1307(MIN_ADDR); // MM -> BCD 
    clock_reg[2] = read_ds1307(SEC_ADDR); // SS -> BCD 
}

char* store_time(unsigned char *clock_reg,char *time)
{
   
     get_time(clock_reg);
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    
    time[2] = ':';
    // MM 
    time[3] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[4] = (clock_reg[1] & 0x0F) + '0';
    
    time[5] = ':';
    // SS
    time[6] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[7] = (clock_reg[2] & 0x0F) + '0';
    time[8] = '\0';
    
    return time;
}

void store_event(int pos)
{
     char time[9];
  int i;
  int adc_val=read_adc(0)/10.23;
  store_time(clock_reg,time);
  unsigned char address = log_index * 10;

  for(i=0;i<8;i++)
  {
      if(i==2 || i==5)
      {
          continue;
      }
      eeprom_write(address++,time[i]);
  }
  
  eeprom_write(address++,event[pos][0]);
  __delay_ms(5);
  eeprom_write(address++,event[pos][1]);
  __delay_ms(5);
    
  eeprom_write(address++,(adc_val/10)+'0');
  __delay_ms(5);
  eeprom_write(address++,(adc_val%10)+'0');
  __delay_ms(5);
  
  //test
//  clcd_print("LOG STORED", LINE1(0));
 
  
//  if(address >= 100)
//        address = 0;

 log_index++;

    if(log_index == 10)
        log_index = 0;
 
  if(log_count < 10)
        log_count++;
    
}




unsigned char dashboard(unsigned char key)
{
     static unsigned char prev_key = ALL_RELEASED;
       static unsigned char screen_init = 0;
    if(screen_init == 0)
    {
        clcd_clear();
        clcd_print("TIME     EV  SP", LINE1(0));
        screen_init = 1;
    }

    get_time(clock_reg);
    display_time(clock_reg);
   
    
    if(key != ALL_RELEASED && prev_key == ALL_RELEASED)
    {
    if(key == SW1)
    {   pos = 7;
     //store_event(pos);
log_event_id = pos;
log_request = 1;
    }
    else if(key == SW2)
    {
        if(pos < 5) // 6 previously
            pos++;
        //store_event(pos);
log_event_id = pos;
log_request = 1;
    }
    else if(key == SW3)
    {
        if(pos > 2) //1 previously
            pos--;
        //store_event(pos);
log_event_id = pos;
log_request = 1;
    }
    else if(key==SW4)
    {
         screen_init = 0; 
        clcd_clear();
        return 1;
    }
    }
    prev_key=key;
    clcd_print(event[pos], LINE2(10));
    
    
    //Display speed
    int adc_val = (read_adc(0) * 99) / 1023;
    if(adc_val==100)
        adc_val=99;
    clcd_putch((adc_val/10)+'0', LINE2(13));
    clcd_putch((adc_val%10)+'0', LINE2(14));
    return 0;
}

