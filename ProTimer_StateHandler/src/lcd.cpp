#include "lcd.h"

LiquidCrystal_I2C  lcd(0x27, 16, 2);
void DISPLAY_INIT(){
    lcd.init();
    lcd.backlight();
}

void DISPLAY_MSG(String data){
    lcd.setCursor(0, 1);
    lcd.print(data);
    Serial.println(data);        
}

void DISPLAY_TIME(uint32_t time){
    int sec = time%60;
    int min = time/60;
    char data[16];

    sprintf(data, "%03d:%02d", min, sec);

    lcd.setCursor(0, 0);
    lcd.print(data);
    Serial.println(data);
}

void DISPLAY_CLR(){
    lcd.clear();
}