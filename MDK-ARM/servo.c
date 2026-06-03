#include "servo.h"

/**
 * @brief 将Pitch或Roll角度值映射为SG90舵机的PWM脉宽值
 * 
 * 线性映射公式:
 * pwm = (angle - ANGLE_MIN) / (ANGLE_MAX - ANGLE_MIN) * (SERVO_PWM_MAX - SERVO_PWM_MIN) + SERVO_PWM_MIN
 * 
 * 即:
 * pwm = (angle + 90) / 180 * 2000 + 500
 */
uint16_t map_angle_to_pwm(float angle)
{
    uint16_t pwm;
    
    /* 限制角度范围 */
    if (angle < ANGLE_MIN) {
        angle = ANGLE_MIN;
    }
    if (angle > ANGLE_MAX) {
        angle = ANGLE_MAX;
    }
    
    /* 线性映射: -90~90 -> 500~2500 */
    pwm = (uint16_t)((angle - ANGLE_MIN) / (ANGLE_MAX - ANGLE_MIN) * 
          (SERVO_PWM_MAX - SERVO_PWM_MIN) + SERVO_PWM_MIN);
    
    return pwm;
}
