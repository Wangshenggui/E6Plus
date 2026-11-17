#ifndef __PLUNGERPUMP_H_
#define __PLUNGERPUMP_H_

#include "stm32h7xx.h"
#include "FluidPath.h"


#ifdef __cplusplus
extern "C" {
#endif


// 定义柱塞泵容积(uL)
#define PLUNGER_PUMP_VOLUME 5000uL
// 满行程电机步数(11.5圈)
#define PLUNGER_PUMP_MAX_STEPS 115000

/* 柱塞泵状态枚举 */
typedef enum
{
    PLUNGER_PUMP_STATE_IDLE,            // 空闲
    PLUNGER_PUMP_STATE_FILLING,         // 充胶中
    PLUNGER_PUMP_STATE_FILLING_DONE,    // 充胶完成
    PLUNGER_PUMP_STATE_DISPENSING,      // 排胶中
    PLUNGER_PUMP_STATE_DISPENSING_DONE, // 排胶完成
} PlungerPump_State;

/* 柱塞泵管内液体标志枚举 */
typedef enum
{
    LIQUID_TYPE_XYLENE,         // 二甲苯
    LIQUID_TYPE_RESIN,          // 树胶
    LIQUID_TYPE_UNKNOWN,        // 未知
} Liquid_Type;

/* 柱塞泵结构体 */
typedef struct
{
    uint32_t volume;                    // 泵内液体体积(uL)
    PlungerPump_State state;            // 泵动作状态
    Liquid_Type liquidType;             // 泵内液体
    PPumpSource source;                 // 液体源
    PPumpDestination dest;              // 去向
} PlungerPump_Structure;
extern PlungerPump_Structure plungerPump_struct;

void PlungerPump_Init(PlungerPump_Structure *ppump);
void PlungerPump_Fill(PlungerPump_Structure *ppump, PPumpSource source, uint32_t volume);

void PlungerPump_SetState(PlungerPump_Structure *ppump, PlungerPump_State state);
void PlungerPump_Dispense(PlungerPump_Structure *ppump, uint32_t volume);
void PlungerPump_SuckBack(PlungerPump_Structure *ppump, uint32_t volume);

#ifdef __cplusplus
}
#endif

#endif

