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
        MyRanseMsg.Step = 1;
        MyRanseMsg.Creat_Ranse();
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
        // 回吸
        // PlungerPump_Stop(&plungerPump_struct);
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
        //								 if(Dj_IN)                    //判断点胶针是否放上
        //									 {
        //										if(!MyDly.PQDLY)
        //										{
        //											MyDly.PQDLY=1;
        //										}
        //										//PENJAO(0);          //开始喷胶
        //										My_BEEP.Blink(5,12,2);//提示一下
        //										MyDacai.SetButtonValue(2,135,1);//按键按下
        //									}
    }
    else if (control_id == 129) // 取架子
    {
        // if (JiaQ_IN)
        // {
        //     if (((!CarRanZhan) && (!CarZhan)))
        //     {
        //         if ((MyWork.FLG_Cha_WOK != 1) && (Fengpian_State == 3))    //叉子不在水平位置
        //         {
        //             //小车使能
        //             CAR_EN_CTRL(1);
        //             CUGANG_DENG(1);
        //             MyDacai.AnimationPlayFrame(18, 12, 1);     //
        //             MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息
        //             CarRanZhan = 0;
        //             Feng_Paused = 0;          //开始
        //             Fengpian_State = 0;         //封片状态置零，叉子到水平位置
        //             if (Modify_flag == 0)  //没有任务
        //             {
        //                 My485_uart6.Light(0x03);            //蓝灯
        //             }
        //             else
        //             {
        //                 My485_uart6.Light(0x02);            //绿灯
        //             }
        //         }
        //         else
        //         {
        //             CAR_EN_CTRL(1);
        //             CUGANG_DENG(1);
        //             MyDacai.AnimationPlayFrame(18, 12, 1);     //
        //             MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息
        //             //CarRanZhan=0;
        //             Feng_Paused = 0;          //开始
        //             WarningFlag = WarningFlag & 0x01;      //将封片完成报警清空
        //             if (Modify_flag == 0)  //没有任务
        //             {
        //                 My485_uart6.Light(0x03);            //蓝灯
        //             }
        //             else
        //             {
        //                 My485_uart6.Light(0x02);            //绿灯
        //             }
        //         }
        //         if (JiaZiFlag)
        //         {
        //             MyDacai.SetScreen(2);//返回监控界面
        //             JiaZiFlag = 0;
        //         }
        //     }
        // }
        // else  //取架检测位置有信号
        // {
        //     JiaZiFlag = 1;
        //     MyDacai.SetScreen(21);//提示界面
        // }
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
    else if (control_id == 131) // 染色取架   先找出出缸的位置   出缸位置 占用的自己占用的都清空
    {
        for (uint8_t i = 0; i < 19; i++) // 循环28个缸
        {
            if (!strcmp((char *)MyRanseMsg.MyGang.GangData[i].Name, (char *)"出缸")) // 是出缸
            {
                if (MyZhan[i].Zhan || MyZhan[i].InUse)
                {
                    if (i == 17 || i == 18) // 是出缸
                    {
                        if (!JIAZI1_IN)
                        {
                            MyDacai.SetScreen(21); // 切换到取架提示
                            // 出缸在内
                            if (!CHUGANG_IN)
                            {
                                // 弹出出缸
                                SetOutVat_State(IOV_STATE_START);
                            }
                            break;
                        }
                        if (!JIAZI2_IN)
                        {
                            MyDacai.SetScreen(21); // 切换到取架提示
                            // 出缸在内
                            if (!CHUGANG_IN)
                            {
                                // 弹出出缸
                                SetOutVat_State(IOV_STATE_START);
                            }
                            break;
                        }
                        MyZhan[i].Zhan = 0; // 占用清空
                        MyZhan[i].InUse = 0;
                        MyDacai.AnimationPlayFrame(2, 1 + i, 0);          // 背景清空
                        MyDacai.SetTextValue(2, 57 + i, (uint8_t *)"  "); // 文字清空
                        WarningFlag = WarningFlag & 0x01;                 // 将封片完成报警清空
                        if (Modify_flag == 0)                             // 没有任务
                        {
                            My485_uart6.Light(0x03); // 蓝灯
                        }
                        else
                        {
                            My485_uart6.Light(0x02); // 绿灯
                        }
                    }
                }
            }
        }
    }

    else if (control_id == 96)
    {
        // 吸胶
        PlungerPump_Fill(&plungerPump_struct, PPumpSourceRESIN, 5000);
    }
    else if (control_id == 97)
    {
        // 复位，排出
        PlungerPump_Dispense(&plungerPump_struct, 5000);
    }
    else if (control_id == 98)
    {
        // 停止
        PlungerPump_Stop(&plungerPump_struct);
    }
}
