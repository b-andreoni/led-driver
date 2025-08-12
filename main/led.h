#ifndef _LED_H_
#define _LED_H_

#include <stdio.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_R   GPIO_NUM_1
#define LED_G   GPIO_NUM_2
#define LED_B   GPIO_NUM_4
#define LED_ON  0
#define LED_OFF 1



#endif // _LED_H_
