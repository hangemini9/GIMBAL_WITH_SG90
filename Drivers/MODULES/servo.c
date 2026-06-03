#include "servo.h"
#include "stm32f1xx_hal.h"

/* 全局变量：保存定时器句柄和通道信息 */
static TIM_HandleTypeDef *g_htim = NULL;
static uint32_t g_channel_pitch = 0;
static uint32_t g_channel_roll = 0;

/**
 * @brief 初始化舵机 - 将舵机转到中央位置(0度对应1500us)
 * 
 * @param htim 定时器句柄指针 (例如 &htim1)
 * @param channel_pitch Pitch通道 (例如 TIM_CHANNEL_1)
 * @param channel_roll Roll通道 (例如 TIM_CHANNEL_2)
 */
void servo_init(void *htim, uint32_t channel_pitch, uint32_t channel_roll)
{
    /* 保存定时器句柄和通道 */
    g_htim = (TIM_HandleTypeDef *)htim;
    g_channel_pitch = channel_pitch;
    g_channel_roll = channel_roll;
    
    /* 将所有舵机转到中间位置(0度对应1500us) */
    __HAL_TIM_SET_COMPARE(g_htim, g_channel_pitch, SERVO_PWM_MID);
    __HAL_TIM_SET_COMPARE(g_htim, g_channel_roll, SERVO_PWM_MID);
}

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

/**
 * @brief 根据角度值设置舵机PWM比较值
 * 
 * @param channel 舵机通道 (TIM_CHANNEL_1 或 TIM_CHANNEL_2)
 * @param angle 输入的角度值 (范围: -90.0 ~ +90.0)
 */
void servo_set_angle(uint32_t channel, float angle)
{
    uint16_t pwm = map_angle_to_pwm(angle);
    __HAL_TIM_SET_COMPARE(g_htim, channel, pwm);
}
