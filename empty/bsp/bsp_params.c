/**
 ******************************************************************************
 * @file    bsp_params.c
 * @brief   10 项参数调节 (MSPM0 无 Flash EEPROM, 掉电丢失)
 * @note    若需持久化, 可扩展用 Flash 最后扇区保存
 ******************************************************************************
 */
#include "bsp_params.h"
#include "bsp_keypad.h"
#include "bsp_oled.h"
#include "bsp_servo.h"
#include <stdio.h>

/* ====================== 参数变量 (默认值) ====================== */
int32_t p_kp         = 35;
int32_t p_ki         = 0;
int32_t p_kd         = 15;
int32_t p_base_spd   = 1600;
int32_t p_turn_spd   = 1000;
int32_t p_servo_mid  = 90;
int32_t p_max_angle  = 45;
int32_t p_accel      = 50;
int32_t p_track_mode = 1;

static ParamDef prm[PARAM_COUNT] = {
    {"KP",      &p_kp,         0, 200,  5},
    {"KI",      &p_ki,         0, 50,   1},
    {"KD",      &p_kd,         0, 100,  5},
    {"BaseSpd", &p_base_spd, 400, 4000, 50},
    {"TurnSpd", &p_turn_spd, 400, 3000, 50},
    {"SrvMid",  &p_servo_mid, 60, 120,  1},
    {"MaxAng",  &p_max_angle, 10, 80,   5},
    {"Accel",   &p_accel,     10, 200,  10},
    {"TrkMode", &p_track_mode, 1,  5,   1},
    {"[SAVE]",  NULL,          0,  0,   0},
};

static int8_t  cur_param = 0;
static SysMode sys_mode  = MODE_AUTO;
static uint8_t save_flag = 0;

void Params_Init(void)
{
    /* 从 Flash 加载参数 (预留)
     * MSPM0G3507 Flash 最后 1KB 可用于参数存储
     * 此处使用默认值
     */
    Servo_SetAngle((float)p_servo_mid);
}

SysMode Params_GetMode(void) { return sys_mode; }

void Params_Save(void)
{
    /* TODO: 写入 Flash 最后扇区
     * MSPM0 Flash: 需调用 DL_Flash_* API 或直接操作 Flash 控制器
     */
    save_flag = 1;
}

void Params_HandleKey(uint8_t key)
{
    static uint32_t last_ms = 0;
    static uint8_t  last_k  = KEY_NONE;
    uint32_t now = BSP_GetTick();

    if (key == KEY_NONE) return;
    uint8_t is_long = (key == last_k && now - last_ms > 800 && last_ms > 0);

    switch (key) {
    case KEY_PLUS:
        if (prm[cur_param].value)
            *prm[cur_param].value += prm[cur_param].step;
        break;
    case KEY_MINUS:
        if (prm[cur_param].value)
            *prm[cur_param].value -= prm[cur_param].step;
        break;
    case KEY_NEXT:
        cur_param = is_long ? 0 : (cur_param + 1) % PARAM_COUNT;
        break;
    case KEY_MODE:
        if (is_long) {
            if (cur_param == PARAM_SAVE) Params_Save();
            else cur_param = PARAM_SAVE;
        } else {
            sys_mode = (sys_mode == MODE_AUTO) ? MODE_STANDBY : MODE_AUTO;
        }
        break;
    }

    last_ms = now; last_k = key;

    ParamDef *p = &prm[cur_param];
    if (p->value) {
        if (*p->value < p->min) *p->value = p->min;
        if (*p->value > p->max) *p->value = p->max;
    }
    if (cur_param == PARAM_SERVO_MID)
        Servo_SetAngle((float)p_servo_mid);
}

void Params_Display(void)
{
    ParamDef *p = &prm[cur_param];
    char b[22];

    OLED_Clear();
    snprintf(b, sizeof(b), "%d.%s", cur_param + 1, p->name);
    OLED_ShowString(0, 0, b, 1);
    if (p->value) OLED_ShowNum(48, 0, *p->value, 5, 2);
    else if (save_flag) OLED_ShowString(48, 0, "OK", 2);

    OLED_ShowString(0, 14, sys_mode == MODE_AUTO ? "AUTO" : "STBY", 1);
    OLED_ShowString(40, 14, "Stp:", 1);
    OLED_ShowNum(64, 14, p->step, 3, 1);

    OLED_ShowString(0, 30, "+  -  Nxt  Back", 1);
    OLED_ShowString(0, 42, "hold Back=Save", 1);
    OLED_Refresh();
}
