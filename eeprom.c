#include <xc.h>
#include "eeprom.h"

void eeprom_write(unsigned char addr, unsigned char data)
{
    EEADR = addr;        // Address
    EEDATA = data;       // Data to write
    EEPGD = 0;           // Access EEPROM
    WREN = 1;            // Enable write

    GIE = 0;             // Disable interrupts

    EECON2 = 0x55;       // Required write sequence
    EECON2 = 0xAA;
    WR = 1;              // Start write

    while(WR);           // Wait till write complete

    WREN = 0;            // Disable write
    GIE = 1;             // Enable interrupts
}

unsigned char eeprom_read(unsigned char addr)
{
    EEADR = addr;        // Address
    EEPGD = 0;           // EEPROM access
    RD = 1;              // Start read

    return EEDATA;       // Return data
}