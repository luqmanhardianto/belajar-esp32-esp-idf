#include <stdio.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <driver/gpio.h>

// gpio config
const uint8_t button_gpio = GPIO_NUM_2;
const uint8_t led_gpio = GPIO_NUM_4;

void app_main(void)
{
    // config button gpio pin
    const gpio_config_t button_config = {
        .pin_bit_mask = (1 << button_gpio),
        .mode = GPIO_MODE_INPUT,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
    };

    // set button gpio direction
    gpio_set_direction(button_gpio, GPIO_MODE_INPUT);

    // config button gpio pin
    gpio_config(&button_config);

}
