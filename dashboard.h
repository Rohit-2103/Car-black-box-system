/* 
 * File:   dashboard.h
 * Author: LENOVO
 *
 * Created on 12 March, 2026, 9:14 PM
 */

#ifndef DASHBOARD_H
#define	DASHBOARD_H
 unsigned char dashboard(unsigned char key);
extern unsigned char log_index;
extern unsigned char log_count;
void store_event(int pos);
#endif	/* DASHBOARD_H */

