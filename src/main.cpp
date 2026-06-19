#include <Arduino.h>
#include <WiFi.h>
#include <ESP32Servo.h>
#include <DHT.h>
#include "Adafruit_NeoPixel.h"
#include "MQUnifiedsensor.h"
#include "config.h"
#include "color.h"
#include "tft_screen.h"
#include "TASK_DATA.h"
#include "TASK_DISPLAY.h"

// khởi tạo task
TaskHandle_t tWiFi, tDisplay, tData, tSensor, tcontrol;

// khỏi tạo class
MQUnifiedsensor MQ_135(NAME_MQ, VOL_MQ, ADC_BIT, PIN_MQ, TYPE_MQ);

Servo myServo;

DHT dht(DHTPIN, DHTTYPE);

QueueHandle_t xQueueData; // Queue để truyền dữ liệu giữa Task_Sensor và Task_Data

bool firebaseReady = false;
bool isSending = false; // Flag để đảm bảo chỉ 1 operation pending cùng lúc


// định nghĩa các biến toàn cục để lưu trữ dữ liệu cảm biến và trạng thái thiết bị ngoại vi
CB_Data kitchenSensor;
NV_Data kitchenDevice;
FIREBASE_DATA FB_DATA;
HeThong he_thong;

TASK_STATUS tasks = {false, false, false, false, false};

// ------------------------------ hàm task WiFi ------------------------------

void Wifi_Connect()
{
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int timeout_seconds = 10;
  int elapsed_seconds = 0;

  LOG_YELLOW("Đang kết nối WiFi...");

  while (WiFi.status() != WL_CONNECTED && elapsed_seconds < timeout_seconds)
  {
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    elapsed_seconds++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    LOG_GREEN("Đã kết nối WiFi!");
    he_thong.connet_wifi = true; // Cập nhật trạng thái kết nối WiFi ngay khi kết nối thành công
  } else {
    LOG_RED("Kết nối thất bại!");
    WiFi.disconnect();
    he_thong.connet_wifi = false; // Cập nhật trạng thái kết nối WiFi khi kết nối thất bại
  }
  
  // TỰ ĐỘNG CẬP NHẬT TRẠNG THÁI NGAY TẠI ĐÂY
  he_thong.connet_wifi = (WiFi.status() == WL_CONNECTED);
}

void Task_WiFi(void *pvParameters)
{
  // printf("Task Wifi đã chạy\n");
  LOG_GREEN("Task Wifi đã chạy");
  while (1)
  {
    // nếu chưa kết nối WiFi thì kết nối lại
    // he_thong.connet_wifi = (WiFi.status() == WL_CONNECTED);
    if (WiFi.status() != WL_CONNECTED) //!he_thong.connet_wifi
    {

      Wifi_Connect();
     
    }
    
    vTaskDelay(20000 / portTICK_PERIOD_MS);

  }
}


void Task_Display(void *pvParameters);


// ----------------- task đọc cảm biến -----------------

// ---- CB MQ -----

float ThreeVol_to_FiveVlo(void)
{
  int adc_MQ = analogRead(PIN_MQ);
  float volt = (adc_MQ * 3.3) / 4095.0; // Chuyển đổi ADC 12-bit (0-4095) sang điện áp 3.3V
  float volt_5V = volt * 1.5;           // Chuyển đổi điện áp từ 3.3V sang 5V

  return volt_5V;
}

float Hieu_chinh_CB_MQ(void)
{
  LOG_YELLOW("Đang hiệu chỉnh MQ-135...");
  float calcR0 = 0;
  for (int i = 0; i < 10; i++)
  {
    MQ_135.externalADCUpdate(ThreeVol_to_FiveVlo());

    calcR0 += MQ_135.calibrate(CleanAir);

    vTaskDelay(100 / portTICK_PERIOD_MS);
    printf("Đang hiệu chỉnh MQ-135... %.1f%%\n", (i + 1) * 10.0);
  }
  float Kq = calcR0 / 10;
  LOG_GREEN("Hiệu chỉnh MQ-135 hoàn tất");

  if (isinf(calcR0) || isnan(calcR0))
  {
    LOG_RED("Hiệu chỉnh MQ-135 thất bại, giá trị R0 không hợp lệ");
    return 10.0;
  }

  return Kq;
}

