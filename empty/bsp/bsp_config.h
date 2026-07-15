/**
 ******************************************************************************
 * @file    bsp_config.h
 * @brief   MSPM0G3507 引脚映射总头文件
 * @note    SysConfig 生成 ti_msp_dl_config.h, 此处做二次映射
 ******************************************************************************
 */
#ifndef __BSP_CONFIG_H__
#define __BSP_CONFIG_H__

#include "ti_msp_dl_config.h"
/* 为 SysConfig 未分配的引脚提供回退定义 */
#include "bsp_pindefs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======================== 系统时钟 ======================== */
#define SYSTEM_CLK_HZ           32000000U   /* 实际生成的 CPUCLK_FREQ = 32MHz */
#define CONTROL_LOOP_PERIOD_MS  10U

/* ======================== 输入引脚 (每引脚独立 PORT+PIN) ======================== */
#define TRACK_D1_PORT       CONFIG_GPIO_INPUTS_TRACK_D1_PORT
#define TRACK_D1_PIN        CONFIG_GPIO_INPUTS_TRACK_D1_PIN
#define TRACK_D2_PORT       CONFIG_GPIO_INPUTS_TRACK_D2_PORT
#define TRACK_D2_PIN        CONFIG_GPIO_INPUTS_TRACK_D2_PIN
#define TRACK_D3_PORT       CONFIG_GPIO_INPUTS_TRACK_D3_PORT
#define TRACK_D3_PIN        CONFIG_GPIO_INPUTS_TRACK_D3_PIN
#define TRACK_D4_PORT       CONFIG_GPIO_INPUTS_TRACK_D4_PORT
#define TRACK_D4_PIN        CONFIG_GPIO_INPUTS_TRACK_D4_PIN
#define TRACK_D5_PORT       CONFIG_GPIO_INPUTS_TRACK_D5_PORT
#define TRACK_D5_PIN        CONFIG_GPIO_INPUTS_TRACK_D5_PIN
#define TRACK_D6_PORT       CONFIG_GPIO_INPUTS_TRACK_D6_PORT
#define TRACK_D6_PIN        CONFIG_GPIO_INPUTS_TRACK_D6_PIN
#define TRACK_D7_PORT       CONFIG_GPIO_INPUTS_TRACK_D7_PORT
#define TRACK_D7_PIN        CONFIG_GPIO_INPUTS_TRACK_D7_PIN
#define TRACK_D8_PORT       CONFIG_GPIO_INPUTS_TRACK_D8_PORT
#define TRACK_D8_PIN        CONFIG_GPIO_INPUTS_TRACK_D8_PIN

#define STEP_LIM_PORT       CONFIG_GPIO_INPUTS_STEP_LIM_PORT
#define STEP_LIM_PIN        CONFIG_GPIO_INPUTS_STEP_LIM_PIN
#define ENC2_A_PORT         CONFIG_GPIO_INPUTS_ENC2_A_PORT
#define ENC2_A_PIN          CONFIG_GPIO_INPUTS_ENC2_A_PIN
#define ENC2_B_PORT         CONFIG_GPIO_INPUTS_ENC2_B_PORT
#define ENC2_B_PIN          CONFIG_GPIO_INPUTS_ENC2_B_PIN
#define KEY_ROW1_PORT       CONFIG_GPIO_INPUTS_KEY_ROW1_PORT
#define KEY_ROW1_PIN        CONFIG_GPIO_INPUTS_KEY_ROW1_PIN
#define KEY_ROW2_PORT       CONFIG_GPIO_INPUTS_KEY_ROW2_PORT
#define KEY_ROW2_PIN        CONFIG_GPIO_INPUTS_KEY_ROW2_PIN

