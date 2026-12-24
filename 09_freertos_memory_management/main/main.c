#include <stdio.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include <esp_log.h>

#include <driver/gpio.h>

/*
board               : esp32-s3-nano
manufacture         : waveshare
documentation board : https://www.waveshare.com/wiki/ESP32-S3-Nano
*/

/*
gpio config mapping led r / g / b
*/
const uint64_t red_led_gpio = GPIO_NUM_46;
const uint64_t green_led_gpio = GPIO_NUM_0;
const uint64_t blue_led_gpio = GPIO_NUM_45;

// tag
const char *TAG = "main";

// stack size init
const uint32_t two_k_bytes = 2048;

// core
const BaseType_t zero_core_id = 0;
const BaseType_t one_core_id = 1;


// create red led blink task, blinking red led in every 500 tick ms
void v_red_blink(void *pvParameters){
    while (1)
    {
        gpio_set_level(red_led_gpio, 0);    // turn on led
        vTaskDelay(pdMS_TO_TICKS(500));     // delay 500 ms
        gpio_set_level(red_led_gpio, 1);    // turn off led
        vTaskDelay(pdMS_TO_TICKS(500));     // delay 500 ms

        ESP_LOGI(TAG,"red free:%d bytes", uxTaskGetStackHighWaterMark(NULL));
    }
}

// create red task
void v_task_red_blink(void){
    static uint8_t ucParameterToPass;
    TaskHandle_t xHandle = NULL;

    xTaskCreatePinnedToCore(
        v_red_blink,        // func task is running
        "red_led_blink",        // task name
        1092,            // size of task
        &ucParameterToPass,     // parameter task
        1,                      // priority low - high | 0 - 24
        &xHandle,                // task handler
        zero_core_id            // core id
    );

    configASSERT(xHandle);
}


// green led blink every 1000 tick ms
void v_green_led_blink(void *pvparameters){
    while (1)
    {
        gpio_set_level(green_led_gpio, 0);  // turn on led
        vTaskDelay(pdMS_TO_TICKS(1000));    // delay 1000
        gpio_set_level(green_led_gpio,1);   // turn off led
        vTaskDelay(pdMS_TO_TICKS(1000));    // delay 1000

        ESP_LOGI(TAG,"green free:%d bytes", uxTaskGetStackHighWaterMark(NULL));
    }
}

//  create green task
void v_task_green_blink(void){
    static uint8_t ucParameterTopass;
    TaskHandle_t xHandle =NULL;

    xTaskCreatePinnedToCore(
        v_green_led_blink,  // FUNC TASK IS RUNNIGN
        "green led blink",  // name task
        1092,        // stack size
        &ucParameterTopass, // param to pass
        1,                  // priority
        &xHandle,           // task control block / task handler
        zero_core_id        // what core is running or core id
    );

    configASSERT(xHandle);
}

// func blue led blink every 2 sec
void v_blue_led_blink(void *pvParameters){
    while (1)
    {
        gpio_set_level(blue_led_gpio, 0);   // turn on led
        vTaskDelay(pdMS_TO_TICKS(2000));    // delay 2000
        gpio_set_level(blue_led_gpio, 1);   // turn off led
        vTaskDelay(pdMS_TO_TICKS(2000));    // delay 2000

        ESP_LOGI(TAG,"blue free:%d bytes", uxTaskGetStackHighWaterMark(NULL));
    }
}

// create blue led blink task
void v_task_blue_blink(void){
    uint8_t ucParameterToPass;
    TaskHandle_t xHandle = NULL;

    xTaskCreatePinnedToCore(
        v_blue_led_blink,   // blue blink func
        "blue led blink",   // task name
        two_k_bytes,        // stack size
        &ucParameterToPass, // pointer param
        1,                  // priority low 0 - 24 high
        xHandle,            // task control block
        zero_core_id        // core id
    );
}

void app_main(void)
{
    // red led config
    const gpio_config_t red_led_config = {
        .pin_bit_mask = (1ULL << red_led_gpio),
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    // apply config to set red led gpio as output
    gpio_config(&red_led_config);

    ESP_LOGI(TAG,"red led config");

    // green led config
    const gpio_config_t green_led_config = {
        .pin_bit_mask = (1ULL << green_led_gpio),
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    // apply config to set green led gpio as output
    gpio_config(&green_led_config);

    ESP_LOGI(TAG,"green led config");

    // blue led config
    const gpio_config_t blue_led_config = {
        .pin_bit_mask = (1ULL << blue_led_gpio),
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    // apply config to set blue_led_gpio as output
    gpio_config(&blue_led_config);

    ESP_LOGI(TAG,"blue led config");

    // default state is turn off (active low)
    gpio_set_level(red_led_gpio, 1);    //  red led off
    gpio_set_level(green_led_gpio, 1);  //  green led off
    gpio_set_level(blue_led_gpio, 1);   //  blue led off

    ESP_LOGI(TAG,"all led turn off");

    v_task_red_blink();
    v_task_green_blink();
    v_task_blue_blink();

}
