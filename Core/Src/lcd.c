#include "lcd.h"
#include "stm32c0xx_hal.h"

// Adresse I2C du LCD (change 0x27 → 0x3F si besoin)
#define LCD_ADDR (0x27 << 1)

I2C_HandleTypeDef *lcd_i2c;
static uint8_t backlight = 0x08;  // Backlight ON

// Fonction interne pour envoyer données
static void lcd_write(uint8_t data)
{
    HAL_I2C_Master_Transmit(lcd_i2c, LCD_ADDR, &data, 1, 100);
}

// Envoi d'un demi-octet (4 bits)
static void lcd_send_nibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data = nibble | rs | backlight;

    lcd_write(data | 0x04);  // EN = 1
    HAL_Delay(1);
    lcd_write(data & ~0x04); // EN = 0
}

// Commande
void lcd_send_cmd(char cmd)
{
    lcd_send_nibble(cmd & 0xF0, 0x00);
    lcd_send_nibble((cmd << 4) & 0xF0, 0x00);
}

// Donnée
void lcd_send_data(char data)
{
    lcd_send_nibble(data & 0xF0, 0x01);
    lcd_send_nibble((data << 4) & 0xF0, 0x01);
}

// Initialisation
void lcd_init(I2C_HandleTypeDef *hi2c)
{
    lcd_i2c = hi2c;

    HAL_Delay(50);

    // Séquence d'initialisation
    lcd_send_nibble(0x30, 0);
    HAL_Delay(5);
    lcd_send_nibble(0x30, 0);
    HAL_Delay(1);
    lcd_send_nibble(0x30, 0);
    HAL_Delay(10);

    lcd_send_nibble(0x20, 0); // mode 4 bits
    HAL_Delay(10);

    lcd_send_cmd(0x28); // 2 lignes, 5x8
    lcd_send_cmd(0x0C); // display ON
    lcd_send_cmd(0x06); // incrément
    lcd_send_cmd(0x01); // clear
    HAL_Delay(2);
}

// Envoyer une chaîne
void lcd_send_string(char *str)
{
    while (*str) lcd_send_data(*str++);
}

// Position curseur
void lcd_put_cur(int row, int col)
{
    uint8_t addr;

    if (row == 0)
        addr = 0x80 + col;
    else
        addr = 0xC0 + col;

    lcd_send_cmd(addr);
}

// Effacer écran
void lcd_clear(void)
{
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

// Backlight
void lcd_backlight(uint8_t state)
{
    if (state)
        backlight = 0x08;
    else
        backlight = 0x00;

    lcd_write(backlight);
}
void lcd_clear_line(uint8_t line)
{
    lcd_put_cur(line, 0);
    lcd_send_string("                "); // 16 espaces (LCD 16x2)
}
