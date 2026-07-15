/*
 * Copyright (c) 2023, Texas Instruments Incorporated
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
 *  ============ ti_msp_dl_config.c =============
 *  Configured MSPM0 DriverLib module definitions
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */

#include "ti_msp_dl_config.h"

DL_UART_Main_backupConfig gCONFIG_UART3_CAMERABackup;

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform any initialization needed before using any board APIs
 */
SYSCONFIG_WEAK void SYSCFG_DL_init(void)
{
    SYSCFG_DL_initPower();
    SYSCFG_DL_GPIO_init();
    /* Module-Specific Initializations*/
    SYSCFG_DL_SYSCTL_init();
    SYSCFG_DL_CONFIG_I2C0_init();
    SYSCFG_DL_CONFIG_UART3_CAMERA_init();
    /* Ensure backup structures have no valid state */
	gCONFIG_UART3_CAMERABackup.backupRdy 	= false;

}
/*
 * User should take care to save and restore register configuration in application.
 * See Retention Configuration section for more details.
 */
SYSCONFIG_WEAK bool SYSCFG_DL_saveConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_UART_Main_saveConfiguration(CONFIG_UART3_CAMERA_INST, &gCONFIG_UART3_CAMERABackup);

    return retStatus;
}


SYSCONFIG_WEAK bool SYSCFG_DL_restoreConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_UART_Main_restoreConfiguration(CONFIG_UART3_CAMERA_INST, &gCONFIG_UART3_CAMERABackup);

    return retStatus;
}

SYSCONFIG_WEAK void SYSCFG_DL_initPower(void)
{
    DL_GPIO_reset(GPIOA);
    DL_GPIO_reset(GPIOB);
    DL_I2C_reset(CONFIG_I2C0_INST);
    DL_UART_Main_reset(CONFIG_UART3_CAMERA_INST);

    DL_GPIO_enablePower(GPIOA);
    DL_GPIO_enablePower(GPIOB);
    DL_I2C_enablePower(CONFIG_I2C0_INST);
    DL_UART_Main_enablePower(CONFIG_UART3_CAMERA_INST);
    delay_cycles(POWER_STARTUP_DELAY);
}

SYSCONFIG_WEAK void SYSCFG_DL_GPIO_init(void)
{

    DL_GPIO_initPeripheralInputFunctionFeatures(GPIO_CONFIG_I2C0_IOMUX_SDA,
        GPIO_CONFIG_I2C0_IOMUX_SDA_FUNC, DL_GPIO_INVERSION_DISABLE,
        DL_GPIO_RESISTOR_NONE, DL_GPIO_HYSTERESIS_DISABLE,
        DL_GPIO_WAKEUP_DISABLE);
    DL_GPIO_initPeripheralInputFunctionFeatures(GPIO_CONFIG_I2C0_IOMUX_SCL,
        GPIO_CONFIG_I2C0_IOMUX_SCL_FUNC, DL_GPIO_INVERSION_DISABLE,
        DL_GPIO_RESISTOR_NONE, DL_GPIO_HYSTERESIS_DISABLE,
        DL_GPIO_WAKEUP_DISABLE);
    DL_GPIO_enableHiZ(GPIO_CONFIG_I2C0_IOMUX_SDA);
    DL_GPIO_enableHiZ(GPIO_CONFIG_I2C0_IOMUX_SCL);

    DL_GPIO_initPeripheralOutputFunction(
        GPIO_CONFIG_UART3_CAMERA_IOMUX_TX, GPIO_CONFIG_UART3_CAMERA_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_CONFIG_UART3_CAMERA_IOMUX_RX, GPIO_CONFIG_UART3_CAMERA_IOMUX_RX_FUNC);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_INPUTS_TRACK_D4_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_INPUTS_TRACK_D5_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_INPUTS_TRACK_D8_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_INPUTS_ENC2_A_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_INPUTS_KEY_ROW2_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_OUTPUTS_MOTOR_AIN2_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_OUTPUTS_STEP_DIR_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_OUTPUTS_LED1_IOMUX);

    DL_GPIO_initDigitalOutput(CONFIG_GPIO_OUTPUTS_BEEP_IOMUX);

    DL_GPIO_clearPins(GPIOA, CONFIG_GPIO_INPUTS_TRACK_D4_PIN |
		CONFIG_GPIO_INPUTS_TRACK_D5_PIN |
		CONFIG_GPIO_INPUTS_KEY_ROW2_PIN);
    DL_GPIO_enableOutput(GPIOA, CONFIG_GPIO_INPUTS_TRACK_D4_PIN |
		CONFIG_GPIO_INPUTS_TRACK_D5_PIN |
		CONFIG_GPIO_INPUTS_KEY_ROW2_PIN);
    DL_GPIO_clearPins(GPIOB, CONFIG_GPIO_INPUTS_TRACK_D8_PIN |
		CONFIG_GPIO_INPUTS_ENC2_A_PIN |
		CONFIG_GPIO_OUTPUTS_MOTOR_AIN2_PIN |
		CONFIG_GPIO_OUTPUTS_STEP_DIR_PIN |
		CONFIG_GPIO_OUTPUTS_LED1_PIN |
		CONFIG_GPIO_OUTPUTS_BEEP_PIN);
    DL_GPIO_enableOutput(GPIOB, CONFIG_GPIO_INPUTS_TRACK_D8_PIN |
		CONFIG_GPIO_INPUTS_ENC2_A_PIN |
		CONFIG_GPIO_OUTPUTS_MOTOR_AIN2_PIN |
		CONFIG_GPIO_OUTPUTS_STEP_DIR_PIN |
		CONFIG_GPIO_OUTPUTS_LED1_PIN |
		CONFIG_GPIO_OUTPUTS_BEEP_PIN);

}



