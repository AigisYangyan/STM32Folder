#ifndef __MOTOR_H
#define __MOTOR_H

#include "main.h"
#include "tim.h"

/* ============================================================================
 * TB6612FNG 双电机驱动模块
 * ============================================================================
 * 硬件连接：
 *   左电机：AIN1(PB15), AIN2(PB14), PWMA(PA9/TIM1_CH2)
 *   右电机：BIN1(PB12), BIN2(PB13), PWMB(PA10/TIM1_CH3)
 * 
 * PWM 配置：TIM1, 频率 1kHz, Period=999
 * 速度范围：-999 到 999 (-100% 到 100%)
 * ============================================================================
 */

/* PWM 最大值（对应 TIM1->ARR） */
#define MOTOR_PWM_MAX    999

/* 左电机 GPIO 引脚定义 */
#define LEFT_IN1_GPIO_Port   GPIOB
#define LEFT_IN1_Pin         GPIO_PIN_15
#define LEFT_IN2_GPIO_Port   GPIOB
#define LEFT_IN2_Pin         GPIO_PIN_14

/* 右电机 GPIO 引脚定义 */
#define RIGHT_IN1_GPIO_Port  GPIOB
#define RIGHT_IN1_Pin        GPIO_PIN_12
#define RIGHT_IN2_GPIO_Port  GPIOB
#define RIGHT_IN2_Pin        GPIO_PIN_13

/* PWM 定时器通道 */
#define LEFT_MOTOR_PWM_TIM   &htim1
#define LEFT_MOTOR_PWM_CH    TIM_CHANNEL_2    // PA9

#define RIGHT_MOTOR_PWM_TIM  &htim1
#define RIGHT_MOTOR_PWM_CH   TIM_CHANNEL_3    // PA10

/* ============================================================================
 * TB6612 真值表宏定义
 * ============================================================================
 * IN1 | IN2 | 功能
 * ----|-----|--------
 *  0  |  0  | 停止（双低）
 *  0  |  1  | 反转
 *  1  |  0  | 正转
 *  1  |  1  | 刹车（短路制动）
 * ============================================================================
 */

/* 左电机方向控制宏（如果方向反了，对调 SET 和 RESET） */
#define LEFT_MOTOR_GO()    do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

#define LEFT_MOTOR_BACK()  do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

#define LEFT_MOTOR_STOP()  do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

#define LEFT_MOTOR_BRAKE() do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

/* 右电机方向控制宏（如果方向反了，对调 SET 和 RESET） */
#define RIGHT_MOTOR_GO()    do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

#define RIGHT_MOTOR_BACK()  do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

#define RIGHT_MOTOR_STOP()  do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

#define RIGHT_MOTOR_BRAKE() do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

/* ============================================================================
 * API 函数声明
 * ============================================================================ */

/**
 * @brief  初始化电机驱动（启动 PWM）
 * @note   在 main 函数中调用，需在 MX_TIM1_Init() 之后
 */
void Motor_Init(void);

/**
 * @brief  设置左轮速度
 * @param  speed: -999 到 999 (-100% 到 100%)
 *         正数前进，负数后退，0停止
 */
void Motor_SetSpeed_Left(int16_t speed);

/**
 * @brief  设置右轮速度
 * @param  speed: -999 到 999 (-100% 到 100%)
 *         正数前进，负数后退，0停止
 */
void Motor_SetSpeed_Right(int16_t speed);

/**
 * @brief  前进（双轮同速）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_Forward(uint16_t speed);

/**
 * @brief  后退（双轮同速）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_Backward(uint16_t speed);

/**
 * @brief  原地左转（左轮后退，右轮前进）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_TurnLeft(uint16_t speed);

/**
 * @brief  原地右转（左轮前进，右轮后退）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_TurnRight(uint16_t speed);

/**
 * @brief  左前转（左轮慢，右轮快）
 * @param  left_speed: 左轮速度 0-999
 * @param  right_speed: 右轮速度 0-999
 */
void Motor_TurnLeftForward(uint16_t left_speed, uint16_t right_speed);

/**
 * @brief  右前转（左轮快，右轮慢）
 * @param  left_speed: 左轮速度 0-999
 * @param  right_speed: 右轮速度 0-999
 */
void Motor_TurnRightForward(uint16_t left_speed, uint16_t right_speed);

/**
 * @brief  停止（双低电平）
 */
void Motor_Stop(void);

/**
 * @brief  刹车（短路制动，双高电平）
 */
void Motor_Brake(void);

#endif /* __MOTOR_H */
