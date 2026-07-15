/**
 ******************************************************************************
 * @file    bsp_system.c
 * @brief   八路模式匹配 + MPU6050 直线稳航 + 摄像头双轴跟踪
 *          从 STM32F407 移植到 MSPM0G3507
 * @note    控制逻辑与 STM32 版本完全一致
 ******************************************************************************
 */
#include "bsp_system.h"
#include "bsp_i2c.h"
#include <math.h>

static Tracking_Data  g_track_data;
static uint32_t       g_last_loop_tick;
static float          yaw_last_err = 0.0f;
static uint8_t        g_pivot_state = 0;     /* 0=直行, 1=左转, 2=右转 */
static uint32_t       g_pivot_ms    = 0;
static uint32_t       g_key_pressed_ms = 0;

#define D1  g_track_data.d1
#define D2  g_track_data.d2
#define D3  g_track_data.d3
#define D4  g_track_data.d4
#define D5  g_track_data.d5
#define D6  g_track_data.d6
#define D7  g_track_data.d7
#define D8  g_track_data.d8

/* ====================== 参数 ====================== */
#define YAW_KP  40.0f
#define YAW_KD  15.0f
#define TRACK_LOST_PWM    1000
#define TRACK_DEADZONE    5

/* 步进电机参数 */
#define X_GAIN      0.12f
#define X_KD        0.2f
#define X_MAX       15.0f
#define X_DEAD      6.0f
#define X_TIMEOUT   1000U
#define X_DIR_FLIP  -1

/* 舵机参数 */
#define Y_GAIN      0.2f
#define Y_KD        0.25f
#define Y_DEAD      3.0f

/* 支点转弯最小时间 */
#define PIVOT_MIN_MS  350

/* ====================== 辅助函数 ====================== */

