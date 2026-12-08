#ifndef LCD_H
#define LCD_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

//LCD PINS
#define LCD_RS      6
#define LCD_RW      7
#define LCD_E       8
#define LCD_D4      9
#define LCD_D5      10
#define LCD_D6      11
#define LCD_D7      12

void DISPLAY_INIT();
void DISPLAY_MSG(String str);
void DISPLAY_TIME(uint32_t time);
void DISPLAY_CLR();
void DO_BEEP();

#endif