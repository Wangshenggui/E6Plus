/* 监控界面 */
#include "MonitorScreen.h"
#include "PlungerPump.h"
#include "DI_control.h"
#include "InOutVat.h"

void MonitorScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id < 95 && control_id > 75) // 监控界面的试剂缸被按下时，弹出试剂名称创建将缸的信息填充到显示界面
    {
        // 没有程序时才可以弹出窗口
        // 将本缸位的信息填充到试剂名称创建界面
        if (!Modify_flag)
        {
            MyRanseMsg.Gang_Index = control_id - 75;                                                     // 选择的当前缸位
            MyDacai.SetTextValue(16, 14, MyRanseMsg.Gang_Index);                                         // 当前缸位
            MyDacai.SetTextValue(16, 15, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Name);    // 当前缸位的试剂名称
            MyDacai.SetTextValue(16, 16, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].NowUseP); // 当前使用片数
            MyDacai.SetTextValue(16, 17, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].AllUseP); // 最大使用片数
            MyDacai.Date2Date(MyDacai.TempData, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date);
            MyDacai.SetTextValue(16, 13, MyDacai.TempData); // 更换日期
            MyDacai.SetScreen(16);
        }
    }
    else if (control_id == 132) // 装载程序
    {
        // MyRanseMsg.Step = 1;
        // MyRanseMsg.Creat_Ranse();

        // 标记为染色任务
        FengTaskFlag = 2;
        // 启动进缸状态机
        SetInVat_State(IOV_STATE_START);
    }
    else if (control_id == 130) // 染色暂停按键
    {
        if (msg->param[1] == 0)
        {
            Ran_Paused = 3;
            MyDacai.SetTextValue(18, 2, (uint8_t *)"已运行!"); //
        }
        else
        {
            Ran_Paused = 1;
            MyDacai.SetTextValue(18, 2, (uint8_t *)"已暂停!"); //
        }
    }
    else if (control_id == 128) // 封片开始暂停
    {
        if (msg->param[1] == 0)
        {
            Feng_Paused = 3;
            MyDacai.SetTextValue(18, 1, (uint8_t *)"已运行!"); //
            if (Modify_flag == 0)                              // 没有任务
            {
                My485_uart6.Light(0x03); // 蓝灯
            }
            else
            {
                My485_uart6.Light(0x02); // 绿灯
            }
        }
        else
        {
            Feng_Paused = 1;
            MyDacai.SetTextValue(18, 1, (uint8_t *)"已暂停!"); //
        }
    }
    else if (control_id == 121) // 程序界面
    {
        Pag_Num = 1;
    }
    else if (control_id == 122) // 监控界面
    {
        Pag_Num = 2;
    }
    else if (control_id == 135) // 喷胶按键
    {
        if(!CarRanZhan)          //没有被染色占用
        {
            if(msg->param[1] == 1)//按下喷胶
            {
                CtrlPenBtnFlag=1;
                MyWork.FLG_WRK_DJZ=1;
            }
            else//弹起点胶针复位
            {
                CtrlPenBtnFlag=0;
                MyWork.FLG_WRK_DJZ=5;
            }
        }
    }
    else if (control_id == 123) // 运行界面
    {
        Roor1_Flag = 0;
        Pag_Num = 3;
    }
    else if (control_id == 124) // 设置界面
    {
        Roor1_Flag = 0;
        Pag_Num = 4;
    }
    else if (control_id == 125) // 历史界面
    {
        MyDacai.DataList_clear(5, 5);
        MyFengWok.Read_History(13); // 读取第一页的历史记录 默认先读取13条信息
        Roor1_Flag = 0;
        MyDacai.SetControlVisiable(5, 6, 0);
        Pag_Num = 5;
    }
    else if (control_id == 131) // 染色取架
    {
        RequestOutVat();
    }
    else if (control_id == 97)  // 柱塞泵界面
    {
        static uint32_t last_click_tick = 0;
        static uint8_t  click_count = 0;

        uint32_t now = HAL_GetTick();

        // 超时复位
        if (click_count == 1 && (now - last_click_tick) > 500)
        {
            click_count = 0;
        }

        if (click_count == 0)
        {
            // 第一次点击
            last_click_tick = now;
            click_count = 1;
        }
        else
        {
            // 双击
            MyDacai.SetScreen(32);  // 切换到柱塞泵界面
            click_count = 0;
        }
    }
}
