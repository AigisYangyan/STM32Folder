/**
 ******************************************************************************
 * @file           : motor.c
 * @brief          : TB6612FNG 双电机驱动实现
 ******************************************************************************
 * @attention
 *
 * 使用说明：
 * 1. 在 main.c 中包含 motor.h
 * 2. 在 MX_TIM1_Init() 之后调用 Motor_Init()
 * 3. 使用 Motor_SetSpeed_Left/Right 或其他高级函数控制电机
 *
 * 硬件连接：
 *   左电机：AIN1(PB15), AIN2(PB14), PWMA(PA9/TIM1_CH2)
 *   右电机：BIN1(PB12), BIN2(PB13), PWMB(PA10/TIM1_CH3)
 *
 ******************************************************************************
 */

#include "motor.h"
#include "stm32f1xx_hal.h" //for HAL
#include <stdint.h>
#include <stdlib.h> // for abs()

/* ============================================================================
 * 私有函数声明
 * ============================================================================ */
static void Motor_SetPWM_Left(uint16_t pwm_value);
static void Motor_SetPWM_Right(uint16_t pwm_value);

/* ============================================================================
 * 公共函数实现
 * ============================================================================ */

/**
 * @brief  初始化电机驱动（启动 PWM）
 */
void Motor_Init(void)
{
  /* 启动 TIM1 CH2 和 CH3 的 PWM 输出 */
  HAL_TIM_PWM_Start(LEFT_MOTOR_PWM_TIM, LEFT_MOTOR_PWM_CH); // 此处的句柄是 &htim1,define处理
  HAL_TIM_PWM_Start(RIGHT_MOTOR_PWM_TIM, RIGHT_MOTOR_PWM_CH);

  /* 初始状态：停止 */
  Motor_Stop();
}

/**
 * @brief  设置左轮速度
 * @param  speed: -999 到 999 (-100% 到 100%)
 *         正数前进，负数后退，0停止
 */
void Motor_SetSpeed_Left(int16_t speed)
{
  /* 限幅 */
  if (speed > MOTOR_PWM_MAX)
    speed = MOTOR_PWM_MAX;
  else if (speed < -MOTOR_PWM_MAX)
    speed = -MOTOR_PWM_MAX;

  /* 根据速度正负设置方向 */
  if (speed > 0)
  {
    LEFT_MOTOR_GO();
    Motor_SetPWM_Left(speed);
  }
  else if (speed < 0)
  {
    LEFT_MOTOR_BACK();
    Motor_SetPWM_Left(-speed); // 使用绝对值
  }
  else // speed == 0
  {
    LEFT_MOTOR_STOP();
    Motor_SetPWM_Left(0);
  }
}

/**
 * @brief  设置右轮速度
 * @param  speed: -999 到 999 (-100% 到 100%)
 *         正数前进，负数后退，0停止
 */
void Motor_SetSpeed_Right(int16_t speed)
{
  /* 限幅 */
  if (speed > MOTOR_PWM_MAX)	
    speed = MOTOR_PWM_MAX;
  else if (speed < -MOTOR_PWM_MAX)
    speed = -MOTOR_PWM_MAX;

  /* 根据速度正负设置方向 */
  if (speed > 0)
  {
    RIGHT_MOTOR_GO();
    Motor_SetPWM_Right(speed);
  }
  else if (speed < 0)
  {
    RIGHT_MOTOR_BACK();
    Motor_SetPWM_Right(-speed); // 使用绝对值
  }
  else // speed == 0
  {
    RIGHT_MOTOR_STOP();
    Motor_SetPWM_Right(0);
  }
}

/**
 * @brief  前进（双轮同速）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_Forward(uint16_t speed)
{
  /* 限幅 */
  if (speed > MOTOR_PWM_MAX)
    speed = MOTOR_PWM_MAX;

  Motor_SetSpeed_Left(speed);
  Motor_SetSpeed_Right(speed);
}

/**
 * @brief  后退（双轮同速）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_Backward(uint16_t speed)
{
  /* 限幅 */
  if (speed > MOTOR_PWM_MAX)
    speed = MOTOR_PWM_MAX;

  Motor_SetSpeed_Left(-speed);
  Motor_SetSpeed_Right(-speed);
}

