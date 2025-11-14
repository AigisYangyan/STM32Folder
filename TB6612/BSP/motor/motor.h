/**
  ******************************************************************************
  * @file    motor.h
  * @brief   TB6612FNG 双电机驱动模块 - 头文件
  * @note    基于宏定义封装，方向反了只需对调 SET/RESET，无需改接线
  ******************************************************************************
  */

#ifndef __MOTOR_H
#define __MOTOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"

/* Exported defines ----------------------------------------------------------*/
// PWM 最大值（对应 TIM1 的 Period）
#define MOTOR_PWM_MAX       999

// PWM 通道定义
#define LEFT_MOTOR_TIM      (&htim1)
#define LEFT_MOTOR_CHANNEL  TIM_CHANNEL_2

#define RIGHT_MOTOR_TIM     (&htim1)
#define RIGHT_MOTOR_CHANNEL TIM_CHANNEL_3

/* ===========================================================================
 * 方向控制宏 - 软件定义"什么是前进"
 * 如果测试发现方向反了，只需对调这里的 SET 和 RESET 即可！
 * ========================================================================= */

// 左轮前进
#define LEFT_MOTOR_GO()    do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

// 左轮后退
#define LEFT_MOTOR_BACK()  do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

// 左轮停止（双低电平）
#define LEFT_MOTOR_STOP()  do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

// 左轮刹车（双高电平 - 短路制动）
#define LEFT_MOTOR_BRAKE() do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

// 右轮前进
#define RIGHT_MOTOR_GO()    do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

// 右轮后退
#define RIGHT_MOTOR_BACK()  do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

// 右轮停止
#define RIGHT_MOTOR_STOP()  do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

// 右轮刹车
#define RIGHT_MOTOR_BRAKE() do { \
    HAL_GPIO_WritePin(RIGHT_IN1_GPIO_Port, RIGHT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(RIGHT_IN2_GPIO_Port, RIGHT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)

/* Exported functions --------------------------------------------------------*/
// 初始化函数
void Motor_Init(void);

// 底层速度控制（-999 到 999，负数表示反转）
void Motor_SetSpeed_Left(int16_t speed);
void Motor_SetSpeed_Right(int16_t speed);

// 高级运动控制
void Motor_Forward(uint16_t speed);          // 直行前进
void Motor_Backward(uint16_t speed);         // 直行后退
void Motor_TurnLeft(uint16_t speed);         // 原地左转
void Motor_TurnRight(uint16_t speed);        // 原地右转
void Motor_TurnLeftForward(uint16_t left_speed, uint16_t right_speed);  // 左前转
void Motor_TurnRightForward(uint16_t left_speed, uint16_t right_speed); // 右前转
void Motor_Stop(void);                       // 停止
void Motor_Brake(void);                      // 刹车

#ifdef __cplusplus
}
#endif

#endif /* __MOTOR_H */
