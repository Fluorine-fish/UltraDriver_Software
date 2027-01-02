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

extern BspTimer_s Timer;
extern BspAdc_s Adc;

void SysApp_Init(void) {
    BspAdc_Init(&Adc);
    BspTimer_Init(&Timer, APP_PWM_FREQ_KHZ);

    while (!Adc.is_calibrated) {} // 等待Adc校准

    DriverApp_Init();
    BspTimer_EnablePwm(&Timer);
}

void SysApp_AdcInjectedStart_Callback(void) {
    if (!Adc.is_inited) return;

    if (Adc.frame_pending) {
        Adc.missed_frame++;
    }
    Adc.ready_flag = 0;
    Adc.frame_pending = true;
}

void SysApp_AdcInjectedComplete_Callback(void) {
    if (!Adc.is_inited) return;

    if (__HAL_TIM_GET_FLAG(&htim1, TIM_FLAG_UPDATE) != RESET) {
        return;
    }

    if (Adc.frame_pending && Adc.ready_flag == 0x07U) {
        Adc.frame_pending = false;
        Adc.ready_flag = 0;
        Adc.frame_cnt++;

        BspAdc_UpdateData(&Adc);
        if (Adc.is_calibrated) DriverApp_CtrlFastLoop();
    }
}

void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef *hadc) {
    if (!Adc.is_inited) return;

    if (hadc->Instance == ADC1) {
        Adc.ready_flag |= 0x01U;
    } else if (hadc->Instance == ADC2) {
        Adc.ready_flag |= 0x02U;
    } else if (hadc->Instance == ADC3) {
        Adc.ready_flag |= 0x04U;
    }
}

void SysApp_Timer2Callback(void) {
    BspAdc_UpdateMosTemp(&Adc);
}

