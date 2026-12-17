#pragma once

/*
datasheet lcd1602
https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/5773/CN0295D%20other%20related%20document.pdf
*/

// lcd pin mapping
const uint8_t LCD_RS_BIT = (1<<0);  //  RS pin  = 0000_0001
const uint8_t LCD_RW_BIT = (1<<1);  //  RW pin  = 0000_0010    
const uint8_t LCD_E_BIT = (1<<2);   //  E pin   = 0000_0100
const uint8_t LCD_BL_BIT = (1<<3);  //  BL pin  = 0000_0100

// lcd command
const uint8_t lcd_init_command = 0x03;              //  0000_0011
const uint8_t lcd_function_set_4bit = 0x02;         //  0000_0010
const uint8_t lcd_function_set_4bit_2row = 0x28;    //  0010_1000
const uint8_t lcd_display_off = 0x08;               //  0000_1000
const uint8_t lcd_display_clear = 0x01;             //  0000_0001
const uint8_t lcd_entry_mode_set = 0x06;            //  0000_0110
const uint8_t lcd_display_control = 0x0C;           //  0000_1100