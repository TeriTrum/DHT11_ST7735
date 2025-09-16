#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f1xx_hal.h"  

// extern: Biến toàn cục để lưu kết quả đọc được
extern uint8_t int_Tem;  // Nhiệt độ nguyên
extern uint8_t int_Hum;  // Độ ẩm nguyên
extern uint8_t float_Tem;  // Nhiệt độ thực
extern uint8_t float_Hum;  // Độ ẩm thực
extern uint8_t CheckSum;

// Khai báo hàm
void DHT11_Init(TIM_HandleTypeDef *htim);  // gọi 1 lần trong main, truyền &htim2
void DHT11_Start();
uint8_t DHT11_Read_byte();
void DHT11_Handle();  // Hàm gọi để đọc cả nhiệt độ và độ ẩm

#endif /* __DHT11_H */
