/* 
 * File:   login_screen.h
 * Author: LENOVO
 *
 * Created on 14 March, 2026, 6:39 PM
 */

#ifndef LOGIN_SCREEN_H
#define	LOGIN_SCREEN_H
#define PASSWORD_LENGTH 4
#define LOGIN_TIMEOUT 100
extern char password[PASSWORD_LENGTH];
unsigned char login_screen(unsigned char key);
extern char password[];
#endif	/* LOGIN_SCREEN_H */

