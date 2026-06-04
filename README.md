# Tech Core — 科技核心灯光控制系统

基于 **STM32F103C8T6**（ARM Cortex-M3）的难度自适应灯光效果系统，驱动 WS2812B RGB LED 灯带，配合传感器输入实现交互式灯光控制。

## 硬件平台

| 项目 | 说明 |
|---|---|
| MCU | STM32F103C8T6（Cortex-M3, 72MHz） |
| Flash / RAM | 64KB / 20KB |
| 工具链 | Keil MDK-ARM (uVision5) |
| 驱动库 | STM32Cube HAL (FW_F1 V1.8.x) |
| 调试接口 | USART1 (PA9 TX, PA10 RX) |

## 功能模块

```
User/
├── APP/             # 应用层
│   ├── adc_app.c/h        — 传感器采集（霍尔、滑变、旋变）
│   ├── lighting_effect.c/h — 灯光效果状态机（5级难度）
│   ├── uart_debug.c/h      — 串口调试命令处理
│   └── typedef.h           — 引脚别名与模式标志定义
├── Bsp/             # 板级支持包
│   ├── WS2812B.c/h         — WS2812B 灯带驱动（PWM + DMA）
│   └── user_uart.c/h       — UART 收发封装
└── Lib/             # 第三方库（预留）
```

## 传感器

| 传感器 | ADC通道 | 说明 |
|---|---|---|
| 霍尔传感器 | ADC1_IN0 (PA0) | 磁场感应 |
| 滑动电位器 | ADC1_IN1 (PA1) | 连续滑动输入 |
| 旋转电位器 | ADC1_IN2 (PA2) | 旋转角度输入 |

## 灯光效果

系统根据传感器输入将难度分为 5 个等级（Grade 0 ~ 4），对应不同的灯光效果：

- **Grade 0** — 所有 LED 熄灭，灯带关闭
- **Grade 1** — LED1 点亮
- **Grade 2** — LED1 + LED2 点亮
- **Grade 3** — LED1~LED3 点亮，灯带按旋变比例显示
- **Grade 4** — 全部 LED 点亮，灯带全白全亮

## 调试模式

定义宏 `DEBUG_MODE` 后可通过串口发送命令直接控制灯光等级：

| 命令 | 作用 |
|---|---|
| `L0` ~ `L4` | 设置难度等级 |
| `S...E` | 协议帧格式（S + 数据 + E） |

串口参数：**115200 8N1**

## 引脚分配

| 引脚 | 功能 |
|---|---|
| PA0 ~ PA2 | ADC 模拟输入（霍尔、滑变、旋变） |
| PA6 | TIM3_CH1 PWM → WS2812B 灯带 |
| PA9 / PA10 | USART1 TX / RX |
| PB3 ~ PB6 | LED1 ~ LED4 |
| PB12 ~ PB15 | SW1 ~ SW4 按键（EXTI 中断） |

## 快速开始

1. 使用 **STM32CubeMX** 打开 `tech_core.ioc` 可重新生成初始化代码
2. 使用 **Keil uVision5** 打开 `MDK-ARM/tech_core.uvprojx` 编译下载
3. 通过串口工具（115200 8N1）连接 PA9/PA10 进行调试

## 目录结构

```
├── Core/              # CubeMX 生成的 HAL 初始化代码
├── Drivers/           # ST 官方驱动库（CMSIS + HAL）
├── User/              # 用户应用程序（App / Bsp / Lib）
├── MDK-ARM/           # Keil 项目文件与构建输出
└── tech_core.ioc      # CubeMX 配置文件
```
