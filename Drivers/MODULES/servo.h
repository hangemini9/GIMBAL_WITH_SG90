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
 * @brief 初始化舵机 - 将舵机转到中央位置(0度对应1500us)
 * 
 * @param htim 定时器句柄指针 (例如 &htim1)
 * @param channel_pitch Pitch通道 (例如 TIM_CHANNEL_1)
 * @param channel_roll Roll通道 (例如 TIM_CHANNEL_2)
 */
void servo_init(void *htim, uint32_t channel_pitch, uint32_t channel_roll);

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
 * @brief 根据角度值设置舵机PWM比较值
 * 
 * @param channel 舵机通道 (TIM_CHANNEL_1 或 TIM_CHANNEL_2)
 * @param angle 输入的角度值 (范围: -90.0 ~ +90.0)
 */
void servo_set_angle(uint32_t channel, float angle);

#endif /* __SERVO_H__ */
