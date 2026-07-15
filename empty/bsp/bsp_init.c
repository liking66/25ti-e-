/**
 ******************************************************************************
 * @file    bsp_init.c
 * @brief   MSPM0G3507 所有外设手动初始化实现
 ******************************************************************************
 */
#include "bsp_init.h"
#include "bsp_config.h"

/* SysTick 计数值 (全局可见) */
volatile uint32_t g_systick_ms = 0;

/* ======================================================================== */
/*                           毫秒延时 / 滴答                                */
/* ======================================================================== */

void BSP_DelayMs(uint32_t ms)
{
    /* 使用 SDK 内置的 delay_cycles, 32MHz 下 1ms ≈ 32000 周期 */
    delay_cycles(ms * (CPUCLK_FREQ / 1000));
}

uint32_t BSP_GetTick(void)
{
    return g_systick_ms;
}

/* SysTick Handler - 用 DriverLib 注册 */
void SysTick_Handler(void)
{
    g_systick_ms++;
}

void BSP_SysTick_Init(void)
{
    SysTick_Config(CPUCLK_FREQ / 1000);
}

/* ======================================================================== */
/*                           I2C 时钟修正                                    */
/* SysConfig 生成的 TimerPeriod=7 → 2MHz, 需修正为 400kHz                   */
/* ======================================================================== */
void BSP_I2C_FixClock(void)
{
    /*
     * I2C 频率公式: f_SCL = BUSCLK / (2 * (TimerPeriod + 1))
     * 目标 400kHz: Period = 32MHz / (2 * 400kHz) - 1 = 39
     */
    DL_I2C_setTimerPeriod(CONFIG_I2C0_INST, 39);
}

/* ======================================================================== */
/*                           GPIO 初始化和操作                              */
/* ======================================================================== */

/**
 * @brief  初始化一个 GPIO 为数字输入 (带上下拉)
 */
static void BSP_GPIO_InitInput(uint32_t iomuxIdx, uint32_t pullMode)
{
    /* MSPM0 SDK: 直接通过 IOMUX 配置引脚功能
     * iomuxIdx: IOMUX_PINCM0 ~ IOMUX_PINCM63
     * 实际使用 SysConfig 生成代码更安全
     */
    /* 此函数占位 - 实际初始化由 SYSCFG_DL_init() + SysConfig 完成 */
    (void)iomuxIdx;
    (void)pullMode;
}

/**
 * @brief  初始化一个 GPIO 为推挽输出
 */
static void BSP_GPIO_InitOutput(uint32_t iomuxIdx, uint32_t initVal)
{
    (void)iomuxIdx;
    (void)initVal;
}

void BSP_GPIO_Init(void)
{
    /* 
     * GPIO 初始化建议通过 SysConfig 完成。
     * 在 empty.syscfg 中已配置所有引脚。
     * 此函数在 SYSCFG_DL_init() 之后调用，用于额外的手动配置。
     * 
     * 需要手动补充的情况：
     * - 中断配置（NVIC 使能）
     * - 软件上下拉切换
     * - 引脚重映射
     */
}

/* ======================================================================== */
/*                           I2C0 初始化                                    */
/*   引脚: PA0=SDA (IOMUX_PINCM1), PA1=SCL (IOMUX_PINCM2)                  */
/*   外设: I2C0, 400kHz, 用于 OLED(0x3C) 和 MPU6050(0x68)                  */
/* ======================================================================== */

void BSP_I2C_Init(void)
{
    /*
     * I2C0 初始化由 SysConfig 完成。
     * 手动配置示例 (SDK 2.x):
     *
     * DL_I2C_ControllerConfig i2cCfg = {
     *     .clockSpeed    = 400000,
     *     .ownAddress    = 0x00,
     *     .addressingMode= DL_I2C_ADDRESSING_MODE_7BIT,
     *     ...
     * };
     * DL_I2C_initController(I2C0_INST, &i2cCfg);
     * DL_I2C_enableController(I2C0_INST);
     */
}

/* ======================================================================== */
/*                     UART 初始化 (调试/摄像头/步进)                        */
/* ======================================================================== */

void BSP_UART_Debug_Init(void)
{
    /* USART0: PA12=RX, PA13=TX, 115200-8N1, 由 SysConfig 完成 */
}

