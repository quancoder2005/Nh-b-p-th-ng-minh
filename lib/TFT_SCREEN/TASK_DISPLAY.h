#ifndef TASK_DISPLAY_H
#define TASK_DISPLAY_H

#include <Arduino.h>
#include "tft_screen.h"
#include "color.h"
#include "config.h"

extern QueueHandle_t xQueueData;
extern TASK_STATUS tasks; // Từ khóa extern rất quan trọng


void Task_Display(void *pvParameters);
void trang_khoi_dong();

#endif // TASK_DISPLAY_H