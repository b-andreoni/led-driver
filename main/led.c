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

rgb_color_t color_name_to_rgb(named_color_t color_name) {
    switch (color_name) {
        // --- Basic Colors ---
        case BLACK:
            return (rgb_color_t){0, 0, 0};
        case WHITE:
            return (rgb_color_t){255, 255, 255};

        // --- Cobli Palette Inspired Colors ---
        case COBLI_BLUE:
            return (rgb_color_t){0, 81, 255}; // A vibrant blue like the logo
        case COBLI_NAVY:
            return (rgb_color_t){21, 27, 48}; // A very dark blue, almost black
        case COBLI_LIGHT_GRAY:
            return (rgb_color_t){242, 242, 242}; // An off-white/light gray

        // --- Primary & Secondary Colors (0 and 255) ---
        case RED:
            return (rgb_color_t){255, 0, 0};
        case GREEN:
            return (rgb_color_t){0, 255, 0};
        case BLUE:
            return (rgb_color_t){0, 0, 255};
        case YELLOW:
            return (rgb_color_t){255, 255, 0};
        case CYAN:
            return (rgb_color_t){0, 255, 255};
        case MAGENTA:
            return (rgb_color_t){255, 0, 255};

        // --- Medium Brightness & Grays (using 127) ---
        case DIM_RED:
            return (rgb_color_t){127, 0, 0};
        case DIM_GREEN:
            return (rgb_color_t){0, 127, 0};
        case DIM_BLUE:
            return (rgb_color_t){0, 0, 127};
        case GRAY:
            return (rgb_color_t){127, 127, 127};

        // --- Tertiary & Mixed Colors (mixing 255 and 127) ---
        case ORANGE:
            return (rgb_color_t){255, 127, 0};
        case LIME:
            return (rgb_color_t){127, 255, 0};
        case MINT:
            return (rgb_color_t){0, 255, 127};
        case SKY_BLUE:
            return (rgb_color_t){0, 127, 255};
        case VIOLET:
            return (rgb_color_t){127, 0, 255};
        case PINK:
            return (rgb_color_t){255, 0, 127};
        case GOLD:
            return (rgb_color_t){255, 215, 0}; // Standard gold color
        case PURPLE:
            return (rgb_color_t){127, 0, 127};
        case TEAL:
            return (rgb_color_t){0, 127, 127};

        // Default case to handle any unexpected value gracefully
        default:
            return (rgb_color_t){0, 0, 0}; // Off
    }
}
