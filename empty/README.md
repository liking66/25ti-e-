## 智能小车 — MSPM0G3507 移植项目

从 **STM32F407** 移植到 **MSPM0G3507** 的智能小车控制系统。

### 功能模块

| 模块 | 外设 | MSPM0G3507 引脚 | 说明 |
|------|------|-----------------|------|
| 八路循迹 | GPIO 输入 | PB24,PB25,PA15,PA14,PA17,PA16,PB18,PB17 | 高电平=检测到线 |
| OLED 屏幕 | I2C0 | PA0=SDA, PA1=SCL | SSD1306 0.96" |
| 舵机 | TIMA0_C0 | PA22 | 50Hz PWM |
| 电机A PWM | TIMA0_C1 | PA24 | 20kHz |
| 电机B PWM | TIMA0_C2 | PA25 | 20kHz |
| 电机方向 | GPIO 输出 | PB1,PB0,PB2,PB3 | AIN1/2, BIN1/2 |
| 电机待机 | GPIO 输出 | PB22 | STBY 高有效 |
| 编码器A | TIMG8 QEI | PA28, PA29 | 硬件四倍频 |
| 编码器B | GPIO 中断 | PB4, PB5 | 软件正交解码 |
| 电流采集 | ADC0_CH8 | PA8 | 12位 ADC |
| 摄像头 | USART3 | PA26=TX, PA27=RX | 115200bps |
| 步进电机 | USART2 | PA11=TX, PA10=RX | PD42S 串行协议 |
| 步进控制 | GPIO | PB14=Step, PB12=Dir, PB13=En | + PB21=Lim |
| MPU6050 | I2C0 (共用) | (同 OLED) | 地址 0x68 |
| 矩阵按键 | GPIO | PB19,PB20,PA18,PA21 | 2x2 矩阵 |
| 调试串口 | USART0 | PA13=TX, PA12=RX | printf 输出 |
| SWD 调试 | DEBUGSS | PA19=SWDIO, PA20=SWCLK | 严禁占用 |

### 项目结构

```
empty/
├── empty.c              # 主程序入口
├── empty.syscfg         # SysConfig 引脚/外设配置
├── bsp/
│   ├── bsp_config.h     # 引脚映射 & 系统配置
│   ├── bsp_pindefs.h    # 回退引脚定义 (无 SysConfig 时)
│   ├── bsp_init.h/c     # 手动外设初始化
│   ├── bsp_system.h/c   # 控制循环主逻辑 (循迹+稳航+摄像头)
│   ├── bsp_pid.h/c      # PID 控制器 (平台无关)
│   ├── bsp_tracking.h/c # 八路循迹读取
│   ├── bsp_motor.h/c    # 双闭环直流电机驱动
│   ├── bsp_encoder.h/c  # 编码器测速
│   ├── bsp_servo.h/c    # 舵机控制
│   ├── bsp_oled.h/c     # OLED SSD1306 驱动
│   ├── bsp_i2c.h/c      # I2C 总线操作
│   ├── bsp_uart.h/c     # 串口 (调试/摄像头/步进)
│   ├── bsp_adc.h/c      # ADC 电流采样
│   ├── bsp_mpu6050.h/c  # MPU6050 六轴传感器
│   ├── bsp_camera.h/c   # 摄像头数据解析
│   ├── bsp_stepper.h/c  # 步进电机 PD42S
│   ├── bsp_keypad.h/c   # 矩阵按键
│   ├── bsp_params.h/c   # 可调参数 & 显示
│   ├── bsp_isr.c        # 中断服务程序
│   └── retarget.c       # printf 重定向
├── targetConfigs/
│   └── MSPM0G3507.ccxml # CCS 调试配置
└── README.md
```

### 使用步骤

1. **用 CCS 打开项目**: 导入 `d:\design\m\empty` 目录
2. **运行 SysConfig**: 打开 `empty.syscfg` 配置引脚和外设
3. **编译**: SysConfig 自动生成 `ti_msp_dl_config.h` 和 `ti_msp_dl_config.c`
4. **下载调试**: 通过 XDS-110 仿真器下载到 LP_MSPM0G3507

### 注意事项

- **I2C 总线共享**: OLED(0x3C) 和 MPU6050(0x68) 共用 I2C0 总线
- **PWM 定时器**: 舵机和电机 PWM 共用 TIMA0，需在 SysConfig 中分别配置通道
- **编码器**: 电机A 使用 TIMG8 硬件 QEI，电机B 使用 GPIO 中断软件解码
- **步进电机协议**: PD42S 串行速度模式，UART 发送 `C5 ADDR FCT ... CK 5C` 指令包
- **参数存储**: MSPM0G3507 无 EEPROM，当前使用默认值，掉电丢失

### 引脚映射对照表

| STM32F407 引脚 | STM32 功能 | MSPM0G3507 引脚 | MSPM0 功能 |
|---------------|-----------|-----------------|-----------|
| PD0~PD7 | 八路循迹 | PB24,PB25,PA15,PA14,PA17,PA16,PB18,PB17 | 八路循迹 |
| PB6,PB7 | I2C1 OLED | PA0,PA1 | I2C0 OLED+MPU6050 |
| PE5 | TIM9_CH1 舵机 | PA22 | TIMA0_C0 舵机 |
| PC6,PC7 | TIM8_CH1/2 电机PWM | PA24,PA25 | TIMA0_C1/2 电机PWM |
| PE0~PE4 | 电机方向+STBY | PB1,PB0,PB2,PB3,PB22 | 电机方向+STBY |
| PA0,PA1 | TIM5_CH1/2 编码器1 | PA28,PA29 | TIMG8_C0/1 QEI |
| PA6,PA7 | TIM3_CH1/2 编码器2 | PB4,PB5 | GPIO中断 软件QEI |
| PC1 | ADC1_IN11 电流 | PA8 | ADC0_CH8 电流 |
| PA2,PA3 | USART2 摄像头 | PA26,PA27 | USART3 摄像头 |
| PA9,PA10 | USART1 步进电机 | PA11,PA10 | USART2 步进电机 |
| PB10,PB11 | I2C2 MPU6050 | (共用 I2C0) | I2C0 MPU6050 |
| PF11~PF14 | 矩阵按键 | PB19,PB20,PA18,PA21 | 矩阵按键 |
| PF8~PF10 | LED/BEEP | PB7,PB6,PB15 | LED/BEEP |
