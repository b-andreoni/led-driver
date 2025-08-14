idf_component_register(SRCS "src/mlr_led_rgb.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_driver_ledc esp_driver_gpio)