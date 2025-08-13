#ifndef _MLR_LED_RGB_H_
#define _MLR_LED_RGB_H_

#include <stdio.h>
#include "driver/gpio.h"
#include "esp_err.h"
// Input externo: apenas RGB
// funções: aceso por quanto tempo (pode estar dentro do set_color), piscar?
// set_color, set_timed_color, blink

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} rgb_color_t;

typedef struct mlr_led_rgb_impl_t mlr_led_rgb_t;

struct mlr_led_rgb_impl_t
{
    bool is_initialized;
    rgb_color_t current_color;
    
    /**
     * @brief Initialize the RGB LED driver.
     * @param r_gpio GPIO number for the red channel.
     * @param g_gpio GPIO number for the green channel.
     * @param b_gpio GPIO number for the blue channel.
     * @return esp_err_t ESP_OK on success, error code otherwise.
     */
    esp_err_t (*init)(mlr_led_rgb_t *self);

    esp_err_t (*set_color)(mlr_led_rgb_t *self, rgb_color_t color);
    esp_err_t (*set_state)(mlr_led_rgb_t *self, bool state);
    esp_err_t (*get_state)(mlr_led_rgb_t *self, bool *state);
    esp_err_t (*get_color)(mlr_led_rgb_t *self, rgb_color_t *color);
}

mlr_led_rgb_t *mlr_led_rgb_get_instance(void);





#endif // _MLR_LED_RGB_H_
