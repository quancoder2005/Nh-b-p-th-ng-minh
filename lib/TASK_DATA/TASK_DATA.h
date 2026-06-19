#ifndef TASK_DATA_H
#define TASK_DATA_H
#include <Arduino.h>
#include "config.h"
#include "color.h"
#include "FirebaseClient.h"
#include "WiFiClientSecure.h"
#include <ESP_Mail_Client.h>
#include <ArduinoJson.h>

extern WiFiClientSecure ssl_client;
extern WiFiClientSecure ssl_client_stream;
extern DefaultNetwork network;
// extern AsyncClientClass aClient; // Thêm lại dòng này
extern UserAuth user_auth;
extern FirebaseApp app;
extern RealtimeDatabase Database;
extern NoAuth noAuth;

extern AsyncClientClass *aClient_send; 
extern AsyncClientClass *aClient_stream; 
extern AsyncResult aResult_no_callback; // Biến này giữ nguyên kiểu thường cũng được
// extern AsyncResult aResult_read_control; // Không còn dùng sau khi loại bỏ readControlFromFirebase
extern bool isSending; // Flag để đảm bảo chỉ 1 operation pending cùng lúc
extern bool firebaseReady; // Flag để kiểm tra Firebase đã sẵn sàng hay chưa
extern QueueHandle_t xQueueData;


extern SMTPSession smtp;


void khoi_tao_firebase();

void asyncResultCallback(AsyncResult &aResult);

void readControlFromFirebase(); // Hàm để đọc lệnh điều khiển từ Firebase

void streamCallback(AsyncResult &aResult); // Hàm để xử lý dữ liệu Stream từ Firebase Realtime Database

void sendDriveDataToFirebase();

void smtpCallback(SMTP_Status status);

void gui_email_canh_bao(String tieuDe, String noiDung);

void kiem_tra_dung_luong_stack();

void readControlFromFirebase();

void Task_Data(void *pvParameters);

void in_thoi_gian_hien_tai();

String lay_chuoi_thoi_gian();



#endif // TASK_DATA_H


// #ifndef TASK_DATA_H
// #define TASK_DATA_H
// #include <Arduino.h>
// #include "config.h"
// #include "color.h"
// #include <FirebaseClient.h>
// #include <WiFiClientSecure.h>
// #include <FirebaseJson.h>

// extern WiFiClientSecure ssl_client;
// extern DefaultNetwork network;
// extern FirebaseApp app;
// extern RealtimeDatabase Database;
// extern NoAuth noAuth;

// extern AsyncClientClass *aClient; 
// extern bool isSending; 
// extern bool firebaseReady; 
// extern QueueHandle_t xQueueData;

// void khoi_tao_firebase();
// void asyncResultCallback(AsyncResult &aResult);
// void streamCallback(AsyncResult &aResult); 
// void Task_Data(void *pvParameters);

// #endif // TASK_DATA_H