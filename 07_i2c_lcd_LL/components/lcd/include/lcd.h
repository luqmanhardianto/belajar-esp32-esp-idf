#pragma once

#include <stdint.h>
#include <pcf8574.h>
#include <esp_err.h>

// lcd configuration
typedef struct
{
    pcf8574_t *pcf8574;

    uint8_t cols;
    uint8_t rows;
} lcd_t;


/* lcd init */
esp_err_t lcd_init(
    lcd_t *lcd,
    uint8_t cols,
    uint8_t rows
);

esp_err_t lcd_screen_clear(
    lcd_t *lcd
);

esp_err_t lcd_set_cursor(
    lcd_t *lcd,
    uint8_t col,
    uint8_t row
);

esp_err_t lcd_write_char(
    lcd_t *lcd,
    char character
);

esp_err_t lcd_write_string(
    lcd_t *lcd,
    const char *string
);