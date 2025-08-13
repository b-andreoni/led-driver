idf_component_register(SRCS "main.c" "led.c"
                    INCLUDE_DIRS "."
                    REQUIRES esp_driver_gpio freertos esp_driver_ledc mlr_led_rgb)