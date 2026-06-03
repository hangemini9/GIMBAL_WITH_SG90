# STM32 MPU6050 二维云台

这是一个基于 STM32F103C8Tx 的姿态解算与二维云台控制小项目。系统通过 MPU6050 采集加速度计/陀螺仪数据，计算 pitch、roll 姿态角，并使用 TIM1 的两路 PWM 驱动舵机完成二维云台姿态跟随。同时，工程通过 OLED 显示实时姿态数据，并通过 USART1 + DMA 输出调试数据。

## 功能概览

- MPU6050 初始化、加速度计/陀螺仪读取
- 基于加速度角和角速度积分的 pitch / roll 姿态估算
- SG90 舵机 PWM 控制，角度范围约为 -90 到 +90 度
- OLED 显示传感器姿态数据
- USART1 DMA 输出原始传感器数据和姿态角，方便串口调试
- 按键复位云台到中位
- 超出姿态范围时通过 PA3 指示灯提示

## 硬件与外设

| 模块 | 引脚 / 外设 | 说明 |
| --- | --- | --- |
| MCU | STM32F103C8Tx | CubeMX 工程目标芯片 |
| MPU6050 | I2C2, PB10=SCL, PB11=SDA | 设备地址代码中使用 `0xD0`，对应 7-bit 地址 `0x68` |
| Pitch 舵机 | TIM1_CH1, PA8 | 50 Hz PWM |
| Roll 舵机 | TIM1_CH2, PA9 | 50 Hz PWM |
| OLED | PB8=SCL, PB9=SDA | 软件 I2C |
| 按键 | PA6 | 按下后舵机回中并退出主循环 |
| 状态指示 | PA3 | 姿态角超限时翻转 |
| 串口调试 | USART1 remap, PB6=TX, PB7=RX | 115200 8N1，TX 使用 DMA1_Channel4 |
| 编码器预留 | TIM2, PA0/PA1 | CubeMX 中已配置为 Encoder Interface |

## 工程结构

```text
Core/
  Inc/                 STM32CubeMX 生成的应用头文件
  Src/                 主程序与外设初始化代码
Drivers/
  MODULES/             MPU6050、OLED、按键、舵机等用户模块
  CMSIS/               CMSIS 依赖
  STM32F1xx_HAL_Driver STM32 HAL 驱动
MDK-ARM/
  PROJECT ONE.uvprojx  Keil MDK 工程文件
PROJECT ONE.ioc        STM32CubeMX 配置文件
```

## 快速开始

1. 使用 STM32CubeMX 打开 `PROJECT ONE.ioc`，检查外设和引脚配置。
2. 使用 Keil MDK 打开 `MDK-ARM/PROJECT ONE.uvprojx`。
3. 编译工程并烧录到 STM32F103C8T6 / STM32F103C8Tx 开发板。
4. 连接 MPU6050、OLED、两路舵机和按键。
5. 打开串口助手，选择 115200 8N1，可以看到类似如下的调试输出：

```text
CNT:123,CHG:1,RAW_X:...,RAW_Y:...,RAW_Z:...,Ax:...,Ay:...,Az:...,Roll:...,Pitch:...
```

## 主要代码路径

- `Core/Src/main.c`：系统初始化、主循环、OLED 刷新、串口输出和舵机控制
- `Drivers/MODULES/mpu6050.c`：MPU6050 初始化、传感器读取和姿态解算
- `Drivers/MODULES/servo.c`：角度到 PWM 脉宽的映射，以及 TIM1 PWM 输出控制
- `Drivers/MODULES/OLED.c`：软件 I2C OLED 驱动和显示函数
- `Drivers/MODULES/button.c`：按键检测和舵机回中逻辑

## 姿态解算与控制逻辑

主循环中持续读取 MPU6050 数据，并计算 pitch、roll：

1. 读取加速度计和陀螺仪原始数据。
2. 将原始值换算为加速度和角速度。
3. 由加速度计算姿态角，由角速度积分估计姿态变化。
4. 使用互补滤波融合两类估计值。
5. 将 pitch、roll 映射到两路舵机 PWM，控制云台姿态。

当前舵机映射为：

```c
-90 deg -> 500 us
  0 deg -> 1500 us
+90 deg -> 2500 us
```

## 注意事项

- `Drivers/MODULES/mpu6050.c` 中对 `Az` 做了 `-0.5` 的修正，这是针对原硬件调试时的偏置补偿。如果换 MPU6050 模块，建议重新标定。
- 工程中保留了 CubeMX/Keil 工程文件，方便继续用图形化工具调整外设。
- `.gitignore` 已排除 Keil 编译输出、IDE 缓存和本地用户配置，GitHub 仓库只保留源码、配置和必要工程文件。
- 项目尚未添加独立开源许可证；如果要公开给别人复用，建议后续补充 LICENSE。

## 后续可以改进

- 给 MPU6050 增加零偏校准流程
- 将滤波参数做成宏或配置项
- 给舵机输出增加限幅和软启动
- 整理 OLED 显示页面，区分调试模式和运行模式
- 添加接线图或实物图片，方便复现