SYSCONFIG_WEAK void SYSCFG_DL_SYSCTL_init(void)
{

	//Low Power Mode is configured to be SLEEP0
    DL_SYSCTL_setBORThreshold(DL_SYSCTL_BOR_THRESHOLD_LEVEL_0);

    
	DL_SYSCTL_setSYSOSCFreq(DL_SYSCTL_SYSOSC_FREQ_BASE);
	/* Set default configuration */
	DL_SYSCTL_disableHFXT();
	DL_SYSCTL_disableSYSPLL();

}


static const DL_I2C_ClockConfig gCONFIG_I2C0ClockConfig = {
    .clockSel = DL_I2C_CLOCK_BUSCLK,
    .divideRatio = DL_I2C_CLOCK_DIVIDE_1,
};

SYSCONFIG_WEAK void SYSCFG_DL_CONFIG_I2C0_init(void) {

    DL_I2C_setClockConfig(CONFIG_I2C0_INST,
        (DL_I2C_ClockConfig *) &gCONFIG_I2C0ClockConfig);
    DL_I2C_setAnalogGlitchFilterPulseWidth(CONFIG_I2C0_INST,
        DL_I2C_ANALOG_GLITCH_FILTER_WIDTH_50NS);
    DL_I2C_enableAnalogGlitchFilter(CONFIG_I2C0_INST);

    /* Configure Controller Mode */
    DL_I2C_resetControllerTransfer(CONFIG_I2C0_INST);
    /* Set frequency to 400000 Hz*/
    DL_I2C_setTimerPeriod(CONFIG_I2C0_INST, 7);
    DL_I2C_setControllerTXFIFOThreshold(CONFIG_I2C0_INST, DL_I2C_TX_FIFO_LEVEL_EMPTY);
    DL_I2C_setControllerRXFIFOThreshold(CONFIG_I2C0_INST, DL_I2C_RX_FIFO_LEVEL_BYTES_1);
    DL_I2C_enableControllerClockStretching(CONFIG_I2C0_INST);


    /* Enable module */
    DL_I2C_enableController(CONFIG_I2C0_INST);


}

static const DL_UART_Main_ClockConfig gCONFIG_UART3_CAMERAClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_BUSCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gCONFIG_UART3_CAMERAConfig = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_CONFIG_UART3_CAMERA_init(void)
{
    DL_UART_Main_setClockConfig(CONFIG_UART3_CAMERA_INST, (DL_UART_Main_ClockConfig *) &gCONFIG_UART3_CAMERAClockConfig);

    DL_UART_Main_init(CONFIG_UART3_CAMERA_INST, (DL_UART_Main_Config *) &gCONFIG_UART3_CAMERAConfig);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 9600
     *  Actual baud rate: 9600.24
     */
    DL_UART_Main_setOversampling(CONFIG_UART3_CAMERA_INST, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_Main_setBaudRateDivisor(CONFIG_UART3_CAMERA_INST, CONFIG_UART3_CAMERA_IBRD_32_MHZ_9600_BAUD, CONFIG_UART3_CAMERA_FBRD_32_MHZ_9600_BAUD);



    DL_UART_Main_enable(CONFIG_UART3_CAMERA_INST);
}

