/* 历史界面 */
#include "HistoryScreen.h"

void HistoryScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 1)  //程序界面
    {
        Pag_Num = 1;
    }
    else if (control_id == 2)  //监控界面
    {
        Pag_Num = 2;
    }
    else if (control_id == 3)  //运行界面
    {
        Pag_Num = 3;
    }
    else if (control_id == 4)  //设置界面
    {
        Pag_Num = 4;
    }
    else if (control_id == 36)   //历史界面
    {
        MyDacai.DataList_clear(5, 5);
        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
        MyDacai.SetControlVisiable(5, 6, 0);
        Pag_Num = 5;
    }
    else if (control_id == 32)   //上一页
    {
    }
    else if (control_id == 33)   //导出历史记录
    {
        if (msg->param[1])
        {
            MyDacai.DataList_intoSD(5, 5);
        }
    }
}

