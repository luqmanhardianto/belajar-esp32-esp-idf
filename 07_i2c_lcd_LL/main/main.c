#include <stdio.h>

#include <i2c_bus.h>
#include <pcf8574.h>
#include <lcd.h>

#include <esp_log.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

static const char *TAG="MAIN";

void app_main(void)
{
    i2c_master_bus_handle_t bus_handle;
    
    const i2c_bus_config_t i2c_config = {
        .port = I2C_NUM_0,
        .sda_io = 21,
        .scl_io = 22,
        .frequency = 100000
    };


    ESP_ERROR_CHECK(
        i2c_bus_init(&i2c_config, &bus_handle)
    );

    pcf8574_t pcf8574_config = {
        .address = 0x27,
        .frequency = 100000
    };

    ESP_ERROR_CHECK(
        pcf8574_init(&pcf8574_config,bus_handle)
    );

    lcd_t lcd = {
        .pcf8574 = &pcf8574_config,
        .cols = 16,
        .rows = 2
    };

    ESP_ERROR_CHECK(
        lcd_init(&lcd, lcd.cols, lcd.rows)
    );

    ESP_LOGI(TAG,"starting apps");

    char character[] = "note";

    ESP_ERROR_CHECK(
        lcd_write_string(&lcd,character)
    );

    ESP_ERROR_CHECK(
        lcd_screen_clear(&lcd)
    );

    esp_rom_delay_us(1000000);

    char capital[] = "NOTE";

    ESP_ERROR_CHECK(
        lcd_set_cursor(&lcd, 0,1)
    );

    ESP_ERROR_CHECK(
        lcd_write_string(&lcd,capital)
    );
}
