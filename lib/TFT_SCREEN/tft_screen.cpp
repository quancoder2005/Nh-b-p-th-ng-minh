#include "TFT_SCREEN.h"



Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_SDA, TFT_SCL, TFT_RST);


void khoi_tao_tft(){
    pinMode(TFT_LED, OUTPUT);
    digitalWrite(TFT_LED, HIGH); // Bật đèn nền TFT
    tft.initR(INITR_BLACKTAB);
    tft.fillScreen(ST7735_BLACK);
    tft.setRotation(2); // Chỉnh hướng
}


// hiển thị chữ
void tft_chu(const char *str1, const char *str2, uint8_t x, uint8_t y, uint8_t size, uint16_t color1, uint16_t color2)
{
  tft.setTextSize(size);
  tft.setCursor(x, y);
  tft.setTextColor(color1, ST7735_BLACK);
  tft.print(str1);
  tft.setTextColor(color2, ST7735_BLACK);
  tft.print(str2);
  // tft.print(str3);
}