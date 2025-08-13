#include "led.h"
#include "mlr_led_rgb.h"

const char *TAG = "main";
static rgb_color_t current_color = {0, 0, 0};
static bool state;

void app_main(void)
{
    init_rgb(R_GPIO, G_GPIO, B_GPIO);
    while (1)
    {
        ESP_ERROR_CHECK(set_color(color_name_to_rgb(COBLI_BLUE))); // COBLI_BLUE
        ESP_LOGI(TAG, "Setting color to Cobli Blue");
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_ERROR_CHECK(set_color(color_name_to_rgb(GOLD))); // GOLD
        ESP_LOGI(TAG, "Setting color to Orange");
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_ERROR_CHECK(set_color((rgb_color_t){255, 0, 0})); // Red
        ESP_LOGI(TAG, "Setting color to Red");
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_ERROR_CHECK(set_color((rgb_color_t){0, 0, 0})); // Off
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_ERROR_CHECK(set_color(color_name_to_rgb(MAGENTA))); // MAGENTA
        ESP_LOGI(TAG, "Setting color to Magenta");
        vTaskDelay(pdMS_TO_TICKS(1000));
        ESP_ERROR_CHECK(set_state(0)); // Turn off the LED
        ESP_LOGI(TAG, "LED off");
        vTaskDelay(pdMS_TO_TICKS(2000));
        get_state(&state);
        ESP_LOGI(TAG, "LED state: %s", state ? "ON" : "OFF");
        get_color(&current_color);
        ESP_LOGI(TAG, "Current color: R=%d, G=%d, B=%d", current_color.red, current_color.green, current_color.blue);
        vTaskDelay(pdMS_TO_TICKS(5000));
        ESP_LOGI(TAG, "Turning on the LED");
        ESP_ERROR_CHECK(set_state(1)); // Turn on the LED
        vTaskDelay(pdMS_TO_TICKS(2000));
        get_state(&state);
        ESP_LOGI(TAG, "LED state: %s", state ? "ON" : "OFF");
        get_color(&current_color);
        ESP_LOGI(TAG, "Current color: R=%d, G=%d, B=%d", current_color.red, current_color.green, current_color.blue);
        vTaskDelay(pdMS_TO_TICKS(5000));

    }
}