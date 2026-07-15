/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     32000000




/* Defines for CONFIG_I2C0 */
#define CONFIG_I2C0_INST                                                    I2C0
#define CONFIG_I2C0_INST_IRQHandler                              I2C0_IRQHandler
#define CONFIG_I2C0_INST_INT_IRQN                                  I2C0_INT_IRQn
#define CONFIG_I2C0_BUS_SPEED_HZ                                          400000
#define GPIO_CONFIG_I2C0_SDA_PORT                                          GPIOA
#define GPIO_CONFIG_I2C0_SDA_PIN                                   DL_GPIO_PIN_0
#define GPIO_CONFIG_I2C0_IOMUX_SDA                                (IOMUX_PINCM1)
#define GPIO_CONFIG_I2C0_IOMUX_SDA_FUNC                 IOMUX_PINCM1_PF_I2C0_SDA
#define GPIO_CONFIG_I2C0_SCL_PORT                                          GPIOA
#define GPIO_CONFIG_I2C0_SCL_PIN                                   DL_GPIO_PIN_1
#define GPIO_CONFIG_I2C0_IOMUX_SCL                                (IOMUX_PINCM2)
#define GPIO_CONFIG_I2C0_IOMUX_SCL_FUNC                 IOMUX_PINCM2_PF_I2C0_SCL


/* Defines for CONFIG_UART3_CAMERA */
#define CONFIG_UART3_CAMERA_INST                                           UART3
#define CONFIG_UART3_CAMERA_INST_FREQUENCY                                32000000
#define CONFIG_UART3_CAMERA_INST_IRQHandler                        UART3_IRQHandler
#define CONFIG_UART3_CAMERA_INST_INT_IRQN                          UART3_INT_IRQn
#define GPIO_CONFIG_UART3_CAMERA_RX_PORT                                   GPIOA
#define GPIO_CONFIG_UART3_CAMERA_TX_PORT                                   GPIOA
#define GPIO_CONFIG_UART3_CAMERA_RX_PIN                           DL_GPIO_PIN_25
#define GPIO_CONFIG_UART3_CAMERA_TX_PIN                           DL_GPIO_PIN_26
#define GPIO_CONFIG_UART3_CAMERA_IOMUX_RX                         (IOMUX_PINCM55)
#define GPIO_CONFIG_UART3_CAMERA_IOMUX_TX                         (IOMUX_PINCM59)
#define GPIO_CONFIG_UART3_CAMERA_IOMUX_RX_FUNC               IOMUX_PINCM55_PF_UART3_RX
#define GPIO_CONFIG_UART3_CAMERA_IOMUX_TX_FUNC               IOMUX_PINCM59_PF_UART3_TX
#define CONFIG_UART3_CAMERA_BAUD_RATE                                     (9600)
#define CONFIG_UART3_CAMERA_IBRD_32_MHZ_9600_BAUD                          (208)
#define CONFIG_UART3_CAMERA_FBRD_32_MHZ_9600_BAUD                           (21)





/* Defines for TRACK_D4: GPIOA.14 with pinCMx 36 on package pin 7 */
#define CONFIG_GPIO_INPUTS_TRACK_D4_PORT                                 (GPIOA)
#define CONFIG_GPIO_INPUTS_TRACK_D4_PIN                         (DL_GPIO_PIN_14)
#define CONFIG_GPIO_INPUTS_TRACK_D4_IOMUX                        (IOMUX_PINCM36)
/* Defines for TRACK_D5: GPIOA.17 with pinCMx 39 on package pin 10 */
#define CONFIG_GPIO_INPUTS_TRACK_D5_PORT                                 (GPIOA)
#define CONFIG_GPIO_INPUTS_TRACK_D5_PIN                         (DL_GPIO_PIN_17)
#define CONFIG_GPIO_INPUTS_TRACK_D5_IOMUX                        (IOMUX_PINCM39)
/* Defines for TRACK_D8: GPIOB.17 with pinCMx 43 on package pin 14 */
#define CONFIG_GPIO_INPUTS_TRACK_D8_PORT                                 (GPIOB)
#define CONFIG_GPIO_INPUTS_TRACK_D8_PIN                         (DL_GPIO_PIN_17)
#define CONFIG_GPIO_INPUTS_TRACK_D8_IOMUX                        (IOMUX_PINCM43)
/* Defines for ENC2_A: GPIOB.4 with pinCMx 17 on package pin 52 */
#define CONFIG_GPIO_INPUTS_ENC2_A_PORT                                   (GPIOB)
#define CONFIG_GPIO_INPUTS_ENC2_A_PIN                            (DL_GPIO_PIN_4)
#define CONFIG_GPIO_INPUTS_ENC2_A_IOMUX                          (IOMUX_PINCM17)
/* Defines for KEY_ROW2: GPIOA.21 with pinCMx 46 on package pin 17 */
#define CONFIG_GPIO_INPUTS_KEY_ROW2_PORT                                 (GPIOA)
#define CONFIG_GPIO_INPUTS_KEY_ROW2_PIN                         (DL_GPIO_PIN_21)
#define CONFIG_GPIO_INPUTS_KEY_ROW2_IOMUX                        (IOMUX_PINCM46)
/* Port definition for Pin Group CONFIG_GPIO_OUTPUTS */
#define CONFIG_GPIO_OUTPUTS_PORT                                         (GPIOB)

/* Defines for MOTOR_AIN2: GPIOB.0 with pinCMx 12 on package pin 47 */
#define CONFIG_GPIO_OUTPUTS_MOTOR_AIN2_PIN                       (DL_GPIO_PIN_0)
#define CONFIG_GPIO_OUTPUTS_MOTOR_AIN2_IOMUX                     (IOMUX_PINCM12)
/* Defines for STEP_DIR: GPIOB.12 with pinCMx 29 on package pin 64 */
#define CONFIG_GPIO_OUTPUTS_STEP_DIR_PIN                        (DL_GPIO_PIN_12)
#define CONFIG_GPIO_OUTPUTS_STEP_DIR_IOMUX                       (IOMUX_PINCM29)
/* Defines for LED1: GPIOB.6 with pinCMx 23 on package pin 58 */
#define CONFIG_GPIO_OUTPUTS_LED1_PIN                             (DL_GPIO_PIN_6)
#define CONFIG_GPIO_OUTPUTS_LED1_IOMUX                           (IOMUX_PINCM23)
/* Defines for BEEP: GPIOB.15 with pinCMx 32 on package pin 3 */
#define CONFIG_GPIO_OUTPUTS_BEEP_PIN                            (DL_GPIO_PIN_15)
#define CONFIG_GPIO_OUTPUTS_BEEP_IOMUX                           (IOMUX_PINCM32)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_CONFIG_I2C0_init(void);
void SYSCFG_DL_CONFIG_UART3_CAMERA_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
