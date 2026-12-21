#ifndef __LCD_H
#define __LCD_H

#include "stm32c0xx_hal.h"
void lcd_clear_line(uint8_t line);
void lcd_init(I2C_HandleTypeDef *hi2c);
void lcd_send_cmd(char cmd);
void lcd_send_data(char data);
void lcd_send_string(char *str);
void lcd_put_cur(int row, int col);
void lcd_clear(void);
void lcd_backlight(uint8_t state);

#endif
