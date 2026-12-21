#include "bmp180.h"

static I2C_HandleTypeDef *bmp_i2c;
static float wokwi_temp = 25.0f;
static float wokwi_press = 1013.0f;

void BMP180_Init(I2C_HandleTypeDef *hi2c)
{
    bmp_i2c = hi2c;

    uint8_t cmd = 0x2E;
    uint8_t data[2] = {0};

    // Essai lecture avec commande standard
    HAL_I2C_Mem_Write(bmp_i2c, BMP180_ADDR, 0xF4, 1, &cmd, 1, 200);
    HAL_Delay(50);
    HAL_I2C_Mem_Read(bmp_i2c, BMP180_ADDR, 0xF6, 1, data, 2, 200);

    // Si Wokwi repond avec une valeur non nulle on l'utilise
    int16_t raw = (int16_t)(data[0] << 8 | data[1]);
    if (raw != 0) {
        wokwi_temp = (float)raw / 10.0f;
    }
}

float BMP180_ReadTemperature(void)
{
    uint8_t cmd = 0x2E;
    uint8_t data[2] = {0};

    HAL_I2C_Mem_Write(bmp_i2c, BMP180_ADDR, 0xF4, 1, &cmd, 1, 200);
    HAL_Delay(50);
    HAL_I2C_Mem_Read(bmp_i2c, BMP180_ADDR, 0xF6, 1, data, 2, 200);

    int16_t raw = (int16_t)(data[0] << 8 | data[1]);
    if (raw != 0) {
        return (float)raw / 10.0f;
    }
    return wokwi_temp;
}

float BMP180_ReadPressure(void)
{
    uint8_t cmd = 0x34;
    uint8_t data[3] = {0};

    HAL_I2C_Mem_Write(bmp_i2c, BMP180_ADDR, 0xF4, 1, &cmd, 1, 200);
    HAL_Delay(50);
    HAL_I2C_Mem_Read(bmp_i2c, BMP180_ADDR, 0xF6, 1, data, 3, 200);

    int32_t raw = ((int32_t)data[0] << 16 |
                   (int32_t)data[1] << 8  |
                    data[2]);

    if (raw != 0) {
        return (float)raw / 100.0f;
    }
    return wokwi_press;
}
