/*
Objetivos: 
1. Fazer um LED acender

Passo a passo:
2. Como acender:
   - Descobrir os pinos R, G e B do LED
   - Descobrir como enviar sinal para um dos LEDs pelo GPIO
3. Conectar ao pino
4. Escrever o código
5. 

*/

// #include "led.h"

// void app_main(void)
// {
//     gpio_reset_pin(LED_R);
//     gpio_reset_pin(LED_G);
//     gpio_reset_pin(LED_B);

//     gpio_set_direction(LED_R, GPIO_MODE_OUTPUT);
//     gpio_set_direction(LED_G, GPIO_MODE_OUTPUT);
//     gpio_set_direction(LED_B, GPIO_MODE_OUTPUT);        // led init

//     while (1) {
//         // Acende o LED vermelho
//         gpio_set_level(LED_R, LED_ON);
//         gpio_set_level(LED_G, LED_OFF);
//         gpio_set_level(LED_B, LED_OFF);
//         vTaskDelay(pdMS_TO_TICKS(1000));                // set color

//         // Acende o LED verde
//         gpio_set_level(LED_R, LED_OFF);
//         gpio_set_level(LED_G, LED_ON);
//         gpio_set_level(LED_B, LED_OFF);
//         vTaskDelay(pdMS_TO_TICKS(1000));

//         // Acende o LED azul
//         gpio_set_level(LED_R, LED_OFF);
//         gpio_set_level(LED_G, LED_OFF);
//         gpio_set_level(LED_B, LED_ON);
//         vTaskDelay(pdMS_TO_TICKS(1000));
//     }
// }