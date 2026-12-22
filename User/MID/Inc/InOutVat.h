#ifndef _INOUTVAT_H
#define _INOUTVAT_H

#include "stm32h7xx.h"
#include "MotorReset_fsm.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /*进出缸状态机状态*/
    typedef enum
    {
        IOV_STATE_START, // 启动
        IOV_STATE_RUN,   // 执行中
        IOV_STATE_STOP,  // 执行中
        IOV_STATE_IDLE   // 空闲
    } IOV_STATE;

    /*前向声明*/
    typedef struct InOutVat_Structure InOutVat_Structure;

    extern uint8_t OutVat_Lock;

    bool IsInVatOccupied(void);
    bool SetInVat_State(IOV_STATE state);
    void SetOutVat_State(IOV_STATE state);
    bool IsOutVatReady(void);
    void RequestOutVat(void);

    void SetInHas_Flag(bool flag);
    void SetOutHas_Flag(bool flag);

    bool GetInVat_Rack(void);
    bool GetOutVat_Rack(void);

    void InOutVat_Fsm(uint32_t tick);

#ifdef __cplusplus
}
#endif

#endif
