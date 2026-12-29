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

void DriverApp_CtrlFastLoop(void);

#endif // ULTRADRIVERH7_DRIVERAPP_H
