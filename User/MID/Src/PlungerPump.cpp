#include "PlungerPump.h"
#include "Interface.h"
#include "Auxiliary.h"
#include "features.h"

#include "main.h"

/*
0:未知
1:二甲苯
2:树胶
*/
uint8_t LiquidType = 0;
uint8_t CleanVolume = 0;

extern MOTO MOT[15]; // 15个电机

PlungerPump_Structure plungerPump_struct =
    {
        .volume = 0,
        .state = PLUNGER_PUMP_STATE_INIT,  // 开机进入初始化状态
        .lase_state = PLUNGER_PUMP_STATE_INIT,
        .liquidType = LIQUID_TYPE_UNKNOWN,
        .source = PPumpSourceXYLENE,
        .dest = PPumpDestOutlet,
        .autofill = 0,                  // 开机初始化不启动自动充胶
        .spraySpeed = 0,
        .fillSpeed = 0,
        .recoverySpeed = 0,   // 回收速度
        .cleanSpeed = 0,      // 清洗速度
        .powerOnSprayVolume = 0, // 开机喷胶体积uL
        .init_state = 0,
        .fill_state = 0,
        .recovery_state = 0,
        .clean_state = 0,
        .clean_volume = 0,

        .dispensing_state = 0,
        .needs_init = 0,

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

    // 设置泵内液体类型为未知
    ppump->liquidType = LIQUID_TYPE_UNKNOWN;
    // 二甲苯
    if(source == PPumpSourceXYLENE)
    {
        LiquidType = 1;
        My_I2C.WriteOneByte(ADDR_PP_LIQUID_TYPE, 1); // 写
    }
    else
    {
        LiquidType = 2;
        My_I2C.WriteOneByte(ADDR_PP_LIQUID_TYPE, 2); // 写
    }
    // 设置液体源
    ppump->source = source;
    // 设置去向为柱塞泵
    ppump->dest = PPumpDestPump;
    // 选择阀
    Valve_CtrlPath(ppump->source, ppump->dest);
    // 执行电机充胶动作
    MOT[MOTOZSB].Speed(1, 300);
    // 填充树胶
    if (ppump->source == PPumpSourceRESIN)
    {
        // 使用充胶速度
        MOT[MOTOZSB].Ctrl_Set(steps, ppump->fillSpeed, 8);
    }
    else
    {
        // 使用清洗速度
        MOT[MOTOZSB].Ctrl_Set(steps, ppump->cleanSpeed, 8);
    }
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

    // 设置泵内液体类型为未知
    ppump->liquidType = LIQUID_TYPE_UNKNOWN;
    // 设置液体源为柱塞泵
    // ppump->source = PPumpSourceRESIN;
    // 设置去向
    ppump->dest = PPumpDestOutlet;
    // 选择阀
    Valve_CtrlPath(ppump->source, ppump->dest);
    
    // 排树胶
    if (ppump->source == PPumpSourceRESIN)
    {
        // 执行电机排胶动作
        MOT[MOTOZSB].Speed(1, ppump->spraySpeed);
        // 使用排胶速度
        MOT[MOTOZSB].Ctrl_Set(-steps, ppump->spraySpeed, 3);
    }
    else
    {
        // 执行电机排胶动作
        MOT[MOTOZSB].Speed(1, 300);
        // 使用清洗速度
        MOT[MOTOZSB].Ctrl_Set(-steps, ppump->cleanSpeed, 3);
    }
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

    // 设置泵内液体类型为未知
    ppump->liquidType = LIQUID_TYPE_UNKNOWN;
    // 设置液体源
    ppump->source = source;
    // 设置去向为柱塞泵
    ppump->dest = PPumpDestPump;
    // 选择阀
    Valve_CtrlPath(ppump->source, ppump->dest);
    // 执行电机回收动作
    MOT[MOTOZSB].Ctrl_Set(-steps, ppump->recoverySpeed, 8);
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
    // 关闭两个电磁阀
    Valve_SetState(PPUMP_VALVE_A, VALVE_STATE_OFF);
    Valve_SetState(PPUMP_VALVE_B, VALVE_STATE_OFF);
}

/**
 * @brief 设置柱塞泵状态
 * @param ppump 柱塞泵结构体指针
 * @param state 状态
 * @return void
 */
void PlungerPump_SetState(PlungerPump_Structure *ppump, PlungerPump_State state)
{
    if (state == PLUNGER_PUMP_STATE_CLEAN)
    {
        ppump->needs_init = 1;
    }
    ppump->state = state;
    ppump->init_state = 0;
    ppump->fill_state = 0;
    ppump->recovery_state = 0;   
    ppump->clean_state = 0;
    ppump->dispensing_state = 0;
}

