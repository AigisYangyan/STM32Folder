/**
  ******************************************************************************
  * @file    motor.c
  * @brief   TB6612FNG 双电机驱动模块 - 实现文件
  * @note    支持正反转、PWM 调速、多种运动模式
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "motor.h"

/* Private function prototypes -----------------------------------------------*/
static void Motor_SetPWM_Left(uint16_t pwm);
static void Motor_SetPWM_Right(uint16_t pwm);

/**
  * @brief  电机模块初始化
  * @note   启动 PWM 输出，初始状态为停止
  * @retval None
  */
void Motor_Init(void)
{
    // 启动 PWM 输出
    HAL_TIM_PWM_Start(LEFT_MOTOR_TIM, LEFT_MOTOR_CHANNEL);
    HAL_TIM_PWM_Start(RIGHT_MOTOR_TIM, RIGHT_MOTOR_CHANNEL);
    
    // 初始状态：停止（双低电平 + PWM=0）
    LEFT_MOTOR_STOP();
    RIGHT_MOTOR_STOP();
    Motor_SetPWM_Left(0);
    Motor_SetPWM_Right(0);
}

/**
  * @brief  设置左轮 PWM 占空比
  * @param  pwm: 占空比值 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
static void Motor_SetPWM_Left(uint16_t pwm)
{
    if (pwm > MOTOR_PWM_MAX)
        pwm = MOTOR_PWM_MAX;
    
    __HAL_TIM_SET_COMPARE(LEFT_MOTOR_TIM, LEFT_MOTOR_CHANNEL, pwm);
}

/**
  * @brief  设置右轮 PWM 占空比
  * @param  pwm: 占空比值 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
static void Motor_SetPWM_Right(uint16_t pwm)
{
    if (pwm > MOTOR_PWM_MAX)
        pwm = MOTOR_PWM_MAX;
    
    __HAL_TIM_SET_COMPARE(RIGHT_MOTOR_TIM, RIGHT_MOTOR_CHANNEL, pwm);
}

/**
  * @brief  左轮速度控制（带方向）
  * @param  speed: -999 ~ 999，正数前进，负数后退，0停止
  * @retval None
  */
void Motor_SetSpeed_Left(int16_t speed)
{
    if (speed > 0)
    {
        // 正转（前进）
        LEFT_MOTOR_GO();
        Motor_SetPWM_Left((uint16_t)speed);
    }
    else if (speed < 0)
    {
        // 反转（后退）
        LEFT_MOTOR_BACK();
        Motor_SetPWM_Left((uint16_t)(-speed));
    }
    else
    {
        // 停止
        LEFT_MOTOR_STOP();
        Motor_SetPWM_Left(0);
    }
}

/**
  * @brief  右轮速度控制（带方向）
  * @param  speed: -999 ~ 999，正数前进，负数后退，0停止
  * @retval None
  */
void Motor_SetSpeed_Right(int16_t speed)
{
    if (speed > 0)
    {
        // 正转（前进）
        RIGHT_MOTOR_GO();
        Motor_SetPWM_Right((uint16_t)speed);
    }
    else if (speed < 0)
    {
        // 反转（后退）
        RIGHT_MOTOR_BACK();
        Motor_SetPWM_Right((uint16_t)(-speed));
    }
    else
    {
        // 停止
        RIGHT_MOTOR_STOP();
        Motor_SetPWM_Right(0);
    }
}

/**
  * @brief  直行前进
  * @param  speed: 速度 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
void Motor_Forward(uint16_t speed)
{
    Motor_SetSpeed_Left(speed);
    Motor_SetSpeed_Right(speed);
}

/**
  * @brief  直行后退
  * @param  speed: 速度 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
void Motor_Backward(uint16_t speed)
{
    Motor_SetSpeed_Left(-speed);
    Motor_SetSpeed_Right(-speed);
}

/**
  * @brief  原地左转（左轮后退，右轮前进）
  * @param  speed: 速度 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
void Motor_TurnLeft(uint16_t speed)
{
    Motor_SetSpeed_Left(-speed);   // 左轮后退
    Motor_SetSpeed_Right(speed);   // 右轮前进
}

/**
  * @brief  原地右转（左轮前进，右轮后退）
  * @param  speed: 速度 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
void Motor_TurnRight(uint16_t speed)
{
    Motor_SetSpeed_Left(speed);    // 左轮前进
    Motor_SetSpeed_Right(-speed);  // 右轮后退
}

/**
  * @brief  左前转（左轮慢速，右轮快速）
  * @param  left_speed: 左轮速度 (0 ~ MOTOR_PWM_MAX)
  * @param  right_speed: 右轮速度 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
void Motor_TurnLeftForward(uint16_t left_speed, uint16_t right_speed)
{
    Motor_SetSpeed_Left(left_speed);
    Motor_SetSpeed_Right(right_speed);
}

/**
  * @brief  右前转（左轮快速，右轮慢速）
  * @param  left_speed: 左轮速度 (0 ~ MOTOR_PWM_MAX)
  * @param  right_speed: 右轮速度 (0 ~ MOTOR_PWM_MAX)
  * @retval None
  */
void Motor_TurnRightForward(uint16_t left_speed, uint16_t right_speed)
{
    Motor_SetSpeed_Left(left_speed);
    Motor_SetSpeed_Right(right_speed);
}

/**
  * @brief  停止（双低电平 + PWM=0）
  * @retval None
  */
void Motor_Stop(void)
{
    LEFT_MOTOR_STOP();
    RIGHT_MOTOR_STOP();
    Motor_SetPWM_Left(0);
    Motor_SetPWM_Right(0);
}

/**
  * @brief  刹车（双高电平 - 短路制动，更强力）
  * @retval None
  */
void Motor_Brake(void)
{
    LEFT_MOTOR_BRAKE();
    RIGHT_MOTOR_BRAKE();
    Motor_SetPWM_Left(0);
    Motor_SetPWM_Right(0);
}