static int32_t clamp_i32(int32_t value, int32_t min, int32_t max)
{
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

static void motor_pwm(int32_t L, int32_t R)
{
    if (L < 0) L = 0; if (L > (int32_t)MOTOR_PWM_MAX) L = MOTOR_PWM_MAX;
    if (R < 0) R = 0; if (R > (int32_t)MOTOR_PWM_MAX) R = MOTOR_PWM_MAX;
    MOTOR_A_FORWARD(); MOTOR_B_FORWARD();
    Motor_SetPWM(MOTOR_A, R); Motor_SetPWM(MOTOR_B, L);
}

static int32_t Tracking_CalcError(uint8_t *active_count)
{
    static int32_t last_error = 0;
    const int8_t weights[8] = {-35, -25, -15, -5, 5, 15, 25, 35};
    const uint8_t sensors[8] = {D1, D2, D3, D4, D5, D6, D7, D8};
    int32_t sum = 0;
    int32_t count = 0;
    uint8_t i;

    for (i = 0; i < 8; i++) {
        if (sensors[i]) { sum += weights[i]; count++; }
    }

    if (active_count != NULL) *active_count = (uint8_t)count;
    if (count == 0) return last_error;

    last_error = sum / count;
    if (last_error > -TRACK_DEADZONE && last_error < TRACK_DEADZONE) last_error = 0;
    return last_error;
}

/* ====================== 支点转弯 ====================== */

static void Tracking_PivotTurn(int32_t *pA, int32_t *pB)
{
    int32_t spd = p_turn_spd;
    if (g_pivot_state == 1)
        { *pA = 0; *pB = spd; }
    else
        { *pA = spd; *pB = 0; }

    if (D4 && D5 && (BSP_GetTick() - g_pivot_ms > PIVOT_MIN_MS)) {
        g_pivot_state = 0;
        MPU6050_SetYawTarget(&g_mpu);
        yaw_last_err = 0.0f;
    }
}

/* ====================== 直行: 位置加权查表 ====================== */

static void Tracking_Straight(int32_t *pA, int32_t *pB)
{
    static int32_t last_diff = 0;
    uint8_t active_count;
    int32_t error  = Tracking_CalcError(&active_count);
    int32_t base_spd = (p_base_spd > 0) ? p_base_spd : 1600;
    int32_t diff;

    if (active_count == 0) {
        if (last_diff < 0) { *pA = 0;    *pB = TRACK_LOST_PWM; }
        else               { *pA = TRACK_LOST_PWM; *pB = 0;    }
        g_pivot_state = 0;
        return;
    }

    /* 位置->差速查表 */
    {
        int32_t abs_err = (error >= 0) ? error : -error;
        if      (abs_err >= 30) diff = 300;
        else if (abs_err >= 25) diff = 220;
        else if (abs_err >= 20) diff = 160;
        else if (abs_err >= 15) diff = 110;
        else if (abs_err >= 10) diff = 70;
        else if (abs_err >= 5)  diff = 35;
        else                    diff = 0;
        if (error < 0) diff = -diff;
    }
    diff = (last_diff + diff) / 2;
    last_diff = diff;

    /* 基础速度随偏差增大而降低 */
    {
        int32_t abs_err = (error >= 0) ? error : -error;
        base_spd = base_spd - abs_err * 5;
        if (base_spd < 800) base_spd = 800;
    }

    *pA = base_spd + diff;
    *pB = base_spd - diff;

    /* 编码器转速匹配 */
    if (D4 && D5) {
        float rpmA = g_motorA.encoder.speed_rpm;
        float rpmB = g_motorB.encoder.speed_rpm;
        float d = rpmA - rpmB;
        if (d > 3.0f || d < -3.0f) {
            int32_t trim = (int32_t)(d * 1.5f);
            trim = clamp_i32(trim, -100, 100);
            *pA += trim; *pB -= trim;
        }
    }

    /* 触发支点转弯 (连续2帧确认) */
    {
        static uint8_t db_cnt = 0;
        static uint8_t db_dir = 0;

        if (D1 || D2) {
            if (db_dir == 1) db_cnt++; else { db_dir = 1; db_cnt = 1; }
            if (db_cnt >= 2) { g_pivot_state = 1; g_pivot_ms = BSP_GetTick(); db_cnt = 0; db_dir = 0; }
        }
        else if (D7 || D8) {
            if (db_dir == 2) db_cnt++; else { db_dir = 2; db_cnt = 1; }
            if (db_cnt >= 2) { g_pivot_state = 2; g_pivot_ms = BSP_GetTick(); db_cnt = 0; db_dir = 0; }
        }
        else { db_cnt = 0; db_dir = 0; }
    }
}

/* ====================== 系统初始化 ====================== */

void BSP_SystemInit(void)
{
    /* I2C 由 SYSCFG_DL_init() 自动初始化 (SysConfig 配置) */
    OLED_Init();
    OLED_Clear();
    OLED_ShowString(0, 0, "MSPM0G3507", 2);
    OLED_ShowString(0, 20, "I2C OLED OK!", 1);
    OLED_Refresh();
    BSP_DelayMs(400);

    Encoder_Init();
    Motor_Init();
    Servo_Init();
    Stepper_Init();
    Servo_SetAngle(90.0f);

    Keypad_Init();
    Params_Init();

    Tracking_Init();
    Camera_Init();

    MPU6050_Init();
    MPU6050_SetYawTarget(&g_mpu);

    yaw_last_err = 0;
    g_last_loop_tick = BSP_GetTick();

    OLED_Clear();
    OLED_ShowString(10, 20, "Cam Ready!", 2);
    OLED_Refresh();
    BSP_DelayMs(300);
}

/* ====================== 控制循环 ====================== */

void BSP_ControlLoop(void)
{
    int32_t pwmA, pwmB, yaw_corr, speed_adj = 0;
    float yaw_err, cam_err;
    static float cam_integral = 0.0f;
    static float servo_angle = 90.0f;
    uint8_t key;

    if (BSP_GetTick() - g_last_loop_tick < CONTROL_LOOP_PERIOD_MS) return;
    g_last_loop_tick = BSP_GetTick();

    /* 按键扫描 */
    key = Keypad_GetKey();
    if (key != KEY_NONE) {
        Params_HandleKey(key);
        g_key_pressed_ms = BSP_GetTick();
    }

    /* 待机模式 */
    if (Params_GetMode() == MODE_STANDBY) {
        static uint32_t last_disp = 0;
        if (BSP_GetTick() - last_disp >= 200) {
            last_disp = BSP_GetTick();
            Params_Display();
        }
        return;
    }

    Tracking_Read(&g_track_data);
    MPU6050_Read(&g_mpu);

    /* ---- 摄像头双轴跟踪 ---- */
    {
        static uint32_t last_cam = 0;

        if (Camera_DataReady()) {
            last_cam = BSP_GetTick();

            /* 舵机 Y: P + D */
            static float yf = 240.0f, ye_prev = 0.0f;
            float ye, y_de;
            yf = yf * 0.9f + (float)g_camera.y * 0.1f;
            ye = yf - 240.0f;

            if (ye > Y_DEAD || ye < -Y_DEAD) {
                y_de = ye - ye_prev;
                ye_prev = ye;
                servo_angle = 90.0f + Y_GAIN * ye + Y_KD * y_de;
            }

            /* 步进 X: P + D 速度 */
            static float xf = 320.0f, xe_prev = 0.0f;
            static uint8_t x_first = 1;
            float xe, de, spd;
            xf = xf * 0.9f + (float)g_camera.x * 0.1f;
            xe = xf - 320.0f;

            if (xe > X_DEAD || xe < -X_DEAD) {
                if (x_first) { xe_prev = xe; x_first = 0; }
                de  = xe - xe_prev;
                xe_prev = xe;
                spd = fabsf(xe) * X_GAIN + de * X_KD;
                if (spd > X_MAX) spd = X_MAX;
                if (spd < 0.0f)  spd = 0.0f;
                if (spd > 3.0f) {
                    uint8_t d = (xe * X_DIR_FLIP > 0.0f) ? STEPPER_DIR_CW : STEPPER_DIR_CCW;
                    Stepper_SetSpeed(d, spd);
                }
            } else {
                x_first = 1;
                Stepper_SetSpeed(STEPPER_DIR_CW, 0.0f);
            }

            if (servo_angle > 180.0f) servo_angle = 180.0f;
            if (servo_angle < 0.0f)   servo_angle = 0.0f;

            /* Y 偏差大 -> 小车调速 */
            cam_err = yf - 240.0f;
            if (cam_err > 40.0f || cam_err < -40.0f) {
                cam_integral += cam_err * 0.01f;
                if (cam_integral > 500.0f)  cam_integral = 500.0f;
                if (cam_integral < -500.0f) cam_integral = -500.0f;
                speed_adj = (int32_t)(2.0f * cam_err + 0.05f * cam_integral);
            } else { cam_integral = 0.0f; speed_adj = 0; }
        } else {
            if (BSP_GetTick() - last_cam > X_TIMEOUT) {
                speed_adj = 0;
                Stepper_Stop();
            }
        }
    }
    Servo_SetAngle(servo_angle);

    /* ---- 八路循迹 ---- */
    if (g_pivot_state != 0)
        Tracking_PivotTurn(&pwmA, &pwmB);
    else
        Tracking_Straight(&pwmA, &pwmB);

    /* 叠加摄像头速度调节 */
    if (g_pivot_state == 0) {
        pwmA += speed_adj;
        pwmB += speed_adj;
    }
    if (pwmA < 0) pwmA = 0; if (pwmA > (int32_t)MOTOR_PWM_MAX) pwmA = MOTOR_PWM_MAX;
    if (pwmB < 0) pwmB = 0; if (pwmB > (int32_t)MOTOR_PWM_MAX) pwmB = MOTOR_PWM_MAX;

    /* ---- yaw 陀螺仪纠偏 ---- */
    if (g_pivot_state == 0 && D4 && D5 && !D3 && !D6) {
        static int32_t yaw_stable = 0;
        yaw_stable++;
        if (yaw_stable >= 8) {
            MPU6050_SetYawTarget(&g_mpu);
            yaw_stable = 0;
        }

        yaw_err = g_mpu.yaw - g_mpu.yaw_target;
        if (yaw_err > 180.0f) yaw_err -= 360.0f;
        if (yaw_err < -180.0f) yaw_err += 360.0f;
        yaw_corr = (int32_t)(YAW_KP * yaw_err + YAW_KD * (yaw_err - yaw_last_err));
        yaw_last_err = yaw_err;
        pwmA -= yaw_corr;
        pwmB += yaw_corr;
    } else {
        yaw_last_err = 0.0f;
    }

    motor_pwm(pwmA, pwmB);
    Encoder_Update(&g_motorA.encoder, &g_motorB.encoder);

    /* OLED 显示 */
    {
        static uint32_t last_disp = 0;
        uint8_t show = (BSP_GetTick() - g_key_pressed_ms < 3000) ? 1 : 0;

        if (show || BSP_GetTick() - last_disp >= 300) {
            last_disp = BSP_GetTick();
            OLED_Clear();

            if (show) {
                Params_Display();
            } else {
                char s[9] = {D1?'1':'0',D2?'1':'0',D3?'1':'0',D4?'1':'0',
                             D5?'1':'0',D6?'1':'0',D7?'1':'0',D8?'1':'0','\0'};
                OLED_ShowString(0, 0, s, 1);
                OLED_ShowString(64, 0, g_pivot_state ? (g_pivot_state==1?"L":"R") : "-", 1);
                OLED_ShowString(0, 10, "L:", 1);  OLED_ShowNum(16, 10, pwmA, 5, 1);
                OLED_ShowString(64, 10, "R:", 1); OLED_ShowNum(80, 10, pwmB, 5, 1);
                OLED_ShowString(0, 22, "Cam:", 1);
                OLED_ShowNum(24, 22, g_camera.x, 3, 1);
                OLED_ShowNum(56, 22, g_camera.y, 3, 1);
                OLED_ShowString(0, 34, "Sv:", 1); OLED_ShowNum(16, 34, (int32_t)servo_angle, 3, 1);
                OLED_ShowString(64, 34, "S:", 1); OLED_ShowNum(80, 34, p_base_spd, 5, 1);
                OLED_ShowString(0, 48, "KP", 1);
                OLED_ShowNum(16, 48, p_kp, 4, 1);
                OLED_ShowString(44, 48, "KI", 1);
                OLED_ShowNum(60, 48, p_ki, 3, 1);
                OLED_ShowString(80, 48, "KD", 1);
                OLED_ShowNum(96, 48, p_kd, 3, 1);
            }
            OLED_Refresh();
        }
    }

    /* MPU6050 数据输出 (200ms 一次) */
    static uint32_t last_uart = 0;
    if (BSP_GetTick() - last_uart >= 200) {
        last_uart = BSP_GetTick();
        MPU6050_PrintToUART(&g_mpu);
    }
}
