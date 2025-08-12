#include "led.c"

void app_main(void)
{
    // Initialize the RGB LED on the specified GPIO channel
    init_rgb(LED_R, LED_G, LED_B);
    while (1) {
        
    }
}