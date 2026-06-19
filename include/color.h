#ifndef COLOR_H
#define COLOR_H

#include <Arduino.h>


#define DEBUG_LOG 1 // Đổi thành 0 nếu muốn TẮT sạch toàn bộ log màu khi xuất xưởng

#define Hien_Mau_do 1
#define Hien_Mau_xanh 1
#define Hien_Mau_vang 1
#define Hien_Mau_cyan 1

#if DEBUG_LOG
    // 1. Định nghĩa mã màu ANSI
    #define TEXT_RESET   "\033[0m"
    #define TEXT_RED     "\033[31m"
    #define TEXT_GREEN   "\033[32m"
    #define TEXT_YELLOW  "\033[33m"
    #define TEXT_CYAN    "\033[36m"

    // 2. Định nghĩa các hàm dùng printf thuần túy (Bỏ chữ Serial.)
    #if Hien_Mau_do
        // Khi bật (bằng 1): Hiện chữ có màu đỏ bình thường
        #define LOG_RED(format, ...)    printf(TEXT_RED format TEXT_RESET "\n", ##__VA_ARGS__)
    #else
        // Khi tắt (bằng 0): Biến hàm thành vô hình, hoàn toàn không in gì ra Monitor
        #define LOG_RED(format, ...)    ((void)0)
    #endif

    #if Hien_Mau_xanh
        // Khi bật (bằng 1): Hiện chữ có màu xanh bình thường
        #define LOG_GREEN(format, ...)  printf(TEXT_GREEN format TEXT_RESET "\n", ##__VA_ARGS__)
    #else
        // Khi tắt (bằng 0): Biến hàm thành vô hình,
        #define LOG_GREEN(format, ...)  ((void)0)
    #endif
    
    #if Hien_Mau_vang
        // Khi bật (bằng 1): Hiện chữ có màu vàng bình thường
        #define LOG_YELLOW(format, ...) printf(TEXT_YELLOW format TEXT_RESET "\n", ##__VA_ARGS__)
    #else
        // Khi tắt (bằng 0): Biến hàm thành vô hình,
        #define LOG_YELLOW(format, ...) ((void)0)
    #endif

    #if Hien_Mau_cyan
        // Khi bật (bằng 1): Hiện chữ có màu cyan bình thường
        #define LOG_CYAN(format, ...)   printf(TEXT_CYAN format TEXT_RESET "\n", ##__VA_ARGS__)
    #else
        // Khi tắt (bằng 0): Biến hàm thành vô hình,
        #define LOG_CYAN(format, ...)   ((void)0)
    #endif



#else
    // Khi DEBUG_LOG = 0, xóa sổ toàn bộ để giải phóng RAM/Flash
    #define LOG_GREEN(format, ...) 
    #define LOG_RED(format, ...)   
    #define LOG_YELLOW(format, ...)
    #define LOG_CYAN(format, ...)
#endif


#endif // COLOR_H