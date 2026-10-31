#ifndef _INOUTVAT_H
#define _INOUTVAT_H

#include "stm32h7xx.h"
#include "MotorReset_fsm.h"

#ifdef __cplusplus
extern "C"{
#endif

    /*进出缸状态机状态*/
    typedef enum
    {
        IOV_STATE_START,		// 启动
        IOV_STATE_RUN,		    // 执行中
        IOV_STATE_IDLE			// 空闲
    } IOV_STATE;

    typedef struct
    {
        IOV_STATE state;
    } InOutVat_Structure;
    extern InOutVat_Structure invat_fsm;
    

void InOutVat_Fsm(uint32_t tick);





#ifdef __cplusplus
}
#endif

#endif
