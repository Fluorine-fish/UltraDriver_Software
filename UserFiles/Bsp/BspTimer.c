/**
*   @file BspTimer.c
*   @brief 
*   @author Wenxin HU
*   @date 2026/12/29
*   @version 1.0
*   @note
*/
#include "BspTimer.h"

BspTimer_s Timer = {};

static float dutyClamp(float duty) {
    if (duty < BSP_PWM_MIN_DUTY) return (BSP_PWM_MIN_DUTY);
    if (duty > BSP_PWM_MAX_DUTY) return (BSP_PWM_MAX_DUTY);
    return (duty);
}

void BspTimer_Init(BspTimer_s *timer,
    uint8_t pwm_freq_khz) {
    if (timer == NULL) return;

    if (pwm_freq_khz < BSP_PWM_MIN_FREQ_KHZ)
        timer->pwm_freq_khz = BSP_PWM_MIN_FREQ_KHZ;
    else if (pwm_freq_khz > BSP_PWM_MAX_FREQ_KHZ)
        timer->pwm_freq_khz = BSP_PWM_MAX_FREQ_KHZ;
    else
        timer->pwm_freq_khz = pwm_freq_khz;
    memset(timer->duty, 0, sizeof(timer->duty));
    timer->is_inited = false;
    timer->is_pwm_enabled = false;

    // 关闭MOE但是使能PWM，确保Enable的时候不存在通道滞后
    // CCER的使能PWM和HAL_TIMEx_PWM等效
    __HAL_TIM_MOE_DISABLE_UNCONDITIONALLY(&htim1);
    TIM1->CCER |= (TIM_CCER_CC1E | TIM_CCER_CC1NE |
                   TIM_CCER_CC2E | TIM_CCER_CC2NE |
                   TIM_CCER_CC3E | TIM_CCER_CC3NE);

    BspTimer_SetPwmFreqKhz(timer, timer->pwm_freq_khz);
    HAL_TIM_Base_Start_IT(&htim1);
    HAL_TIM_Base_Start_IT(&htim2);

    timer->is_inited = true;
}

void BspTimer_EnablePwm(BspTimer_s *timer) {
    if (timer == NULL || !timer->is_inited) return;

    __HAL_TIM_MOE_ENABLE(&htim1);
    timer->is_pwm_enabled = true;
}

void BspTimer_DisablePwm(BspTimer_s* timer) {
    if (timer == NULL || !timer->is_inited) return;

    // 仅关闭MOE，关断PWM输出；仍保留Base输出触发ADC采样以及Update中断
    __HAL_TIM_MOE_DISABLE_UNCONDITIONALLY(&htim1);

    timer->is_pwm_enabled = false;
}

void BspTimer_SetPwmFreqKhz(BspTimer_s *timer, uint8_t pwm_freq_khz) {
    if (timer == NULL) return;

    timer->pwm_freq_khz = pwm_freq_khz;
    // 超范围拒绝修改，一直卡修改则会保持关闭引起死锁
    if (pwm_freq_khz < BSP_PWM_MIN_FREQ_KHZ) return;
    else if (pwm_freq_khz > BSP_PWM_MAX_FREQ_KHZ) return;

    if (timer->is_pwm_enabled) {
        BspTimer_DisablePwm(timer);

        __HAL_TIM_DISABLE(&htim1); // 关闭CEN计数器

        TIM1->ARR = (uint32_t)(((float)HAL_RCC_GetPCLK2Freq() * 2.f) / ((float)timer->pwm_freq_khz * 2000));
        BspTimer_SetDuty(timer, 0.5f, 0.5f, 0.5f);
        TIM1->CNT = 0; // 清除计数器
        TIM1->EGR = TIM_EGR_UG; // 从预装载搬运到影子寄存器
        __HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);  // 清掉 UG 产生的 UIF 标志，防止立刻误进中断

        __HAL_TIM_ENABLE(&htim1); // 启动CEN计数器

        BspTimer_EnablePwm(timer);
    }else {
        __HAL_TIM_DISABLE(&htim1); // 关闭CEN计数器

        TIM1->ARR = (uint32_t)(((float)HAL_RCC_GetPCLK2Freq() * 2.f) / ((float)timer->pwm_freq_khz * 2000));
        BspTimer_SetDuty(timer, 0.5f, 0.5f, 0.5f);
        TIM1->CNT = 0; // 清除计数器
        TIM1->EGR = TIM_EGR_UG; // 从预装载搬运到影子寄存器
        __HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);  // 清掉 UG 产生的 UIF 标志，防止立刻误进中断

        __HAL_TIM_ENABLE(&htim1); // 启动CEN计数器
    }
}

void BspTimer_SetDuty(BspTimer_s *timer, float duty_A, float duty_B, float duty_C) {
    if (timer == NULL) return;

    timer->duty[0] = dutyClamp(duty_A);
    timer->duty[1] = dutyClamp(duty_B);
    timer->duty[2] = dutyClamp(duty_C);

    // Hardware Map: PhaseA -> TIM1_CH2, PhaseB -> TIM1_CH3, PhaseC ->TIM1_CH1
    TIM1->CCR2 = (uint32_t)(((1.f - timer->duty[0]) * (float)TIM1->ARR));
    TIM1->CCR3 = (uint32_t)(((1.f - timer->duty[1]) * (float)TIM1->ARR));
    TIM1->CCR1 = (uint32_t)(((1.f - timer->duty[2]) * (float)TIM1->ARR));
}
