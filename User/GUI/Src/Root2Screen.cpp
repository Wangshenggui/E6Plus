#include "Root2Screen.h"
#include "InOutVat.h"

void Root2Screen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 25) // 程序界面
    {
        Roor1_Flag = 0;
        Pag_Num = 1;
    }
    else if (control_id == 26) // 监控界面
    {
        Roor1_Flag = 0;
        Pag_Num = 2;
    }
    else if (control_id == 27) // 运行界面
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
    else if (control_id == 28) // 历史界面
    {
        MyDacai.DataList_clear(5, 5);
        MyFengWok.Read_History(13); // 读取第一页的历史记录 默认先读取13条信息
        Roor1_Flag = 0;
        Pag_Num = 5;
    }
    else if (control_id == 24) // 缸配置
    {
        Roor1_Flag = 0;
    }
}

// 弹窗处理
void Root2Screen::HandleMotorPopup(uint16_t screen_id, PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 7) // 快速定位调用RanseMsg函数
    {
        MyRanseMsg.QuickPosition();
    }
    else if (control_id == 8) // X轴复位
    {
        MyRanseMsg.Zrst = 0xff;
        MyRanseMsg.Zwok = 0; // 互斥
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.Xrst = 1;
        MyRanseMsg.XYZrst = 3; // Y轴复位
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 9) // Y轴复位
    {
        MyRanseMsg.Zrst = 0xff;
        MyRanseMsg.Zwok = 0; // 互斥
        MyRanseMsg.Xrst = 0xff;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.Yrst = 1;
        MyRanseMsg.XYZrst = 2; // Y轴复位
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 10) // Z轴复位
    {
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Xrst = 0;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.Zwok = 0; // 互斥
        MyRanseMsg.Zrst = 1;
        MyRanseMsg.XYZrst = 1; // Z轴复位
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 6) // Z轴下降
    {
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Xrst = 0;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.Zrst = 0; // 互斥
        MyRanseMsg.Zwok = 1;
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 11) // 全部轴复位
    {
        MyRanseMsg.Zrst = 1;
        MyRanseMsg.Zwok = 0; // 互斥
        MyRanseMsg.Yrst = 1;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.Xrst = 1;
        MyRanseMsg.XYZrst = 4; // Y轴复位
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 5) // 走位
    {
        MyHand.ZhuaAble = 0;   // 去缸位
        MyRanseMsg.Zrst = 1;   // 互斥
        MyRanseMsg.XYZrst = 1; // Z轴复位
        MyRanseMsg.Zwok = 0;
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Xrst = 0;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Xytest = 1;
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 21) // 去抓
    {
        MyRanseMsg.Zrst = 0; // 互斥
        MyRanseMsg.Zwok = 0;
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Xrst = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Goto = 1;
        MyRanseMsg.Check_Code = 0;
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 22) // 去放
    {
        MyRanseMsg.Zrst = 0; // 互斥
        MyRanseMsg.Zwok = 0;
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Xrst = 0;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.Move = 1;
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 23) // 后退升起
    {
        MyRanseMsg.Zrst = 0; // 互斥
        MyRanseMsg.Zwok = 0;
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Xrst = 0;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.UpDown = 1;
        MyRanseMsg.CZtest = 0;
    }
    else if (control_id == 24) // 叉子连贯动作
    {
        MyRanseMsg.Zrst = 0; // 互斥
        MyRanseMsg.Zwok = 0;
        MyRanseMsg.Yrst = 0;
        MyRanseMsg.Xrst = 0;
        MyRanseMsg.Goto = 0;
        MyRanseMsg.Move = 0;
        MyRanseMsg.Xytest = 0;
        MyRanseMsg.UpDown = 0;
        MyRanseMsg.CZtest = 1;
    }
    else if (control_id == 14) // 泵1正转补水  正转---M10(1)M11(0)
    {
        if (msg->param[1] == 1) // 按键被按下
        {
            BengLeftM10(1);
            BengLeftM11(0);
        }
        else // 刹车停止  刹车---M10(1)M11(1)
        {
            BengLeftM10(1);
            BengLeftM11(1);
        }
    }
    else if (control_id == 15) // 泵1反转排水  反转---M10(0)M11(1)
    {
        if (msg->param[1] == 1) // 按键被按下
        {
            BengLeftM10(0);
            BengLeftM11(1);
        }
        else // 刹车停止  刹车---M10(1)M11(1)
        {
            BengLeftM10(1);
            BengLeftM11(1);
        }
    }
    else if (control_id == 25) // 进缸测试
    {
        // 在里面
        if (!MOT[MOTOJG].Rst_Read())
        {
            if (IsInVatOccupied())
            {
                return;
            }
            // 缸-出
            MOT[MOTOJG].Ctrl_Set(MyData.JGEND, MyData.JGSPD, 3);
        }
        else // 在外面
        {
            // 缸-入，确保进缸到位
            MOT[MOTOJG].Ctrl_Set(-0x7FFFFFFF, MyData.JGRST, 3);
        }
    }
    else if (control_id == 47) // 出缸测试
    {
        // 在里面
        if (!MOT[MOTOCG].Rst_Read())
        {
            // 缸-出
            MOT[MOTOCG].Ctrl_Set(MyData.CGEND, MyData.CGSPD, 3);
        }
        else // 在外面
        {
            // 缸-入，确保进缸到位
            MOT[MOTOCG].Ctrl_Set(-0x7FFFFFFF, MyData.CGRST, 3);
        }
    }
    else if (control_id == 26) // 泵2反转排水  反转---M20(0)M21(1)
    {
        if (msg->param[1] == 1) // 按键被按下
        {
            BengRightM20(0);
            BengRightM21(1);
        }
        else // 刹车停止  刹车---M20(1)M21(1)
        {
            BengRightM20(1);
            BengRightM21(1);
        }
    }
    else if (control_id == 29) // 查询烤缸温度补偿值SC 0x010B
    {
        Reg_ContrlNum = 3;
        My485_uart6.FindSetData(0x1B, 1);
    }
    else if (control_id == 35) // 查询烤缸温度补偿值SC 0x011D
    {
        Reg_ContrlNum = 4;
        My485_uart6.FindSetData(0x2D, 1);
    }
    else if (control_id == 36) // 查询烤缸温度补偿值SC 0x012F
    {
        Reg_ContrlNum = 5;
        My485_uart6.FindSetData(0x03F, 1);
    }
    else if (control_id == 37) // 红灯
    {
        My485_uart6.Light(0x01);
    }
    else if (control_id == 38) // 绿灯
    {
        My485_uart6.Light(0x02);
    }
    else if (control_id == 40) // 蓝灯
    {
        My485_uart6.Light(0x03);
    }
    else if (control_id == 41) // 绿灯闪烁
    {
        My485_uart6.Light(0x04);
    }
}
