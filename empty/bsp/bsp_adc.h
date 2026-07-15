/**
 ******************************************************************************
 * @file    bsp_adc.h
 * @brief   ADC 电流采样 (ADC0_CH8 = PA8)
 ******************************************************************************
 */
#ifndef __BSP_ADC_H__
#define __BSP_ADC_H__

#include "bsp_config.h"

#define ADC_VREF            3.3f
#define ADC_RESOLUTION      4096U
#define ADC_SAMPLE_COUNT    8U
#define ADC_CURRENT_SCALE   (5.0f / 3.3f)
#define ADC_CURRENT_OFFSET_V 1.65f

float ADC_ReadVoltage(void);
float ADC_ReadCurrent(void);
uint16_t ADC_ReadRaw(void);
uint16_t ADC_ReadRawAvg(uint8_t count);

#endif
