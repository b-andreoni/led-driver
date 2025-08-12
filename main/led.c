#include "led.h"

static rgb_color_t current_color = {0, 0, 0};
static bool state = 0;

esp_err_t init_led(gpio_num_t channel)
{
    // Prepare and then apply the LEDC PWM timer configuration
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .duty_resolution  = LEDC_DUTY_RES,
        .timer_num        = LEDC_TIMER,
        .freq_hz          = LEDC_FREQUENCY,  // Set output frequency at 4 kHz
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // Prepare and then apply the LEDC PWM channel configuration
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = channel,
        .duty           = 0, // Set duty to 0%
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
    return ESP_OK;
}

esp_err_t init_rgb(gpio_num_t r_channel, gpio_num_t g_channel, gpio_num_t b_channel) {
    // Initialize each color channel
    init_led(r_channel);
    init_led(g_channel);
    init_led(b_channel);
}

esp_err_t set_color(rgb_color_t color) {
    // Set the duty cycle for each color channel
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_R, color.r * LEDC_DUTY_100 / 255));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_R));
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_G, color.g * LEDC_DUTY_100 / 255));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_G));
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_B, color.b * LEDC_DUTY_100 / 255));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_B));
    current_color = color; // Update the current color
    return ESP_OK;
}

esp_err_t set_state(bool state) {
    if (state) {
        // Turn on the LED by setting duty cycle to 100%
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_R, current_color.r * LEDC_DUTY_100 / 255));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_R));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_G, current_color.g * LEDC_DUTY_100 / 255));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_G));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_B, current_color.b * LEDC_DUTY_100 / 255));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_B));
    } else {
        // Turn off the LED by setting duty cycle to 0%
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_R, LEDC_DUTY_0));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_R));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_G, LEDC_DUTY_0));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_G));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_B, LEDC_DUTY_0));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_B));
    }
    return ESP_OK;
}

esp_err_t get_state(bool *state) {
    uint8_t duty_r, duty_g, duty_b;
    duty_r = ledc_get_duty(LEDC_MODE, LED_R);
    duty_g = ledc_get_duty(LEDC_MODE, LED_G);
    duty_b = ledc_get_duty(LEDC_MODE, LED_B);
    *state = (duty_r > 0 || duty_g > 0 || duty_b > 0);
    return ESP_OK;
}

esp_err_t get_color(rgb_color_t *color) {
    uint8_t duty_r, duty_g, duty_b;
    duty_r = ledc_get_duty(LEDC_MODE, LED_R);
    duty_g = ledc_get_duty(LEDC_MODE, LED_G);
    duty_b = ledc_get_duty(LEDC_MODE, LED_B);
    color->r = duty_r * 255 / LEDC_DUTY_100;
    color->g = duty_g * 255 / LEDC_DUTY_100;
    color->b = duty_b * 255 / LEDC_DUTY_100;
    return ESP_OK;
}