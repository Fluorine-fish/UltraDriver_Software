/**
*   @file BspTimer.h
*   @brief 
*   @author Wenxin HU
*   @date 2026/12/29
*   @version 1.0
*   @note
*/
#ifndef ULTRADRIVERH7_BSPTIMER_H
#define ULTRADRIVERH7_BSPTIMER_H

#include "BspParams.h"
#include "stdint.h"
#include "stdbool.h"
#include "string.h"
#include "tim.h"

typedef struct {
    uint8_t pwm_freq_khz;
    float duty[3];

    bool is_inited;
    bool is_pwm_enabled;
}BspTimer_s;

void BspTimer_Init(BspTimer_s *timer,
    uint8_t pwm_freq_khz);
void BspTimer_EnablePwm(BspTimer_s* timer);
void BspTimer_DisablePwm(BspTimer_s* timer);
void BspTimer_SetPwmFreqKhz(BspTimer_s *timer, uint8_t pwm_freq_khz);
void BspTimer_SetDuty(BspTimer_s *timer, float duty_A, float duty_B, float duty_C);

#endif //ULTRADRIVERH7_BSPTIMER_H
