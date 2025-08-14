#include "mlr_led_rgb.h"
#include "driver/ledc.h"
#include "esp_log.h"

// --- Hardware and Configuration Definitions ---
#define LEDC_TIMER              (LEDC_TIMER_0)
#define LEDC_MODE               (LEDC_LOW_SPEED_MODE)
#define LEDC_DUTY_RES           (LEDC_TIMER_8_BIT)
#define LEDC_MAX_DUTY           (255U)
#define LEDC_FREQUENCY          (4000U)

#define LED_R_GPIO              (GPIO_NUM_1)
#define LED_G_GPIO              (GPIO_NUM_2)
#define LED_B_GPIO              (GPIO_NUM_4)

#define LED_R_CH                (LEDC_CHANNEL_0)
#define LED_G_CH                (LEDC_CHANNEL_1)
#define LED_B_CH                (LEDC_CHANNEL_2)

#define NUM_LED_CHANNELS        (3U)

// --- Private Function Prototypes ---
static esp_err_t _mlr_private_led_rgb_init(mlr_led_rgb_t *self);
static esp_err_t _mlr_private_led_rgb_set_color(mlr_led_rgb_t *self, const rgb_color_t color);
static esp_err_t _mlr_private_led_rgb_set_state(mlr_led_rgb_t *self, bool state);
static esp_err_t _mlr_private_led_rgb_get_state(mlr_led_rgb_t *self, bool *state);
static esp_err_t _mlr_private_led_rgb_get_color(mlr_led_rgb_t *self, rgb_color_t *color);

// --- Singleton Instance ---
static mlr_led_rgb_t mlr_led_rgb_instance;

// --- Singleton Instance Constructor ---
mlr_led_rgb_t *mlr_led_rgb_get_instance(void)
{
    static bool instance_done = false;

    if (!instance_done)
    {
        mlr_led_rgb_instance.is_initialized = false;
        mlr_led_rgb_instance.current_color.red = 0U;
        mlr_led_rgb_instance.current_color.green = 0U;
        mlr_led_rgb_instance.current_color.blue = 0U;
        mlr_led_rgb_instance.init = _mlr_private_led_rgb_init;
        mlr_led_rgb_instance.set_color = _mlr_private_led_rgb_set_color;
        mlr_led_rgb_instance.set_state = _mlr_private_led_rgb_set_state;
        mlr_led_rgb_instance.get_state = _mlr_private_led_rgb_get_state;
        mlr_led_rgb_instance.get_color = _mlr_private_led_rgb_get_color;
        instance_done = true;
    }

    return &mlr_led_rgb_instance;
}

