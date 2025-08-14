#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "mlr_led_rgb.h"

typedef enum {
    COBLI_BLUE,
    GOLD,
    MAGENTA,
    // Add other colors here
} named_color_t;

static rgb_color_t color_name_to_rgb(named_color_t color_name)
{
    switch (color_name)
    {
        case COBLI_BLUE:
            return (rgb_color_t){1, 23, 44}; // Example values
        case GOLD:
            return (rgb_color_t){255, 165, 0};
        case MAGENTA:
            return (rgb_color_t){255, 0, 255};
        default:
            return (rgb_color_t){0, 0, 0}; // Default color (off)
    }
}

static const char *TAG = "main";

void app_main(void)
{
    // Local variables to store state and color read from the driver
    rgb_color_t current_color = {0, 0, 0};
    bool state = false;
    esp_err_t err;

    // 1. Get the driver instance
    mlr_led_rgb_t *led = mlr_led_rgb_get_instance();

    // 2. Initialize the driver and check for errors
    err = led->init(led);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to initialize RGB LED driver: %s", esp_err_to_name(err));
        return; // Do not continue if initialization fails
    }

    ESP_LOGI(TAG, "RGB LED Driver Initialized. Starting color loop...");

    while (1)
    {
        ESP_LOGI(TAG, "Setting color to Cobli Blue");
        err = led->set_color(led, color_name_to_rgb(COBLI_BLUE));
        if (err != ESP_OK) { ESP_LOGE(TAG, "Error setting color"); }
        vTaskDelay(pdMS_TO_TICKS(1000));

        ESP_LOGI(TAG, "Setting color to Gold");
        err = led->set_color(led, color_name_to_rgb(GOLD));
        if (err != ESP_OK) { ESP_LOGE(TAG, "Error setting color"); }
        vTaskDelay(pdMS_TO_TICKS(1000));

        ESP_LOGI(TAG, "Setting color to Red");
        err = led->set_color(led, (rgb_color_t){255, 0, 0});
        if (err != ESP_OK) { ESP_LOGE(TAG, "Error setting color"); }
        vTaskDelay(pdMS_TO_TICKS(1000));
        
        ESP_LOGI(TAG, "Turning LED off (via set_color)");
        err = led->set_color(led, (rgb_color_t){0, 0, 0});
        if (err != ESP_OK) { ESP_LOGE(TAG, "Error setting color"); }
        vTaskDelay(pdMS_TO_TICKS(1000));
        
        ESP_LOGI(TAG, "Setting color to Magenta");
        err = led->set_color(led, color_name_to_rgb(MAGENTA));
        if (err != ESP_OK) { ESP_LOGE(TAG, "Error setting color"); }
        vTaskDelay(pdMS_TO_TICKS(1000));

        ESP_LOGI(TAG, "Turning LED off (via set_state)");
        err = led->set_state(led, false); // false to turn off
        if (err != ESP_OK) { ESP_LOGE(TAG, "Error setting state"); }
        vTaskDelay(pdMS_TO_TICKS(2000));

        led->get_state(led, &state);
        ESP_LOGI(TAG, "LED state: %s", state ? "ON" : "OFF");
        led->get_color(led, &current_color);
        ESP_LOGI(TAG, "Last saved color: R=%d, G=%d, B=%d", current_color.red, current_color.green, current_color.blue);
        vTaskDelay(pdMS_TO_TICKS(5000));

        ESP_LOGI(TAG, "Turning LED on with last saved color");
        err = led->set_state(led, true); // true to turn on
        if (err != ESP_OK) { ESP_LOGE(TAG, "Error setting state"); }
        vTaskDelay(pdMS_TO_TICKS(2000));

        led->get_state(led, &state);
        ESP_LOGI(TAG, "LED state: %s", state ? "ON" : "OFF");
        led->get_color(led, &current_color);
        ESP_LOGI(TAG, "Current color: R=%d, G=%d, B=%d", current_color.red, current_color.green, current_color.blue);
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}