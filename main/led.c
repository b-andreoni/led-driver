#include "led.h"

static rgb_color_t current_color = {0, 0, 0};

esp_err_t init_rgb(gpio_num_t r_gpio, gpio_num_t g_gpio, gpio_num_t b_gpio)
{
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_MODE,
        .timer_num = LEDC_TIMER,
        .duty_resolution = LEDC_DUTY_RES,
        .freq_hz = LEDC_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK};
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel[] = {
        {// Red channel
         .gpio_num = r_gpio,
         .speed_mode = LEDC_MODE,
         .channel = LED_R_CH,
         .intr_type = LEDC_INTR_DISABLE,
         .timer_sel = LEDC_TIMER,
         .duty = 0,
         .hpoint = 0},
        {// Green channel
         .gpio_num = g_gpio,
         .speed_mode = LEDC_MODE,
         .channel = LED_G_CH,
         .intr_type = LEDC_INTR_DISABLE,
         .timer_sel = LEDC_TIMER,
         .duty = 0,
         .hpoint = 0},
        {// Blue channel
         .gpio_num = b_gpio,
         .speed_mode = LEDC_MODE,
         .channel = LED_B_CH,
         .intr_type = LEDC_INTR_DISABLE,
         .timer_sel = LEDC_TIMER,
         .duty = 0,
         .hpoint = 0}};

    // Apply the configuration for each channel
    for (int i = 0; i < 3; i++)
    {
        ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel[i]));
    }

    return ESP_OK;
}

esp_err_t set_color(rgb_color_t color)
{
    uint8_t duty_r = (255 - color.red) * LEDC_MAX_DUTY / 255;
    uint8_t duty_g = (255 - color.green) * LEDC_MAX_DUTY / 255;
    uint8_t duty_b = (255 - color.blue) * LEDC_MAX_DUTY / 255;

    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_R_CH, duty_r));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_R_CH));

    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_G_CH, duty_g));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_G_CH));

    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LED_B_CH, duty_b));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LED_B_CH));

    ESP_LOGI("LED", "Setting color: R=%d, G=%d, B=%d", color.red, color.green, color.blue);

    // Update the current color state, unless the color is the "off" state.
    if (!(color.red == 0 && color.green == 0 && color.blue == 0))
    {
        current_color = color;
    }

    return ESP_OK;
}

esp_err_t set_state(bool state)
{
    if (state)
    {
        set_color(current_color);
    }
    else
    {
        set_color((rgb_color_t){0, 0, 0});
    }
    return ESP_OK;
}

esp_err_t get_state(bool *state)
{
    uint8_t duty_r = ledc_get_duty(LEDC_MODE, LED_R_CH);
    uint8_t duty_g = ledc_get_duty(LEDC_MODE, LED_G_CH);
    uint8_t duty_b = ledc_get_duty(LEDC_MODE, LED_B_CH);

    *state = (duty_r < 255 || duty_g < 255 || duty_b < 255);

    return ESP_OK;
}

esp_err_t get_color(rgb_color_t *color)
{
    uint8_t duty_r = ledc_get_duty(LEDC_MODE, LED_R_CH);
    uint8_t duty_g = ledc_get_duty(LEDC_MODE, LED_G_CH);
    uint8_t duty_b = ledc_get_duty(LEDC_MODE, LED_B_CH);

    color->red = 255 - duty_r;
    color->green = 255 - duty_g;
    color->blue = 255 - duty_b;

    return ESP_OK;
}

