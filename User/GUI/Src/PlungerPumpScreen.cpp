/* 柱塞泵设置弹窗 */
#include "PlungerPumpScreen.h"
#include "PlungerPump.h"

void PlungerPumpScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 1) // 排出
    {
        // 去废胶位
        CtrlPenBtnFlag=2;
        MyWork.FLG_WRK_DJZ=1;
        PlungerPump_SetState(&plungerPump_struct, PLUNGER_PUMP_STATE_DISPENSING);
    }
    else if (control_id == 2) // 停止
    {
        PlungerPump_SetState(&plungerPump_struct, PLUNGER_PUMP_STATE_STOP);
    }
    else if (control_id == 3) // 抽胶
    {
        PlungerPump_SetState(&plungerPump_struct, PLUNGER_PUMP_STATE_FILLING);
    }
    else if (control_id == 4) // 抽二甲苯
    {
        PlungerPump_Fill(&plungerPump_struct, PPumpSourceXYLENE, 5000);
    }
    else if (control_id == 16) // 回收到胶瓶
    {
        PlungerPump_SetState(&plungerPump_struct, PLUNGER_PUMP_STATE_RECOVERY);
    }
    else if (control_id == 19) // 清洗
    {
        PlungerPump_SetState(&plungerPump_struct, PLUNGER_PUMP_STATE_CLEAN);
    }
}
