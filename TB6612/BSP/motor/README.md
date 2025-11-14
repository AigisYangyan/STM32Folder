# TB6612FNG 双电机驱动模块使用说明

## 📋 硬件连接

| TB6612 引脚 | STM32 引脚 | 功能说明 |
|------------|-----------|---------|
| **左电机** |
| AIN1 | PB15 (LEFT_IN1) | 方向控制 |
| AIN2 | PB14 (LEFT_IN2) | 方向控制 |
| PWMA | PA9 (TIM1_CH2) | 速度控制 |
| **右电机** |
| BIN1 | PB12 (RIGHT_IN1) | 方向控制 |
| BIN2 | PB13 (RIGHT_IN2) | 方向控制 |
| PWMB | PA10 (TIM1_CH3) | 速度控制 |

## 🚀 快速开始

### 1. 在 main.c 中包含头文件
```c
/* USER CODE BEGIN Includes */
#include "motor.h"
/* USER CODE END Includes */
```

### 2. 初始化电机（在 main 函数中）
```c
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM1_Init();
    
    /* USER CODE BEGIN 2 */
    Motor_Init();  // 初始化电机驱动
    /* USER CODE END 2 */
    
    while (1)
    {
        // 你的代码
    }
}
```

## 📖 API 使用示例

### 基础速度控制
```c
// 左轮速度控制（-999 到 999）
Motor_SetSpeed_Left(500);   // 左轮 50% 速度前进
Motor_SetSpeed_Left(-300);  // 左轮 30% 速度后退
Motor_SetSpeed_Left(0);     // 左轮停止

// 右轮速度控制
Motor_SetSpeed_Right(800);  // 右轮 80% 速度前进
```

### 高级运动控制
```c
// 前进（速度 600）
Motor_Forward(600);
HAL_Delay(2000);  // 前进 2 秒

// 后退（速度 500）
Motor_Backward(500);
HAL_Delay(1500);

// 原地左转（速度 400）
Motor_TurnLeft(400);
HAL_Delay(1000);

// 原地右转（速度 400）
Motor_TurnRight(400);
HAL_Delay(1000);

// 左前转（左轮 200，右轮 600）
Motor_TurnLeftForward(200, 600);
HAL_Delay(1000);

// 右前转（左轮 600，右轮 200）
Motor_TurnRightForward(600, 200);
HAL_Delay(1000);

// 停止
Motor_Stop();
```

### 完整示例程序
```c
/* USER CODE BEGIN 0 */
void Motor_Test_Demo(void)
{
    // 1. 前进 3 秒
    Motor_Forward(700);
    HAL_Delay(3000);
    
    // 2. 原地右转 90 度（根据实际情况调整延时）
    Motor_TurnRight(500);
    HAL_Delay(800);
    
    // 3. 继续前进 2 秒
    Motor_Forward(700);
    HAL_Delay(2000);
    
    // 4. 紧急刹车
    Motor_Brake();
    HAL_Delay(100);
    
    // 5. 后退 2 秒
    Motor_Backward(600);
    HAL_Delay(2000);
    
    // 6. 停止
    Motor_Stop();
}
/* USER CODE END 0 */

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM1_Init();
    
    /* USER CODE BEGIN 2 */
    Motor_Init();
    HAL_Delay(1000);  // 等待系统稳定
    
    Motor_Test_Demo();  // 运行测试程序
    /* USER CODE END 2 */
    
    while (1)
    {
        /* USER CODE BEGIN 3 */
        /* USER CODE END 3 */
    }
}
```

## ⚙️ 方向修正指南

如果测试发现某个电机方向反了：

**只需修改 `motor.h` 中的宏定义，对调 SET 和 RESET 即可！**

### 示例：左轮方向反了
```c
// 修改前（原定义）
#define LEFT_MOTOR_GO()    do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_SET);   \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_RESET); \
} while(0)

// 修改后（对调 SET 和 RESET）
#define LEFT_MOTOR_GO()    do { \
    HAL_GPIO_WritePin(LEFT_IN1_GPIO_Port, LEFT_IN1_Pin, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(LEFT_IN2_GPIO_Port, LEFT_IN2_Pin, GPIO_PIN_SET);   \
} while(0)
```

**同时也要对调 `LEFT_MOTOR_BACK()` 的 SET 和 RESET！**

## 🔧 TB6612 真值表

| IN1 | IN2 | 功能 | 宏定义 |
|-----|-----|------|--------|
| 0 | 0 | 停止（双低） | `MOTOR_STOP()` |
| 0 | 1 | 反转 | `MOTOR_BACK()` |
| 1 | 0 | 正转 | `MOTOR_GO()` |
| 1 | 1 | 刹车（短路制动） | `MOTOR_BRAKE()` |

## 📝 注意事项

1. **PWM 频率**：当前配置为 1kHz（Period=999），适合大多数电机
2. **速度范围**：0-999，对应 0-100% 占空比
3. **电源要求**：TB6612 VM 引脚需连接 4.5-13.5V 电源（电机电源）
4. **STBY 引脚**：需接 VCC 或单独控制（低电平待机）
5. **方向修正**：永远不要改物理接线，只需改代码！

## 🎯 最佳实践

```c
// ✅ 推荐：渐进启动（避免电流冲击）
for (uint16_t speed = 0; speed <= 700; speed += 50)
{
    Motor_Forward(speed);
    HAL_Delay(50);
}

// ✅ 推荐：停车前减速
for (int16_t speed = 700; speed >= 0; speed -= 50)
{
    Motor_Forward(speed);
    HAL_Delay(50);
}
Motor_Stop();

// ❌ 避免：高速直接刹车（机械冲击大）
Motor_Forward(999);
Motor_Brake();  // 不推荐
```

## 📦 文件结构

```
BSP/motor/
├── motor.h         # 头文件（宏定义 + 函数声明）
├── motor.c         # 实现文件
└── README.md       # 本文档
```

## 🐛 调试技巧

1. **电机不转**：
   - 检查 PWM 是否启动（示波器测量 PA9/PA10）
   - 检查 TB6612 电源（VM 和 VCC）
   - 检查 STBY 引脚是否拉高

2. **方向不对**：
   - 按照上面的"方向修正指南"修改宏定义

3. **速度太慢**：
   - 检查 VM 电压是否足够
   - 尝试增大 PWM 占空比

4. **电机抖动**：
   - 降低 PWM 频率（增大 TIM1 Period）
   - 检查电源电流是否足够
