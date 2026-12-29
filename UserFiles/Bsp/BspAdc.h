/**
 *   @file BspAdc.h
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/29
 *   @version 1.0
 *   @note
 */
#ifndef ULTRADRIVERH7_BSPADC_H
#define ULTRADRIVERH7_BSPADC_H

#include "BspParams.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
    uint16_t encoder_raw[2];        // [0]: SNS_H1 (ADC2 JDR3), [1]: SNS_H2 (ADC1 JDR4)
    uint16_t current_raw[3];        // [0]: IA (ADC3 JDR1), [1]: IB (ADC2 JDR1), [2]: IC (ADC1 JDR1)
    uint32_t current_adc_offset[3];
    uint16_t phase_voltage_raw[3];  // [0]: V_PA (ADC1 JDR2), [1]: V_PB (ADC2 JDR2), [2]: V_PC (ADC1 JDR3)
    uint16_t vbus_raw;              // ADC2 DR (TIM2_TRGO 1kHz)
    uint16_t mos_temp_raw;          // ADC1 DR (TIM2_TRGO 1kHz)
} BspAdc_RawData_t;

typedef struct {
    BspAdc_RawData_t raw_data;
    float phase_current[3];         // A, [0]=IA, [1]=IB, [2]=IC
    float phase_voltage[3];         // V, [0]=V_PA, [1]=V_PB, [2]=V_PC
    float encoder_voltage[2];       // V, [0]=SNS_H1, [1]=SNS_H2
    float vbus;                     // V
    float mos_temp;                 // degC

    uint16_t calib_cnt;

    volatile uint8_t ready_flag;
    volatile bool frame_pending;
    volatile uint32_t frame_cnt;
    volatile uint16_t missed_frame;

    volatile bool is_inited;
    volatile bool is_calibrated;
}BspAdc_s;

void BspAdc_Init(BspAdc_s *adc);
void BspAdc_UpdateData(BspAdc_s *adc);
void BspAdc_UpdateMosTemp(BspAdc_s *adc);

#endif // ULTRADRIVERH7_BSPADC_H
