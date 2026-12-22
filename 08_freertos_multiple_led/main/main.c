#include <stdio.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <driver/gpio.h>

#include <esp_log.h>

/*
board           : esp32-s3 nano
product desc    : https://docs.waveshare.com/ESP32-S3-Nano
schematic board : https://files.waveshare.com/wiki/ESP32-S3-Nano/ESP32-S3-Nano-Schematic.pdf 
*/

// gpio config
const uint8_t button_gpio = GPIO_NUM_2;

const uint64_t blue_led_gpio = GPIO_NUM_45;
const uint64_t red_led_gpio = GPIO_NUM_46;
const uint64_t green_led_gpio = GPIO_NUM_0;

// tag log
const char *TAG = "main";

// func for button read task
void button_read(void *pvParameters){
        ESP_LOGI(
                TAG,
                " button_read"
            );
    uint8_t button_state;

    while (1)
    {
        // read button state
        // high is pressed
        button_state = gpio_get_level(button_gpio);

        // button is pressed
        if (button_state == 1)
        {
            ESP_LOGI(
                TAG,
                "button state: %d", button_state
            );
        }
        

        // read every 50ms - blocking
        vTaskDelay(pdMS_TO_TICKS(50));
    }

}

// function create button read task - running at core 1, priority 5
void button_task(void){
    ESP_LOGI(
                TAG,
                " button_task"
            );
    static uint8_t ucParameterToPass;
    TaskHandle_t xHandle = NULL;

    xTaskCreatePinnedToCore(
        button_read,
        "button read task",
        2048,
        &ucParameterToPass,
        5,
        &xHandle,
        1
    );

    configASSERT(xHandle);
}

void led_toggle(void *pvParameters){
    ESP_LOGI(
                TAG,
                " led_toggle"
            );

    uint8_t led_state = false;

    while (1)
    {
        gpio_set_level(red_led_gpio,!led_state);
        gpio_set_level(green_led_gpio, led_state);
        gpio_set_direction(blue_led_gpio, !led_state);
        ESP_LOGI(
                TAG,
                "led state:%d",!led_state
            );
        vTaskDelay(pdMS_TO_TICKS(500));
        led_state = !led_state;
    }
    
}

// create led task - priority 5 - core 0
void led_task(void){
    ESP_LOGI(
                TAG,
                " led_task"
            );
    static uint8_t ucParameterToPass;
    TaskHandle_t xHandle = NULL;

    xTaskCreatePinnedToCore(
        led_toggle,
        "led_task",
        2048,
        &ucParameterToPass,
        5,
        &xHandle,
        0
    );
    configASSERT(xHandle);
}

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

    // set config led_gpio
    const gpio_config_t red_led_config = {
        .pin_bit_mask = (1ULL < red_led_gpio),
        .mode = GPIO_MODE_OUTPUT
    };

    const gpio_config_t green_led_config= {
        .pin_bit_mask = (1ULL < green_led_gpio),
        .mode = GPIO_MODE_OUTPUT
    };

    const gpio_config_t blue_led_config = {
        .pin_bit_mask = (1ULL << blue_led_gpio),
        .mode = GPIO_MODE_OUTPUT,
    };

    // set led_gpio direction
    gpio_set_direction(red_led_gpio, GPIO_MODE_OUTPUT);
    gpio_set_direction(green_led_gpio, GPIO_MODE_OUTPUT);
    gpio_set_direction(blue_led_gpio, GPIO_MODE_OUTPUT);

    // config led_gpio
    gpio_config(&red_led_config);
    gpio_config(&green_led_config);
    gpio_config(&blue_led_config);

    gpio_set_level(red_led_gpio, false);
    gpio_set_level(green_led_gpio, false);
    gpio_set_level(blue_led_gpio, false);

    button_task();
    led_task();
}
