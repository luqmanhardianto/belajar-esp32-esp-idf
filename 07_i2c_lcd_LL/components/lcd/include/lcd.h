#pragma once

#include <stdint.h>
#include <pcf8574.h>
#include <esp_err.h>

// lcd pin mapping
#define LCD_RS_BIT (1<<0)
#define LCD_RW_BIT (1<<1)
#define LCD_E_BIT (1<<2)
#define LCD_BL_BIT (1<<3)

#define LCD_D4_BIT (1<<4)
#define LCD_D5_BIT (1<<5)
#define LCD_D6_BIT (1<<6)
#define LCD_D7_BIT (1<<7)

// lcd configuration
typedef struct
{
    pcf8574_t *pcf8574;

    uint8_t rows;
    uint8_t columns;

    uint8_t backlight;
    uint8_t display_control;
} lcd_t;


/* lcd init */
esp_err_t lcd_init(
    lcd_t *lcd,
    uint8_t cols,
    uint8_t rows
);

/* lcd display control */
esp_err_t lcd_clear(lcd_t *lcd);
esp_err_t lcd_home(lcd_t *lcd);

/* lcd cursor control */
esp_err_t lcd_set_cursor(
    lcd_t *lcd,
    uint8_t row,
    uint8_t column
);

/* lcd data transmission */
esp_err_t lcd_write_char(
    lcd_t *lcd, 
    char character
);

esp_err_t lcd_write_string(
    lcd_t *lcd, 
    const char *string
);