#include "PlungerPump.h"
#include "Interface.h"
#include "Auxiliary.h"
#include "features.h"

extern MOTO MOT[15]; // 15个电机

PlungerPump_Structure plungerPump_struct =
    {
        .volume = 0,
        .state = PLUNGER_PUMP_STATE_IDLE,
        .liquidType = LIQUID_TYPE_UNKNOWN,
        .source = PPumpSourceXYLENE,
        .dest = PPumpDestOutlet,
        .spraySpeed = 0,
        .fillSpeed = 0,

};

/*
 * @brief 柱塞泵初始化
 * @param ppump 柱塞泵结构体指针
 * @return void
 */
void PlungerPump_Init(PlungerPump_Structure *ppump)
{
    // 关闭两个电磁阀
    Valve_Init();
}

/**
 * @brief 柱塞泵填充
 * @param ppump 柱塞泵结构体指针
 * @param source 液体源
 * @param volume 填充量(uL)
 * @return void
 */
void PlungerPump_Fill(PlungerPump_Structure *ppump, PPumpSource source, uint32_t volume)
{
    // 计算电机步数
    uint32_t steps = (volume * PLUNGER_PUMP_MAX_STEPS) / PLUNGER_PUMP_VOLUME;

    // 设置泵状态为充胶中
    ppump->state = PLUNGER_PUMP_STATE_FILLING;
    // 设置泵内液体类型为未知
    ppump->liquidType = LIQUID_TYPE_UNKNOWN;
    // 设置液体源
    ppump->source = source;
    // 设置去向为柱塞泵
    ppump->dest = PPumpDestPump;
    // 选择阀
    Valve_CtrlPath(ppump->source, ppump->dest);
    // 执行电机充胶动作
    MOT[MOTOZSB].Speed(1, 300);
    MOT[MOTOZSB].Ctrl_Set(steps, ppump->fillSpeed, 8);
}

/*
 * @brief 柱塞泵排放
 * @param ppump 柱塞泵结构体指针
 * @param volume 排放量(uL)
 * @return void
 */
void PlungerPump_Dispense(PlungerPump_Structure *ppump, uint32_t volume)
{
    // 计算电机步数
    uint32_t steps = (volume * PLUNGER_PUMP_MAX_STEPS) / PLUNGER_PUMP_VOLUME;

    // 设置泵状态为排胶中
    ppump->state = PLUNGER_PUMP_STATE_DISPENSING;
    // 设置泵内液体类型为未知
    ppump->liquidType = LIQUID_TYPE_UNKNOWN;
    // 设置液体源为柱塞泵
    // ppump->source = PPumpSourceRESIN;
    // 设置去向
    ppump->dest = PPumpDestOutlet;
    // 选择阀
    Valve_CtrlPath(ppump->source, ppump->dest);
    // 执行电机排胶动作
    MOT[MOTOZSB].Speed(1, 50);
    MOT[MOTOZSB].Ctrl_Set(-steps, ppump->spraySpeed, 3);
}

/**
 * @brief 柱塞泵回收
 * @param ppump 柱塞泵结构体指针
 * @param source 液体源
 * @param volume 回收量(uL)
 * @return void
 */
void PlungerPump_Recovery(PlungerPump_Structure *ppump, PPumpSource source, uint32_t volume)
{
    // 计算电机步数
    uint32_t steps = (volume * PLUNGER_PUMP_MAX_STEPS) / PLUNGER_PUMP_VOLUME;

    // 设置泵状态为充胶中
    ppump->state = PLUNGER_PUMP_STATE_FILLING;
    // 设置泵内液体类型为未知
    ppump->liquidType = LIQUID_TYPE_UNKNOWN;
    // 设置液体源
    ppump->source = source;
    // 设置去向为柱塞泵
    ppump->dest = PPumpDestPump;
    // 选择阀
    Valve_CtrlPath(ppump->source, ppump->dest);
    // 执行电机充胶动作
    MOT[MOTOZSB].Ctrl_Set(-steps, ppump->fillSpeed, 8);
}

/**
 * @brief 柱塞泵回吸
 * @param ppump 柱塞泵结构体指针
 * @param volume 回吸量(uL)
 * @return void
 */
void PlungerPump_SuckBack(PlungerPump_Structure *ppump, uint32_t volume)
{
    // 计算电机步数
    uint32_t steps = (volume * PLUNGER_PUMP_MAX_STEPS) / PLUNGER_PUMP_VOLUME;

    // 设置泵状态为排胶中
    ppump->state = PLUNGER_PUMP_STATE_DISPENSING;
    // 设置泵内液体类型为未知
    ppump->liquidType = LIQUID_TYPE_UNKNOWN;
    // 设置液体源为柱塞泵
    // ppump->source = PPumpSourceRESIN;
    // 设置去向
    ppump->dest = PPumpDestOutlet;
    // 选择阀
    Valve_CtrlPath(ppump->source, ppump->dest);
    // 执行电机回吸动作
    MOT[MOTOZSB].Ctrl_Set(steps, ppump->fillSpeed, 8);
}

/**
 * @brief 柱塞泵停止
 * @param ppump 柱塞泵结构体指针
 * @return void
 */
void PlungerPump_Stop(PlungerPump_Structure *ppump)
{
    // 停止电机动作
    MOT[MOTOZSB].Set_States(STOP);
    // 设置泵状态为空闲
    ppump->state = PLUNGER_PUMP_STATE_IDLE;
}

/**
 * @brief 设置柱塞泵状态
 * @param ppump 柱塞泵结构体指针
 * @param state 状态
 * @return void
 */
void PlungerPump_SetState(PlungerPump_Structure *ppump, PlungerPump_State state)
{
    ppump->state = state;
}
/*
 * @brief 柱塞泵状态机
 * @param ppump 柱塞泵结构体指针
 * @return void
 */
void PlungerPump_Fsm(PlungerPump_Structure *ppump)
{
    switch (ppump->state)
    {
    // 空闲状态，关闭两个电磁阀
    case PLUNGER_PUMP_STATE_IDLE:
    {
        // 空闲状态，关闭两个电磁阀
        // Valve_SetState(PPUMP_VALVE_A, VALVE_STATE_OFF);
        // Valve_SetState(PPUMP_VALVE_B, VALVE_STATE_OFF);
    }
    break;

    // 充胶中，等待电机动作完成
    case PLUNGER_PUMP_STATE_FILLING:
    {
        // 判断电机停止
        if (!MOT[MOTOZSB].Get_States())
        {
            ppump->state = PLUNGER_PUMP_STATE_FILLING_DONE;
        }
    }

    // 充胶完成，关闭两个电磁阀
    case PLUNGER_PUMP_STATE_FILLING_DONE:
    {
        // 充胶完成，关闭两个电磁阀
        Valve_SetState(PPUMP_VALVE_A, VALVE_STATE_OFF);
        Valve_SetState(PPUMP_VALVE_B, VALVE_STATE_OFF);
        ppump->state = PLUNGER_PUMP_STATE_IDLE;
    }

    default:
        break;
    }
}
