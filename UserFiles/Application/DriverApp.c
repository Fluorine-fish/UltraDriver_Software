/**
 *   @file DriverApp.c
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/29
 *   @version 1.0
 *   @note
 */
#include "DriverApp.h"
#include "stdint.h"

extern BspTimer_s Timer;
extern BspAdc_s Adc;

uint8_t debug_pwm_freq_khz = 20;

void DriverApp_CtrlFastLoop(void) {
    if (!Adc.is_calibrated) return;

    if (Timer.pwm_freq_khz != debug_pwm_freq_khz) {
        BspTimer_SetPwmFreqKhz(&Timer, debug_pwm_freq_khz);
    }
}
