#ifndef __SERVO_H__
#define __SERVO_H__

#include <stdint.h>

/* SG90舵机PWM脉宽范围 */
#define SERVO_PWM_MIN 500      /* 对应 -90度 (单位: 微秒) */
#define SERVO_PWM_MAX 2500     /* 对应 +90度 (单位: 微秒) */
#define SERVO_PWM_MID 1500     /* 中点位置 (单位: 微秒) */

/* Pitch 和 Roll 角度范围 */
#define ANGLE_MIN -90.0f
#define ANGLE_MAX 90.0f

/**
 * @brief 将Pitch或Roll角度值映射为SG90舵机的PWM脉宽值
 * 
 * @param angle 输入的角度值 (范围: -90.0 ~ +90.0)
 * @return uint16_t 对应的PWM脉宽 (范围: 500 ~ 2500 微秒)
 * 
 * @note 映射关系:
 *       -90° -> 500us
 *       0°   -> 1500us
 *       +90° -> 2500us
 */
uint16_t map_angle_to_pwm(float angle);

/**
 * @brief 将PWM脉宽值反向映射为角度值
 * 
 * @param pwm PWM脉宽值 (范围: 500 ~ 2500 微秒)
 * @return float 对应的角度值 (范围: -90.0 ~ +90.0)
 */
float map_pwm_to_angle(uint16_t pwm);

#endif /* __SERVO_H__ */
