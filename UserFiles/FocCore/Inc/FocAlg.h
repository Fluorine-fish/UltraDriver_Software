/**
 *   @file FocAlg.h
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/30
 *   @version 0.1
 *   @note
 */
#ifndef ULTRADRIVERH7_FOCALG_H
#define ULTRADRIVERH7_FOCALG_H

#include "stdint.h"

// Encoder
typedef enum {
    ENCODER_HALL = 0,
    ENCODER_MEG,
    ENCODER_SENSORLESS_ALG,
}FocAlg_EncoderType_e;

typedef struct {
    FocAlg_EncoderType_e type;
    uint16_t raw_data[2];
    uint16_t valid_mask;
}FocAlg_EncoderRawData_t;

#endif // ULTRADRIVERH7_FOCALG_H
