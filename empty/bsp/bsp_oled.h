/**
 ******************************************************************************
 * @file    bsp_oled.h
 * @brief   OLED 0.96" SSD1306 I2C 驱动 (MSPM0G3507)
 ******************************************************************************
 */
#ifndef __BSP_OLED_H__
#define __BSP_OLED_H__

#include "bsp_config.h"

#define OLED_ADDR       0x3C
#define OLED_WIDTH      128
#define OLED_HEIGHT     64
#define OLED_PAGE_COUNT (OLED_HEIGHT / 8)

void OLED_Init(void);
void OLED_Clear(void);
void OLED_Refresh(void);
void OLED_ShowString(uint8_t x, uint8_t y, const char *str, uint8_t size);
void OLED_ShowNum(uint8_t x, uint8_t y, int32_t num, uint8_t len, uint8_t size);
void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t mode);
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);

#endif
