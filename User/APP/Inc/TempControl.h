#ifndef _TEMPCONTROL_H
#define _TEMPCONTROL_H


#include "stm32h7xx.h"

#ifdef __cplusplus
extern "C"
{
#endif


typedef enum
{
    REAGENT_STATE_IDLE,        // 空闲
    REAGENT_STATE_HEAT_ON,     // 加热开
    REAGENT_STATE_HEAT_OFF,    // 加热关
} ReagentState;
 
typedef struct
{
    volatile ReagentState state;
    uint32_t last_tick;
    uint8_t heat_on_state;  // 加热子状态机
    uint8_t heat_off_state;  // 关闭子状态机
} ReagentControl_Structure;
extern ReagentControl_Structure ReagentControl_Struct;

void Reagent_Fsm(ReagentControl_Structure *ctrl, uint32_t tick);

#ifdef __cplusplus
}
#endif

#endif
