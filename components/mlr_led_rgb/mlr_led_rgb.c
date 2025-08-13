#include <stdio.h>
#include "led_rgb.h"
#include "esp_log.h"
#include "driver/ledc.h"

#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_MODE LEDC_LOW_SPEED_MODE
#define LEDC_DUTY_RES LEDC_TIMER_8_BIT // Set duty resolution to 8 bits
#define LEDC_MAX_DUTY (255)            // Set duty to 100%. (2 ** 8) * 100% = 256
#define LEDC_FREQUENCY (4000)          // Frequency in Hertz. Set frequency at 4 kHz

#define LED_R_CH LEDC_CHANNEL_0
#define LED_G_CH LEDC_CHANNEL_1
#define LED_B_CH LEDC_CHANNEL_2
#define R_GPIO GPIO_NUM_1
#define G_GPIO GPIO_NUM_2
#define B_GPIO GPIO_NUM_4

static mlr_led_rgb_t mlr_led_rgb_instance = NULL;

static esp_err_t _mlr_led_rgb_init(mlr_led_rgb_t *self);
static esp_err_t _mlr_led_rgb_set_color(mlr_led_rgb_t *self, rgb_color_t color);
static esp_err_t _mlr_led_rgb_set_state(mlr_led_rgb_t *self, bool state);
static esp_err_t _mlr_led_rgb_get_state(mlr_led_rgb_t *self, bool *state);
static esp_err_t _mlr_led_rgb_get_color(mlr_led_rgb_t *self, rgb_color_t *color);

mlr_led_rgb_t *mlr_led_rgb_get_instance(void)
{ 
    static bool is_initialized = false;

    if (!is_initialized) {
        mlr_led_rgb_instance.init = _mlr_led_rgb_init;
        mlr_led_rgb_instance.set_color = _mlr_led_rgb_set_color;
        mlr_led_rgb_instance.set_state = _mlr_led_rgb_set_state;
        mlr_led_rgb_instance.get_state = _mlr_led_rgb_get_state;
        mlr_led_rgb_instance.get_color = _mlr_led_rgb_get_color;
        mlr_led_rgb_instance.is_initialized = true;
        is_initialized = true;
    }
    ESP_LOGI(__FILE__, "[%s]: LED RGB initialized.",__func__);
    return &mlr_led_rgb_instance;
}

static esp_err_t _mlr_led_rgb_init(gpio_num_t r_gpio, gpio_num_t g_gpio, gpio_num_t b_gpio)
{
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_MODE,
        .timer_num = LEDC_TIMER,
        .duty_resolution = LEDC_DUTY_RES,
        .freq_hz = LEDC_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK};
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel[] = {
        {
         .gpio_num = r_gpio,
         .speed_mode = LEDC_MODE,
         .channel = LED_R_CH,
         .intr_type = LEDC_INTR_DISABLE,
         .timer_sel = LEDC_TIMER,
         .duty = 0,
         .hpoint = 0},
        {
         .gpio_num = g_gpio,
         .speed_mode = LEDC_MODE,
         .channel = LED_G_CH,
         .intr_type = LEDC_INTR_DISABLE,
         .timer_sel = LEDC_TIMER,
         .duty = 0,
         .hpoint = 0},
        {
         .gpio_num = b_gpio,
         .speed_mode = LEDC_MODE,
         .channel = LED_B_CH,
         .intr_type = LEDC_INTR_DISABLE,
         .timer_sel = LEDC_TIMER,
         .duty = 0,
         .hpoint = 0}};

    for (int i = 0; i < 3; i++)
    {
        ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel[i]));
    }

    return ESP_OK;
}

static esp_err_t _mlr_led_rgb_set_color(rgb_color_t color)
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

    if (!(color.red == 0 && color.green == 0 && color.blue == 0))
    {
        current_color = color;
    }

    return ESP_OK;
}

static esp_err_t _mlr_led_rgb_set_state(bool state)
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

static esp_err_t _mlr_led_rgb_get_state(bool *state)
{
    uint8_t duty_r = ledc_get_duty(LEDC_MODE, LED_R_CH);
    uint8_t duty_g = ledc_get_duty(LEDC_MODE, LED_G_CH);
    uint8_t duty_b = ledc_get_duty(LEDC_MODE, LED_B_CH);

    *state = (duty_r < 255 || duty_g < 255 || duty_b < 255);

    return ESP_OK;
}

static esp_err_t _mlr_led_rgb_get_color(rgb_color_t *color)
{
    uint8_t duty_r = ledc_get_duty(LEDC_MODE, LED_R_CH);
    uint8_t duty_g = ledc_get_duty(LEDC_MODE, LED_G_CH);
    uint8_t duty_b = ledc_get_duty(LEDC_MODE, LED_B_CH);

    color->red = 255 - duty_r;
    color->green = 255 - duty_g;
    color->blue = 255 - duty_b;

    return ESP_OK;
}
