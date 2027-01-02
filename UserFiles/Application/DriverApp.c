/**
 *   @file DriverApp.c
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/29
 *   @version 1.0
 *   @note 根据不同驱动器自行维护的和FocCore交互层
 */
#include "DriverApp.h"
#include "stdint.h"

extern BspTimer_s Timer;
extern BspAdc_s Adc;

uint8_t debug_pwm_freq_khz = 20;

FocCore_Config_t config = {
    .limiters = {
        .max_duty = BSP_PWM_MAX_DUTY,
        .min_duty = BSP_PWM_MIN_DUTY,

        .under_voltage_lock = UVLO,
        .over_voltage_lock = OVLO,
    }
};

void DriverApp_Init(void) {
    while (FocCore_Config(&config) != true) {}
}

void DriverApp_CtrlFastLoop(void) {
    if (!Adc.is_calibrated) return;

    FocCore_PowerFSM_Runtime();
}
