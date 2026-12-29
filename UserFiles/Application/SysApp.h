/**
 *   @file SysApp.h
 *   @brief 实现状态机等Sys功能
 *   @author Wenxin HU
 *   @date 2026/12/29
 *   @version 1.0
 *   @note
 */
#ifndef ULTRADRIVERH7_SYSAPP_H
#define ULTRADRIVERH7_SYSAPP_H

#include "BspTimer.h"
#include "BspAdc.h"
#include "DriverApp.h"

void SysApp_Init(void);
void SysApp_Timer2Callback(void);
void SysApp_AdcInjectedStart_Callback(void);
void SysApp_AdcInjectedComplete_Callback(void);

#endif // ULTRADRIVERH7_SYSAPP_H
