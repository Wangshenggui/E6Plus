/* 试剂名称创建弹窗 */
#include "ReagentScreen.h"

void ReagentScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 7)     //返回
                    {
                        MyDacai.SetScreen(2);     //返回到监控界面
                        MyDacai.ClickRegListFlag = false;
                    }
                    else if (control_id == 6)    //更换试剂
                    {
                        if (MyDacai.ClickRegListFlag)
                            strcpy((char*)MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Name, (char*)MyRanseMsg.MyReagName.ReagName[MyDacai.SelectStep + MyDacai.ReagNumPage * 14].Name);
                        //更换试剂就将试剂使用次数清空
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].NowUseP = 0;
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date[0] = D_Year;
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date[1] = D_Month;
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date[2] = D_Day;
                        //将缸位信息重新存储一边到Flash
                        //储存Flash扇区 将缸位试剂信息存到了21扇区
                        My_Flash.W25QXX_Write(MyRanseMsg.MyGang.U8Data, 21 * 4096, 550);
                        MyRanseMsg.Net_GangData(Produc_WLUser, Produc_N, FengP_AllNum);    //第一次配置网络发送缸位数据   设备编号 
                        //更新试剂缸位信息
                        MyRanseMsg.ReadGang_data();
                        MyDacai.ClickRegListFlag = false;
                        MyDacai.SetScreen(2);     //返回到监控界面
                    }
                    else if (control_id == 8)   //添加
                    {
                        //将选择的试剂添加插入
                        if (MyData.ReagNameNum > ReagNum)
                        {
                            MyData.ReagNameNum = 0;
                        }
                        //当前的数据插入在选中行中，原来的数据后移
                        if (MyData.ReagNameNum < ReagNum)
                        {
                            if (MyData.ReagNameNum >= (MyDacai.SelectStep + MyDacai.ReagNumPage * 14 + 1))
                            {
                                for (MyDacai.Tempi = 0; MyDacai.Tempi < (MyData.ReagNameNum - (MyDacai.SelectStep + MyDacai.ReagNumPage * 14)); MyDacai.Tempi++)
                                {
                                    strcpy((char*)MyRanseMsg.MyReagName.ReagName[MyData.ReagNameNum - MyDacai.Tempi].Name, (char*)MyRanseMsg.MyReagName.ReagName[MyData.ReagNameNum - MyDacai.Tempi - 1].Name);
                                }
                                strcpy((char*)MyRanseMsg.MyReagName.ReagName[MyDacai.SelectStep + MyDacai.ReagNumPage * 14].Name, (char*)MyDacai.ReagName); //当前试剂
                            }
                            else
                            {
                                MyDacai.Tempi = 0;
                                strcpy((char*)MyRanseMsg.MyReagName.ReagName[MyData.ReagNameNum].Name, (char*)MyDacai.ReagName); //当前试剂
                            }
                            //试剂列表数量++
                            MyData.ReagNameNum++;
                            My_I2C.WriteTwoByte(Add_ReagNameNum, MyData.ReagNameNum);//写试剂名数量
                            My_Flash.W25QXX_Write(MyRanseMsg.MyReagName.U8Data, 22 * 4096, 1200);
                            MyRanseMsg.DacaiReagNameRead();  //读取22扇区的试剂名
                            My_BEEP.Blink(5, 8, 1);   //提示一下
                        }
                    }
                    else if (control_id == 10) //删除
                    {
                        //将选择的试剂清空
                        if (MyData.ReagNameNum > ReagNum)
                        {
                            MyData.ReagNameNum = 0;
                        }
                        for (MyDacai.Tempi = MyDacai.SelectStep + MyDacai.ReagNumPage * 14; MyDacai.Tempi < (MyData.ReagNameNum - 1); MyDacai.Tempi++)
                        {
                            strcpy((char*)MyRanseMsg.MyReagName.ReagName[MyDacai.Tempi].Name, (char*)MyRanseMsg.MyReagName.ReagName[MyDacai.Tempi + 1].Name);
                        }
                        //试剂列表数量--
                        MyData.ReagNameNum--;
                        My_I2C.WriteTwoByte(Add_ReagNameNum, MyData.ReagNameNum);//写试剂名数量
                        My_Flash.W25QXX_Write(MyRanseMsg.MyReagName.U8Data, 22 * 4096, 1200);
                        MyRanseMsg.DacaiReagNameRead();  //读取22扇区的试剂名
                        My_BEEP.Blink(5, 8, 1);   //提示一下
                    }
                    else if (control_id == 11) //上一页
                    {
                        if ((MyData.ReagNameNum > 0) && (MyData.ReagNameNum < ReagNum))
                        {//有试剂才显示
                            if (MyDacai.ReagNumPage > 0)
                            {
                                MyDacai.ReagNumPage--;
                                MyRanseMsg.SHowReagNameList(MyDacai.ReagNumPage, MyData.ReagNameNum);
                            }
                            else
                            {
                                MyDacai.ReagNumPage = 0;
                            }
                        }
                    }
                    else if (control_id == 12) //下一页
                    {
                        if ((MyData.ReagNameNum > 0) && (MyData.ReagNameNum < ReagNum))
                        {//有试剂才显示
                            if (MyData.ReagNameNum > (MyDacai.ReagNumPage * 16))
                            {
                                MyDacai.ReagNumPage++;
                                if (MyDacai.ReagNumPage > 6)
                                {
                                    MyDacai.ReagNumPage = 6;
                                }
                                MyRanseMsg.SHowReagNameList(MyDacai.ReagNumPage, MyData.ReagNameNum);
                            }
                        }
                    }
                    else if ((control_id >= 33) && (control_id <= 46))    //选中的试剂列表的行号
                    {
                        MyDacai.SelectStep = control_id - 33;
                        if (MyDacai.SelectStep > 13)
                        {
                            MyDacai.SelectStep = 0;
                        }
                        //判断试剂名数小于总的试剂名数
                        if (MyData.ReagNameNum < ReagNum)
                        {
                            //判断一下选择的试剂位置和总步数位置
                            if ((MyDacai.SelectStep + MyDacai.ReagNumPage * 14) < MyData.ReagNameNum)   //小于总的试剂名数
                            {
                                MyDacai.SetTextValue(16, 15, MyRanseMsg.MyReagName.ReagName[MyDacai.SelectStep + MyDacai.ReagNumPage * 14].Name);    //当前步骤试剂名
                                MyDacai.SetTextValue(16, 9, MyRanseMsg.MyReagName.ReagName[MyDacai.SelectStep + MyDacai.ReagNumPage * 14].Name);    //当前步骤试剂名
                                MyDacai.ClickRegListFlag = true;
                            }
                            else
                            {
                                MyDacai.SetTextValue(16, 15, (uint8_t*)" ");    //当前步骤试剂名
                                MyDacai.SetTextValue(16, 9, (uint8_t*)" ");    //当前步骤试剂名
                            }
                        }
                    }
                    else if (control_id == 8)     //试剂列表添加
                    {

                    }
                    else if (control_id == 10)     //试剂列表删除
                    {

                    }
}

