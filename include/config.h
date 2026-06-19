#ifndef CONFIG_H
#define CONFIG_H
#include <Arduino.h>

// Wifi
#define WIFI_SSID "Doremon"
#define WIFI_PASSWORD "H27102005"

// firebase
#define API_KEY "AIzaSyCaBtYNbGof7YT44ht4Q3f7WH7uTIC-b44"
#define DATABASE_URL "https://nckh-27a54-default-rtdb.asia-southeast1.firebasedatabase.app"

// gmail để nhận thông báo
#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465 // Cổng SSL bảo mật

#define AUTHOR_EMAIL "ee23ab.nckh@gmail.com"
#define AUTHOR_PASSWORD "dyws hyqj dxmz srso"
#define RECIPIENT_EMAIL "ee23ab.nckh@gmail.com"


// -------------------------- cảm biến ---------------------------
#define PIN_FLAME 1
#define DHTPIN 2
#define DHTTYPE DHT11
// MQ135
#define PIN_MQ 17
#define NAME_MQ "ESP32S3"
#define VOL_MQ 5.0
#define ADC_BIT 12
#define TYPE_MQ "MQ-135"
#define CleanAir 3.6


// input
#define button_adc 3


// output
#define SERVO 18
#define buzzer 8
#define RELAY_1 13
#define RELAY_2 14

// màn hình TFT
#define TFT 0

#if TFT == 0
    #define TFT_LED 4
    #define TFT_CS 16
    #define TFT_DC 7
    #define TFT_RST 15
    #define TFT_SDA 6
    #define TFT_SCL 5

#elif TFT == 1
    // Chỉnh sửa các chân tại đây nếu cấu hình 1 khác với cấu hình 0
    #define TFT_LED 4
    #define TFT_CS 5
    #define TFT_DC 6
    #define TFT_RST 7
    #define TFT_SDA 15
    #define TFT_SCL 16

#endif


typedef struct
{
  bool Task_Sensor;
  bool Task_WiFi;
  bool Task_Data;
  bool Task_Control;
  bool Task_Display;
} TASK_STATUS; // trạng thái task

extern TASK_STATUS tasks; // Từ khóa extern rất quan trọng


typedef struct
{
  float gas;
  float temperature;
  float humidity;
  bool flame_detected;
  bool canh_bao_chay; // Cảnh báo cháy nếu có lửa hoặc gas vượt ngưỡng
} CB_Data; // cảm biến data

extern CB_Data kitchenSensor;

typedef struct
{
  uint8_t SV; // Servo
  bool RY1;   // Relay 1
  bool RY2;   // Relay 2
  bool BZ;    // Buzzer
} NV_Data;    // ngoại vi data

extern NV_Data kitchenDevice;

typedef struct
{
  bool auto_mode; // true là Auto, false là Manual
  uint8_t servo_pos; // góc quay Servo (0-180 độ)
  bool relay1_btn; // trạng thái nút nhấn Relay 1 (Quạt)
  bool relay2_btn; // trạng thái nút nhấn Relay 2
  bool buzzer_btn; // trạng thái nút nhấn Còi
} FIREBASE_DATA;  // nhận dữ liệu từ firebase để điều khiển thiết bị ngoại vi, có thể mở rộng sau này
extern FIREBASE_DATA FB_DATA;


typedef struct
{
  bool connet_wifi;
} HeThong; // hệ thống

extern HeThong he_thong; // Từ khóa extern rất quan trọng

#endif // CONFIG_H
