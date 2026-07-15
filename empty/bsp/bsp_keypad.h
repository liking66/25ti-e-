/**
 ******************************************************************************
 * @file    bsp_keypad.h
 * @brief   2x2 矩阵按键 (MSPM0G3507)
 * @note    COL1=PB19, COL2=PB20, ROW1=PA18, ROW2=PA21
 *          KEY1(+):COL1+ROW1  KEY2(-):COL2+ROW1
 *          KEY3(切换):COL1+ROW2  KEY4(返回):COL2+ROW2
 ******************************************************************************
 */
#ifndef __BSP_KEYPAD_H__
#define __BSP_KEYPAD_H__

#include "bsp_config.h"

#define KEY_NONE    0
#define KEY_PLUS    1
#define KEY_MINUS   2
#define KEY_NEXT    3
#define KEY_MODE    4

void Keypad_Init(void);
uint8_t Keypad_GetKey(void);

#endif
