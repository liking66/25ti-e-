/**
 ******************************************************************************
 * @file    bsp_adc.c
 * @brief   ADC 电流采样实现 - ADC0 CH8 (PA8)
 ******************************************************************************
 */
#include "bsp_adc.h"

uint16_t ADC_ReadRaw(void)
{
    /*
     * DL_ADC_startConversion(CONFIG_ADC0_INST);
     * while (DL_ADC_isConversionDone(CONFIG_ADC0_INST) == false);
     * uint16_t val = DL_ADC_getConversionResult(CONFIG_ADC0_INST);
     * DL_ADC_stopConversion(CONFIG_ADC0_INST);
     * return val;
     */
    return 2048; /* 占位: 中值 */
}

uint16_t ADC_ReadRawAvg(uint8_t count)
{
    uint32_t sum = 0;
    uint8_t i;
    if (count == 0) count = 1;
    for (i = 0; i < count; i++) sum += ADC_ReadRaw();
    return (uint16_t)(sum / count);
}

float ADC_ReadVoltage(void)
{
    uint16_t raw = ADC_ReadRawAvg(ADC_SAMPLE_COUNT);
    return (float)raw / (float)(ADC_RESOLUTION - 1) * ADC_VREF;
}

float ADC_ReadCurrent(void)
{
    float voltage = ADC_ReadVoltage();
    float diff = voltage - ADC_CURRENT_OFFSET_V;
    float current = diff * ADC_CURRENT_SCALE;
    if (current < 0.0f) current = -current;
    return current * 1000.0f; /* mA */
}
