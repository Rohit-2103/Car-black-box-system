#ifndef TIMER_H
#define TIMER_H

#include <xc.h>

extern volatile unsigned long sys_time;

void init_timer0(void);

#endif