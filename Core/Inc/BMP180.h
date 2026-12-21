#ifndef BMP180_H
#define BMP180_H

#include "main.h"

#define BMP180_ADDR (0x76 << 1) // Adresse 0xEE pour STM32

void BMP180_Init(I2C_HandleTypeDef *hi2c);
float BMP180_ReadTemperature(void);
float BMP180_ReadPressure(void);

#endif
