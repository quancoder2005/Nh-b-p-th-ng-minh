#include "TASK_DISPLAY.h"

extern TASK_STATUS tasks;
extern CB_Data kitchenSensor;
extern HeThong he_thong;


void trang_khoi_dong()
{
    tft_chu("KHOI DONG", "", 10, 10, 2, ST7735_GREEN);
    tft_chu("TASK_DISPLAY: ", tasks.Task_Display ? "ON" : "OFF", 10, 40, 1, ST7735_CYAN,tasks.Task_Display ? ST7735_GREEN : ST7735_RED);
    tft_chu("TASK_CONTROL: ", tasks.Task_Control ? "ON" : "OFF", 10, 60, 1, ST7735_CYAN,tasks.Task_Control ? ST7735_GREEN : ST7735_RED);
    tft_chu("TASK_DATA: ", tasks.Task_Data ? "ON" : "OFF", 10, 80, 1, ST7735_CYAN,tasks.Task_Data ? ST7735_GREEN : ST7735_RED);
    tft_chu("TASK_SENSOR: ", tasks.Task_Sensor ? "ON" : "OFF", 10, 100, 1, ST7735_CYAN,tasks.Task_Sensor ? ST7735_GREEN : ST7735_RED);
    tft_chu("TASK_WIFI: ", tasks.Task_WiFi ? "ON" : "OFF", 10, 120, 1, ST7735_CYAN,tasks.Task_WiFi ? ST7735_GREEN : ST7735_RED);
}


// void index(bool reset){
//     char buffer_gas[15];
//     char buffer_temp[15];
//     char buffer_humi[15];

//     sprintf(buffer_gas, "%.1f ppm   ", kitchenSensor.gas);
//     sprintf(buffer_temp, "%.1f C     ", kitchenSensor.temperature);
//     sprintf(buffer_humi, "%.1f %%     ", kitchenSensor.humidity);

    

//     if(reset){
//         tft.fillScreen(ST7735_BLACK);
//         tft_chu("HE THONG", "", 10, 10, 2, ST7735_GREEN);
//     }


//     // tft_chu("CANH BAO:", "", 10, 40, 2, ST7735_YELLOW, ST7735_WHITE);
//     tft_chu("GAS: ", buffer_gas, 10, 50, 1, ST7735_RED, ST7735_WHITE);
//     tft_chu("TEMP: ", buffer_temp, 10, 70, 1, ST7735_RED, ST7735_WHITE);
//     tft_chu("HUMI: ", buffer_humi, 10, 90, 1, ST7735_RED, ST7735_WHITE);

    

// }