/**
 * @brief  原地左转（左轮后退，右轮前进）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_TurnLeft(uint16_t speed)
{
  /* 限幅 */
  if (speed > MOTOR_PWM_MAX)
    speed = MOTOR_PWM_MAX;

  Motor_SetSpeed_Left(-speed); // 左轮后退
  Motor_SetSpeed_Right(speed); // 右轮前进
}

/**
 * @brief  原地右转（左轮前进，右轮后退）
 * @param  speed: 0-999 (0-100%)
 */
void Motor_TurnRight(uint16_t speed)
{
  /* 限幅 */
  if (speed > MOTOR_PWM_MAX)
    speed = MOTOR_PWM_MAX;

  Motor_SetSpeed_Left(speed);   // 左轮前进
  Motor_SetSpeed_Right(-speed); // 右轮后退
}

/**
 * @brief  左前转（左轮慢，右轮快）
 * @param  left_speed: 左轮速度 0-999
 * @param  right_speed: 右轮速度 0-999
 */
void Motor_TurnLeftForward(uint16_t left_speed, uint16_t right_speed)
{
  /* 限幅 */
  if (left_speed > MOTOR_PWM_MAX)
    left_speed = MOTOR_PWM_MAX;
  if (right_speed > MOTOR_PWM_MAX)
    right_speed = MOTOR_PWM_MAX;

  Motor_SetSpeed_Left(left_speed);
  Motor_SetSpeed_Right(right_speed);
}

/**
 * @brief  右前转（左轮快，右轮慢）
 * @param  left_speed: 左轮速度 0-999
 * @param  right_speed: 右轮速度 0-999
 */
void Motor_TurnRightForward(uint16_t left_speed, uint16_t right_speed)
{
  /* 限幅 */
  if (left_speed > MOTOR_PWM_MAX)
    left_speed = MOTOR_PWM_MAX;
  if (right_speed > MOTOR_PWM_MAX)
    right_speed = MOTOR_PWM_MAX;

  Motor_SetSpeed_Left(left_speed);
  Motor_SetSpeed_Right(right_speed);
}

/**
 * @brief  停止（双低电平，IN1=0, IN2=0）
 */
void Motor_Stop(void)
{
  LEFT_MOTOR_STOP();
  RIGHT_MOTOR_STOP();
  Motor_SetPWM_Left(0);
  Motor_SetPWM_Right(0);
}

/**
 * @brief  刹车（短路制动，IN1=1, IN2=1）
 * @note   刹车效果比停止更强，适合紧急制动
 */
void Motor_Brake(void)
{
  LEFT_MOTOR_BRAKE();
  RIGHT_MOTOR_BRAKE();
  Motor_SetPWM_Left(MOTOR_PWM_MAX);  // 全速刹车
  Motor_SetPWM_Right(MOTOR_PWM_MAX); // 全速刹车
}

/* ============================================================================
 * 私有函数实现
 * ============================================================================ */

/**
 * @brief  设置左电机 PWM 占空比
 * @param  pwm_value: 0-999
 */
static void Motor_SetPWM_Left(uint16_t pwm_value)
{
  /* 限幅保护 */
  if (pwm_value > MOTOR_PWM_MAX)
    pwm_value = MOTOR_PWM_MAX;

  /* 设置 TIM1 CH2 的 CCR 值 */
  __HAL_TIM_SET_COMPARE(LEFT_MOTOR_PWM_TIM, LEFT_MOTOR_PWM_CH, pwm_value);
}

/**
 * @brief  设置右电机 PWM 占空比
 * @param  pwm_value: 0-999
 */
static void Motor_SetPWM_Right(uint16_t pwm_value)
{
  /* 限幅保护 */
  if (pwm_value > MOTOR_PWM_MAX)
    pwm_value = MOTOR_PWM_MAX;

  /* 设置 TIM1 CH3 的 CCR 值 */
  __HAL_TIM_SET_COMPARE(RIGHT_MOTOR_PWM_TIM, RIGHT_MOTOR_PWM_CH, pwm_value);
}
