/**
 *   @file FocCore.h
 *   @brief
 *   @author Wenxin HU
 *   @date 2026/12/30
 *   @version 0.1
 *   @note
 */
#ifndef ULTRADRIVERH7_FOCCORE_H
#define ULTRADRIVERH7_FOCCORE_H

#include "stdbool.h"
#include "stdint.h"

#include "FocAlg.h"

/************* FocStateMachine *************/

typedef void (*StateFunc)(void);

typedef enum {
    TSK_PENDING = 0,
    TSK_REQ_STANDBY,
    TSK_REQ_CLOSED_LOOP,
    TSK_REQ_OPEN_LOOP,
    TSK_REQ_SENSOR_CALIB,
    TSK_REQ_PARAM_ID,
    TSK_REQ_FREQ_SWEEP,
}FocCore_StateMachine_TaskState_e;

typedef enum {
    PWR_STATE_UNCONFIG = 0,
    PWR_STATE_IDLE,
    PWR_STATE_RUN,
    PWR_STATE_STOP,
    PWR_STATE_FAULT,
    PWR_STATE_CNT,
}FocCore_PowerFSM_State_e;

typedef enum {
    PWR_EVENT_UNCONFIG = 0,
    PWR_EVENT_CFG_OK,
    PWR_EVENT_IDLE,
    PWR_EVENT_ENABLE,
    PWR_EVENT_RUN,
    PWR_EVENT_DISABLE,
    PWR_EVENT_STOP,
    PWR_EVENT_SAFE_STOP,
    PWR_EVENT_RELEASE,
    PWR_EVENT_FAULT,
    PWR_EVENT_FAULT_CLEAR,
    PWR_EVENT_CNT,
}FocCore_PowerFSM_Event_e;

typedef struct {
    FocCore_PowerFSM_State_e state;
    FocCore_PowerFSM_Event_e event;
}FocCore_PowerFSM_t;

typedef enum {
    TSK_STATE_ALIGN = 0,
    TSK_STATE_CHIME,
    TSK_STATE_STANDBY,
    TSK_STATE_CLOSED_LOOP,
    TSK_STATE_OPEN_LOOP,
    TSK_STATE_SENSOR_CALIB,
    TSK_STATE_PARAM_ID,
    TSK_STATE_FREQ_SWEEP,
    TSK_STATE_CNT,
}FocCore_TaskFSM_State_e;

typedef enum {
    TSK_EVENT_ALIGN = 0,
    TSK_EVENT_ALIGN_OK,
    TSK_EVENT_SKIP_CHIME,
    TSK_EVENT_CHIME,
    TSK_EVENT_CHIME_DONE,
    TSK_EVENT_STANDBY,
    TSK_EVENT_RUN_CLOSED,
    TSK_EVENT_CLOSED_LOOP,
    TSK_EVENT_RUN_OPEN,
    TSK_EVENT_OPEN_LOOP,
    TSK_EVENT_HANDOFF,
    TSK_EVENT_STOP,
    TSK_EVENT_REQ_CALIB,
    TSK_EVENT_SENSOR_CALIB,
    TSK_EVENT_REQ_PARAM_ID,
    TSK_EVENT_PARAM_ID,
    TSK_EVENT_REQ_SWEEP,
    TSK_EVENT_FREQ_SWEEP,
    TSK_EVENT_DONE,
    TSK_EVENT_ABORT,
    TSK_EVENT_CNT,
}FocCore_TaskFSM_Event_e;

typedef struct {
    FocCore_TaskFSM_State_e state;
    FocCore_TaskFSM_Event_e event;
}FocCore_TaskFSM_t;

void FocCore_PowerFSM_Runtime(void);

/**************** FocConfig ***************/

typedef struct {
    float max_duty;
    float min_duty;

    float under_voltage_lock;
    float over_voltage_lock;
    float over_mos_temp;
    float over_current_a;
    float over_current_us;

    float can_time_out_ms;

    float max_mech_rpm;
    float max_mech_acc_rpm_per_s;
}FocCore_Limiters_t;

typedef struct {
    float rs_ohm;
    float ls_h;
    float delta_ls_h; // 凸极使用参数
    uint8_t pole_pairs;
}FocCore_MotorParams_t;

