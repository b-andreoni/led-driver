#ifndef _MLR_LED_H_
#define _MLR_LED_H_

#include <stdio.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"

#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_DUTY_RES           LEDC_TIMER_8_BIT // Set duty resolution to 8 bits
#define LEDC_MAX_DUTY           (255)  // Set duty to 100%. (2 ** 8) * 100% = 256
#define LEDC_MEAN_DUTY          (127)  // Set duty to  50%. (2 ** 8) * 50%  = 128
#define LEDC_MIN_DUTY           (0)    // Set duty to   0%. (2 ** 8) * 0%   = 0
#define LEDC_FREQUENCY          (4000) // Frequency in Hertz. Set frequency at 4 kHz

#define LED_R_CH                LEDC_CHANNEL_0
#define LED_G_CH                LEDC_CHANNEL_1
#define LED_B_CH                LEDC_CHANNEL_2
#define R_GPIO   GPIO_NUM_1
#define G_GPIO   GPIO_NUM_2
#define B_GPIO   GPIO_NUM_4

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

/**
 * @brief An enumeration of predefined color names for easy use.
 */
typedef enum {
    // --- Basic Colors ---
    BLACK, // Represents "off"
    WHITE,

    // --- Cobli Palette Inspired Colors ---
    COBLI_BLUE,
    COBLI_NAVY,
    COBLI_LIGHT_GRAY,

    // --- Primary & Secondary Colors (0 and 255) ---
    RED,
    GREEN,
    BLUE,
    YELLOW,
    CYAN,
    MAGENTA,

    // --- Medium Brightness & Grays (using 127) ---
    DIM_RED,
    DIM_GREEN,
    DIM_BLUE,
    GRAY, // Also called Medium Gray

    // --- Tertiary & Mixed Colors (mixing 255 and 127) ---
    ORANGE,
    LIME,
    MINT,
    SKY_BLUE,
    VIOLET,
    PINK,
    GOLD,
    PURPLE,
    TEAL
} named_color_t;

/** * @brief Initialize the RGB LED on the specified GPIO channels.
 * 
 * @param r_gpio GPIO number for the red channel.
 * @param g_gpio GPIO number for the green channel.
 * @param b_gpio GPIO number for the blue channel.
 * @return esp_err_t ESP_OK on success, error code otherwise.
*/
esp_err_t init_rgb(gpio_num_t r_gpio, gpio_num_t g_gpio, gpio_num_t b_gpio);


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

/** * @brief Get the current state of the RGB LED.
 * 
 * @param state Pointer to a boolean where the state will be stored.
 * @return esp_err_t ESP_OK on success, error code otherwise.
 */
esp_err_t get_state(bool *state);

/** * @brief Get the current color of the RGB LED.
 * 
 * @param color Pointer to an rgb_color_t structure where the color will be stored.
 * @return esp_err_t ESP_OK on success, error code otherwise.
 */
esp_err_t get_color(rgb_color_t *color);

rgb_color_t color_name_to_rgb(named_color_t color_name);

#endif // _MLR_LED_H_
