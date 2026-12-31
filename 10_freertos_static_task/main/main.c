#include <stdio.h>
#include <freertos/FreeRTOS.h>  // free rtos lig
#include <freertos/task.h>      // free rtos task lib
#include <driver/gpio.h>        // gpio lib
#include <esp_log.h>            // log lib
#include <esp_err.h>            // error log check
#include <esp_task_wdt.h>       // watchdog

static const char *TAG = "led blink";

// rgb led pin mapping
#define red_led_pin     GPIO_NUM_46
#define green_led_pin   GPIO_NUM_0
#define blue_led_pin    GPIO_NUM_45

// timing mapping
#define red_period_ms       500U
#define green_period_ms      1000U
#define blue_period_ms      2000U

#define stack_size (configMINIMAL_STACK_SIZE * 2U)  // define stack size  for gpio + watchdog to verify high water mark 2048
#define task_priority   (tskIDLE_PRIORITY + 2U)     // task priority
#define core_zero 0     // core id 0

typedef struct {
    const char *taskName;   // task name
    gpio_num_t gpio_pin;    // gpio pin number
    uint32_t period_ms;     // period ms blink
    BaseType_t core_id;     // core id
} led_task_config_t;

// enumeration led id
typedef enum {
    LED_ID_RED = 0,     // index 0
    LED_ID_GREEN,       // index 1
    LED_ID_BLUE,        // index 2
    LED_ID_COUNT        // index 3
} led_id_t;

// static allocation memory in internal DRAM (.bss)
static StaticTask_t s_led_tcb[LED_ID_COUNT];    // tcb array 3 index
static StackType_t s_led_stack[LED_ID_COUNT][stack_size];   // task stack array 3 index each index have stack size 
static TaskHandle_t s_led_handles[LED_ID_COUNT] = {NULL};   // task handler array 3 index, each index equal NULL

// const config for each index. this format is [index] = {value}
static const led_task_config_t led_task_config[LED_ID_COUNT] = {
    [LED_ID_RED] = {.taskName = "red task", .gpio_pin = red_led_pin, .period_ms = red_period_ms, .core_id = core_zero},
    [LED_ID_GREEN] = {.taskName = "green task", .gpio_pin = green_led_pin, .period_ms = green_period_ms, .core_id = core_zero},
    [LED_ID_BLUE] = {.taskName = "blue task", .gpio_pin = blue_led_pin, .period_ms = blue_period_ms, .core_id = core_zero}
};

// task function
static void ledBlinkTask(void *pvParameters){

    configASSERT(pvParameters != NULL);     // validate pointer
    const led_task_config_t *config = (const led_task_config_t*)pvParameters;   // convert from void to led_task_config_t

    // validate configuration
    configASSERT(GPIO_IS_VALID_OUTPUT_GPIO(config->gpio_pin));  // check gpio is valid output
    configASSERT(config->period_ms > 0);    // check period must greater than 0

    esp_err_t err = esp_task_wdt_add(NULL);     // register task to watchdof
    configASSERT(err == ESP_OK);    // check is watchdog register

    uint32_t led_state = 0U;    // variable for save led state
    TickType_t lastWakeUp = xTaskGetTickCount();    // count tick since task called
    const TickType_t frequency = pdMS_TO_TICKS(config->period_ms);  // frequency blink, grab from config parameter

    configASSERT(frequency > 0U);    // check frequeency greater than 0

    for (;;)    // infinite loop
    {
        vTaskDelayUntil(&lastWakeUp, frequency);    // periodic time
        led_state = (led_state == 0U) ? 1U : 0U;    // update led state
        err = gpio_set_level(config->gpio_pin, led_state);  // set gpio output state
        ESP_LOGI(TAG,"%s - free space:%u bytes", config->taskName, uxTaskGetStackHighWaterMark(NULL));
        if (err != ESP_OK)
        {
            ESP_LOGE(TAG,"[%s] gpio write failed: %s", config->taskName, esp_err_to_name(err));
            // fault handle or safe-state
        }

        // prove task watchdog is alive, not deadlock
        err = esp_task_wdt_reset();
        configASSERT(err== ESP_OK);
    }

    // defensive cleanup if loop is break
    (void) esp_task_wdt_delete(NULL);
    vTaskDelete(NULL);
}

esp_err_t led_init(void){

    for (size_t i = 0; i < LED_ID_COUNT; i++)
    {
        // create read only pointer variable for read data from led_task_config
        const led_task_config_t *cfg = &led_task_config[i];

        // check gpio pin is valid
    if (!GPIO_IS_VALID_OUTPUT_GPIO(cfg->gpio_pin))
    {
        return ESP_ERR_INVALID_ARG;
    }

    // config gpio as output
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << cfg->gpio_pin),
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    esp_err_t err = gpio_config(&io_conf);  // implement gpio config
    if (err != ESP_OK)
    {
        return err;
    }

    err = gpio_set_level(cfg->gpio_pin, 0U);
    if (err != ESP_OK)
    {
        return err;
    }

    // create static task
    s_led_handles[i] = xTaskCreateStaticPinnedToCore(
        ledBlinkTask,   // task function
        cfg->taskName,  // task name
        stack_size,     // task stack size
        (void*)cfg,     // pointer parameter pass to task function
        task_priority,  // task priority
        s_led_stack[i],    // array to use in task
        &s_led_tcb[i],     // task control block
        cfg->core_id    // core id
    );

    if (s_led_handles[i] == NULL)
    {
        return ESP_ERR_NO_MEM;
    }

    }

    return ESP_OK;
}

void app_main(void)
{
    esp_err_t status = led_init();
    if (status != ESP_OK)
    {
        ESP_LOGE(TAG,"critical led init fail:%s",esp_err_to_name(status));


        abort();
    }
}
