#pragma once

/*
datasheet lcd1602
https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/5773/CN0295D%20other%20related%20document.pdf
*/

// lcd pin mapping
static const uint8_t LCD_RS_BIT = (1<<0);  //  RS pin  = 0000_0001
static const uint8_t LCD_RW_BIT = (1<<1);  //  RW pin  = 0000_0010    
static const uint8_t LCD_E_BIT = (1<<2);   //  E pin   = 0000_0100
static const uint8_t LCD_BL_BIT = (1<<3);  //  BL pin  = 0000_0100

// lcd init command
static const uint8_t lcd_init_command = 0x03;              //  0000_0011
static const uint8_t lcd_function_set_4bit = 0x02;         //  0000_0010
static const uint8_t lcd_function_set_4bit_2row = 0x28;    //  0010_1000
static const uint8_t lcd_display_clear = 0x01;             //  0000_0001
static const uint8_t lcd_entry_mode_set = 0x06;            //  0000_0110

const typedef  enum : uint8_t {
    CMD_ALL_OFF = 0x08,                 //  0000_1000   all off
    CMD_DISPLAY = (0x08 | 0x04),        //  0000_1100   display on
    CMD_CURSOR = (0x08 | 0x02),         //  0000_1010   cursor on
    CMD_BLINK = (0x08 | 0x01),          //  0000_1001   blingking cursor on
    CMD_ALL_ON = (0x08 | 0x07),         //  0000_1111   all on
    CMD_DISPLAY_CURSOR = (0x08 | 0x06), //  0000_1110   display, cursor on
    CMD_DISPLAY_BLINK = (0x08 | 0x05),  //  0000_1101   display, blinking cursor on
    CMD_CURSOR_BLINK = (0x08 | 0x03),   //  0000_1011   cursor, blinking cursor on
} lcd_display_control;

const uint8_t lcd_set_ddram_address = 0x80;     //  1000_000    set CGRAM address in address counter

const uint8_t row_offset[]= {
    0x00,
    0x40,
};