/**
 *   @file DriverApp.h
 *   @brief 实现Driver应用层的接口以供状态机调用
 *   @author Wenxin HU
 *   @date 2026/12/29
 *   @version 1.0
 *   @note
 */
#ifndef ULTRADRIVERH7_DRIVERAPP_H
#define ULTRADRIVERH7_DRIVERAPP_H

#include "BspTimer.h"
#include "BspAdc.h"

#include "FocGlobalInc.h"

#define UVLO 7.f
#define OVLO 30.f
#define OVER_TEMP 80.f
#define OVER_CURRENT 15.f
#define OVER_CURRENT_US 1000

#define CAN_TIMEOUT_MS 500

#define M3508_MOTOR_RS 0.097f
#define M3508_MOTOR_LS 0.0485e-3f
#define M3508_MOTOR_POLE_PAIRS 7.f
#define M3508_CURRENT_CONTROLLER_CROSS_FREQ 450.f // Hz
#define M3508_IQ_TARGET_RAMP_ACC_RATE 150.f         // A/s，限制力矩目标绝对值上升变化率
#define M3508_IQ_TARGET_RAMP_DEC_RATE 1800.f        // A/s，限制力矩目标绝对值下降变化率

#define MAX_MECH_RPM 12000.f                  // 机械转速上限
#define MAX_MECH_ACC_RPM_PER_S 15000.f        // 机械加速度上限


void DriverApp_Init(void);
void DriverApp_CtrlFastLoop(void);

#endif // ULTRADRIVERH7_DRIVERAPP_H