void BSP_UART_Camera_Init(void)
{
    /* USART3: PA26=TX, PA27=RX, 115200-8N1, 由 SysConfig 完成 */
}

void BSP_UART_Stepper_Init(void)
{
    /* USART2: PA10=RX, PA11=TX, 115200-8N1, 由 SysConfig 完成 */
}

/* ======================================================================== */
/*                         PWM 初始化                                       */
/*   舵机:  TIMA0_C0 = PA22, 50Hz                                          */
/*   电机A: TIMA0_C1 = PA24, 20kHz                                          */
/*   电机B: TIMA0_C2 = PA25, 20kHz                                          */
/* ======================================================================== */

void BSP_PWM_Servo_Init(void)
{
    /*
     * TIMA0 配置为 50Hz PWM:
     * - 时钟 80MHz
     * - 预分频 160 -> 500kHz
     * - ARR = 10000 -> 50Hz (周期 20ms)
     * - C0 通道用于舵机, 脉宽 500~2500 (0.5ms~2.5ms)
     *
     * 由 SysConfig 配置 TIMA0 模块完成。
     */
}

void BSP_PWM_Motor_Init(void)
{
    /*
     * TIMA0 C1(PA24) + C2(PA25) 配置为 20kHz PWM:
     * - 时钟 80MHz
     * - 预分频 0 -> 80MHz
     * - ARR = 3999 -> 20kHz
     * - 占空比 0~3999
     *
     * 实际与舵机共用 TIMA0:
     * - 采用同一个定时器基准
     * - 舵机 C0: 50Hz 需要单独定时器, 改用 TIMG6 或重新分配
     *
     * 推荐方案:
     * - 舵机: TIMG6_C0 (PA22), 独立 50Hz
     * - 电机 PWM: TIMA0_C1(PA24), TIMA0_C2(PA25), 20kHz
     *
     * 由 SysConfig 配合 empty.syscfg 完成。
     */
}

/* ======================================================================== */
/*                     步进电机脉冲定时器                                   */
/*   TIMG2_C0 = PB14, 输出步进脉冲                                           */
/* ======================================================================== */

void BSP_Timer_Stepper_Init(void)
{
    /*
     * TIMG2 配置为 PWM/脉冲输出模式:
     * - 时钟 80MHz
     * - 根据目标转速调节频率
     * 由 SysConfig 完成。
     */
}

/* ======================================================================== */
/*                        编码器初始化                                      */
/*   电机A: TIMG8_C0(PA28) + TIMG8_C1(PA29) 硬件 QEI                       */
/*   电机B: PB4(ENC2_A) + PB5(ENC2_B)  GPIO 双边沿中断 软件解码            */
/* ======================================================================== */

void BSP_Encoder_Init(void)
{
    /*
     * TIMG8 QEI 编码器模式:
     * - PA28=C0 (A相), PA29=C1 (B相)
     * - 四倍频计数
     * 由 SysConfig 完成。
     *
     * 电机B编码器:
     * - PB4, PB5 GPIO 双边沿中断
     * - 软件正交解码
     * 需在 NVIC 中使能 GPIOB 中断。
     */
}

/* ======================================================================== */
/*                         ADC 初始化                                       */
/*   ADC0_CH8 = PA8, 电机电流采集                                            */
/* ======================================================================== */

void BSP_ADC_Init(void)
{
    /*
     * ADC0 CH8 (PA8):
     * - 12位分辨率
     * - 3.3V 参考电压
     * - 软件触发单次转换
     * 由 SysConfig 完成。
     */
}

/* ======================================================================== */
/*                         一次性全部初始化                                  */
/* ======================================================================== */

void BSP_All_Init(void)
{
    BSP_SysTick_Init();
    BSP_I2C_FixClock();     /* 修正 I2C 频率: 2MHz → 400kHz */
    BSP_GPIO_Init();
    BSP_UART_Debug_Init();
    BSP_UART_Camera_Init();
    BSP_UART_Stepper_Init();
    BSP_PWM_Servo_Init();
    BSP_PWM_Motor_Init();
    BSP_Timer_Stepper_Init();
    BSP_Encoder_Init();
    BSP_ADC_Init();
}
