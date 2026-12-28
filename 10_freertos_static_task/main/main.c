#include <stdio.h>

#include <freertos/FreeRTOS.h>  // free rtos lig
#include <freertos/task.h>      // free rtos task lib

#include <driver/gpio.h>        // gpio lib

#include <esp_log.h>            // log lib

// rgb led pin mapping
const uint64_t red_led_pin = GPIO_NUM_46;
const uint64_t green_led_pin = GPIO_NUM_0;
const uint64_t blue_led_pin = GPIO_NUM_45;

void app_main(void)
{

}