/* ======================== 输出引脚 (共用 PORT, 每引脚独立 PIN) ======================== */
/* SysConfig 输出引脚全部在 CONFIG_GPIO_OUTPUTS_PORT 下 */
#define MOTOR_AIN1_PORT     CONFIG_GPIO_OUTPUTS_PORT
#define MOTOR_AIN1_PIN      CONFIG_GPIO_OUTPUTS_MOTOR_AIN1_PIN
#define MOTOR_AIN2_PORT     CONFIG_GPIO_OUTPUTS_PORT
#define MOTOR_AIN2_PIN      CONFIG_GPIO_OUTPUTS_MOTOR_AIN2_PIN
#define MOTOR_BIN1_PORT     CONFIG_GPIO_OUTPUTS_PORT
#define MOTOR_BIN1_PIN      CONFIG_GPIO_OUTPUTS_MOTOR_BIN1_PIN
#define MOTOR_BIN2_PORT     CONFIG_GPIO_OUTPUTS_PORT
#define MOTOR_BIN2_PIN      CONFIG_GPIO_OUTPUTS_MOTOR_BIN2_PIN
#define MOTOR_STBY_PORT     CONFIG_GPIO_OUTPUTS_PORT
#define MOTOR_STBY_PIN      CONFIG_GPIO_OUTPUTS_MOTOR_STBY_PIN
#define STEP_DIR_PORT       CONFIG_GPIO_OUTPUTS_PORT
#define STEP_DIR_PIN        CONFIG_GPIO_OUTPUTS_STEP_DIR_PIN
#define STEP_EN_PORT        CONFIG_GPIO_OUTPUTS_PORT
#define STEP_EN_PIN         CONFIG_GPIO_OUTPUTS_STEP_EN_PIN
#define KEY_COL1_PORT       CONFIG_GPIO_OUTPUTS_PORT
#define KEY_COL1_PIN        CONFIG_GPIO_OUTPUTS_KEY_COL1_PIN
#define KEY_COL2_PORT       CONFIG_GPIO_OUTPUTS_PORT
#define KEY_COL2_PIN        CONFIG_GPIO_OUTPUTS_KEY_COL2_PIN
#define LED0_PORT           CONFIG_GPIO_OUTPUTS_PORT
#define LED0_PIN            CONFIG_GPIO_OUTPUTS_LED0_PIN
#define LED1_PORT           CONFIG_GPIO_OUTPUTS_PORT
#define LED1_PIN            CONFIG_GPIO_OUTPUTS_LED1_PIN
#define BEEP_PORT           CONFIG_GPIO_OUTPUTS_PORT
#define BEEP_PIN            CONFIG_GPIO_OUTPUTS_BEEP_PIN
#define PWM_SERVO_PORT      CONFIG_GPIO_OUTPUTS_PORT
#define PWM_SERVO_PIN       CONFIG_GPIO_OUTPUTS_PWM_SERVO_PIN
#define STEPPER_STEP_PORT   CONFIG_GPIO_OUTPUTS_PORT
#define STEPPER_STEP_PIN    CONFIG_GPIO_OUTPUTS_STEPPER_STEP_PIN

/* ======================== GPIO 读写宏 ======================== */
#define BSP_GPIO_Write(port, pin, val)  DL_GPIO_writePins((port), (pin), (val) ? (pin) : 0)
#define BSP_GPIO_Read(port, pin)        ((DL_GPIO_readPins((port), (pin)) & (pin)) ? 1 : 0)
#define BSP_GPIO_Set(port, pin)         DL_GPIO_setPins((port), (pin))
#define BSP_GPIO_Clear(port, pin)       DL_GPIO_clearPins((port), (pin))
#define BSP_GPIO_Toggle(port, pin)      DL_GPIO_togglePins((port), (pin))

/* ======================== I2C 实例 (SysConfig 生成) ======================== */
/* OLED(0x3C) + MPU6050(0x68) 共用 I2C0: SDA=PA0, SCL=PA1, 400kHz */
#define BSP_I2C_INST                    CONFIG_I2C0_INST

/* ======================== 毫秒延时 / 滴答 ======================== */
void BSP_DelayMs(uint32_t ms);
uint32_t BSP_GetTick(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_CONFIG_H__ */
