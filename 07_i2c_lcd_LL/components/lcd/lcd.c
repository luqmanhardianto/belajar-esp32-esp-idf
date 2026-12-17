#include <stdio.h>
#include "lcd.h"
#include "esp_check.h"

// lcd command
static const uint8_t lcd_init_command = 0x03;           //  0000_0011
static const uint8_t lcd_function_set_4bit = 0x02;      //  0000_0010
static const uint8_t lcd_function_set_4bit_2row = 0x28;  //  0010_1000
static const uint8_t lcd_display_off = 0x08;            //  0000_1000
static const uint8_t lcd_display_clear = 0x01;          //  0000_0001
static const uint8_t lcd_entry_mode_set = 0x06;         //  0000_0110
static const uint8_t lcd_display_control = 0x0C;        //  0000_1100

// private function declaration
static esp_err_t lcd_write_nibble(
    lcd_t *lcd,
    uint8_t nibble,
    uint8_t rs
);

static esp_err_t lcd_pulse_enable(
    lcd_t *lcd,
    uint8_t data
);

static esp_err_t lcd_send_byte(
    lcd_t *lcd,
    uint8_t data,
    uint8_t rs
);

static esp_err_t lcd_send_command(
    lcd_t *lcd,
    uint8_t command
);

// static esp_err_t lcd_send_data(
//     lcd_t *lcd,
//     uint8_t data
// );

static const char *TAG="lcd";


// implementation private func
// ==============================
// write nibble data using for 4bit interface lcd
static esp_err_t lcd_write_nibble(
    lcd_t *lcd,
    uint8_t nibble,
    uint8_t rs
)
{
    /*
    (nibble & 0x0F)<<4 - masking lower nibble only, and shift it to upper nibble
    (rs ? LCD_RS_BIT:0) - tenary operator, if rs true : LCD_RS_BIT, false : 0
    lcd->backlight - value of lcd backlight
    after all value calculate, combine it using OR operator
    */
    uint8_t data = ((nibble&0x0F)<<4) | (rs ? LCD_RS_BIT:0) | LCD_BL_BIT;

    // write nibble data
    ESP_RETURN_ON_ERROR(
        pcf8574_write(lcd->pcf8574, data), 
        TAG,
        "failed to write lcd nibble"
    );

    // pulse lcd enable
    ESP_RETURN_ON_ERROR(
        lcd_pulse_enable(lcd,data),
        TAG,
        "failed to pulse lcd enable"
    );

    return ESP_OK;
}

// pulse trigger function for nibble data sending to controller lcd
static esp_err_t lcd_pulse_enable(
    lcd_t *lcd,
    uint8_t data
){
    // enable high
    ESP_RETURN_ON_ERROR(
        pcf8574_write(lcd->pcf8574, data | LCD_E_BIT),
        TAG,
        "failed to set enable high"
    );

    esp_rom_delay_us(1);

    // enable low
    ESP_RETURN_ON_ERROR(
        pcf8574_write(lcd->pcf8574, data),
        TAG,
        "failed to set enable low"
    );

    esp_rom_delay_us(50);

    return ESP_OK;
}

static esp_err_t lcd_send_byte(
    lcd_t *lcd,
    uint8_t data,
    uint8_t rs
){
    // send upper nibble
    ESP_RETURN_ON_ERROR(
        lcd_write_nibble(lcd, data >> 4, rs),
        TAG,
        "failed to send upper nibble"
    );

    ESP_RETURN_ON_ERROR(
        lcd_write_nibble(lcd,data & 0x0F, rs),
        TAG,
        "failed to send lower nibble"
    );

    return ESP_OK;
}

// send command to lcd
static esp_err_t lcd_send_command(
    lcd_t *lcd,
    uint8_t command
){
    return lcd_send_byte(lcd,command,0);
}

// send data to lcd
static esp_err_t lcd_send_data(
    lcd_t *lcd,
    uint8_t data
){
    return lcd_send_byte(lcd,data,1);
}

