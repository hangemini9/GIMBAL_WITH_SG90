#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "gpio.h"
#include"math.h"
#include"mpu6050.h"
#include"servo.h"
int Press_or_not(void){
if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6) == GPIO_PIN_SET) {
        /* 按键被按*/
        HAL_Delay(20);  /* 消抖 */
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6) == GPIO_PIN_SET) {
            /* 舵机复位到中央位 */
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, SERVO_PWM_MID);
            __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, SERVO_PWM_MID);
            HAL_Delay(300); /* 防止按键重复触发 */
            return 1;
        }
}
return 0;
}
	
