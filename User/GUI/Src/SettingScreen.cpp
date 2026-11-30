/* 设置界面 */
#include "SettingScreen.h"

void SettingScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 2) // 喷胶模式1  A
    {
        My_I2C.WriteOneByte(Add_MODE, 0); // 写
    }
    else if (control_id == 3) // 喷胶模式2  B
    {
        My_I2C.WriteOneByte(Add_MODE, 1); // 写
    }
    else if (control_id == 4) // 喷胶模式3  C
    {
        My_I2C.WriteOneByte(Add_MODE, 2); // 写
    }
    else if (control_id == 5) // 喷胶模式4  D
    {
        My_I2C.WriteOneByte(Add_MODE, 3); // 写
    }
    else if (control_id == 43) // 喷胶模式5  E
    {
        My_I2C.WriteOneByte(Add_MODE, 4); // 写
    }
    else if (control_id == 45) // 喷胶模式6  F
    {
        My_I2C.WriteOneByte(Add_MODE, 5); // 写
    }
    else if (control_id == 42)  // 水泵排水打开
    {
        MyData.Reag1_PumpFill = 1;
        // 关闭试剂进水阀
        SHIJI_JINSHUI(1);
        // 打开抽水电机
        CHOUSHUI_MOTO(0);
        MyDacai.AnimationPlayFrame(4, 48, 1);
        MyDacai.AnimationPlayFrame(4, 49, 0);
    }
    else if (control_id == 47)  // 水泵排水关闭
    {
        MyData.Reag1_PumpFill = 0;
        CHOUSHUI_MOTO(1);
        MyDacai.AnimationPlayFrame(4, 48, 0);
        MyDacai.AnimationPlayFrame(4, 49, 1);
    }
    else if (control_id == 10) // 染色程序选择切换到程序界面
    {
        MyRanseMsg.Prog_Select_Flag = 1; // 标记一下
        MyDacai.SetScreen(1);            // 切换界面程序
    }
    else if (control_id == 37) // 自动染色 是
    {
        My_I2C.WriteOneByte(Add_Auto_Ranse, 1); // 写
        // 自动染色
        MyFlag.Auto_Ranse = My_I2C.ReadOneByte(Add_Auto_Ranse); // 自动染色
        MyFlag.PRONUM = My_I2C.ReadOneByte(Add_ProNum);         // 储存的染色流程
        if (MyFlag.PRONUM > 21)
        {
            MyFlag.PRONUM = 1;
        }
    }
    else if (control_id == 38) // 自动染色 否
    {
        My_I2C.WriteOneByte(Add_Auto_Ranse, 0); // 写
        // 需要更新一下监控界面缸的状态
        MyFlag.Auto_Ranse = My_I2C.ReadOneByte(Add_Auto_Ranse); // 试剂提醒
    }
    else if (control_id == 13) // 试剂提醒是
    {
        My_I2C.WriteOneByte(Add_REAWARN, 1); // 写
        // 需要更新一下监控界面缸的状态
        MyFlag.REAWARN = My_I2C.ReadOneByte(Add_REAWARN); // 试剂提醒
        MyRanseMsg.ReadGang_data();                       // 读取缸位信息更新监控列表
    }
    else if (control_id == 14) // 试剂提醒否
    {
        My_I2C.WriteOneByte(Add_REAWARN, 0);              // 写
        MyFlag.REAWARN = My_I2C.ReadOneByte(Add_REAWARN); // 试剂提醒
        MyRanseMsg.ReadGang_data();                       // 读取缸位信息更新监控列表
    }
    else if (control_id == 18) // 水阀测试开水阀
    {
        SHUIXI_JINSHUI(0); // 开水阀
        Water_OpenFlag = 1;
    }
    else if (control_id == 19) // 水阀测试关水阀
    {
        SHUIXI_JINSHUI(1); // 关水阀
        Water_OpenFlag = 0;
    }
    else if (control_id == 24) // 开启水流检测  是
    {
        MyFlag.CHECKWATER = 1;
        My_I2C.WriteOneByte(Add_CHECKWATER, 1); // 写
    }
    else if (control_id == 25) // 开启水流检测  否
    {
        MyFlag.CHECKWATER = 0;
        My_I2C.WriteOneByte(Add_CHECKWATER, 0); // 写
    }
    else if (control_id == 29) // 警告选择 先读控件状态判断是否按下
    {
        if (msg->param[1] == 1) // 按键被按下
        {
            MyFlag.WARNCLASS = MyFlag.WARNCLASS | 0x02;
            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS); // 写
            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
            // 报警
            SoundMsg.JQCWarn(ERRADRR1);
        }
        else if (!msg->param[1]) // 按键被抬起
        {
            MyFlag.WARNCLASS = MyFlag.WARNCLASS & 0x01;
            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS); // 写
            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
        }
    }
    else if (control_id == 30) // 染色完成选择 先读控件状态判断是否按下
    {
        if (msg->param[1] == 1) // 按键被按下
        {
            MyFlag.WARNCLASS = MyFlag.WARNCLASS | 0x01;
            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS); // 写
            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
            // 报警
            SoundMsg.JQCWarn(ERRADRR2);
        }
        else if (!msg->param[1]) // 按键被抬起
        {
            MyFlag.WARNCLASS = MyFlag.WARNCLASS & 0x02;
            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS); // 写
            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
        }
    }
    else if (control_id == 45) // 泵1左侧泵反转排水 反转---M10(0)M11(1)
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
    else if (control_id == 46) // 泵2右侧泵反转排水  反转---M20(0)M21(1)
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
    else if (control_id == 33) // 任意缸开始按键
    {
        for (MyDacai.XZi = 0; MyDacai.XZi < MyRanseMsg.ProgNum; MyDacai.XZi++)
        {
            MyDacai.SetControlForeColor(26, MyDacai.XZi + 57, BLACK);
        }
        for (MyDacai.XZi = 0; MyDacai.XZi < 27; MyDacai.XZi++)
        {
            MyDacai.SetControlForeColor(26, MyDacai.XZi + 1, BLACK);
        }
        MyDacai.SetScreen(25); // 切换到任意缸染色程序
    }
    else if (control_id == 112) // 程序界面
    {
        Pag_Num = 1;
    }
    else if (control_id == 34) // 监控界面
    {
        Pag_Num = 2;
    }
    else if (control_id == 35) // 运行界面
    {
        Pag_Num = 3;
    }
    else if (control_id == 39) // 设置界面
    {
        Pag_Num = 4;
    }
    else if (control_id == 36) // 历史界面
    {
        MyDacai.DataList_clear(5, 5);
        MyFengWok.Read_History(13); // 读取第一页的历史记录 默认先读取13条信息
        MyDacai.SetControlVisiable(5, 6, 0);
        Pag_Num = 5;
    }
    MyData.MODE = My_I2C.ReadOne(Add_MODE); // 读

    if (MyData.MODE == 0) // 喷胶模式1  A
    {
        MyDacai.SetButtonValue(4, 2, 1);                    // 显示  1
        MyDacai.SetButtonValue(4, 3, 0);                    // 显示  2
        MyDacai.SetButtonValue(4, 4, 0);                    // 显示  3
        MyDacai.SetButtonValue(4, 5, 0);                    // 显示  4
        MyDacai.SetButtonValue(4, 42, 0);                   // 显示 5
        MyDacai.SetButtonValue(4, 43, 0);                   // 显示 6
        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MAPFGSTAT); // 喷胶起始位置
        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MAFPGLTH);   // 喷胶长度
        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MAPFGPRES); // 喷胶压力
    }
    else if (MyData.MODE == 1) // 喷胶模式2  B
    {
        MyDacai.SetButtonValue(4, 2, 0);                    // 显示  1
        MyDacai.SetButtonValue(4, 3, 1);                    // 显示  2
        MyDacai.SetButtonValue(4, 4, 0);                    // 显示  3
        MyDacai.SetButtonValue(4, 5, 0);                    // 显示  4
        MyDacai.SetButtonValue(4, 42, 0);                   // 显示 5
        MyDacai.SetButtonValue(4, 43, 0);                   // 显示 6
        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MBPFGSTAT); // 喷胶起始位置
        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MBFPGLTH);   // 喷胶长度
        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MBPFGPRES); // 喷胶压力
    }
    else if (MyData.MODE == 2) // 喷胶模式3  C
    {
        MyDacai.SetButtonValue(4, 2, 0);                    // 显示  1
        MyDacai.SetButtonValue(4, 3, 0);                    // 显示  2
        MyDacai.SetButtonValue(4, 4, 1);                    // 显示  3
        MyDacai.SetButtonValue(4, 5, 0);                    // 显示  4
        MyDacai.SetButtonValue(4, 42, 0);                   // 显示 5
        MyDacai.SetButtonValue(4, 43, 0);                   // 显示 6
        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MCPFGSTAT); // 喷胶起始位置
        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MCFPGLTH);   // 喷胶长度
        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MCPFGPRES); // 喷胶压力
    }
    else if (MyData.MODE == 3) // 喷胶模式4  D
    {
        MyDacai.SetButtonValue(4, 2, 0);                    // 显示  1
        MyDacai.SetButtonValue(4, 3, 0);                    // 显示  2
        MyDacai.SetButtonValue(4, 4, 0);                    // 显示  3
        MyDacai.SetButtonValue(4, 5, 1);                    // 显示  4
        MyDacai.SetButtonValue(4, 42, 0);                   // 显示 5
        MyDacai.SetButtonValue(4, 43, 0);                   // 显示 6
        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MDPFGSTAT); // 喷胶起始位置
        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MDFPGLTH);   // 喷胶长度
        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MDPFGPRES); // 喷胶压力
    }
    else if (MyData.MODE == 4) // 喷胶模式5  E
    {
        MyDacai.SetButtonValue(4, 2, 0);                    // 显示  1
        MyDacai.SetButtonValue(4, 3, 0);                    // 显示  2
        MyDacai.SetButtonValue(4, 4, 0);                    // 显示  3
        MyDacai.SetButtonValue(4, 5, 0);                    // 显示  4
        MyDacai.SetButtonValue(4, 42, 1);                   // 显示 5
        MyDacai.SetButtonValue(4, 43, 0);                   // 显示 6
        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MEPFGSTAT); // 喷胶起始位置
        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MEFPGLTH);   // 喷胶长度
        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MEPFGPRES); // 喷胶压力
    }
    else if (MyData.MODE == 5) // 喷胶模式6  F
    {
        MyDacai.SetButtonValue(4, 2, 0);                    // 显示  1
        MyDacai.SetButtonValue(4, 3, 0);                    // 显示  2
        MyDacai.SetButtonValue(4, 4, 0);                    // 显示  3
        MyDacai.SetButtonValue(4, 5, 0);                    // 显示  4
        MyDacai.SetButtonValue(4, 42, 0);                   // 显示 5
        MyDacai.SetButtonValue(4, 43, 1);                   // 显示 6
        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MFPFGSTAT); // 喷胶起始位置
        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MFFPGLTH);   // 喷胶长度
        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MFPFGPRES); // 喷胶压力
    }
    My_Dac.Set1(MyData.PFGPRES * 40);           // 设定比例阀的电压
    MyDacai.SetTextValue(4, 6, MyData.PFGSTAT); // 显示/喷胶起始位置
    MyDacai.SetTextValue(4, 7, MyData.FPGLTH);  // 显示喷胶长度
    MyDacai.SetTextValue(4, 8, MyData.PFGPRES); // 显示喷胶压力
    MyWork.FLG_PLA_SET = 1;                     // 允许设置喷胶压力
}