bool PlungerPump_PrepareForCoverslip(PlungerPump_Structure *ppump)
{
    if (ppump->state != PLUNGER_PUMP_STATE_IDLE || MOT[MOTOZSB].Get_States())
    {
        return false;
    }
    if (ppump->needs_init || ppump->lase_state == PLUNGER_PUMP_STATE_CLEAN || LiquidType == 1)
    {
        // 清洗结束后的浸针动作仍可能停泵，须等它结束再启动初始化。
        if (MyWork.FLG_WRK_DJZ != 0 && MyWork.FLG_WRK_DJZ != 0xFF)
        {
            return false;
        }
        PlungerPump_SetState(ppump, PLUNGER_PUMP_STATE_INIT);
        return false;
    }
    ppump->volume = (uint32_t)((MOT[MOTOZSB].Get_Position() * PLUNGER_PUMP_VOLUME) / PLUNGER_PUMP_MAX_STEPS);
    if (ppump->volume < PLUNGER_PUMP_WARN_VALUE)
    {
        ppump->autofill = 1;
        return false;
    }
    return true;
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
    // 初始化状态
    case PLUNGER_PUMP_STATE_INIT:
    {
        static uint32_t tick = 0;
        switch (ppump->init_state)
        {
        case 0:
        {
            // 柱塞泵复位
            // 树胶
            if(LiquidType == 2)
            {
                // 回收
                PlungerPump_Recovery(&plungerPump_struct, PPumpSourceRESIN, 5000uL);
                MyDacai.SetTextValue(2, 96, (uint8_t *)"回收...");
                MyDacai.SetTextValue(32, 17, (uint8_t *)"回收...");
                ppump->init_state++;
            }
            // 二甲苯
            else if(LiquidType == 1)
            {
                if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000))) // 就在废胶位置
                {
                    // 排出
                    PlungerPump_Dispense(&plungerPump_struct, 6000uL);
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"排出二甲苯");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"排出二甲苯");
                    ppump->init_state++;
                }
                else
                {
                    // 去废胶位
                    CtrlPenBtnFlag=2;
                    MyWork.FLG_WRK_DJZ=1;
                    ppump->init_state = 0xFF;
                    tick = HAL_GetTick();
                }
            }
            break;
        }
        case 1:
        {
            // 复位完成，开始填充
            if (!MOT[MOTOZSB].Get_States())
            {
                // 充胶会更新液体类型；二甲苯分支需留在废胶位继续置换残液。
                const bool purgeAfterFill = LiquidType == 1;
                CtrlPenBtnFlag = purgeAfterFill ? 2 : 0;
                MyWork.FLG_WRK_DJZ = purgeAfterFill ? 1 : 21;
                MyDacai.SetTextValue(2, 96, (uint8_t *)"充胶中...");
                MyDacai.SetTextValue(32, 17, (uint8_t *)"充胶中...");
                // 充胶
                PlungerPump_Fill(&plungerPump_struct, PPumpSourceRESIN, 5000);
                ppump->init_state = purgeAfterFill ? 3 : 2;
            }
            break;
        }
        case 2:
        {
            // 充胶和浸针复位都完成后才能交还点胶针控制权。
            if (!MOT[MOTOZSB].Get_States() && MyWork.FLG_WRK_DJZ == 0xFF)
            {
                ppump->init_state = 0;
                ppump->lase_state = PLUNGER_PUMP_STATE_INIT;
                ppump->needs_init = 0;
                MyDacai.SetTextValue(2, 96, (uint8_t *)"就绪");
                MyDacai.SetTextValue(32, 17, (uint8_t *)"就绪");
                ppump->state = PLUNGER_PUMP_STATE_IDLE;
                ppump->autofill = 1;    // 启动自动充胶
            }
            break;
        }
        case 3:
        {
            if (!MOT[MOTOZSB].Get_States() && MyWork.FLG_WRK_DJZ == 0xFF)
            {
                if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000)))
                {
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"排出废胶");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"排出废胶");
                    PlungerPump_Dispense(ppump, ppump->powerOnSprayVolume);  // 排出一定废胶体积
                    ppump->init_state = 4;
                }
                else
                {
                    CtrlPenBtnFlag = 2;
                    MyWork.FLG_WRK_DJZ = 1;
                }
            }
            break;
        }
        case 4:
        {
            if (!MOT[MOTOZSB].Get_States())
            {
                CtrlPenBtnFlag = 0;
                MyWork.FLG_WRK_DJZ = 21;
                ppump->init_state = 2;
            }
            break;
        }
        case(0xFF):
        {
            if(HAL_GetTick() - tick >= 5000)
            {
                ppump->init_state = 0;
            }
            if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000))) // 就在废胶位置
            {
                ppump->init_state = 0;
            }
        }
        break;
        default:
            break;
        }
        break;
    }

    // 空闲状态，关闭两个电磁阀
    case PLUNGER_PUMP_STATE_IDLE:
    {
        if (!MOT[MOTOZSB].Get_States())
        {
            // 关闭两个电磁阀
            Valve_SetState(PPUMP_VALVE_A, VALVE_STATE_OFF);
            Valve_SetState(PPUMP_VALVE_B, VALVE_STATE_OFF);
        }

        ppump->volume = (uint32_t)((MOT[MOTOZSB].Get_Position() * PLUNGER_PUMP_VOLUME) / PLUNGER_PUMP_MAX_STEPS);
        // 余量不足，需要充胶
        if ((ppump->volume <= PLUNGER_PUMP_WARN_VALUE) 
            && (ppump->autofill != 0)
            && !ppump->needs_init
            && (ppump->lase_state != PLUNGER_PUMP_STATE_CLEAN))
        {
            // 切换到充胶状态
            PlungerPump_SetState(&plungerPump_struct, PLUNGER_PUMP_STATE_FILLING);
        }
    }
    break;

    // 填充状态
    case PLUNGER_PUMP_STATE_FILLING:
    {
        switch (ppump->fill_state)
        {
            case(0):
            {
                MyDacai.SetTextValue(2, 96, (uint8_t *)"充胶中...");
                MyDacai.SetTextValue(32, 17, (uint8_t *)"充胶中...");
                // 开始填充
                PlungerPump_Fill(&plungerPump_struct,
                    PPumpSourceRESIN,
                    PLUNGER_PUMP_VOLUME 
                    - (uint32_t)((MOT[MOTOZSB].Get_Position() * PLUNGER_PUMP_VOLUME)
                                     / PLUNGER_PUMP_MAX_STEPS));
                ppump->fill_state++;
            }
            break;
            case(1):
            {
                // 填充完成
                if (!MOT[MOTOZSB].Get_States())
                {
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"就绪");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"就绪");
                    // 清洗之后需要手动填充才能自动填充
                    ppump->lase_state = ppump->state;
                    // 回到空闲
                    ppump->state = PLUNGER_PUMP_STATE_IDLE;
                    ppump->fill_state = 0;
                }
            }
            break;
        }
    }
    break;

    // 回收
    case(PLUNGER_PUMP_STATE_RECOVERY):
    {
        switch (ppump->fill_state)
        {
            case(0):
            {
                MyDacai.SetTextValue(2, 96, (uint8_t *)"回收...");
                MyDacai.SetTextValue(32, 17, (uint8_t *)"回收...");
                // 回收
                PlungerPump_Recovery(&plungerPump_struct, PPumpSourceRESIN, 5000uL);
                ppump->fill_state++;
            }
            break;
            case(1):
            {
                // 回收结束
                if (!MOT[MOTOZSB].Get_States())
                {
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"就绪");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"就绪");
                    ppump->fill_state = 0;
                    // 回到空闲
                    ppump->state = PLUNGER_PUMP_STATE_IDLE;
                }
            }
            break;
        }
    }
    break;

    // 排空
    case(PLUNGER_PUMP_STATE_DISPENSING):
    {
        static uint32_t tick = 0;
        switch(ppump->dispensing_state)
        {
            case(0):
            {
                if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000))) // 就在废胶位置
                {
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"排出...");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"排出...");
                    // 排出
                    PlungerPump_Dispense(&plungerPump_struct, 6000);
                    // 不允许自动充胶
                    plungerPump_struct.autofill = 0;
                    ppump->dispensing_state++;
                }
                else
                {
                    // 去废胶位
                    CtrlPenBtnFlag=2;
                    MyWork.FLG_WRK_DJZ=1;
                    ppump->dispensing_state = 0xFF;
                    tick = HAL_GetTick();
                }
            }
            break;
            case(1):
            {
                // 等待排空
                if (!MOT[MOTOZSB].Get_States())
                {
                    // 打开自动充胶
                    plungerPump_struct.autofill = 1;
                    ppump->dispensing_state = 0;

                    MyDacai.SetTextValue(2, 96, (uint8_t *)"已排空");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"已排空");
                    // 回到空闲
                    ppump->state = PLUNGER_PUMP_STATE_IDLE;
                }
            }
            break;
            case(0xFF):    // 去废胶位
            {
                if(HAL_GetTick() - tick >= 5000)
                {
                    ppump->dispensing_state = 0;
                }
                if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000))) // 就在废胶位置
                {
                    ppump->dispensing_state = 0;
                }
            }
            break;
        }
    }
    break;

    // 停止
    case(PLUNGER_PUMP_STATE_STOP):
    {
        PlungerPump_Stop(&plungerPump_struct);
        // 回到空闲
        ppump->state = PLUNGER_PUMP_STATE_IDLE;
        // 浸针位置
        CtrlPenBtnFlag=2;
        MyWork.FLG_WRK_DJZ=5;
    }
    break;

    // 清洗
    case(PLUNGER_PUMP_STATE_CLEAN):
    {
        static uint32_t tick = 0;
        switch(ppump->clean_state)
        {
            case(0):
            {
                if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000))) // 就在废胶位置
                {
                    ppump->clean_volume = CleanVolume * 1000;
                    // 树胶
                    if(LiquidType == 2)
                    {
                        // 回收
                        PlungerPump_Recovery(&plungerPump_struct, PPumpSourceRESIN, 5000uL);
                        MyDacai.SetTextValue(2, 96, (uint8_t *)"回收...");
                        MyDacai.SetTextValue(32, 17, (uint8_t *)"回收...");
                    }
                    // 二甲苯
                    else if(LiquidType == 1)
                    {
                        // 排出
                        PlungerPump_Dispense(&plungerPump_struct, 5000uL);
                        MyDacai.SetTextValue(2, 96, (uint8_t *)"排二甲苯");
                        MyDacai.SetTextValue(32, 17, (uint8_t *)"排二甲苯");
                    }
                    ppump->clean_state++;
                }
                else
                {
                    // 去废胶位
                    CtrlPenBtnFlag=2;
                    MyWork.FLG_WRK_DJZ=1;
                    ppump->clean_state = 0xFF;
                    tick = HAL_GetTick();
                }
            }
            break;
            case(1):
            {
                // 复位完成，开始填充二甲苯
                if (!MOT[MOTOZSB].Get_States())
                {
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"充二甲苯...");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"充二甲苯...");
                    // 小于5000uL，只需要抽一定量
                    if (ppump->clean_volume <= 5000)
                    {
                        // 充一定量
                        PlungerPump_Fill(&plungerPump_struct, PPumpSourceXYLENE, ppump->clean_volume);
                        ppump->clean_volume = 0;
                        ppump->clean_state++;
                    }
                    else
                    {
                        // 充二甲苯,充满
                        PlungerPump_Fill(&plungerPump_struct, PPumpSourceXYLENE, 5000);
                        ppump->clean_volume -= 5000;
                        ppump->clean_state++;
                    }
                }
            }
            break;
            case(2):
            {
                // 填充完成，排出二甲苯
                if (!MOT[MOTOZSB].Get_States())
                {
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"排出...");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"排出...");
                    PlungerPump_Dispense(&plungerPump_struct, 5000uL);
                    ppump->clean_state++;
                }
            }
            break;
            case(3):
            {
                // 排出完成
                if (!MOT[MOTOZSB].Get_States())
                {
                    // 排空了
                    if (ppump->clean_volume <= 0)
                    {
                        ppump->clean_state++;
                        // 充二甲苯浸泡
                        PlungerPump_Fill(&plungerPump_struct, PPumpSourceXYLENE, 5000);
                        MyDacai.SetTextValue(2, 96, (uint8_t *)"充二甲苯...");
                        MyDacai.SetTextValue(32, 17, (uint8_t *)"充二甲苯浸泡...");
                    }
                    else
                    {
                        ppump->clean_state = 1;  // 从 case 1 开始（充二甲苯）
                    }
                }
            }
            break;
            case(4):
            {
                if (!MOT[MOTOZSB].Get_States())
                {
                    // 浸针位置
                    CtrlPenBtnFlag=2;
                    MyWork.FLG_WRK_DJZ=5;
                    MyDacai.SetTextValue(2, 96, (uint8_t *)"清洗完成");
                    MyDacai.SetTextValue(32, 17, (uint8_t *)"清洗完成");
                    // 标记，清洗过后，不要自动填充
                    ppump->lase_state = ppump->state;
                    ppump->clean_state = 0;
                    ppump->state = PLUNGER_PUMP_STATE_IDLE;
                }
            }
            break;
            case(0xFF):    // 去废胶位
            {
                if(HAL_GetTick() - tick >= 5000)
                {
                    ppump->clean_state = 0;
                }
                if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000))) // 就在废胶位置
                {
                    ppump->clean_state = 0;
                }
            }
            break;
        }
    }
    break;

    default:
        break;
    }
}
