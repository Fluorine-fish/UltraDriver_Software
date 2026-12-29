/**
 *   @file SysApp.c
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/29
 *   @version 1.0
 *   @note
 */
#include "SysApp.h"
#include "AppParams.h"

BspTimer_s Timer;
uint8_t debug_pwm_freq_khz = 20;

void SysApp_Init(void) {
    BspTimer_Init(&Timer, APP_PWM_FREQ_KHZ);

    BspTimer_EnablePwm(&Timer);
}

void SysApp_Timer1Callback(void) {
    if (Timer.pwm_freq_khz != debug_pwm_freq_khz) {
        BspTimer_SetPwmFreqKhz(&Timer, debug_pwm_freq_khz);
    }
}

void SysApp_Timer2Callback(void) {

}

void SysApp_AdcCallback(void) {

}
