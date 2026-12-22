#ifndef __PLUNGERPUMP_H_
#define __PLUNGERPUMP_H_

#include "stm32h7xx.h"
#include "FluidPath.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 定义柱塞泵容积(uL)
#define PLUNGER_PUMP_VOLUME (5000uL)
// 满行程电机步数(11.5圈)
#define PLUNGER_PUMP_MAX_STEPS (11.0 * 25000)

// 自动充胶预警值(uL)
#define PLUNGER_PUMP_WARN_VALUE (1000uL)

/*
0:未知
1:二甲苯
2:树胶
*/
extern uint8_t LiquidType;
extern uint8_t CleanVolume;

    /* 柱塞泵状态枚举 */
    typedef enum
    {
        PLUNGER_PUMP_STATE_IDLE,            // 空闲
        PLUNGER_PUMP_STATE_INIT,            // 初始化
        PLUNGER_PUMP_STATE_FILLING,         // 填充
        PLUNGER_PUMP_STATE_RECOVERY,        // 回收胶
        PLUNGER_PUMP_STATE_DISPENSING,      // 排出
        PLUNGER_PUMP_STATE_STOP,            // 停止
        PLUNGER_PUMP_STATE_CLEAN,           // 清洗
    } PlungerPump_State;

    /* 柱塞泵管内液体标志枚举 */
    typedef enum
    {
        LIQUID_TYPE_XYLENE,  // 二甲苯
        LIQUID_TYPE_RESIN,   // 树胶
        LIQUID_TYPE_UNKNOWN, // 未知
    } Liquid_Type;

    /* 柱塞泵结构体 */
    typedef struct
    {
        uint32_t volume;         // 泵内液体体积(uL)
        PlungerPump_State state; // 泵动作状态
        PlungerPump_State lase_state; // 上一次泵动作状态
        Liquid_Type liquidType;  // 泵内液体
        PPumpSource source;      // 液体源
        PPumpDestination dest;   // 去向
        uint8_t autofill;           // 自动充胶
        uint8_t spraySpeed;      // 排出速度
        uint8_t fillSpeed;       // 填充速度
        uint8_t recoverySpeed;   // 回收速度
        uint8_t cleanSpeed;      // 清洗速度
        uint16_t powerOnSprayVolume; // 开机喷胶体积uL

        uint8_t init_state;      // 初始化子状态机
        uint8_t fill_state;      // 填充子状态机
        uint8_t recovery_state;     // 回收子状态机
        uint8_t clean_state;     // 清洗子状态机
        uint32_t clean_volume;    // 清洗体积
        uint8_t dispensing_state;    // 排出子状态机
        uint8_t needs_init;          // 清洗后封片前需完成初始化
    } PlungerPump_Structure;
    extern PlungerPump_Structure plungerPump_struct;

    // 初始化柱塞泵结构体
    void PlungerPump_Init(PlungerPump_Structure *ppump);
    // 柱塞泵填充
    void PlungerPump_Fill(PlungerPump_Structure *ppump, PPumpSource source, uint32_t volume);
    // 柱塞泵排放
    void PlungerPump_Dispense(PlungerPump_Structure *ppump, uint32_t volume);
    // 柱塞泵回吸
    void PlungerPump_SuckBack(PlungerPump_Structure *ppump, uint32_t volume);
    // 柱塞泵回收
    void PlungerPump_Recovery(PlungerPump_Structure *ppump, PPumpSource source, uint32_t volume);
    // 停止柱塞泵动作
    void PlungerPump_Stop(PlungerPump_Structure *ppump);

    // 设置柱塞泵状态
    void PlungerPump_SetState(PlungerPump_Structure *ppump, PlungerPump_State state);
    // 封片前确保清洗后的初始化和充胶已完成
    bool PlungerPump_PrepareForCoverslip(PlungerPump_Structure *ppump);
    // 柱塞泵状态机
    void PlungerPump_Fsm(PlungerPump_Structure *ppump);

#ifdef __cplusplus
}
#endif

#endif
