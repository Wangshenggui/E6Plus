/* 步骤设置弹窗 */
#include "StepSettingScreen.h"

void StepSettingScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 6)    //插入
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > StepALL)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount = 0;
                            }
                            //当前的数据插入在选中行中，原来的数据后移
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount < StepALL)
                            {
                                if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount >= (MyDacai.SelectStep + MyDacai.StepPage * 16 + 1))
                                {
                                    for (MyDacai.Tempi = 0; MyDacai.Tempi < (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - MyDacai.SelectStep - MyDacai.StepPage * 16); MyDacai.Tempi++)
                                    {
                                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - MyDacai.Tempi] = \
                                            MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - MyDacai.Tempi - 1];
                                        //自身ID++
                                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - MyDacai.Tempi].StepID++;
                                    }
                                    MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyDacai.SelectStep + MyDacai.StepPage * 16] = MyDacai.TempStr;//当前数据
                                }
                                else
                                {
                                    MyDacai.Tempi = 0;
                                    MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount] = MyDacai.TempStr;//当前数据
                                }
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount++;
                                //刷新一下当前页面数据
                                if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount <= 16)
                                {
                                    MyDacai.StepPage = 0;
                                }
                                else if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount <= 32)
                                {
                                    MyDacai.StepPage = 1;
                                }
                                else
                                {
                                    MyDacai.StepPage = 2;
                                }
                                MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, MyDacai.StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
                                MyDacai.SetScreen(14);//程序步骤详情
                                My_BEEP.Blink(5, 8, 1);   //提示一下	
                            }
                            else
                            {
                                My_BEEP.Blink(5, 8, 3);   //提示一下	
                            }
                        }
                    }
                    else if (control_id == 7)   //修改
                    {
                        if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > StepALL)
                        {
                            MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount = 0;
                        }
                        MyDacai.SetScreen(14);//程序步骤详情
                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyDacai.SelectStep + MyDacai.StepPage * 16] = MyDacai.TempStr;//当前数据
                        MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, MyDacai.StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);  //刷新一下
                        My_BEEP.Blink(5, 8, 1);   //提示一下
                    }
                    else if (control_id == 8) //删除
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > StepALL)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount = 0;
                            }
                            for (MyDacai.Tempi = MyDacai.SelectStep + MyDacai.StepPage * 16; MyDacai.Tempi < (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - 1); MyDacai.Tempi++)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyDacai.Tempi] = MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyDacai.Tempi + 1];
                                //自身ID--
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyDacai.Tempi].StepID--;
                            }
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > 0)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount--;
                            }
                            MyDacai.SetScreen(14);//程序步骤详情
                            //刷新一下当前页面数据
                            MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, MyDacai.StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
                            My_BEEP.Blink(5, 8, 1);   //提示一下	
                        }
                    }
                    else if (control_id == 9)  //返回
                    {
                        MyDacai.SetScreen(14);//程序步骤详情
                    }
                    else if (control_id == 5) //缸位选择
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            GangSeN = 1;
                            MyDacai.SetScreen(17);//缸位选择
                        }
                    }
}

