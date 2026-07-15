/**
 ******************************************************************************
 * @file    bsp_pindefs.h
 * @brief   MSPM0G3507 引脚回退定义 (当 SysConfig 未分配某引脚时使用)
 ******************************************************************************
 */
#ifndef __BSP_PINDEFS_H__
#define __BSP_PINDEFS_H__

#include <ti/devices/msp/msp.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ======================== 已验证可用的 GPIO ========================
 * 以下引脚在 MSPM0G3507 LQFP-64(PM) 封装上已验证可用:
 *   PA0, PA8, PA10, PA14, PA17, PA21, PA23, PA26, PA28
 *   PB0, PB2, PB4, PB6, PB12, PB15, PB17
 *
 * 其余引脚需在 SysConfig GUI 中确认可用性后添加。
 * ================================================================ */

/* 未在 SysConfig 中分配的引脚, 此处提供回退宏 (默认 PA0/PB0) */

#ifndef CONFIG_GPIO_INPUTS_TRACK_D1_PORT
#define CONFIG_GPIO_INPUTS_TRACK_D1_PORT        GPIOA
#define CONFIG_GPIO_INPUTS_TRACK_D1_PIN         DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_INPUTS_TRACK_D2_PORT
#define CONFIG_GPIO_INPUTS_TRACK_D2_PORT        GPIOA
#define CONFIG_GPIO_INPUTS_TRACK_D2_PIN         DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_INPUTS_TRACK_D3_PORT
#define CONFIG_GPIO_INPUTS_TRACK_D3_PORT        GPIOA
#define CONFIG_GPIO_INPUTS_TRACK_D3_PIN         DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_INPUTS_TRACK_D6_PORT
#define CONFIG_GPIO_INPUTS_TRACK_D6_PORT        GPIOA
#define CONFIG_GPIO_INPUTS_TRACK_D6_PIN         DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_INPUTS_TRACK_D7_PORT
#define CONFIG_GPIO_INPUTS_TRACK_D7_PORT        GPIOA
#define CONFIG_GPIO_INPUTS_TRACK_D7_PIN         DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_INPUTS_STEP_LIM_PORT
#define CONFIG_GPIO_INPUTS_STEP_LIM_PORT        GPIOA
#define CONFIG_GPIO_INPUTS_STEP_LIM_PIN         DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_INPUTS_ENC2_B_PORT
#define CONFIG_GPIO_INPUTS_ENC2_B_PORT          GPIOA
#define CONFIG_GPIO_INPUTS_ENC2_B_PIN           DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_INPUTS_KEY_ROW1_PORT
#define CONFIG_GPIO_INPUTS_KEY_ROW1_PORT        GPIOA
#define CONFIG_GPIO_INPUTS_KEY_ROW1_PIN         DL_GPIO_PIN_0
#endif

/* 输出引脚回退 (使用与 SysConfig 一致的共用端口模式) */
#ifndef CONFIG_GPIO_OUTPUTS_PORT
#define CONFIG_GPIO_OUTPUTS_PORT                GPIOB
#endif
#ifndef CONFIG_GPIO_OUTPUTS_MOTOR_AIN1_PIN
#define CONFIG_GPIO_OUTPUTS_MOTOR_AIN1_PIN      DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_MOTOR_BIN1_PIN
#define CONFIG_GPIO_OUTPUTS_MOTOR_BIN1_PIN      DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_MOTOR_BIN2_PIN
#define CONFIG_GPIO_OUTPUTS_MOTOR_BIN2_PIN      DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_MOTOR_STBY_PIN
#define CONFIG_GPIO_OUTPUTS_MOTOR_STBY_PIN      DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_STEP_EN_PIN
#define CONFIG_GPIO_OUTPUTS_STEP_EN_PIN         DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_KEY_COL1_PIN
#define CONFIG_GPIO_OUTPUTS_KEY_COL1_PIN        DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_KEY_COL2_PIN
#define CONFIG_GPIO_OUTPUTS_KEY_COL2_PIN        DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_LED0_PIN
#define CONFIG_GPIO_OUTPUTS_LED0_PIN            DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_PWM_SERVO_PIN
#define CONFIG_GPIO_OUTPUTS_PWM_SERVO_PIN       DL_GPIO_PIN_0
#endif
#ifndef CONFIG_GPIO_OUTPUTS_STEPPER_STEP_PIN
#define CONFIG_GPIO_OUTPUTS_STEPPER_STEP_PIN    DL_GPIO_PIN_0
#endif

#ifdef __cplusplus
}
#endif

#endif

