#ifndef _MOTORRESET_FSM_H
#define _MOTORRESET_FSM_H

#include "stm32h7xx.h"

#ifdef __cplusplus
extern "C" {
#endif
#include "features.h"

    /*最大状态机数量(用于静态内存池分配)*/
#define MOTORREST_FSM_MAX_NUM 15

/*复位状态机状态枚举*/
    typedef enum
    {
        MOTRES_STATE_IDLE,            /* 空闲，等待复位命令 */
        MOTRES_STATE_RESET_START,     /* 收到复位命令，准备开始 */
        MOTRES_STATE_RESET_RUNNING,   /* 复位动作进行中*/
        MOTRES_STATE_BACK_RUNNING,		// 回退动作
        MOTRES_STATE_RESET_DONE,      /* 复位完成 */
        MOTRES_STATE_RESET_FAULT      /* 超时/限位异常*/
    } MotRes_FSM_State;

    /*复位状态机事件枚举*/
    typedef enum
    {
        MOTRES_EVENT_NONE,            /* 无事件 */
        MOTRES_EVENT_START,       /* 开始复位 */
        MOTRES_EVENT_BACK,			// 回退
    } MotRes_FSM_Event;

    /*前向声明*/
    typedef struct MotorRestFSM_Structure MotorRestFSM_Structure;


    /*电机复位完成回调函数*/
    void MotorRest_OnDone(uint8_t mot_index);
	/*电机复位失败回调函数*/
	void MotorRest_OnFault(uint8_t mot_index);
    // 设置复位状态
    void SetMotorRestState(MotorRestFSM_Structure* fsm, MotRes_FSM_State state);
    /*状态机初始化*/
    MotorRestFSM_Structure* Motor_RestFSM_Init(
        uint8_t mot_index,
        uint16_t step,
        uint16_t back_step,
        uint16_t ret_speed,
        uint32_t timeout);
    void Motor_Rest_FSM(MotorRestFSM_Structure* fsm, uint32_t tick);

#ifdef __cplusplus
}
#endif

#endif
