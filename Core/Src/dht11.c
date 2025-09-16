#include "dht11.h"
#include "main.h"

static TIM_HandleTypeDef *dht_htim = NULL;   // Con trỏ tới Timer dùng để delay microsecond
extern TIM_HandleTypeDef htim2;

uint8_t int_Tem = 0;
uint8_t int_Hum = 0;
uint8_t float_Tem = 0;
uint8_t float_Hum = 0;
uint8_t CheckSum = 0;

static void delay_us(uint16_t time_us) {
  HAL_TIM_Base_Start(&htim2);
	htim2.Instance->CNT = 0;  //Instance la con tro struct, CNT bat dau tu 0
	while(htim2.Instance->CNT < time_us) {}  //Ban chat la delay time us
	HAL_TIM_Base_Stop(&htim2);
}


// Hàm cấu hình chân PA2 là output
static void DHT11_SetPinOutput() {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

// Hàm cấu hình chân PA2 là input
static void DHT11_SetPinInput() {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

void DHT11_Start() {
  DHT11_SetPinOutput();                        // Đặt chân PA2 thành output
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET); // Keo len cao
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);   // Kéo xuong thap
  HAL_Delay(20);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET); // Kéo len cao
  delay_us(30);
  DHT11_SetPinInput();                         // Đổi chân sang input để DHT11 phản hồi

  while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == 1); // doi = 0
  while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == 0); // doi = 1
  while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == 1); // doi = 0
  // Sau khi xong 3 bước này -> bắt đầu đọc 40 bit dữ liệu
}

uint8_t DHT11_Read_byte() {
  uint8_t res = 0;
  for(int i = 0; i < 8; i++) {   //doc 8 bit
	while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == 0) {}   //doi = 1 
	delay_us(40);
	if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == 1) {
	  res = (res << 1) | 1;   // bit 1
	} else {
	  res = res << 1;   // bit 0
	}
    while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == 1) {}   //doi = 0
  }
  return res;
}

void DHT11_Handle() {    //doc du lieu lien tuc
  DHT11_Start();
  //4 byte: int_Hum -> float_Hum -> int_Tem -> float_Tem
  //1 byte: CheckSum
  int_Hum = DHT11_Read_byte();
  float_Hum = DHT11_Read_byte();
  int_Tem = DHT11_Read_byte();
  float_Tem = DHT11_Read_byte();
  CheckSum = DHT11_Read_byte();
}