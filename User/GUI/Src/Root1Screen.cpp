#include "Root1Screen.h"

void Root1Screen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 6) // 吸盘A  Y5
    {
        if (msg->param[1] == 0) // 弹起来 关电磁阀
        {
            XP_A(1);
        }
        else // 按下去 开电磁阀
        {
            XP_A(0);
        }
    }
    else if (control_id == 7) // 吸盘B  Y6
    {
        if (msg->param[1] == 0) // 弹起来 关电磁阀
        {
            XP_B(1);
        }
        else // 按下去 开电磁阀
        {
            XP_B(0);
        }
    }
    else if (control_id == 8) // 真空泵
    {
        if (msg->param[1] == 0) // 弹起来 关泵
        {
            ZHENKONG_MOTO(1);
        }
        else // 按下去 开泵
        {
            ZHENKONG_MOTO(0);
        }
    }
    else if (control_id == 29) // 程序界面
    {
        Roor1_Flag = 0;
        Pag_Num = 1;
    }
    else if (control_id == 30) // 监控界面
    {
        Roor1_Flag = 0;
        Pag_Num = 2;
    }
    else if (control_id == 31) // 运行界面
    {
        Roor1_Flag = 0;
        Pag_Num = 3;
    }
    else if (control_id == 39) // 设置界面
    {
        MyDacai.SetControlVisiable(5, 6, 0);
        Roor1_Flag = 0;
        Pag_Num = 4;
    }
    else if (control_id == 32) // 历史界面
    {
        MyDacai.DataList_clear(5, 5);
        MyFengWok.Read_History(13); // 读取第一页的历史记录 默认先读取13条信息
        Roor1_Flag = 0;
        Pag_Num = 5;
    }
    else if (control_id == 33) // 和监控界面封片界面的一致
    {
        if (msg->param[1] == 0)
        {
            Feng_Paused = 3;
            MyDacai.SetTextValue(18, 1, (uint8_t *)"已运行!"); //
        }
        else
        {
            Feng_Paused = 1;
            MyDacai.SetTextValue(18, 1, (uint8_t *)"已暂停!"); //
        }
    }
}

// 弹窗处理
void Root1Screen::HandleMotorPopup(uint16_t screen_id, PCTRL_MSG msg, u8 control_id)
{
    switch (screen_id)
    {
    case 7: // 吸弹框
    {
        if (control_id > 10 && control_id < 15)         // 吸片电机
            MyFengMsg.CTRLB = MOTOXP << 5 | control_id; // 最高三位电机编码低五位控件ID
        else if (control_id == 15)                      // 返回
        {
        }
        break;
    }
    case 8: // 压弹框
    {
        if (control_id > 11 && control_id < 16)         // 压片电机
            MyFengMsg.CTRLB = MOTOYP << 5 | control_id; // 最高三位电机编码低五位控件ID
        else if (control_id == 16)                      // 返回
        {
        }
        break;
    }
    case 9: // 推弹框
    {
        if (control_id > 12 && control_id < 17)
            MyFengMsg.CTRLB = MOTOTP << 5 | control_id; // 最高三位电机编码低五位控件ID
        else if (control_id == 40)                      // 返回
        {
        }
        break;
    }
    case 10: // 升降弹窗
    {
        if (control_id > 10 && control_id < 16)         // 升降电机
            MyFengMsg.CTRLB = MOTOSJ << 5 | control_id; // 最高三位电机编码低五位控件ID
        else if (control_id == 16)                      // 返回
        {
        }
        break;
    }
    case 11: // 叉子弹窗
    {
        if (control_id > 7 && control_id < 11) // 叉子电机
        {
            MyFengMsg.CTRLB = MOTOCZ << 5 | control_id; // 最高三位电机编码低五位控件ID
        }
        if (control_id == 17 || control_id == 12) // 小车电机
        {
            // 0x07代表小车
            // 小车使能
            CAR_EN_CTRL(1);
            MyFengMsg.CTRLB = (MOTOCar) << 5 | control_id; // 最高三位电机编码低五位控件ID
        }
        if (control_id == 21)   // 检测位置测试按钮
        {
            MOT[MOTOCar].Ctrl_Set(-MyData.CARCHECK, MyData.CARSPD, 3); // 小车回到玻片检测位置
        }
    }
    }
}