typedef struct {
    float fastloop_freq_hz, fastloop_maxfreq_hz, fastloop_minfreq_hz;
    float slowloop_freq_hz, slowloop_maxfreq_hz, slowloop_minfreq_hz;
}FocCore_FreqConfig_s;

typedef struct {
    float v_normal;
    float omega_e;
}FocCore_VFOpenLoopCtrlParams_t;

typedef struct {
    FocCore_VFOpenLoopCtrlParams_t vf_params;
}FocCore_CtrlParams_t;

typedef struct {
    FocCore_Limiters_t limiters;
    FocCore_MotorParams_t motor_params;
    FocCore_FreqConfig_s freq_config;
    FocCore_CtrlParams_t ctrl_params;

    float algin_voltage;
    bool enable_kirchhoff;
    bool enable_startup_charm;
}FocCore_Config_t;

/**************** FocInput ***************/

typedef struct {
    float phase_current[3];
    float phase_voltage[3];
    float vbus;
    float mos_temp;
}FocCore_DriverData_t;

typedef struct {
    FocAlg_EncoderRawData_t first_encoder_raw;
    FocAlg_EncoderRawData_t second_encoder_raw;

    bool is_used[2]; // 编码器信号是否被使用
}FocCore_EncoderData_t;

typedef struct {
    float target_iq;
    float target_id;
    float target_omega_e;

    bool cmd_online;
    bool req_safe_stop;
    bool req_clear_fault;
    FocCore_StateMachine_TaskState_e req_state;
}FocCore_Target_t;

typedef struct {
    FocCore_DriverData_t driver_data;
    FocCore_EncoderData_t encoder_data;
    float actual_fast_hz; // 当前定时器配置运行的快环频率
    float actual_slow_hz; // 当前定时器配置运行的慢环频率
}FocCore_Input_t;

/**************** FocOutput ***************/

typedef enum {
    POWER_VBUS_OK = 0,
    POWER_VBUS_LOW,
    POSER_VBUS_HIGH,
}FocCore_PowerState_e;

typedef struct {
    float theta_e;
    float theta_m;
    float omega_e;
    float omega_m;
    float rpm_e;
    float rpm_r;
    float i_dq[2];
}FocCore_SensorFdbData_t;

typedef struct {
    float duty[3];
    float target_fast_hz; // Core期望定时器配置的运行快环频率
    float target_slow_hz; // Core期望定时器配置的运行慢环频率

    bool pwm_enable;
}FocCore_DriverCtrl_t;

typedef struct {
    FocCore_DriverCtrl_t driver_ctrl;
    FocCore_PowerState_e power_state;
    FocCore_SensorFdbData_t sensor_fdb;
}FocCore_Output_t;

/**************** FocCoreData ***************/
// 运行时数据，允许故障复位
typedef struct {
    // dt数据周期修改，避免重复除法
    float fastloop_dt;
    float slowloop_dt;

    // 中间物理量
    float fdb_i_abc[3]; // 三相电流原始值
    float fdb_i_abc_kirchoff[3]; // 基尔霍夫处理之后的三相电流
    float fdb_i_alphabeta[2];
    float fdb_i_dq[2];
    float ref_i_dq[2]; // Ramped target_idq
    float fdb_u_abc[3];
    float fdb_u_alphabeta[2];
    float cmd_u_dq[2]; // 补偿/限幅之后的dq电压指令

    // 开环指令 + 内部计时器(单位s)
    float openloop_theta_e;
    float openloop_omega_e;
    float align_time_s;
    float over_current_time_s;
    float fault_recover_time_s;
}FocCore_RuntimeData_t;

typedef struct {

}FocCore_AlgInstance_s;

// 电机控制内核数据
typedef struct {
    // 状态机实例
    FocCore_PowerFSM_t powerFSM;
    FocCore_TaskFSM_t taskFSM;

    // 外部输入输出
    FocCore_Config_t config;
    FocCore_Input_t input;
    FocCore_Target_t target;
    FocCore_Output_t output;

    // 内部中间数据+算法实例
    FocCore_RuntimeData_t runtime;
    FocCore_AlgInstance_s alg_instance;
}FocCore_t;

bool FocCore_Config(FocCore_Config_t *config);
bool FocCore_Input(FocCore_Input_t *input);
bool FocCore_Target(FocCore_Target_t *target);
bool FocCore_Output(FocCore_Output_t *output);

#endif // ULTRADRIVERH7_FOCCORE_H
