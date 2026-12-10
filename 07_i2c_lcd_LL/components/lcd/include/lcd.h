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

    uint8_t backlight;
    uint8_t display_control;
} lcd_t;


/* lcd init */
esp_err_t lcd_init(
    lcd_t *lcd,
    uint8_t cols,
    uint8_t rows
);