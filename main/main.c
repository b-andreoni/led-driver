#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "mlr_led_rgb.h"

static const char *TAG = "main";

void app_main(void)
{
    // Local variables to store state and color read from the driver
    rgb_color_t current_color = {0, 0, 0};
    bool state = false;

    // 1. Get the driver instance
    mlr_led_rgb_t *led = mlr_led_rgb_get_instance();

    // 2. Initialize the driver
    led->init(led);

    while (1)
    {
        led->set_color(led, COBLI_BLUE);
        vTaskDelay(pdMS_TO_TICKS(1000));

        led->set_color(led, ORANGE);
        vTaskDelay(pdMS_TO_TICKS(1000));

        led->set_color(led, COBLI_NAVY);
        vTaskDelay(pdMS_TO_TICKS(1000));
        
        led->set_color(led, (rgb_color_t){0, 0, 0});
        vTaskDelay(pdMS_TO_TICKS(1000));
        
        led->set_color(led, LIME);
        vTaskDelay(pdMS_TO_TICKS(1000));

        ESP_LOGI(TAG, "Turning LED off (via set_state)");
        led->set_state(led, false); // false to turn off
        vTaskDelay(pdMS_TO_TICKS(2000));

        led->get_state(led, &state);
        ESP_LOGI(TAG, "LED state: %s", state ? "ON" : "OFF");
        led->get_color(led, &current_color);
        ESP_LOGI(TAG, "Last saved color: R=%d, G=%d, B=%d", current_color.red, current_color.green, current_color.blue);
        vTaskDelay(pdMS_TO_TICKS(5000));

        ESP_LOGI(TAG, "Turning LED on with last saved color");
        led->set_state(led, true); // true to turn on
        vTaskDelay(pdMS_TO_TICKS(2000));

        led->get_state(led, &state);
        ESP_LOGI(TAG, "LED state: %s", state ? "ON" : "OFF");
        led->get_color(led, &current_color);
        ESP_LOGI(TAG, "Current color: R=%d, G=%d, B=%d", current_color.red, current_color.green, current_color.blue);
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}