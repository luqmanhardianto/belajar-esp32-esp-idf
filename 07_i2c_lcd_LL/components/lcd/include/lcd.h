#pragma once

#include <stdint.h>
#include <pcf8574.h>
#include <esp_err.h>

// lcd pin mapping
#define LCD_RS_BIT (1<<0)
#define LCD_RW_BIT (1<<1)
#define LCD_E_BIT (1<<2)
#define LCD_BL_BIT (1<<3)   //  0000_0100

#define LCD_D4_BIT (1<<4)
#define LCD_D5_BIT (1<<5)
#define LCD_D6_BIT (1<<6)
#define LCD_D7_BIT (1<<7)

/*
datasheet lcd1602
https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/5773/CN0295D%20other%20related%20document.pdf
*/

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

esp_err_t lcd_write_char(
    lcd_t *lcd,
    char character
);

esp_err_t lcd_write_string(
    lcd_t *lcd,
    const char *string
);