void khoi_tao()
{
  MQ_135.setRegressionMethod(1); //_PPM =  a*ratio^b  // 1 là phương pháp hồi quy mũ, 2 là phương pháp hồi quy tuyến tính
  MQ_135.setA(110.47);
  MQ_135.setB(-2.862);
  MQ_135.init();
  MQ_135.setR0(Hieu_chinh_CB_MQ()); // Điện trở tải RL = 10KOhm
}

// ---- CB FFlame ----

uint16_t Flame(void)
{
  uint16_t adc = analogRead(PIN_FLAME);
  uint16_t adc_map = map(adc, 0, 4095, 100, 0); // Chuyển đổi giá trị ADC sang phần trăm (0-100%)
  return adc_map;
}

bool Flame_bool(uint16_t adc_limit)
{
  uint16_t phan_tram_lua = Flame();
  if (phan_tram_lua > adc_limit)
  {              // Ngưỡng phát hiện lửa, có thể điều chỉnh tùy theo cảm biến và môi trường
    return true; // Có lửa
  }
  else
  {
    return false; // Không có lửa
  }
}

void Task_Sensor(void *pvParameters)
{
  CB_Data goi_data;
  // printf("Task Sensor đã chạy\n");
  LOG_GREEN("Task Sensor đã chạy");
  float GAS = 0;
  uint16_t flame = 0;
  bool flame_bool = false;
  float temp = 0;
  float humi = 0;

  while (1)
  {

    MQ_135.externalADCUpdate(ThreeVol_to_FiveVlo());
    GAS = MQ_135.readSensor();

    flame = Flame();
    flame_bool = Flame_bool(50); // Ngưỡng phát hiện lửa

    temp = dht.readTemperature();
    humi = dht.readHumidity();

    if (isnan(temp) || isnan(humi))
    {
      LOG_YELLOW("DHT11/22 bị lỗi đọc dữ liệu!");
      temp = 0.0;
      humi = 0.0;
    }

    // printf("Nồng độ khí: %.2f PPM  | Nhiệt độ: %.2f°C | Độ ẩm: %.2f%% | Giá trị cảm biến lửa: %d | Có lửa: %s\n", GAS, temp, humi, flame, flame_bool ? "Có" : "Không");
    
    goi_data.gas = constrain(GAS, 0.0f, 9999.0f);

    goi_data.temperature = temp;
    goi_data.humidity = humi;
    goi_data.flame_detected = flame_bool;

    // Gửi dữ liệu qua queue
    if (xQueueSend(xQueueData, (void *)&goi_data, pdMS_TO_TICKS(10)) != pdPASS)
    {
      LOG_RED("Queue đầy! Bỏ qua chu kỳ gửi này.");
    }

    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}

// ------------------ task xử lý dữ liệu -------------------  


void Task_Data(void *pvParameters);

// ------------------------------- task điều khiển thiết bị ngoại vi -------------------------------

void AuTo(uint8_t truong_hop)
{
  switch (truong_hop)
  {
  case 1:                     // Trường hợp 1: MỨC ĐỘ ĐỎ (NGUY HIỂM KHẨN CẤP) - CÓ LỬA HOẶC GAS VƯỢT QUÁ 300 PPM
    kitchenDevice.SV = 90;    // Mở toang cửa thông gió góc 90 độ
    kitchenDevice.RY1 = true; // Bật quạt hút khói/gas công suất lớn (Relay 1)
    // kitchenDevice.RY2 = true; // Bật hệ thống ngắt điện tổng/phun sương (Relay 2)
    kitchenDevice.BZ = true;  // Kích còi hú liên tục không ngừng
    kitchenSensor.canh_bao_chay = true; // Cập nhật trạng thái cảnh báo cháy để hiển thị trên TFT

    LOG_RED("⚠️ [CẢNH BÁO ĐỎ]: PHÁT HIỆN CHÁY HOẶC RÒ RỈ GAS CỰC KỲ NGUY HIỂM!");
    break;
  case 2:                      // Trường hợp 2: MỨC ĐỘ VÀNG (CẢNH BÁO CHÚ Ý) - GAS HƠI CAO (150-300 PPM) HOẶC QUÁ NÓNG (>50°C)
    kitchenDevice.SV = 45;     // Mở hé cửa thông gió góc 45 độ để thoáng khí
    kitchenDevice.RY1 = true;  // Bật quạt hút nhẹ (Relay 1)
    // kitchenDevice.RY2 = false; // Chưa cần kích hoạt Relay 2

    // Đảo trạng thái còi liên tục sau mỗi 200ms để tạo tiếng kêu "Tít... Tít... Tít..."
    kitchenDevice.BZ = !kitchenDevice.BZ;

    LOG_YELLOW("⚡ [CẢNH BÁO VÀNG]: Không khí có mùi gas nhẹ hoặc nhiệt độ bếp cao.");
    break;
  case 3:                      // Trường hợp 3: MỨC ĐỘ XANH (AN TOÀN) - KHÔNG CÓ NGUY HIỂM
    kitchenDevice.SV = 0;      // Đóng chặt cửa thông gió (0 độ)
    kitchenDevice.RY1 = false; // Tắt quạt hút
    // kitchenDevice.RY2 = false; // Tắt thiết bị phụ
    kitchenDevice.BZ = false;  // Tắt còi hoàn toàn
    kitchenSensor.canh_bao_chay = false; // Xóa trạng thái cảnh báo cháy
    break;
  default:
    break;
  }
}

void Manual() // nhận lệnh từ firebase để điều khiển trực tiếp
{
  // 1. Lấy góc quay Servo từ Firebase gán cho thiết bị
  kitchenDevice.SV = FB_DATA.servo_pos; 

  // 2. Lấy trạng thái nút nhấn Relay 1 (Quạt) từ Firebase
  kitchenDevice.RY1 = FB_DATA.relay1_btn; 

  // 3. Lấy trạng thái nút nhấn Relay 2 từ Firebase
  kitchenDevice.RY2 = FB_DATA.relay2_btn; 

  // 4. Lấy trạng thái nút nhấn Còi từ Firebase
  kitchenDevice.BZ = FB_DATA.buzzer_btn; 

  // digitalWrite(RELAY_1, FB_DATA.relay1_btn ? LOW : HIGH); // Relay kích mức Thấp để BẬT
  // digitalWrite(RELAY_2, FB_DATA.relay2_btn ? LOW : HIGH);
  // digitalWrite(buzzer, FB_DATA.buzzer_btn ? HIGH : LOW);

  // In log để dễ debug khi test qua Terminal
  // LOG_CYAN("Đang điều khiển bằng tay (Manual Mode)...");
}

void Task_Control(void *pvParameters)
{
  // printf("Task Control đã chạy\n");
  LOG_GREEN("Task Control đã chạy");

  kitchenDevice.SV = 0;
  kitchenDevice.RY1 = false; // false là TẮT
  kitchenDevice.RY2 = false;
  kitchenDevice.BZ = false;

  myServo.write(kitchenDevice.SV);
  digitalWrite(buzzer, LOW);
  digitalWrite(RELAY_1, HIGH); // Mức HIGH là TẮT (Đối với module Relay kích mức Thấp)
  digitalWrite(RELAY_2, HIGH);
  while (1)
  {
    // BẪY AN TOÀN TRƯỚC TIẾN: Nếu có cháy hoặc gas quá cao, luôn ưu tiên tự động xử lý (Mức Đỏ)
    if (kitchenSensor.gas > 300 || kitchenSensor.flame_detected)
    {
      kitchenSensor.canh_bao_chay = true;
      AuTo(1); // Ép buộc chạy Mức Đỏ bất kể đang ở chế độ Auto hay Manual
       // Cập nhật trạng thái cảnh báo cháy để hiển thị trên TFT
    }
    // Nếu không có nguy hiểm khẩn cấp, lúc này mới xét đến chế độ Auto / Manual thông thường
    else
    {
      if (FB_DATA.auto_mode)
      {
        if (kitchenSensor.gas > 150 || kitchenSensor.temperature > 50 )
        {
          AuTo(2); // Mức Vàng 
        }
        else
        {
          AuTo(3); // Mức Xanh
          kitchenSensor.canh_bao_chay = false; // Xóa trạng thái cảnh báo cháy
        }
      }
      else
      {
        Manual(); // Chạy chế độ điều khiển bằng tay bình thường khi an toàn
      }
    }

    if (myServo.read() != kitchenDevice.SV)
    {
      myServo.write(kitchenDevice.SV);
    }

    digitalWrite(RELAY_1, kitchenDevice.RY1 ? LOW : HIGH); // Relay kích mức Thấp để BẬT
    digitalWrite(RELAY_2, kitchenDevice.RY2 ? LOW : HIGH);
    digitalWrite(buzzer, kitchenDevice.BZ ? HIGH : LOW);

    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void setup()
{
  Serial.begin(115200);
  LOG_GREEN("=== KHỞI ĐỘNG HỆ THỐNG IOT CẢNH BÁO CHÁY VÀ RÒ RỈ GAS ===");

  khoi_tao();
  khoi_tao_tft();
  

  dht.begin();

  myServo.attach(SERVO); // Gắn chân servo, sử dụng giá trị min/max mặc định

  pinMode(RELAY_1, OUTPUT);
  pinMode(RELAY_2, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(button_adc, INPUT);

  digitalWrite(RELAY_1, HIGH); // high là tắt, low là bật
  digitalWrite(RELAY_2, HIGH);
  digitalWrite(buzzer, LOW);

  // LittleFS.format();

  xQueueData = xQueueCreate(10, sizeof(CB_Data)); // Tạo queue chứa tối đa 10 struct CB_Data

  LOG_GREEN("--- KÍCH HOẠT CÁC TASK FREERTOS ---");
  // --- CORE 0: CHUYÊN TRÁCH ĐỌC PHẦN CỨNG THÔ VÀ TRUYỀN THÔNG ---
  // Task_Sensor: Đọc cảm biến liên tục, không tốn RAM. Ưu tiên 3 để đọc số liệu chính xác
  xTaskCreatePinnedToCore(Task_Sensor, "Sensor", 4096, NULL, 3, &tSensor, 0);

  // Task_WiFi: Đẩy dữ liệu lên Firebase, cần nhiều RAM để xử lý chuỗi dữ liệu mạng
  xTaskCreatePinnedToCore(Task_WiFi, "WiFi", 8192, NULL, 1, &tWiFi, 0);

  // Task_Data: Đóng gói và xử lý trung gian biến struct
  xTaskCreatePinnedToCore(Task_Data, "Data", 16384, NULL, 1, &tData, 0);

  // --- CORE 1: CHUYÊN TRÁCH XỬ LÝ AN TOÀN VÀ ĐỒ HỌA HIỂN THỊ ---
  // Task_Control: Logic cứu hỏa, còi hú, relay. Phải ở Core 1 và ƯU TIÊN CAO NHẤT (Mức 4) để phản hồi tức thì
  xTaskCreatePinnedToCore(Task_Control, "Control", 4096, NULL, 4, &tcontrol, 1);

  // Task_Display: Vẽ giao diện TFT 1.8" (Sử dụng thư viện đồ họa ngốn rất nhiều RAM)
  xTaskCreatePinnedToCore(Task_Display, "Display", 8192, NULL, 2, &tDisplay, 1);
}

void loop()
{
// KIỂM TRA TRẠNG THÁI KHỞI ĐỘNG CỦA APP FIREBASE NGAY TẠI LOOP CHÍNH
  if (!firebaseReady && WiFi.status() == WL_CONNECTED && app.ready()) {
    firebaseReady = true;
    LOG_GREEN("Firebase: Sẵn sàng thực hiện kết nối đồng bộ dữ liệu!");
  }
  Database.loop();
  app.loop(); // Phải có loop trong khi chờ để Firebase hoạt động đúng, nếu không sẽ bị treo ở Task_Data khi chờ app.ready()
  // KHÔNG gọi app.loop() và Database.loop() ở đây nữa vì đã có trong Task_Data
  vTaskDelay(pdMS_TO_TICKS(1000)); 
}
