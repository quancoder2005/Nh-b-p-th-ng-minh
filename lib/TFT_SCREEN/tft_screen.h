#ifndef TFT_SCREEN_H
#define TFT_SCREEN_H
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "config.h"
#include "color.h" 

 
extern Adafruit_ST7735 tft; 

void khoi_tao_tft();
void tft_chu(const char *str1, const char *str2 = "", uint8_t x = 0, uint8_t y = 0, uint8_t size = 1, uint16_t color1 = ST7735_WHITE, uint16_t color2 = ST7735_WHITE);


 
#endif // TFT_SCREEN_H