/* lcd init */
esp_err_t lcd_init(
    lcd_t *lcd,
    uint8_t cols,
    uint8_t rows
){
    // param check
    ESP_LOGI(TAG,"check param init");
    if (lcd == NULL || lcd->pcf8574 == NULL || cols == 0 || rows == 0)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // lcd init sequence

    // wait after power lcd stabilize 50ms
    esp_rom_delay_us(50000); 

    // first command
    ESP_LOGI(TAG,"init %u",lcd_init_command);
    ESP_RETURN_ON_ERROR(
        lcd_write_nibble(lcd, lcd_init_command, 0),
        TAG,
        "failed init first command"
    );

    // wait 5 ms
    esp_rom_delay_us(5000);

    // second command
    ESP_LOGI(TAG,"init %u",lcd_init_command);
    ESP_RETURN_ON_ERROR(
        lcd_write_nibble(lcd, lcd_init_command, 0),
        TAG,
        "failed init second command"
    );

    // wait 150 us
    esp_rom_delay_us(150);

    // third command
    ESP_LOGI(TAG,"init %u",lcd_init_command);
    ESP_RETURN_ON_ERROR(
        lcd_write_nibble(lcd, lcd_init_command, 0),
        TAG,
        "failed init second command"
    );

    // wait 150 us
    esp_rom_delay_us(150);

    // function set 4 bit interface
    ESP_LOGI(TAG,"init %u",lcd_function_set_4bit);
    ESP_RETURN_ON_ERROR(
        lcd_write_nibble(lcd, lcd_function_set_4bit, 0),
        TAG,
        "failed set 4 bit interface"
    );

    // function set 4 bit interface with specify number of display lines and character font
    ESP_LOGI(TAG,"init %u",lcd_function_set_4bit_2row);
    ESP_RETURN_ON_ERROR(
        lcd_send_command(lcd, lcd_function_set_4bit_2row),
        TAG,
        "failed set 4 bit with 2 row config"
    );

    // display off
    ESP_LOGI(TAG,"init %u",lcd_display_off);
    ESP_RETURN_ON_ERROR(
        lcd_send_command(lcd, lcd_display_off),
        TAG,
        "failed set lcd display off"
    );

    // display clear
    ESP_LOGI(TAG,"init %u",lcd_display_clear);
    ESP_RETURN_ON_ERROR(
        lcd_send_command(lcd, lcd_display_clear),
        TAG,
        "failed set lcd display clear"
    );

    // wait 2ms
    esp_rom_delay_us(2000);

    // lcd entry mode set
    ESP_LOGI(TAG,"init %u",lcd_entry_mode_set);
    ESP_RETURN_ON_ERROR(
        lcd_send_command(lcd, lcd_entry_mode_set),
        TAG,
        "failed set entry mode"
    );
    // end of lcd init sequence

    // enable on, display on
    ESP_LOGI(TAG,"init %u", lcd_display_control);
    ESP_RETURN_ON_ERROR(
        lcd_send_command(lcd, lcd_display_control),
        TAG,
        "failed display on"
    );

    return ESP_OK;
}

esp_err_t lcd_screen_clear(
    lcd_t *lcd
){
    // param check
    if (lcd == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // screen clear command
    ESP_LOGI(TAG,"%u", lcd_display_clear);
    ESP_RETURN_ON_ERROR(
        lcd_send_command(lcd, lcd_display_clear),
        TAG,
        "failed screen clear"
    );

    return ESP_OK;
}

esp_err_t lcd_write_char(
    lcd_t *lcd,
    char character
){
    // param check
    if (lcd == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    return lcd_send_data(lcd, (uint8_t)character);
}

esp_err_t lcd_write_string(
    lcd_t *lcd,
    const char *string
){
    // param check
    if (lcd == NULL || string == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    while (*string)
    {
        esp_err_t ret = lcd_write_char(lcd, *string);

        if (ret != ESP_OK)
        {
            return ret;
        }

        string++;
    }
    
    return ESP_OK;
}