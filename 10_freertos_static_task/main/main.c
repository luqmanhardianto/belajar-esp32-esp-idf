#include <stdio.h>
#include <stdbool.h>

#include <freertos/FreeRTOS.h>  // free rtos lig
#include <freertos/task.h>      // free rtos task lib

#include <driver/gpio.h>        // gpio lib

#include <esp_log.h>            // log lib

// rgb led pin mapping
const uint64_t red_led_pin = GPIO_NUM_46;
const uint64_t green_led_pin = GPIO_NUM_0;
const uint64_t blue_led_pin = GPIO_NUM_45;

const char *TAG ="red blink";

bool red_led_state = true;      // init true, electrical circuit is active low

#define stack_size configMINIMAL_STACK_SIZE  // stack size in bytes

StaticTask_t x_task_buffer;     // variable to hold task data structure

StackType_t stack_size_task_buffer[stack_size];     // array to use task stack

const BaseType_t core_zero = 0;

TaskHandle_t handle_task_red_blink = NULL;

void red_blink(void *param){
    configASSERT((uint32_t)param == 1UL);

    for (;;)
    {
        red_led_state = !red_led_state;                 // change state
        gpio_set_level(red_led_pin, red_led_state);     // update output state
        vTaskDelay(pdMS_TO_TICKS(500));                 // 500ms

    }
}

void task_red_blink(void){

    // create static task
    handle_task_red_blink = xTaskCreateStaticPinnedToCore(
        red_blink,              // func - implement task
        "task red blink",
        stack_size,             // stack size in bytes
        (void*)1,               // parameter passing into the task
        1,                      // task priority low 0 - 24 high
        stack_size_task_buffer, // array to use as task stack
        &x_task_buffer,
        core_zero
    );
}

void app_main(void)
{
    gpio_set_direction(red_led_pin, GPIO_MODE_OUTPUT);              // configure red led pin as output
    gpio_set_level(red_led_pin, red_led_state);                     // set output off (high), (low is turn on)

    task_red_blink();

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));
        ESP_LOGI(TAG,":%d bytes",uxTaskGetStackHighWaterMark(handle_task_red_blink));
    }
    
}
