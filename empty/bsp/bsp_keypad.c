/**
 ******************************************************************************
 * @file    bsp_keypad.c
 * @brief   2x2 矩阵按键 + 长按自动连发 (从 STM32 移植)
 ******************************************************************************
 */
#include "bsp_keypad.h"

#define COL_PINS  (KEY_COL1_PIN | KEY_COL2_PIN)
#define ROW_PINS  (KEY_ROW1_PIN | KEY_ROW2_PIN)

static const uint32_t col_pins[2] = {KEY_COL1_PIN, KEY_COL2_PIN};
static const uint32_t row_pins[2] = {KEY_ROW1_PIN, KEY_ROW2_PIN};
static GPIO_Regs* const col_ports[2] = {KEY_COL1_PORT, KEY_COL2_PORT};
static GPIO_Regs* const row_ports[2] = {KEY_ROW1_PORT, KEY_ROW2_PORT};
static const uint8_t key_map[2][2] = {{KEY_PLUS, KEY_MINUS}, {KEY_NEXT, KEY_MODE}};

void Keypad_Init(void)
{
    /* GPIO 已在 SysConfig 中配置 */
}

static uint8_t Keypad_Scan(void)
{
    uint8_t c, r;
    for (c = 0; c < 2; c++) {
        /* 所有列置高 */
        BSP_GPIO_Set(KEY_COL1_PORT, COL_PINS);
        /* 当前列置低 */
        BSP_GPIO_Clear(col_ports[c], col_pins[c]);
        /* 短暂延时 */
        for (volatile int d = 0; d < 20; d++);
        for (r = 0; r < 2; r++) {
            if (!BSP_GPIO_Read(row_ports[r], row_pins[r]))
                return key_map[r][c];
        }
    }
    return KEY_NONE;
}

uint8_t Keypad_GetKey(void)
{
    static uint8_t  last_key = KEY_NONE;
    static uint32_t press_ms = 0;
    static uint32_t repeat_ms = 0;
    static uint8_t  fired = 0;
    uint8_t key = Keypad_Scan();

    if (key == KEY_NONE) {
        last_key = KEY_NONE;
        fired = 0;
        return KEY_NONE;
    }

    if (key != last_key) {
        last_key = key;
        press_ms = BSP_GetTick();
        repeat_ms = press_ms;
        fired = 1;
        return key;
    }

    uint32_t hold_ms = BSP_GetTick() - press_ms;

    if (key == KEY_PLUS || key == KEY_MINUS) {
        if (hold_ms > 500 && BSP_GetTick() - repeat_ms >= 100) {
            repeat_ms = BSP_GetTick();
            return key;
        }
    } else {
        if (!fired && hold_ms > 800) {
            fired = 1;
            return key;
        }
    }
    return KEY_NONE;
}
