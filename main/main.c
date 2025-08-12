#include "led.c"
#include "esp_log.h"

const char *TAG = "main";

void app_main(void)
{
    // Initialize the RGB LED on the specified GPIO channel
    init_rgb(LED_R, LED_G, LED_B);

    set_color((rgb_color_t){0xFF, 0xFF, 0xFF}); // Set color to red
    ESP_LOGI(TAG, "LED set to red, value:");
}