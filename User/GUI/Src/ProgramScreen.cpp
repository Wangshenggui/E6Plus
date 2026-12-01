/* 程序界面 */
#include "ProgramScreen.h"

void ProgramScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id < 21) // 程序框被按下其他框应处于弹起状态
    {
        if (msg->param[1]) // 按下时选择
        {
            MyRanseMsg.Prog_Index = control_id; // 选择的程序块
            if (MyRanseMsg.Prog_Select_Flag)
            {
                MyRanseMsg.Prog_Select_Flag = 0;                                                                                    // 标志位置0
                MyFlag.PRONUM = MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1];                                                   // 第几扇区的程序
                My_I2C.WriteOneByte(Add_ProNum, MyFlag.PRONUM);                                                                     // 写
                MyDacai.SetTextValue(4, 15, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.Name); // 显示程序名称
                MyDacai.SetScreen(4);                                                                                               // 切换设置界面
            }
            for (int8_t i = 1; i <= MyRanseMsg.ProgNum; i++)
            {
                if (i != control_id)
                {
                    MyDacai.SetButtonValue(1, i, 0);
                }
            }
        }
        else // 弹起
        {
            MyRanseMsg.Prog_Index = 0; // 选择的程序编号
        }
    }
    else if (control_id == 81) // 查看程序详情程序界面当前控件值对应的程序
    {
        if (MyRanseMsg.Prog_Index > 0)
        {
            MyDacai.StepPage = 0; // 显示第一页步骤内容
            if (MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] == 0)
            {
                MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] = MyRanseMsg.Prog_Index;
            }
            MyRanseMsg.SHowStepList((MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1), MyDacai.StepPage, (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount));
            // 显示第一页
            // 先判断一下名字是否为空，空的话写'XX'
            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.Name[0] == 0xFF)
            {
                MyDacai.SetTextValue(14, 5, (uint8_t *)"XX");
            }
            else
            {
                MyDacai.SetTextValue(14, 5, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.Name);
            }
            MyDacai.SetScreen(14); // 切换界面程序步骤详情
        }
    }
    else if (control_id == 82) // 复制程序
    {
        if (!Modify_flag) // 没有程序运行
        {
            if (MyRanseMsg.Prog_Index > 0) // 如果选择了要复制的程序
            {
                // 复制程序就是添加程序
                if (MyRanseMsg.ProgNum < 20) // 判断程序数是否小于总程序数
                {
                    MyRanseMsg.ProgNum++;
                    // 先再读取一边选择的按键对应的程序扇区
                    MyRanseMsg.ProgUniRead(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);
                    for (MyDacai.Tempi = 0; MyDacai.Tempi < 20; MyDacai.Tempi++) // 循环20次
                    {
                        MyRanseMsg.ProgUniRead(MyDacai.Tempi);                      // 读取当前扇区的数据
                        if (MyRanseMsg.MyProg[MyDacai.Tempi].ProgData.IDVlaue > 21) // 读取当前程序的ID大于21则表示本扇区为空扇区
                        {
                            // 空的就要
                            memcpy(MyRanseMsg.MyProg[MyDacai.Tempi].U8Data, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].U8Data, sizeof(MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].U8Data));
                            MyRanseMsg.MyProg[MyDacai.Tempi].ProgData.IDVlaue = MyRanseMsg.ProgNum;
                            MyRanseMsg.ProgUniWrite(MyDacai.Tempi);
                            // 刷新程序列表
                            MyRanseMsg.DacaiprogRead();
                            MyDacai.SetScreen(1); // 显示
                            break;
                        }
                    }
                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum, 1);      // 按键
                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 20, 1); // 程序名
                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 40, 1); // 步数
                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 60, 1); // 时间
                }
            }
        }
    }

    else if (control_id == 83) // 添加程序
    {
        if (!Modify_flag) // 没有程序运行
        {
            // 添加程序，ID值是看20个扇区中那个空着，ID值就是多少
            if (MyRanseMsg.ProgNum < 20)
            {
                MyRanseMsg.ProgNum++;
                for (uint8_t i = 0; i < 20; i++) // 循环20次
                {
                    MyRanseMsg.ProgUniRead(i);                      // 读取当前扇区的数据
                    if (MyRanseMsg.MyProg[i].ProgData.IDVlaue > 21) // 读取当前程序的ID大于21则表示本扇区为空扇区
                    {
                        MyRanseMsg.ProgButton[MyRanseMsg.ProgNum - 1] = i + 1;                                         // 按键代表的第几扇区
                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.ProgNum - 1] - 1].ProgData.IDVlaue = i + 1; // 选择程序的ID
                        break;
                    }
                }
                MyDacai.SetTextValue(1, 20 + MyRanseMsg.ProgNum, (uint8_t *)"Please Set"); // 程序名称
                MyDacai.SetTextValue(1, 40 + MyRanseMsg.ProgNum, (uint8_t *)"   ");        // 步骤数目
                MyDacai.SetTextValue(1, 60 + MyRanseMsg.ProgNum, (uint8_t *)"   ");        // 步骤总时间
                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum, 1);                      // 按键
                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 20, 1);                 // 程序名
                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 40, 1);                 // 步数
                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 60, 1);                 // 时间
            }
        }
    }
    else if (control_id == 84) // 删除程序
    {
        if (!Modify_flag) // 没有程序运行
        {
            static uint32_t last_tick = 0;   // 上次点击时刻(ms)

            uint32_t now = HAL_GetTick();

            if (MyDacai.DeleProg > 0 && (now - last_tick) > 1000)
            {
                MyDacai.DeleProg = 0;
            }
            last_tick = now;                 // 记录本次点击时刻

            if (MyDacai.DeleProg < 1)
            {
                MyDacai.DeleProg++;
            }
            else
            {
                if (MyRanseMsg.Prog_Index > 0)
                {
                    MyDacai.DeleProg = 0;
                    MyDacai.SetTextValue(1, 20 + MyRanseMsg.Prog_Index, (uint8_t *)"请设置");
                    MyDacai.SetTextValue(1, 40 + MyRanseMsg.Prog_Index, (uint8_t *)"   ");
                    MyDacai.SetTextValue(1, 60 + MyRanseMsg.Prog_Index, (uint8_t *)"   ");
                    MyDacai.SetButtonValue(1, MyRanseMsg.Prog_Index, 0);

                    My_Flash.W25QXX_Erase_Sector(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);

                    MyRanseMsg.DacaiprogRead();
                    MyRanseMsg.Prog_Index = 0;
                }
            }
        }
    }
    else if (control_id == 89) // 程序界面
    {
        Pag_Num = 1;
        MyDacai.DeleProg = 0;
    }
    else if (control_id == 85) // 监控界面
    {
        Pag_Num = 2;
        MyDacai.DeleProg = 0;
    }
    else if (control_id == 86) // 运行界面
    {
        Pag_Num = 3;
        MyDacai.DeleProg = 0;
    }
    else if (control_id == 87) // 设置界面
    {
        Pag_Num = 4;
        MyDacai.DeleProg = 0;
    }
    else if (control_id == 88) // 历史界面
    {
        MyDacai.DataList_clear(5, 5);
        MyFengWok.Read_History(13); // 读取第一页的历史记录 默认先读取13条信息
        MyDacai.SetControlVisiable(5, 6, 0);
        Pag_Num = 5;
        MyDacai.DeleProg = 0;
    }
}
