/**
 * @file mlr_led_rgb.h
 * @author Bruno Andreoni Sarmento (bruno.sarmento@cobli.co)
 * @brief Driver for controlling an RGB LED using the ESP32's LEDC peripheral.
 * @details This driver provides an interface to initialize and control an RGB LED.
 * It uses the LEDC (LED Control) peripheral for PWM signal generation,
 * allowing for smooth color mixing.
 * @note This driver uses the Singleton design pattern to ensure a single
 * instance is used throughout the system. It is designed with MISRA C
 * compliance in mind.
 * @version 1.1
 */

#ifndef MLR_LED_RGB_H_
#define MLR_LED_RGB_H_

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// --- Predefined Color Macros ---
// Standard Colors
#define BLACK                (rgb_color_t){.red = 0,   .green = 0,   .blue = 0}
#define WHITE                (rgb_color_t){.red = 255, .green = 255, .blue = 255}

// Cobli Palette Inspired Colors
#define COBLI_BLUE           (rgb_color_t){.red = 0,   .green = 81,  .blue = 255}
#define COBLI_NAVY           (rgb_color_t){.red = 21,  .green = 27,  .blue = 48}
#define COBLI_LIGHT_GRAY     (rgb_color_t){.red = 242, .green = 242, .blue = 242}

// Primary & Secondary Colors
#define RED                  (rgb_color_t){.red = 255, .green = 0,   .blue = 0}
#define GREEN                (rgb_color_t){.red = 0,   .green = 255, .blue = 0}
#define BLUE                 (rgb_color_t){.red = 0,   .green = 0,   .blue = 255}
#define YELLOW               (rgb_color_t){.red = 255, .green = 255, .blue = 0}
#define CYAN                 (rgb_color_t){.red = 0,   .green = 255, .blue = 255}
#define MAGENTA              (rgb_color_t){.red = 255, .green = 0,   .blue = 255}

// Medium Brightness & Grays
#define DIM_RED              (rgb_color_t){.red = 127, .green = 0,   .blue = 0}
#define DIM_GREEN            (rgb_color_t){.red = 0,   .green = 127, .blue = 0}
#define DIM_BLUE             (rgb_color_t){.red = 0,   .green = 0,   .blue = 127}
#define GRAY                 (rgb_color_t){.red = 127, .green = 127, .blue = 127}
#define PURPLE               (rgb_color_t){.red = 127, .green = 0,   .blue = 127}
#define TEAL                 (rgb_color_t){.red = 0,   .green = 127, .blue = 127}

// Tertiary & Mixed Colors
#define ORANGE               (rgb_color_t){.red = 255, .green = 127, .blue = 0}
#define LIME                 (rgb_color_t){.red = 127, .green = 255, .blue = 0}
#define MINT                 (rgb_color_t){.red = 0,   .green = 255, .blue = 127}
#define SKY_BLUE             (rgb_color_t){.red = 0,   .green = 127, .blue = 255}
#define VIOLET               (rgb_color_t){.red = 127, .green = 0,   .blue = 255}
#define PINK                 (rgb_color_t){.red = 255, .green = 0,   .blue = 127}
#define GOLD                 (rgb_color_t){.red = 255, .green = 215, .blue = 0}

// --- Public Data Types ---

/**
 * @brief Structure to represent an RGB color.
 */
typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} rgb_color_t;

// Forward declaration for the opaque struct type
typedef struct mlr_led_rgb_impl_t mlr_led_rgb_t;

/**
 * @brief Defines the structure for the RGB LED driver instance.
 * @note This is an opaque type. Users should not access its members directly
 * but use the provided function pointers.
 */
struct mlr_led_rgb_impl_t
{
    bool is_initialized;
    rgb_color_t current_color;

    /**
     * @brief Initializes the LEDC peripheral to control the RGB LED.
     * @param self Pointer to the driver instance.
     * @return ESP_OK on success, or an error code on failure.
     */
    esp_err_t (*init)(mlr_led_rgb_t *self);

    /**
     * @brief Sets the color of the RGB LED.
     * @param self Pointer to the driver instance.
     * @param color The color to be set.
     * @return ESP_OK on success, or an error code on failure.
     */
    esp_err_t (*set_color)(mlr_led_rgb_t *self, const rgb_color_t color);

    /**
     * @brief Turns the LED on or off.
     * @param self Pointer to the driver instance.
     * @param state 'true' to turn on (with last known color), 'false' to turn off.
     * @return ESP_OK on success, or an error code on failure.
     */
    esp_err_t (*set_state)(mlr_led_rgb_t *self, bool state);

    /**
     * @brief Gets the current on/off state of the LED.
     * @param self Pointer to the driver instance.
     * @param[out] state Pointer to a boolean to store the state.
     * @return ESP_OK on success, or an error code on failure.
     */
    esp_err_t (*get_state)(mlr_led_rgb_t *self, bool *state);

    /**
     * @brief Gets the last configured color of the LED.
     * @param self Pointer to the driver instance.
     * @param[out] color Pointer to a color structure to store the color.
     * @return ESP_OK on success, or an error code on failure.
     */
    esp_err_t (*get_color)(mlr_led_rgb_t *self, rgb_color_t *color);
};

/**
 * @brief Gets the singleton instance of the RGB LED driver.
 * @return A pointer to the driver instance.
 */
mlr_led_rgb_t *mlr_led_rgb_get_instance(void);

#ifdef __cplusplus
}
#endif

#endif // MLR_LED_RGB_H_