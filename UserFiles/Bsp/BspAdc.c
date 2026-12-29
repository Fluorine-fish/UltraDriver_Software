/**
 *   @file BspAdc.c
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/29
 *   @version 1.0
 *   @note
 */
#include "BspAdc.h"
#include "string.h"
#include "adc.h"
#include "tim.h"
#include "math.h"

BspAdc_s Adc = {};

void BspAdc_Init(BspAdc_s *adc) {
    if (adc == NULL) return;

    memset(adc, 0, sizeof(BspAdc_s));

    // H743 single-ended offset & linearity calibration before start
    (void)HAL_ADCEx_Calibration_Start(&hadc1, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED);
    (void)HAL_ADCEx_Calibration_Start(&hadc2, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED);
    (void)HAL_ADCEx_Calibration_Start(&hadc3, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED);

    // Regular (TIM2_TRGO 1kHz -> ADC1->DR=MOS_TEMP, ADC2->DR=V_BUS) + Injected (TIM1_TRGO2 20kHz)
    HAL_ADC_Start(&hadc1);
    HAL_ADCEx_InjectedStart_IT(&hadc1);
    HAL_ADC_Start(&hadc2);
    HAL_ADCEx_InjectedStart_IT(&hadc2);
    HAL_ADCEx_InjectedStart_IT(&hadc3);

    adc->ready_flag = 0;
    adc->frame_pending = false;

    adc->is_inited = true;
    adc->is_calibrated = false;
}

void BspAdc_UpdateData(BspAdc_s *adc) {
    if (adc == NULL || !adc->is_inited) return;

    // Scheme C injected mapping (Rank1 simultaneous IA/IB/IC) + TIM2 regular DR
    adc->raw_data.current_raw[0]       = (uint16_t)hadc3.Instance->JDR1; // IA (PC2_C)
    adc->raw_data.current_raw[1]       = (uint16_t)hadc2.Instance->JDR1; // IB (PC0)
    adc->raw_data.current_raw[2]       = (uint16_t)hadc1.Instance->JDR1; // IC (PC1)

    adc->raw_data.phase_voltage_raw[0] = (uint16_t)hadc1.Instance->JDR2; // V_PA (PA1)
    adc->raw_data.phase_voltage_raw[1] = (uint16_t)hadc2.Instance->JDR2; // V_PB (PB1)
    adc->raw_data.phase_voltage_raw[2] = (uint16_t)hadc1.Instance->JDR3; // V_PC (PA0)

    adc->raw_data.encoder_raw[0]       = (uint16_t)hadc2.Instance->JDR3; // SNS_H1 (PA6)
    adc->raw_data.encoder_raw[1]       = (uint16_t)hadc1.Instance->JDR4; // SNS_H2 (PA5)

    adc->raw_data.vbus_raw             = (uint16_t)hadc2.Instance->DR;   // V_BUS (PA7)
    adc->raw_data.mos_temp_raw         = (uint16_t)hadc1.Instance->DR;   // MOS_TEMP (PA3)

    adc->vbus               = (float)adc->raw_data.vbus_raw * BSP_ADC_VOLTAGE_SCALE;
    adc->phase_voltage[0]   = (float)adc->raw_data.phase_voltage_raw[0] * BSP_ADC_VOLTAGE_SCALE;
    adc->phase_voltage[1]   = (float)adc->raw_data.phase_voltage_raw[1] * BSP_ADC_VOLTAGE_SCALE;
    adc->phase_voltage[2]   = (float)adc->raw_data.phase_voltage_raw[2] * BSP_ADC_VOLTAGE_SCALE;
    adc->encoder_voltage[0] = (float)adc->raw_data.encoder_raw[0] * BSP_ADC_RAW_TO_V;
    adc->encoder_voltage[1] = (float)adc->raw_data.encoder_raw[1] * BSP_ADC_RAW_TO_V;

    if (!adc->is_calibrated) {
        adc->raw_data.current_adc_offset[0] += adc->raw_data.current_raw[0];
        adc->raw_data.current_adc_offset[1] += adc->raw_data.current_raw[1];
        adc->raw_data.current_adc_offset[2] += adc->raw_data.current_raw[2];
        adc->calib_cnt++;

        if (adc->calib_cnt >= BSP_ADC_CALIB_SAMPLES) {
            adc->raw_data.current_adc_offset[0] /= BSP_ADC_CALIB_SAMPLES;
            adc->raw_data.current_adc_offset[1] /= BSP_ADC_CALIB_SAMPLES;
            adc->raw_data.current_adc_offset[2] /= BSP_ADC_CALIB_SAMPLES;
            adc->is_calibrated = true;
        }
        return;
    }

    adc->phase_current[0] = ((float)adc->raw_data.current_raw[0] - (float)adc->raw_data.current_adc_offset[0])
                         * BSP_ADC_CURRENT_SCALE;
    adc->phase_current[1] = ((float)adc->raw_data.current_raw[1] - (float)adc->raw_data.current_adc_offset[1])
                         * BSP_ADC_CURRENT_SCALE;
    adc->phase_current[2] = ((float)adc->raw_data.current_raw[2] - (float)adc->raw_data.current_adc_offset[2])
                         * BSP_ADC_CURRENT_SCALE;
}

void BspAdc_UpdateMosTemp(BspAdc_s *adc) {
    if (adc == NULL || !adc->is_inited) return;

    float v_ntc = (float)adc->raw_data.mos_temp_raw * BSP_ADC_RAW_TO_V;
    if (v_ntc <= 0.001f || v_ntc >= (BSP_ADC_VREF - 0.001f)) {
        adc->mos_temp = NAN;
        return;
    }

    // R6: 10k NTC (B=3950) pull-up to 3.3V, R7: 10k pull-down -> R_ntc / 10k = 3.3/V - 1
    float r_ratio = BSP_ADC_VREF / v_ntc - 1.0f;
    if (r_ratio < 0.0341f || r_ratio > 34.527f) {
        adc->mos_temp = NAN;
        return;
    }

    const float c0 =  25.0057087f;
    const float c1 = -22.6733208f;
    const float c2 =   1.51452422f;
    const float c3 =  -0.12007042f;
    const float c4 =   0.0107816132f;

    float x = logf(r_ratio);
    adc->mos_temp = (((c4 * x + c3) * x + c2) * x + c1) * x + c0;
}
