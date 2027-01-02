/**
 *   @file FocCore.c
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/30
 *   @version 0.1
 *   @note
 */
#include "FocCore.h"
#include "stddef.h"

/************* FocCore *************/

static FocCore_t focCore;

bool FocCore_Config(FocCore_Config_t *config) {
    if (config == NULL) return false;
}

bool FocCore_Input(FocCore_Input_t *input) {
    if (input == NULL) return false;
}

bool FocCore_Target(FocCore_Target_t *target) {
    if (target == NULL) return false;
}

bool FocCore_Output(FocCore_Output_t *output) {
    if (output == NULL) return false;
}

/************* FocTaskFSM *************/

static FocCore_TaskFSM_t taskFSM = {
    .state = TSK_STATE_ALIGN,
    .event = TSK_EVENT_ALIGN,
};

static void focCore_TaskFSM_Align(void) {


}

static void focCore_TaskFSM_Chime(void) {

}

static void focCore_TaskFSM_Standby(void) {

}

static void focCore_TaskFSM_ClosedLoop(void) {

}

static void focCore_TaskFSM_OpenLoop(void) {

}

static void focCore_TaskFSM_SensorCalib(void) {

}

static void focCore_TaskFSM_ParamId(void) {

}

static void focCore_TaskFSM_FreqSweep(void) {

}

static StateFunc const taskFSMFuncTable[TSK_EVENT_CNT][TSK_STATE_CNT] = {
    /* CurrentState                 ALIGN                   CHIME                   STANDBY                 CLOSED_LOOP                OPEN_LOOP                 SENSOR_CALIB               PARAM_ID                FREQ_SWEEP */
    /* TSK_EVENT_ALIGN        */ {focCore_TaskFSM_Align,   focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_ALIGN_OK     */ {focCore_TaskFSM_Chime,   focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_SKIP_CHIME   */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_CHIME        */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Chime,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_CHIME_DONE   */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_STANDBY      */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_RUN_CLOSED   */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_ClosedLoop,  focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_CLOSED_LOOP  */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_ClosedLoop, focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_RUN_OPEN     */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_OpenLoop,    focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_OPEN_LOOP    */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_OpenLoop,  focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_HANDOFF      */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_ClosedLoop,focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_STOP         */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_REQ_CALIB    */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_SensorCalib, focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_SENSOR_CALIB */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_SensorCalib, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_REQ_PARAM_ID */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_ParamId,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_PARAM_ID     */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_ParamId, focCore_TaskFSM_Standby},
    /* TSK_EVENT_REQ_SWEEP    */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_FreqSweep,   focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_FREQ_SWEEP   */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_FreqSweep},
    /* TSK_EVENT_DONE         */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
    /* TSK_EVENT_ABORT        */ {focCore_TaskFSM_Standby, focCore_TaskFSM_Standby, focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby,    focCore_TaskFSM_Standby,   focCore_TaskFSM_Standby,     focCore_TaskFSM_Standby, focCore_TaskFSM_Standby},
};

static void focCore_TaskFSM_Runtime(void) {
    taskFSMFuncTable[taskFSM.event][taskFSM.state]();
}

/************* FocPowerFSM *************/

static FocCore_PowerFSM_t powerFSM = {
    .state = PWR_STATE_UNCONFIG,
    .event = PWR_EVENT_UNCONFIG,
};

static void focCore_PowerFSM_Unconfig(void) {
    powerFSM.state = PWR_STATE_UNCONFIG;


}

static void focCore_PowerFSM_Idle(void) {

}

static void focCore_PowerFSM_Run(void) {

    focCore_TaskFSM_Runtime();

}

static void focCore_PowerFSM_Stop(void) {

}

static void focCore_PowerFSM_Fault(void) {

}

static StateFunc const powerFSMFuncTable[PWR_EVENT_CNT][PWR_STATE_CNT] = {
    /* CurrentState               UNCONFIG                  IDLE                   RUN                    STOP                   FAULT */
    /* PWR_EVENT_UNCONFIG    */ {focCore_PowerFSM_Unconfig, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault},
    /* PWR_EVENT_CFG_OK      */ {focCore_PowerFSM_Idle,     focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault},
    /* PWR_EVENT_IDLE        */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Idle,  focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault},
    /* PWR_EVENT_ENABLE      */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Run,   focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault},
    /* PWR_EVENT_RUN         */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Fault, focCore_PowerFSM_Run,   focCore_PowerFSM_Fault, focCore_PowerFSM_Fault},
    /* PWR_EVENT_DISABLE     */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Fault, focCore_PowerFSM_Idle,  focCore_PowerFSM_Fault, focCore_PowerFSM_Fault},
    /* PWR_EVENT_STOP        */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Stop,  focCore_PowerFSM_Fault},
    /* PWR_EVENT_SAFE_STOP   */ {focCore_PowerFSM_Stop,     focCore_PowerFSM_Stop,  focCore_PowerFSM_Stop,  focCore_PowerFSM_Stop,  focCore_PowerFSM_Fault},
    /* PWR_EVENT_RELEASE     */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Idle,  focCore_PowerFSM_Fault},
    /* PWR_EVENT_FAULT       */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault},
    /* PWR_EVENT_FAULT_CLEAR */ {focCore_PowerFSM_Fault,    focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Fault, focCore_PowerFSM_Idle},
};

void FocCore_PowerFSM_Runtime(void) {
    powerFSMFuncTable[powerFSM.event][powerFSM.state]();
}
