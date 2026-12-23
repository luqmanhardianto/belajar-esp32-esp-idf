#include <stdio.h>

#include <freertos/task.h>
#include <freertos/FreeRTOS.h>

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
const uint8_t green_led_gpio = GPIO_NUM_0;
const uint64_t blue_led_gpio = GPIO_NUM_45;

void app_main(void)
{

}
