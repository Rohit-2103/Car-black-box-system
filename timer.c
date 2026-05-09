#include <xc.h>
#include "timer.h"

volatile unsigned long sys_time = 0;

void init_timer0(void)
{
    OPTION_REG = 0b00000100;   // prescaler 1:32 assigned to Timer0
    TMR0 = 100;                // preload for ~1 ms

    TMR0IE = 1;                // enable Timer0 interrupt
    PEIE = 1;
    GIE = 1; 
}

void __interrupt() isr(void)
{
   if(TMR0IF)
    {
        TMR0 = 100;        // reload value
        sys_time++;        // increase global time (1 ms)
        TMR0IF = 0;
    }
}