void index(bool reset) {
    char buffer_gas[20];
    char buffer_temp[20];
    char buffer_humi[20];

    // Dinh format chuoi co dinh do dai de chong lem chu/rac chu khi so thay doi
    sprintf(buffer_gas, "%.0f ppm  ", kitchenSensor.gas);
    sprintf(buffer_temp, "%.1f", kitchenSensor.temperature);
    sprintf(buffer_humi, "%.1f", kitchenSensor.humidity);

    // 🌟 1. VE KHUNG CO DINH (CHI CHAY DUNG 1 LAN LUC RESET = TRUE)
    if (reset) {
        tft.fillScreen(ST7735_BLACK); // Xoa toan nen ve den

        // --- TOP BAR ---
        tft_chu("NHA BEP", "", 5, 4, 1, ST7735_CYAN, ST7735_BLACK);
        tft.drawFastHLine(0, 16, 128, ST7735_GREEN); // Duong ke ngang tren

        // --- KHOI CAM BIEN GAS (Dong khung chu nhat trung tam)
        // tft.drawRect(4, 20, 120, 55, ST7735_GREEN); 
        tft_chu("NONG DO GAS", "", 35, 24, 1, ST7735_YELLOW, ST7735_BLACK);
        // tft_chu("ppm", "", 85, 42, 2, ST7735_YELLOW, ST7735_BLACK);

        // --- KHOI MOI TRUONG (Chia doi thanh 2 o vuong ben duoi)
        tft.drawRect(4, 80, 58, 42, ST7735_GREEN);  // O Nhiet do (Trai)
        tft.drawRect(66, 80, 58, 42, ST7735_GREEN); // O Do am (Phai)
        
        tft_chu("NHIET DO", "", 10, 84, 1, ST7735_WHITE, ST7735_BLACK);
        tft_chu("C", "", 46, 105, 1, ST7735_GREEN, ST7735_BLACK); // Chu C don vi
        
        tft_chu("DO AM", "", 74, 84, 1, ST7735_WHITE, ST7735_BLACK);
        tft_chu("%", "", 110, 105, 1, ST7735_GREEN, ST7735_BLACK); // Dau % don vi

        // --- BOTTOM BAR ---
        tft.drawFastHLine(0, 126, 128, ST7735_GREEN); // Duong ke ngang duoi
    }

    // 🌟 2. CAP NHAT DU LIEU THAY DOI LIEN TUC (TRONG WHILE)

    // Trang thai ket noi mang (Goc tren cung ben phai)

    tft_chu("WIFI:", he_thong.connet_wifi ? "ON " : "OFF", 75, 4, 1, ST7735_CYAN, he_thong.connet_wifi ? ST7735_GREEN : ST7735_RED);
    // Cap nhat So Gas chu to (Size = 2) o chinh giua o Gas
    // Tu dong doi mau chu sang Do neu vuor nguong 300 PPM đe canh bao
    uint16_t mau_gas = (kitchenSensor.gas > 300.0f) ? ST7735_RED : ST7735_GREEN;
    tft_chu(buffer_gas, "", 10, 42, 2, mau_gas, ST7735_BLACK);

    // DO HOA CHAY: Thanh Progress Bar bieu dien muc do Gas (Dai toi da 104 pixel)
    // Giap lap Gas tu 0 -> 1000 ppm tuong ung chieu dai thanh tu 0 -> 104 pixel
    int thanh_len = (int)(kitchenSensor.gas * 104.0f / 1000.0f);
    if (thanh_len > 104) thanh_len = 104; 
    if (thanh_len < 0) thanh_len = 0;

    // Xoa vung thanh cu bang mau den truoc, roi de thanh mau moi len đe chong giat
    tft.fillRect(12, 60, 104, 6, ST7735_BLACK); 
    tft.fillRect(12, 60, thanh_len, 6, mau_gas); 

    // Cap nhat so thap phan Nhiet do & Do am vao giua o
    tft_chu(buffer_temp, "", 10, 105, 1, ST7735_ORANGE, ST7735_BLACK);
    tft_chu(buffer_humi, "", 72, 105, 1, ST7735_BLUE, ST7735_BLACK);

    // Cap nhat che do dieu khien va trang thai thiet bi o day man hinh
    
    tft_chu("MODE:", FB_DATA.auto_mode ? "AUTO" : "MANU", 6, 134, 1, ST7735_WHITE, FB_DATA.auto_mode ? ST7735_GREEN : ST7735_YELLOW);
    tft_chu("LUA:", kitchenSensor.canh_bao_chay ? "ON " : "OFF", 68, 134, 1, ST7735_WHITE, kitchenSensor.canh_bao_chay ? ST7735_GREEN : ST7735_RED);
            
    tft_chu("QUAT:", FB_DATA.relay2_btn || kitchenDevice.RY2 ? "ON " : "OFF", 6, 148, 1, ST7735_WHITE, FB_DATA.relay2_btn || kitchenDevice.RY2 ? ST7735_GREEN : ST7735_RED);
            
    tft_chu("DEN:", FB_DATA.relay1_btn || kitchenDevice.RY1 ? "ON " : "OFF", 68, 148, 1, ST7735_WHITE, FB_DATA.relay1_btn || kitchenDevice.RY1 ? ST7735_GREEN : ST7735_RED);

}

void Task_Display(void *pvParameters)
{
    // printf("Task Display đã chạy\n");
    LOG_GREEN("Task Display đã chạy");
    CB_Data nhan_data;

    tasks.Task_Display = true;

    trang_khoi_dong();
    vTaskDelay(2000 / portTICK_PERIOD_MS); // Delay 2 giây để hiển thị thông tin khởi động
    bool chest_reset = true; // Biến để theo dõi trạng
    index(chest_reset); // Hiển thị thông tin ban đầu
    chest_reset = false; // Sau lần hiển thị đầu tiên, đặt lại biến để không reset

    while (1)
    {
        // nhận dữ liệu từ Task_Sensor
        // Thay portMAX_DELAY bằng timeout 500ms để task không bị treo
        if (xQueueReceive(xQueueData, &nhan_data, pdMS_TO_TICKS(500)) == pdPASS)
        {
            kitchenSensor = nhan_data;
            // LOG_GREEN("Nhiệt độ: %.2f°C | Độ ẩm: %.2f%% | Nồng độ khí: %.2f PPM | Có lửa: %s", nhan_data.temperature, nhan_data.humidity, nhan_data.gas, nhan_data.flame_detected ? "Có" : "Không");
        }
        index(chest_reset);


        // Đảm bảo task có thời gian nghỉ để các task khác chạy
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}