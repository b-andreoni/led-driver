#ifndef _LED_H_
#define _LED_H_

#include <stdio.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"

#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_DUTY_RES           LEDC_TIMER_13_BIT // Set duty resolution to 13 bits
#define LEDC_DUTY_100           (8192)  // Set duty to 100%. (2 ** 13) * 100% = 8192
#define LEDC_DUTY_50            (4096)  // Set duty to  50%. (2 ** 13) * 50%  = 4096
#define LEDC_DUTY_0             (0)     // Set duty to   0%. (2 ** 13) * 0%   = 0
#define LEDC_FREQUENCY          (4000)  // Frequency in Hertz. Set frequency at 4 kHz

#define LED_R   GPIO_NUM_1
#define LED_G   GPIO_NUM_2
#define LED_B   GPIO_NUM_4
#define LED_ON  0
#define LED_OFF 1

/**
 * @brief Structure to hold RGB color values.
 * 
 */
typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} rgb_color_t;

/** * @brief Initialize the LED on the specified GPIO channel.
 * 
 * @param channel GPIO channel to which the LED is connected.
 * @return esp_err_t ESP_OK on success, error code otherwise.
 */
esp_err_t init_led(gpio_num_t channel);

/** * @brief Initialize the RGB LED on the specified GPIO channels.
 * 
 * @param r_channel GPIO channel for the red color.
 * @param g_channel GPIO channel for the green color.
 * @param b_channel GPIO channel for the blue color.
 * @return esp_err_t ESP_OK on success, error code otherwise.
 */
esp_err_t init_rgb(gpio_num_t r_channel, gpio_num_t g_channel, gpio_num_t b_channel);


/** * @brief Set the color of the RGB LED.
 * 
 * @param color RGB color to set.
 * @return esp_err_t ESP_OK on success, error code otherwise.
 */
esp_err_t set_color(rgb_color_t color);

/** * @brief Set the state of the RGB LED (on/off).
 * 
 * @param state true to turn on the LED, false to turn it off.
 * @return esp_err_t ESP_OK on success, error code otherwise.
 */
esp_err_t set_state(bool state);

// /** * @brief Get the current state of the RGB LED.
//  * 
//  * @param state Pointer to a boolean where the state will be stored.
//  * @return esp_err_t ESP_OK on success, error code otherwise.
//  */
// esp_err_t get_state(bool *state);

// /** * @brief Get the current color of the RGB LED.
//  * 
//  * @param color Pointer to an rgb_color_t structure where the color will be stored.
//  * @return esp_err_t ESP_OK on success, error code otherwise.
//  */
// esp_err_t get_color(rgb_color_t *color);

#endif // _LED_H_
