#include "TempControl.h"
#include "Interface.h"


extern DATA_Str MyData;			 // 电机配置结构体 喷胶等
extern Uart My485_uart6;
extern uint8_t Reg_ContrlNum;
extern uint8_t Reag1_Temp;

ReagentControl_Structure ReagentControl_Struct = 
{
    .state = REAGENT_STATE_IDLE,
    .last_tick = 0,
    .heat_on_state = 0,
    .heat_off_state = 0,

};

void Reagent_Fsm(ReagentControl_Structure *ctrl, uint32_t tick)
{
    // 判断水位
    if(!SJ_FUZI_IN)
    {
        // 关闭试剂进水阀
        SHIJI_JINSHUI(1);
    }
    switch (ctrl->state)
    {
        // 空闲状态
        case(REAGENT_STATE_IDLE):
        {
            // 如果试剂加热打开，且抽水关闭，打开抽水，那么关闭自动补水
            if (MyData.Reag1_Heat && (MyData.Reag1_PumpFill == 0))
            {
                // 水位达到
                if(!SJ_FUZI_IN)
                {
                    if(Reag1_Temp != MyData.Reag1T)
                    {
                        ctrl->state = REAGENT_STATE_HEAT_ON;
                        ctrl->last_tick = tick;
                    }
                }
                else
                {
                    // 打开试剂进水阀
                    SHIJI_JINSHUI(0);
                    if(Reag1_Temp != 0)
                    {
                        ctrl->state = REAGENT_STATE_HEAT_OFF;
                        ctrl->last_tick = tick;
                    }
                }
            }
            else
            {
                if(Reag1_Temp != 0)
                {
                    ctrl->state = REAGENT_STATE_HEAT_OFF;
                    ctrl->last_tick = tick;
                }
            }
        }
        break;

        // 加热开
        case(REAGENT_STATE_HEAT_ON):
        {
            switch(ctrl->heat_on_state)
            {
                case(0):
                {
                    // 500ms查询一次温度
                    if(tick - ctrl->last_tick >= 100)
                    {
                        Reg_ContrlNum = 1;
                        Reag1_Temp = 1;
                        // 查询温度
                        My485_uart6.FindSetData(1, 1);
                        ctrl->heat_on_state++;
                        ctrl->last_tick = tick;
                    }
                }
                break;
                case(1):
                {
                    if(tick - ctrl->last_tick >= 100)
                    {
                        // 没有查询到温度
                        if(Reag1_Temp == 1)
                        {
                            // 重新查询
                            ctrl->heat_on_state--;
                            ctrl->last_tick = tick;
                            My485_uart6.SetTemp(1, MyData.Reag1T * 10);
                        }
                        // 温度设置成功
                        else if(Reag1_Temp == MyData.Reag1T)
                        {
                            ctrl->heat_on_state = 0;
                            ctrl->state = REAGENT_STATE_IDLE;
                        }
                        else
                        {
                            // 重新查询
                            ctrl->heat_on_state--;
                            ctrl->last_tick = tick;
                            My485_uart6.SetTemp(1, MyData.Reag1T * 10);
                        }
                    }
                }
                break;
            }
        }
        break;

        // 加热关
        case(REAGENT_STATE_HEAT_OFF):
        {
            switch(ctrl->heat_off_state)
            {
                case(0):
                {
                    // 500ms查询一次温度
                    if(tick - ctrl->last_tick >= 100)
                    {
                        Reg_ContrlNum = 1;
                        Reag1_Temp = 1;
                        // 查询温度
                        My485_uart6.FindSetData(1, 1);
                        ctrl->heat_off_state++;
                        ctrl->last_tick = tick;
                    }
                }
                break;
                case(1):
                {
                    if(tick - ctrl->last_tick >= 100)
                    {
                        // 没有查询到温度
                        if(Reag1_Temp == 1)
                        {
                            // 重新查询
                            ctrl->heat_off_state = 0;
                            ctrl->last_tick = tick;
                            My485_uart6.SetTemp(1, 0);
                        }
                        // 温度设置成功
                        else if(Reag1_Temp == 0)
                        {
                            ctrl->heat_off_state = 0;
                            ctrl->state = REAGENT_STATE_IDLE;
                        }
                        else
                        {
                            // 重新查询
                            ctrl->heat_off_state = 0;
                            ctrl->last_tick = tick;
                            My485_uart6.SetTemp(1, 0);
                        }
                    }
                }
                break;
            }
        }
        break;
    }
}