// --- Private Function Implementations ---
static esp_err_t _mlr_private_led_rgb_init(mlr_led_rgb_t *self)
{
    if (self == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    if (self->is_initialized)
    {
        return ESP_OK;
    }

    esp_err_t ret;

    const ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_MODE,
        .timer_num = LEDC_TIMER,
        .duty_resolution = LEDC_DUTY_RES,
        .freq_hz = LEDC_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ret = ledc_timer_config(&ledc_timer);
    if (ret != ESP_OK)
    {
        return ret;
    }

    const ledc_channel_config_t ledc_channel_conf[NUM_LED_CHANNELS] = {
        {.gpio_num = LED_R_GPIO, .speed_mode = LEDC_MODE, .channel = LED_R_CH, .timer_sel = LEDC_TIMER, .duty = LEDC_MAX_DUTY, .hpoint = 0, .intr_type = LEDC_INTR_DISABLE},
        {.gpio_num = LED_G_GPIO, .speed_mode = LEDC_MODE, .channel = LED_G_CH, .timer_sel = LEDC_TIMER, .duty = LEDC_MAX_DUTY, .hpoint = 0, .intr_type = LEDC_INTR_DISABLE},
        {.gpio_num = LED_B_GPIO, .speed_mode = LEDC_MODE, .channel = LED_B_CH, .timer_sel = LEDC_TIMER, .duty = LEDC_MAX_DUTY, .hpoint = 0, .intr_type = LEDC_INTR_DISABLE}
    };

    for (uint8_t i = 0U; i < NUM_LED_CHANNELS; ++i)
    {
        ret = ledc_channel_config(&ledc_channel_conf[i]);
        if (ret != ESP_OK)
        {
            return ret;
        }
    }

    self->is_initialized = true;
    ESP_LOGI(__FILE__, "[%s] Driver initialized successfully.", __func__);
    return ESP_OK;
}

static esp_err_t _mlr_private_led_rgb_set_color(mlr_led_rgb_t *self, const rgb_color_t color)
{
    if (self == NULL)
    {
        ESP_LOGE(__FILE__, "[%s] set_color called with NULL instance.", __func__);
        return ESP_ERR_INVALID_ARG;
    }

    if (!self->is_initialized)
    {
        ESP_LOGW(__FILE__, "[%s] set_color called before init.", __func__);
        return ESP_ERR_INVALID_STATE;
    }
    
    ESP_LOGD(__FILE__, "[%s] Setting color to R:%u, G:%u, B:%u", __func__, color.red, color.green, color.blue);

    esp_err_t ret;
    const uint32_t duty_r = (uint32_t)LEDC_MAX_DUTY - color.red;
    const uint32_t duty_g = (uint32_t)LEDC_MAX_DUTY - color.green;
    const uint32_t duty_b = (uint32_t)LEDC_MAX_DUTY - color.blue;

    ret = ledc_set_duty(LEDC_MODE, LED_R_CH, duty_r);
    if (ret == ESP_OK) { ret = ledc_update_duty(LEDC_MODE, LED_R_CH); }
    if (ret != ESP_OK) { return ret; }

    ret = ledc_set_duty(LEDC_MODE, LED_G_CH, duty_g);
    if (ret == ESP_OK) { ret = ledc_update_duty(LEDC_MODE, LED_G_CH); }
    if (ret != ESP_OK) { return ret; }

    ret = ledc_set_duty(LEDC_MODE, LED_B_CH, duty_b);
    if (ret == ESP_OK) { ret = ledc_update_duty(LEDC_MODE, LED_B_CH); }
    if (ret != ESP_OK) { return ret; }

    if ((color.red > 0U) || (color.green > 0U) || (color.blue > 0U))
    {
        self->current_color = color;
    }

    return ESP_OK;
}

static esp_err_t _mlr_private_led_rgb_set_state(mlr_led_rgb_t *self, bool state)
{
    if (self == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    if (state)
    {
        return _mlr_private_led_rgb_set_color(self, self->current_color);
    }
    else
    {
        const rgb_color_t off_color = {0U, 0U, 0U};
        return _mlr_private_led_rgb_set_color(self, off_color);
    }
}

static esp_err_t _mlr_private_led_rgb_get_state(mlr_led_rgb_t *self, bool *state)
{
    if ((self == NULL) || (state == NULL))
    {
        return ESP_ERR_INVALID_ARG;
    }

    if (!self->is_initialized)
    {
        return ESP_ERR_INVALID_STATE;
    }

    const uint32_t duty_r = ledc_get_duty(LEDC_MODE, LED_R_CH);
    const uint32_t duty_g = ledc_get_duty(LEDC_MODE, LED_G_CH);
    const uint32_t duty_b = ledc_get_duty(LEDC_MODE, LED_B_CH);

    *state = (duty_r < LEDC_MAX_DUTY) || (duty_g < LEDC_MAX_DUTY) || (duty_b < LEDC_MAX_DUTY);

    return ESP_OK;
}

static esp_err_t _mlr_private_led_rgb_get_color(mlr_led_rgb_t *self, rgb_color_t *color)
{
    if ((self == NULL) || (color == NULL))
    {
        return ESP_ERR_INVALID_ARG;
    }

    if (!self->is_initialized)
    {
        return ESP_ERR_INVALID_STATE;
    }

    *color = self->current_color;

    return ESP_OK;
}