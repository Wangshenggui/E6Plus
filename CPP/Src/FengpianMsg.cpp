#include "FengpianMsg.h"
#include "features.h"
/**************************************************
*封片部分复位函数
************************************************/
void FengWork::MaiTaRest(void)
{
    static uint32_t tick = 0;
	//点胶针电机复位
    switch (MyRst.FLG_RST_DJZD)
    {
    case 1:      //查询电机角度
    {
        MOT[MOTMTDJ].AskMTAngle();
        MyRst.FLG_RST_DJZD++;
        break;
    }
    case 2:    //判断当前角度
    {
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            Rx_Count = 0;
            MOT[MOTMTDJ].SetMTMotFlag = 0;
            MyRst.FLG_RST_DJZD++;
        }
        else
        {
            MyRst.FLG_RST_DJZD = 1;       //重新查询编码器值
        }
        break;
    }
    case 3:     //点胶针电机去浸针位置
    {
        if ((MOT[MOTMTDJ].Code < 35000) && (MOT[MOTMTDJ].Code > 23000))     //处理异常情况1  在浸针位置本应该是负数读成正数
        {
            MOT[MOTMTDJ].MTSetMot(0xA6, 0x00, MyData.DJRST, 5000);
            MyData.MTSendTim = 1;
            MyRst.FLG_RST_DJZD++;
        }
        else if ((MOT[MOTMTDJ].Code > (-35000)) && (MOT[MOTMTDJ].Code < (-20000))) //处理异常情况2  开机在点胶位置本来是正数读成负数
        {
            MOT[MOTMTDJ].MTSetMot(0xA6, 0x01, MyData.DJRST, 35000);
            MyData.MTSendTim = 1;
            MyRst.FLG_RST_DJZD++;
        }
        else
        {
            MyRst.FLG_RST_DJZD = 7;//开机到浸针位                       //正常情况
        }
        break;
    }
    case 4:  //发生成功查询电机角度
    {
        if (MOT[MOTMTDJ].SetMTMotSucFlag)     //接收成功
        {
            MOT[MOTMTDJ].AskMTAngle();
            MyRst.FLG_RST_DJZD++;
            MyData.MTSendTim = 0;
        }
        else
        {
            MyRst.FLG_RST_DJZD = 3;       //重新配置点胶针电机动作
        }
        break;
    }
    case 5:
    {
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            if (((MOT[MOTMTDJ].Code - 36000) < (5000 + 1000)) && ((MOT[MOTMTDJ].Code - 36000) >= (5000 - 1000)))   //异常情况1
            {
                MyRst.FLG_RST_DJZD++;
                tick = HAL_GetTick();
                MAITA_POW(1); //开机点胶针断电
            }
            else if (((MOT[MOTMTDJ].Code + 36000) < (-1000 + 1000)) && ((MOT[MOTMTDJ].Code + 36000) >= (-1000 - 1000)))  //异常情况2
            {
                MyRst.FLG_RST_DJZD++;
                tick = HAL_GetTick();
                MAITA_POW(1); //开机点胶针断电
            }
            else
            {
                MOT[MOTMTDJ].AskMTAngle();
            }
        }
        else
        {
            MOT[MOTMTDJ].AskMTAngle();
            MyRst.FLG_RST_DJZD = 5;       //重新查询编码器值
        }
        break;
    }
    case 6:
    {
        static bool flag = false;
        if(HAL_GetTick() - tick >= 1000)
        {
            tick = HAL_GetTick();

            if(flag == false)
            {
                flag = true;
                MAITA_POW(0); //开机点胶针供电
            }
            else
            {
                flag = false;
                MyRst.FLG_RST_DJZD++;
            }
        }

        // MAITA_POW(1); //开机点胶针断电
        // delay_ms(1000);
        // MAITA_POW(0); //开机点胶针供电
        // delay_ms(1000);
        // MyRst.FLG_RST_DJZD++;
        break;
    }
    case 7:     //点胶针电机去浸针位置
    {
        MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJRST, MyData.DJJZW);//开机到浸针位
        MyData.MTSendTim = 1;
        MyRst.FLG_RST_DJZD++;
        break;
    }
    case 8:  //发生成功查询电机角度
    {
        if (MOT[MOTMTDJ].SetMTMotSucFlag)     //接收成功
        {
            MOT[MOTMTDJ].AskMTAngle();
            MyRst.FLG_RST_DJZD++;
            MyData.MTSendTim = 0;
        }
        else
        {
            MyRst.FLG_RST_DJZD = 7;       //重新配置点胶针电机动作
        }
        break;
    }
    case 9:
    {
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            if ((MOT[MOTMTDJ].Code < (MyData.DJJZW + 1000)) && (MOT[MOTMTDJ].Code >= (MyData.DJJZW - 1000)))
            {
                MyRst.FLG_RST_DJZD = 0x80;
            }
            else
            {
                MyRst.FLG_RST_DJZD = 7;       //
            }
        }
        else
        {
            MOT[MOTMTDJ].AskMTAngle();
            MyRst.FLG_RST_DJZD = 9;       //重新查询编码器值
        }
        break;
    }
    default: break;
    }
	return;
}
//	
//    switch (MyRst.FLG_RST_FALL)
//    {
//    case 1:                    //启动全部复位
//    {
//        BILI(1);                //比例阀供电开启
//        //PENJAO(1);              //喷胶电磁阀关闭
//        PenjiaoFlag = 0;            //喷胶标志位
//        Kaogang(0);             //烤缸关
//        ZHENKONG_MOTO(1);             //吸盘气泵
//        XP_B(1);              //吸盘B关
//        XP_A(1);              //吸盘A关
//        MyDly.PQDLY = 0;
//        MOT[MOTOYP].SetEndCheck(0);//设置不检测限位 压片电机
//        MyRst.FLG_RST_CARD = 1;  //小车电机复位 
//        MyRst.FLG_RST_TPD = 1;   //推片电机复位
//        MyRst.FLG_RST_XPD = 1;   //吸片电机复位
//        MyRst.FLG_RST_YPD = 1;   //压片电机复位
//        MyRst.FLG_RST_CZD = 1;   //叉子电机复位
//        MyRst.FLG_RST_SSD = 1;   //升降电机复位
//        MyRst.FLG_RST_DJZD = 1;  //点胶针电机复位
//		MyRst.FLG_RST_JG = 1;
//        MyRst.FLG_RST_FALL = 2;  //下一步
//        break;
//    }
//    case 2:
//    {
//        if (sendFlag == 1)
//        {
//            MyDacai.SetTextValue(0, 3, (uint8_t*)"升降电机复位...");//
//            sendFlag = 2;
//        }
//        if (MyRst.FLG_RST_SSD & 0x80)   //升降电机
//        {
//            if (sendFlag == 2)
//            {
//                MyDacai.SetTextValue(0, 3, (uint8_t*)"叉子电机复位...");//
//                sendFlag = 3;
//            }
//            if (MyRst.FLG_RST_CZD & 0x80)   //叉子电机
//            {
//                if (sendFlag == 3)
//                {
//                    MyDacai.SetTextValue(0, 3, (uint8_t*)"推片电机复位...");//
//                    sendFlag = 4;
//                }
//                if (MyRst.FLG_RST_TPD & 0x80)    //推片电机
//                {
//                    if (sendFlag == 4)
//                    {
//                        MyDacai.SetTextValue(0, 3, (uint8_t*)"压片电机复位...");//
//                        sendFlag = 5;
//                    }
//                    if (MyRst.FLG_RST_YPD & 0x80)    //压片电机
//                    {
//                        if (sendFlag == 5)
//                        {
//                            MyDacai.SetTextValue(0, 3, (uint8_t*)"吸片电机复位...");//
//                            sendFlag = 6;
//                        }
//                        if(MyRst.FLG_RST_XPD&0x80)    //吸片电机
//						{
//							if(sendFlag==6)
//							{
//								MyDacai.SetTextValue(0,3,(uint8_t *)"小车电机复位...");//
//								sendFlag=7;
//							}
//							if(MyRst.FLG_RST_CARD&0x80)   //小车也到位运行完成
//							{
//								if(sendFlag==7)
//								{
//									MyDacai.SetTextValue(0,3,(uint8_t *)"存储工位电机复位...");//
//									sendFlag=8;
//								}
//								if(MyRst.FLG_RST_JG&0x80)   //进缸复位
//								{
//									if(sendFlag==8)
//									{
//										MyDacai.SetTextValue(0,3,(uint8_t *)"点胶针电机复位...");//
//										sendFlag=9;
//									}
//								}
//								if(MyRst.FLG_RST_DJZD&0x80)   //小车也到位运行完成
//								{
//									MyRst.FLG_RST_FALL=0x80;
//									delay_ms(200);               //等待屏幕稳定
//								}
//						  }
//					   }
//                    }
//                }
//            }
//        }
//        break;
//    }
//    default: break;
//    }
//    //推片复位
//    switch (MyRst.FLG_RST_TPD)
//    {
//    case 1:    //推片电机最大位置复位
//    {
//        if (MyRst.FLG_RST_YPD & 0x80)    //压片复位    
//        {
//            MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST + 20, 3);//开机复位
//            MyRst.FLG_RST_TPD++;                   //下一步				
//        }
//        break;
//    }
//    case 2:  //判断状态	
//    {
//        if (!MOT[MOTOTP].Get_States())//运动完成
//        {
//            if (!MOT[MOTOTP].Rst_Read())   //推片电机到复位点  再往前走300步脱离复位点
//            {
//                MOT[MOTOTP].Ctrl_Set(300, MyData.TPRST, 3);//开机复位
//                MyRst.FLG_RST_TPD++;
//            }
//            else
//            {
//                MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST + 20, 3);//开机复位
//            }
//        }
//        break;
//    }
//    case 3:  //询问当前状态
//    {
//        if (!MOT[MOTOTP].Get_States())//运动完成
//        {
//            MOT[MOTOTP].Ctrl_Set(-300, MyData.TPRST, 3);//开机复位
//            MyRst.FLG_RST_TPD++;
//        }
//        break;
//    }
//    case 4:
//    {
//        if (!MOT[MOTOTP].Get_States())//运动完成
//        {
//            if (!MOT[MOTOTP].Rst_Read())   //如果限位了   结束复位完成
//            {
//                MOT[MOTOTP].Set_Position(0);
//                MyRst.FLG_RST_TPD = 0x80;
//            }
//            else    //没有收到限位信号
//            {
//                MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    default: break;
//    }
//    //吸片复位
//    switch (MyRst.FLG_RST_XPD)
//    {
//    case 1:        //先确保压片电机处于复位状态
//    {
//        if (MyRst.FLG_RST_YPD & 0x80)    //确定推片电机复位了
//        {
//            MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片电机复位
//            MyRst.FLG_RST_XPD++;
//        }
//        break;
//    }
//    case 2:   //读取状态
//    {
//        if (!MOT[MOTOXP].Get_States())//运动完成
//        {
//            if (!MOT[MOTOXP].Rst_Read())    //如果限位了
//            {
//                MOT[MOTOXP].Ctrl_Set(100, MyData.XPRST, 3);//开机复位
//                MyRst.FLG_RST_XPD++;
//            }
//            else     //没有限制位置
//            {
//                MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    case 3:     //判断状态
//    {
//        if (!MOT[MOTOXP].Get_States())//运动完成
//        {
//            MOT[MOTOXP].Ctrl_Set(-100, MyData.XPRST, 3);//开机复位
//            MyRst.FLG_RST_XPD++;
//        }
//        break;
//    }
//    case 4:         //判断复位信号
//    {
//        if (!MOT[MOTOXP].Get_States())//运动完成
//        {
//            if (!MOT[MOTOXP].Rst_Read())    //如果限位了
//            {
//                MOT[MOTOXP].Set_Position(0);
//                MyRst.FLG_RST_XPD = 0x80;
//            }
//            else     //没有限制位置
//            {
//                MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    default: break;
//    }
//    //压片电机复位
//    switch (MyRst.FLG_RST_YPD)
//    {
//    case 1:     //压片电机先复位
//    {
//        if (MyRst.FLG_RST_CZD & 0x80)//确保叉子电机复位了
//        {
//            MOT[MOTOYP].Ctrl_Set(-MyData.YPEND, MyData.YPRST, 3);//吸片电机复位
//            MyRst.FLG_RST_YPD++;
//        }
//        break;
//    }
//    case 2:  //判断状态
//    {
//        if (!MOT[MOTOYP].Get_States())//运动完成
//        {
//            if (!MOT[MOTOYP].Rst_Read())    //如果限位了
//            {
//                MOT[MOTOYP].Ctrl_Set(200, MyData.YPRST, 3);//开机复位
//                MyRst.FLG_RST_YPD++;
//            }
//            else     //没有限制位置
//            {
//                MOT[MOTOYP].Ctrl_Set(-MyData.YPEND, MyData.YPRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    case 3:  //复位完成后再脱离一下复位传感器		
//    {
//        if (!MOT[MOTOYP].Get_States())//运动完成
//        {
//            MOT[MOTOYP].Ctrl_Set(-200, MyData.YPRST, 3);//开机复位
//            MyRst.FLG_RST_YPD++;
//        }
//        break;
//    }
//    case 4:    //询问当前状态
//    {
//        if (!MOT[MOTOYP].Get_States())//运动完成
//        {
//            if (!MOT[MOTOYP].Rst_Read())    //如果限位了
//            {
//                MOT[MOTOYP].Set_Position(0);
//                MyRst.FLG_RST_YPD = 0x80;
//            }
//            else     //没有限制位置
//            {
//                MOT[MOTOYP].Ctrl_Set(-MyData.YPEND, MyData.YPRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    default: break;
//    }
//    //升降复位
//    switch (MyRst.FLG_RST_SSD)
//    {
//    case 1:    //升降复位
//    {
//        MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);//开机复位
//        MyRst.FLG_RST_SSD++;
//        break;
//    }
//    case 2:    //判断状态
//    {
//        if (!MOT[MOTOSJ].Get_States())//运动完成
//        {
//            if (!MOT[MOTOSJ].Rst_Read())    //如果限位了
//            {
//                MOT[MOTOSJ].Ctrl_Set(200, MyData.SJRST, 3);//开机复位
//                MyRst.FLG_RST_SSD++;
//            }
//            else     //没有限制位置
//            {
//                MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    case 3:   //复位完成后再脱离一下复位传感器
//    {
//        if (!MOT[MOTOSJ].Get_States())//运动完成
//        {
//            MOT[MOTOSJ].Ctrl_Set(-200, MyData.SJRST, 3);//开机复位
//            MyRst.FLG_RST_SSD++;
//        }
//        break;
//    }
//    case 4:   ///询问当前状态
//    {
//        if (!MOT[MOTOSJ].Get_States())//运动完成
//        {
//            if (!MOT[MOTOSJ].Rst_Read())    //如果限位了
//            {
//                MOT[MOTOSJ].Set_Position(0);
//                MyRst.FLG_RST_SSD = 0x80;
//            }
//            else     //没有限制位置
//            {
//                MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    default: break;
//    }
//    //叉子复位
//    switch (MyRst.FLG_RST_CZD)
//    {
//    case 1:
//    {
//        if (MyRst.FLG_RST_SSD == 0x80)    //确保升降电机复位了  
//        {
//            MOT[MOTOCZ].Ctrl_Set(-MyData.CZEND, MyData.CZRST, 3);//开机复位
//            MyRst.FLG_RST_CZD++;                   //下一步		
//        }
//        break;
//    }
//    case 2:   //判断状态
//    {
//        if (!MOT[MOTOCZ].Get_States())//运动完成
//        {
//            if (!MOT[MOTOCZ].Rst_Read())   //如果限位了，再往前走300步脱离复位点
//            {
//                MOT[MOTOCZ].Ctrl_Set(300, MyData.CZRST, 3);//开机复位
//                MyRst.FLG_RST_CZD++;
//            }
//            else    //没有收到限位信号
//            {
//                MOT[MOTOCZ].Ctrl_Set(-MyData.CZEND, MyData.CZRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    case 3:   //询问当前状态
//    {
//        if (!MOT[MOTOCZ].Get_States())//运动完成
//        {
//            MOT[MOTOCZ].Ctrl_Set(-300, MyData.CZRST, 3);//开机复位
//            MyRst.FLG_RST_CZD++;
//        }
//        break;
//    }
//    case 4:   //复位完成
//    {
//        if (!MOT[MOTOCZ].Get_States())//运动完成
//        {
//            if (!MOT[MOTOCZ].Rst_Read())   //如果限位了   结束复位完成
//            {
//                MOT[MOTOCZ].Set_Position(0);
//                MOT[MOTOCZ].Ctrl_Set(MyData.CZEND - MOT[MOTOCZ].Get_Position(), MyData.CZSPD, 3);//到水平位置
//                MyRst.FLG_RST_CZD = 0x80;
//            }
//            else    //没有收到限位信号
//            {
//                MOT[MOTOCZ].Ctrl_Set(-MyData.CZEND, MyData.CZRST, 3);//开机复位
//            }
//        }
//        break;
//    }
//    default: break;
//    }
//    //小车复位
//    switch (MyRst.FLG_RST_CARD)
//    {
//    case 1:
//    {
//        MOT[MOTOCar].SetEndCheck(1);     //使能小车终点检测
//        MOT[MOTOCar].Ctrl_Set(-MyData.CAREND, MyData.CARSPD, 3);//开机复位
//        MyRst.FLG_RST_CARD++;                   //下一步							
//        break;
//    }
//    case 2:   //判断状态
//    {
//        if (!MOT[MOTOCar].Get_States())//运动完成
//        {
//            if (!MOT[MOTOCar].Rst_Read())   //复位完成后，放放架子的等待位置
//            {
//                MOT[MOTOCar].Ctrl_Set(MyData.CAREND, MyData.CARRST, 3);
//                MyRst.FLG_RST_CARD++;
//            }
//            else    //没有收到限位信号
//            {
//                MOT[MOTOCar].Ctrl_Set(-MyData.CAREND, MyData.CARSPD, 3);//开机复位
//            }
//        }
//        break;
//    }
//    case 3:   //获取状态
//    {
//        if (!MOT[MOTOCar].Get_States())//运动完成
//        {
//            if (!MOT[MOTOCar].End_Read())   //小车到终点位置
//            {
//                Fengpian_State = 1;             //小车到位
//                MyWork.FLG_Cha_WOK = 1;          //达到水平位置
//                CarZhan = 0;
//                MyZhan[0].Zhan = 0;            //叉子位置被占用
//                MyZhan[0].InUse = 0;            //叉子位置自占用
//                MyDacai.SetTextValue(2, 98, (uint8_t*)"  ");
//                MyRst.FLG_RST_CARD = 0x80;      //运行完成	
//            }
//            else    //没有收到终点信号
//            {
//                MOT[MOTOCar].ChackFlag = CHACK;
//                MOT[MOTOCar].Ctrl_Set(MyData.CAREND, MyData.CARRST, 3);
//            }
//        }
//        break;
//    }
//    default: break;
//    }
//	//进缸电机复位
//  switch(MyRst.FLG_RST_JG)
//    {
//      case 1:    //存储工位复位
//        {
//          MOT[MOTOJG].Ctrl_Set(-MyData.CCQHRD,MyData.CCQHRS,3);//存储工位复位
//          MyRst.FLG_RST_JG++;
//          break;					
//        }
//      case 2:    //判断状态
//        {
//					if(!MOT[MOTOJG].Get_States())//运动完成
//					{
//						if(!MOT[MOTOJG].Rst_Read())   //复位完成后，放放架子的等待位置
//						{
//							MOT[MOTOJG].Ctrl_Set(500,MyData.CCQHRS,3);//脱离复位开关
//							MyRst.FLG_RST_JG++;
//						}
//						else    //没有收到限位信号
//						{
//							MOT[MOTOJG].Ctrl_Set(-MyData.CCQHRD,MyData.CCQHRS,3);//进缸复位
//						}
//					}
//					break;
//        }
//      case 3:  //获取状态	
//        {
//					if(!MOT[MOTOJG].Get_States())//运动完成
//					{
//						MOT[MOTOJG].Ctrl_Set(-500,MyData.CCQHRS,3);//再次复位
//						MyRst.FLG_RST_JG++;
//					}
//					break;
//        }	
//			case 4:    //判断状态
//        {
//					if(!MOT[MOTOJG].Get_States())//运动完成
//					{
//						if(!MOT[MOTOJG].Rst_Read())   //复位完成后，放放架子的等待位置
//						{
//              MyRst.FLG_RST_JG=0x80;
//						}
//						else    //没有收到限位信号
//						{
//							MOT[MOTOJG].Ctrl_Set(-500,MyData.CCQHRS,3);//再次复位
//						}
//					}
//					break;
//        }
//        default:break;
//      }
//		
//    //点胶针电机复位
//    switch (MyRst.FLG_RST_DJZD)
//    {
//    case 1:      //查询电机角度
//    {
//        MOT[MOTMTDJ].AskMTAngle();
//        MyRst.FLG_RST_DJZD++;
//        break;
//    }
//    case 2:    //判断当前角度
//    {
//        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
//        {
//            Rx_Count = 0;
//            MOT[MOTMTDJ].SetMTMotFlag = 0;
//            MyRst.FLG_RST_DJZD++;
//        }
//        else
//        {
//            MyRst.FLG_RST_DJZD = 1;       //重新查询编码器值
//        }
//        break;
//    }
//    case 3:     //点胶针电机去浸针位置
//    {
//        if ((MOT[MOTMTDJ].Code < 35000) && (MOT[MOTMTDJ].Code > 23000))     //处理异常情况1  在浸针位置本应该是负数读成正数
//        {
//            MOT[MOTMTDJ].MTSetMot(0xA6, 0x00, MyData.DJRST, 5000);
//            MyData.MTSendTim = 1;
//            MyRst.FLG_RST_DJZD++;
//        }
//        else if ((MOT[MOTMTDJ].Code > (-35000)) && (MOT[MOTMTDJ].Code < (-20000))) //处理异常情况2  开机在点胶位置本来是正数读成负数
//        {
//            MOT[MOTMTDJ].MTSetMot(0xA6, 0x01, MyData.DJRST, 35000);
//            MyData.MTSendTim = 1;
//            MyRst.FLG_RST_DJZD++;
//        }
//        else
//        {
//            MyRst.FLG_RST_DJZD = 7;//开机到浸针位                       //正常情况
//        }
//        break;
//    }
//    case 4:  //发生成功查询电机角度
//    {
//        if (MOT[MOTMTDJ].SetMTMotSucFlag)     //接收成功
//        {
//            MOT[MOTMTDJ].AskMTAngle();
//            MyRst.FLG_RST_DJZD++;
//            MyData.MTSendTim = 0;
//        }
//        else
//        {
//            MyRst.FLG_RST_DJZD = 3;       //重新配置点胶针电机动作
//        }
//        break;
//    }
//    case 5:
//    {
//        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
//        {
//            if (((MOT[MOTMTDJ].Code - 36000) < (5000 + 1000)) && ((MOT[MOTMTDJ].Code - 36000) >= (5000 - 1000)))   //异常情况1
//            {
//                MyRst.FLG_RST_DJZD++;
//            }
//            else if (((MOT[MOTMTDJ].Code + 36000) < (-1000 + 1000)) && ((MOT[MOTMTDJ].Code + 36000) >= (-1000 - 1000)))  //异常情况2
//            {
//                MyRst.FLG_RST_DJZD++;
//            }
//            else
//            {
//                MOT[MOTMTDJ].AskMTAngle();
//            }
//        }
//        else
//        {
//            MOT[MOTMTDJ].AskMTAngle();
//            MyRst.FLG_RST_DJZD = 5;       //重新查询编码器值
//        }
//        break;
//    }
//    case 6:
//    {
//        MAITA_POW(1); //开机点胶针断电
//        delay_ms(1000);
//        MAITA_POW(0); //开机点胶针供电
//        delay_ms(1000);
//        MyRst.FLG_RST_DJZD++;
//        break;
//    }
//    case 7:     //点胶针电机去浸针位置
//    {
//        MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJRST, MyData.DJJZW);//开机到浸针位
//        MyData.MTSendTim = 1;
//        MyRst.FLG_RST_DJZD++;
//        break;
//    }
//    case 8:  //发生成功查询电机角度
//    {
//        if (MOT[MOTMTDJ].SetMTMotSucFlag)     //接收成功
//        {
//            MOT[MOTMTDJ].AskMTAngle();
//            MyRst.FLG_RST_DJZD++;
//            MyData.MTSendTim = 0;
//        }
//        else
//        {
//            MyRst.FLG_RST_DJZD = 7;       //重新配置点胶针电机动作
//        }
//        break;
//    }
//    case 9:
//    {
//        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
//        {
//            if ((MOT[MOTMTDJ].Code < (MyData.DJJZW + 1000)) && (MOT[MOTMTDJ].Code >= (MyData.DJJZW - 1000)))
//            {
//                MyRst.FLG_RST_DJZD = 0x80;
//            }
//            else
//            {
//                MyRst.FLG_RST_DJZD = 7;       //
//            }
//        }
//        else
//        {
//            MOT[MOTMTDJ].AskMTAngle();
//            MyRst.FLG_RST_DJZD = 9;       //重新查询编码器值
//        }
//        break;
//    }
//    default: break;
//    }
//}
/*****************************************************
*电机控制页面按键响应
*
*****************************************************/
void FengWork::PageMotoCtrlFeng(u8 Cmd)
{
    uint8_t Moto, Ctrl;
    Moto = (Cmd & 0xE0) >> 5;//高三位电机地址
    Ctrl = Cmd & 0x1F;  //低五位控件地址
    switch (Moto)               //电机
    {
    case MOTOCZ:             //叉子电机  0x00
    {
        if (Ctrl == 9)//复位
        {
            switch (DealFlag)
            {
            case 0:             //查询叉子状态
            {
                if (!MOT[MOTOCZ].Get_States())//停止状态
                {
                    if (!MOT[MOTOCZ].Rst_Read())   //在复位点
                    {
                        MyZhan[0].Zhan = 1;            //叉子位置被占用
                        MyZhan[0].InUse = 1;            //叉子位置自占用
                        DealFlag = 0;
                        MyFengMsg.CTRLB = 0;
                    }
                    else    //没有收到限位信号
                    {
                        MOT[MOTOCZ].Ctrl_Set(-MyData.CZEND, MyData.CZRST, 3);
                    }
                }
                break;
            }
            default: break;
            }
        }
        else if (Ctrl == 10)    //打架子位置
        {
            switch (DealFlag)
            {
            case 0:          //查询状态
            {
                if (!MOT[MOTOCZ].Get_States())//停止状态
                {
                    MOT[MOTOCZ].Ctrl_Set(MyData.H_CZHA_DIS - MOT[MOTOCZ].Get_Position(), MyData.CZSPD, 3);//打架子位置
                    DealFlag = 0;
                    MyFengMsg.CTRLB = 0; //设置成功
                }
                break;
            }
            default: break;
            }
        }
        else if (Ctrl == 8)  //水平位置
        {
            switch (DealFlag)
            {
            case 0:          //查询状态
            {
                if (!MOT[MOTOCZ].Get_States())//停止状态
                {
                    MOT[MOTOCZ].Ctrl_Set(MyData.CZEND - MOT[MOTOCZ].Get_Position(), MyData.CZSPD, 3);//水平位置
                    DealFlag = 0;
                    MyFengMsg.CTRLB = 0; //设置成功
                    MyWork.FLG_Cha_WOK = 1;          //达到水平位置
                }
                break;
            }
            default: break;
            }
        }
        break;
    }
    case MOTOYP:             //压片电机  0x01
    {
        if (Ctrl == 12)         //复位 
        {
            MOT[MOTOYP].SetEndCheck(0);//设置不检测限位
            switch (DealFlag)
            {
            case 0:           // 压片电机复位
            {
                if (!MOT[MOTOYP].Get_States())//停止状态
                {
                    if (!MOT[MOTOYP].Rst_Read())   //在复位点
                    {
                        DealFlag = 0;
                        MyFengMsg.CTRLB = 0;
                    }
                    else    //没有收到限位信号
                    {
                        MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPRST, 3);
                    }
                }
                break;
            }
            default: break;
            }
        }
        else                  //其他按键
        {
            switch (DealFlag)
            {
            case 0:
            {
                if (!MOT[MOTOYP].Get_States())//停止状态
                {
                    if (Ctrl == 13)  //压片位置
                    {
                        MOT[MOTOYP].Ctrl_Set(MyData.YPWRK - MOT[MOTOYP].Get_Position(), MyData.YPSPD, 3);//压片位置
                    }
                    else if (Ctrl == 14)  //吸片位置
                    {
                        MOT[MOTOYP].Ctrl_Set(MyData.YPALL - MOT[MOTOYP].Get_Position(), MyData.YPSPD, 3);//吸片位置
                    }
                    else if (Ctrl == 15)  //压片距离
                    {
                        MOT[MOTOYP].Ctrl_Set(MyData.YPEND - MOT[MOTOYP].Get_Position(), MyData.YPYPSPD, 3);//压片距离
                    }
                    DealFlag = 0;
                    MyFengMsg.CTRLB = 0; //设置成功
                }
                break;
            }
            default: break;
            }
        }
        break;
    }
    case MOTOXP:             //吸片电机  0x02
    {
        if (Ctrl == 11)         //复位
        {
            switch (DealFlag)
            {
            case 0:            //查询状态
            {
                if (!MOT[MOTOXP].Get_States())//停止状态
                {
                    if (!MOT[MOTOXP].Rst_Read())   //在复位点
                    {
                        DealFlag = 0;
                        MyFengMsg.CTRLB = 0;
                    }
                    else    //没有收到限位信号
                    {
                        MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);
                    }
                }
                break;
            }
            default: break;
            }
        }
        else                   //其他按键
        {
            switch (DealFlag)
            {
            case 0:          //查询状态
            {
                if (!MOT[MOTOXP].Get_States())//停止状态
                {
                    if (Ctrl == 12)   //吸片电机工作位置
                    {
                        MOT[MOTOXP].Ctrl_Set(MyData.XPWRK - MOT[MOTOXP].Get_Position(), MyData.XPSPD, 3);//工作位置
                    }
                    else if (Ctrl == 13)  //吸片位置
                    {
                        MOT[MOTOXP].Ctrl_Set(MyData.XPXPD - MOT[MOTOXP].Get_Position(), MyData.XPSPD, 3);//吸片位置
                    }
                    else if (Ctrl == 14)   //废片位置
                    {
                        MOT[MOTOXP].Ctrl_Set(MyData.XPFPD - MOT[MOTOXP].Get_Position(), MyData.XPSPD, 3);//废片位置
                    }
                    DealFlag = 0;
                    MyFengMsg.CTRLB = 0;
                }
                break;
            }
            default: break;
            }
        }
        break;
    }
    case MOTOTP:             //推片电机  0x03
    {
        if (Ctrl == 13)         //推片电机复位
        {
            switch (DealFlag)
            {
            case 0:            //询问电机状态
            {
                if (!MOT[MOTOTP].Get_States())//停止状态
                {
                    if (!MOT[MOTOTP].Rst_Read())   //在复位点
                    {
                        DealFlag = 0;
                        MyFengMsg.CTRLB = 0;
                    }
                    else    //没有收到限位信号
                    {
                        MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST, 3);
                    }
                }
                break;
            }
            default: break;
            }
        }
        else                   //其他测试按键
        {
            switch (DealFlag)
            {
            case 0:             //查询电机状态
            {
                if (!MOT[MOTOTP].Get_States())//停止状态
                {
                    if (Ctrl == 14)             //检测位置
                    {
                        MOT[MOTOTP].Ctrl_Set(MyData.TPCHK - MOT[MOTOTP].Get_Position(), MyData.TPSPD, 3);//检测位置
                    }
                    else if (Ctrl == 15)      //喷胶位置
                    {
                        MOT[MOTOTP].Ctrl_Set(MyData.TPPRE + MyData.PFGSTAT * LONGTHC - MOT[MOTOTP].Get_Position(), MyData.TPSP3, 3);//喷胶位置
                    }
                    else if (Ctrl == 16)      //终止位置
                    {
                        MOT[MOTOTP].Ctrl_Set(MyData.TPEND - MOT[MOTOTP].Get_Position(), MyData.TPSP2, 3);//终点位置
                    }
                    DealFlag = 0;
                    MyFengMsg.CTRLB = 0;
                }
                break;
            }
            default: break;
            }
        }
        break;
    }
    case MOTOCar:            //此处代表是小车电机 0x04
    {
        if (Ctrl == 17)         //小车电机复位
        {
            switch (DealFlag)
            {
            case 0:             //查询状态
            {
                if (!MOT[MOTOCar].Get_States())//停止状态
                {
                    if (!MOT[MOTOCar].Rst_Read())   //在复位点
                    {
                        //有复位小车失能
                        CAR_EN_CTRL(0);
                        DealFlag = 0;
                        MyFengMsg.CTRLB = 0;
                    }
                    else    //没有收到限位信号
                    {
                        MOT[MOTOCar].Ctrl_Set(-MyData.CAREND, MyData.CARSPD, 3);
                    }
                }
                break;
            }
            default: break;
            }
        }
        else if (Ctrl == 12)    //小车放架子位置
        {
            switch (DealFlag)
            {
            case 0:          //查询状态
            {
                if (!MOT[MOTOCar].Get_States())//停止状态
                {
                    MOT[MOTOCar].SetEndCheck(1);     //使能小车终点检测
                    MOT[MOTOCar].Ctrl_Set(MyData.CAREND, MyData.CARRST, 3);//小车回到放架子位置
                    Fengpian_State = 1;               //叉子封片已经完成  状态1
                    DealFlag = 0;
                    MyFengMsg.CTRLB = 0; //设置成功
                }
                break;
            }
            default: break;
            }
        }
        break;
    }
    case MOTOSJ:             //升降电机  0x06
    {
        if (Ctrl == 11)         //复位
        {
            switch (DealFlag)
            {
            case 0:           //查询位置
            {
                if (!MOT[MOTOSJ].Get_States())//停止状态
                {
                    if (!MOT[MOTOSJ].Rst_Read())   //在复位点
                    {
                        DealFlag = 0;
                        MyFengMsg.CTRLB = 0;
                    }
                    else    //没有收到限位信号
                    {
                        MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);
                    }
                }
                break;
            }
            default: break;
            }
        }
        else                   //其他按键
        {
            switch (DealFlag)
            {
            case 0:           //获取状态
            {
                if (!MOT[MOTOSJ].Get_States())//停止状态
                {
                    if (Ctrl == 12)            //工作位置
                    {
                        MOT[MOTOSJ].Ctrl_Set(MyData.SJWRK - MOT[MOTOSJ].Get_Position(), MyData.SJSPD, 3);
                    }
                    else if (Ctrl == 13)       //单片长度
                    {
                        MOT[MOTOSJ].Ctrl_Set(MyData.SJONE, MyData.SJRST, 3);//单片长度
                    }
                    else if (Ctrl == 14)   //单片补偿
                    {
                        MOT[MOTOSJ].Ctrl_Set(-MyData.SJGAN, MyData.SJRST, 3);//单片补偿
                    }
                    else if (Ctrl == 15)
                    {
                        MOT[MOTOSJ].Ctrl_Set(MyData.SJEND - MOT[MOTOSJ].Get_Position(), MyData.SJSPD, 3);//终点位置
                    }
                    DealFlag = 0;
                    MyFengMsg.CTRLB = 0; //设置成功
                }
                break;
            }
            default: break;
            }
        }
        break;
    }
    default: break;
    }
}
/*************************************
*叉子工作函数
*两个位置  水平位置  垂直位置
*变量Chazi_flag    1 动作是从垂直位置到水平位置
                   2 动作从水平位置到垂直位置
*第一个动作要确保封片已经完成 已经取架
*第二个动作要确保染色架已经放入
*********************************************/
void FengWork::MotoChackJia(uint8_t ChaJia)
{
    if ((ChaJia == 1) && (!Fengpian_State))    //垂直到水平，且封片标志位完成
    {
        Fengpian_State = 0x01;
        MyWork.FLG_WRK_CCD = 0x09;            //从6开始
        WarningFlag1 = 0;
    }
    else if ((ChaJia == 1) && RanseFengJia_Flag)  //从水平位置到垂直位置  且 染色架已经放入
    {
        RanseFengJia_Flag = 0;
        MyWork.FLG_WRK_CCD = 0x01;            //从1开始

    }
    switch (MyWork.FLG_WRK_CCD)
    {
    case 1://叉子水平
    {
        MyWork.FLG_WRK_DJZ = 11;//点胶针到废液位置
        MOT[MOTOCZ].Ctrl_Set(MyData.CZEND - MOT[MOTOCZ].Get_Position(), MyData.CZSPD, 3);//到水平位置
        MyWork.FLG_WRK_CCD++;
        break;
    }
    case 2:
    {
        if (MOT[MOTOCZ].Get_State() == STOP)
        {
            MOT[MOTOCar].Ctrl_Set(-MyData.CAREND, MyData.CARSPD, 3);//小车回到叉子位置
            MyWork.FLG_WRK_CCD++;
        }
        break;
    }
    case 3:
    {
        if (!MOT[MOTOCar].Rst_Read())     //小车入有信号 先查询叉子状态
        {
            CAR_EN_CTRL(0);//小车失能
            if (MOT[MOTOCZ].Get_State() == STOP)
            {
                ChaZiErrorCount = 0;
                ChaZiErrorFlag = 0;
                ChaZiErrorFlag1 = 0;
                MOT[MOTOCZ].Ctrl_Set(MyData.H_CZHA_DIS - MOT[MOTOCZ].Get_Position(), MyData.CZSPD, 3);//到打架子位置
                MyWork.FLG_WRK_CCD++;
            }
        }
        else
        {
            if (MOT[MOTOCar].Get_State() == STOP)
            {
                MOT[MOTOCar].Ctrl_Set(-MyData.CAREND, MyData.CARSPD, 3);//小车回到叉子位置
                ChaZiErrorCount++;
                if (ChaZiErrorCount > 4)    //走了3次都不到位那就是卡住了或者传感器坏了
                {
                    ChaZiErrorCount = 0;
                    SoundC = MyFlag.WARNTIME;
                    WarningFlag = WarningFlag | 0x01;
                    //监控界面2 控件104 显示错误状态 
                    MyDacai.SetTextValue(18, 1, (uint8_t*)"转运车不到位！");
                    Feng_Paused = 1;
                    MyDacai.SetButtonValue(2, 159, 1);           //暂停键按下
                    MyDacai.SetButtonValue(6, 33, 1);
                    MyWork.FLG_WRK_CCD = 0xFC;
                    ChaZiErrorFlag1 = 1;
                    MyDacai.SetScreen(18);//监控状态详情界面	
                }
            }
        }
        break;
    }
    case 4://叉子到位
    {
        if (MOT[MOTOCZ].Get_State() == STOP || MOT[MOTOCZ].Get_State() == MERR)
        {
            CZLYTemp = CZLYTim;      //叉子沥液时间
            MyWork.FLG_WRK_CCD = 0xB0;             //Z轴复位	
        }
        break;
    }
    case 0xB0:
    {
        if (CZLYTemp == 0)                   //打不打架子还得判断下存储满不满不满就打架子
        {
			// 推片打架子
			MOT[MOTOTP].Ctrl_Set(4400, MyData.TPRST, 3);
			
            MyWork.FLG_WRK_CCD = 5;
        }
        break;
    }
    case 5:
    {
        // 推片到位
		if (MOT[MOTOTP].Get_State() == STOP)
		{
			// 推片复位
			MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST, 3);
			MyWork.FLG_WRK_CCD = 0xC0;
		}
        break;
    }
	case 0xC0:
    {
        // 推片到位
		if (MOT[MOTOTP].Get_State() == STOP)
		{
			MyWork.FLG_WRK_CCD = 6;
		}
        break;
    }
    case 6:  //判读入的状态
    {
        // 直接下一步，不检测气缸
        MyWork.FLG_WRK_CCD++;

        break;
    }
    case 7:  //如果处于停止状态  叉子复位
    {
        if (!MOT[MOTOCZ].Get_States())   //停止了
        {
            MOT[MOTOCZ].Ctrl_Set(-MyData.CZEND, MyData.CZSPD, 3);//叉子复位
            MyWork.FLG_WRK_CCD++;
        }
        break;
    }
    case 8: //获取复位信号状态  如果没到位就再来一次，如果超过两次复位报警说叉子回错误
    {
        if (!MOT[MOTOCZ].Get_States())
        {
            if (!MOT[MOTOCZ].Rst_Read())
            {
                MyZhan[0].Zhan = 1;            //叉子位置被占用
                MyZhan[0].InUse = 1;            //叉子位置自占用
                Moto_Cha_Error = 0;
                MyWork.FLG_WRK_TPS = 1;        //启动推片子
                MyWork.FLG_Cha_WOK = 2;         //达到垂直位置为2 开始封片子
                Fengpian_State = 2;             //封片的状态也为2
                MyWork.FLG_WRK_CCD = 0x80;      //运行完成
            }
            else
            {
                Moto_Cha_Error++;
                if (Moto_Cha_Error < 4)    //小于10光重新问
                {
                    MOT[MOTOCZ].Ctrl_Set(-MyData.CZEND, MyData.CZSPD, 3);//叉子复位
                }
                else   //还没有到位报警
                {
                    MyWork.FLG_WRK_CCD = 0xFE;
                    Moto_Cha_Error = 0;
                    SoundC = MyFlag.WARNTIME;
                    WarningFlag = WarningFlag | 0x01;
                    //有错误置位暂停标志位
                    Feng_Paused = 1;
                    //封片开始键按下显示暂停
                    MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下
                    MyDacai.SetButtonValue(6, 33, 1);
                    //监控界面2 控件110 显示状态 
                    MyDacai.SetButtonValue(6, 33, 1);
                    MyDacai.SetTextValue(18, 1, (uint8_t*)"叉子回错误！");
                    MyDacai.SetScreen(18);//监控状态详情界面
                }
            }
        }
        break;
    }
    //从垂直位置到水平位置，先判断是否升降电机处于复位点
    case 9:
    {
        if (!MOT[MOTOSJ].Get_States())   //升降停止
        {
            if (!MOT[MOTOSJ].Rst_Read())
            {
                MyWork.FLG_WRK_CCD++;
            }
            else
            {
                MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);
            }
        }
        break;
    }
    case 10:   //叉子水平
    {
        if (!MOT[MOTOCZ].Get_States())
        {
            MOT[MOTOCZ].Ctrl_Set(MyData.CZEND, MyData.CZSPD, 3); //叉子到达水平位置
//            MOT[MOTOCar].Ctrl_Set(MyData.CAREND, MyData.CARRST, 3);//小车回到等待位置
            MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
            MyWork.FLG_WRK_CCD++;
        }
        break;
    }
    case 11:      //获取状态
    {
        if (!MOT[MOTOCZ].Get_States())   //到位
        {
            // MyDacai.AnimationPlayFrame(2, 1, 0);  //小车
            // MyDacai.SetTextValue(2, 57, (uint8_t*)"  ");
            RanseFengJia_Flag = 0;
			// 架子放回后重新使能小车
			CAR_EN_CTRL(1);
            //小车回到等待位置
            MOT[MOTOCar].Ctrl_Set(MyData.CAREND, MyData.CARRST, 3);//小车回到等待位置
            //后面加判断信号
            MyWork.FLG_WRK_CCD++;          //叉子水平了然后让吸片电机也复位，方便盖玻片少了加盖玻片,同时推片电机也到终点位置
        }
        break;
    }
    case 12:       //判断小车到位
    {
        if (!MOT[MOTOCar].Get_States())     //小车停止
        {
            if (!MOT[MOTOCar].End_Read())     //小车在等待位置   吸片电机复位
            {
//                MyZhan[0].Zhan = 0;            //叉子位置被占用
//                MyZhan[0].InUse = 0;            //叉子位置自占用
                // MyDacai.SetTextValue(2, 57, (uint8_t*)"  ");
                Fengpian_State = 1;               //叉子封片已经完成
                MyWork.FLG_Cha_WOK = 1;          //达到水平位置
                CarZhan = 0;
                
                //封片完成，恢复在1号缸位暂停的染色程序
                for (uint8_t i = 0; i < RunALL; i++)
                {
                    if (MyProgRun[i].progNum > 0 && MyProgRun[i].paused && MyProgRun[i].nowGang == 0)
                    {
                        MyProgRun[i].paused = 0;  //恢复运行
                        break;
                    }
                }
                
                MyWork.FLG_WRK_CCD = 0xA0;//下一步	
            }
            else
            {
                MOT[MOTOCar].Ctrl_Set(MyData.CAREND, MyData.CARRST, 3);//小车回到放架子位置
            }
        }
        break;
    }
    case 0xA0:                 //先判断下吸片电机是不是在复位点上
    {
        if ((!MOT[MOTOXP].Rst_Read()))//检测到了复位信号
        {
            Moto_Xi_Error = 0;
            MyWork.FLG_WRK_XYP = 0;
            MyWork.FLG_WRK_CCD = 14;
        }
        else
        {
            MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
            MyWork.FLG_WRK_CCD = 13;//下一步		
        }
        break;
    }
    case 13:
    {
        if (!MOT[MOTOXP].Get_States())
        {
            if ((!MOT[MOTOXP].Rst_Read()))//检测到了复位信号并且检测到小车出信号
            {
                Moto_Xi_Error = 0;
                MyWork.FLG_WRK_XYP = 0;
                Fengpian_State = 1;               //叉子封片已经完成
                MyWork.FLG_WRK_CCD++;
            }
            else
            {
                Moto_Xi_Error++;
                if (Moto_Xi_Error < 4)   //光重新问
                {
                    MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
                }
                else
                {
                    MyWork.FLG_WRK_CCD = 0xFD;
                    Moto_Xi_Error = 0;
                    SoundC = MyFlag.WARNTIME;
                    WarningFlag = WarningFlag | 0x01;
                    //有错误置位暂停标志位
                    Feng_Paused = 1;
                    //封片开始键按下显示暂停
                    MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下
                    MyDacai.SetButtonValue(6, 33, 1);
                    //监控界面2 控件110 显示状态 
                    MyDacai.AnimationPlayFrame(18, 17, 0);     //吸片电机故障
                    MyDacai.SetTextValue(18, 1, (uint8_t*)"吸片回错误！");
                    MyDacai.SetScreen(18);//监控状态详情界面
                }
            }
        }
        break;
    }
    case 14:
    {
        if (HandFengFlag)//是手单独封片
        {
            HandFengFlag = 0;
            if (CarRanZhan != 2)//不是染色占用的小车，可以取消掉
                CarRanZhan = 0;
        }
        else//到这可以判断出是染色占用的小车
            CarRanZhan = 0;
        MyWork.FLG_WRK_CCD = 15;
        break;
    }
    case 15:
    {
        MyWork.FLG_WRK_CCD = 0x80;
        break;
    }
    default: break;
    }
}
/*****************************************************
*卡片处理函数
*
*****************************************************/
void FengWork::MotoKaPian(void)
{
    switch (MyWork.FLG_KaPian_WOK)     //卡片处理
    {
    case 1:    //先压片电机复位,查询压片电机状态
    {
        MyWork.FLG_KaPian_WOK++;//下一步
        break;
    }
    case 2:   //状态判断
    {
        if (!MOT[MOTOYP].Get_States())
        {
            //卡片时将推片电机终点限位失能
            //	      MOT[MOTOTP].SetEndCheck(0);
            MyWork.FLG_KaPian_WOK++;//下一步
        }
        else
        {
            MyWork.FLG_KaPian_WOK = 1;   //重新读取
        }
        break;
    }
    case 3:
    {
        MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
        MyWork.FLG_KaPian_WOK++;          //下一步
        break;
    }
    case 4:      //查询状态
    {
        MyWork.FLG_KaPian_WOK++;//下一步
        break;
    }
    case 5:   //判断状态
    {
        if (!MOT[MOTOYP].Get_States())
        {
            MyWork.FLG_KaPian_WOK++;//下一步
        }
        else
        {
            MyWork.FLG_KaPian_WOK = 4;    //循环查询
        }
        break;
    }
    case 6:    //
    {
        if (!MOT[MOTOYP].Rst_Read())//检测到了复位信号
        {
            Moto_Ya_Error = 0;
            MyWork.FLG_KaPian_WOK++;//下一步
        }
        else
        {
            if (Moto_Ya_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Ya_Error++;
                if (Moto_Ya_Error < 18)   //光重新问
                {
                    MyWork.FLG_KaPian_WOK = 5;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
                    Moto_Ya_Error = 0;
                    MyWork.FLG_KaPian_WOK = 4;
                }
            }
            else
            {
                MyWork.FLG_KaPian_WOK = 0xFE;
                Moto_Ya_Error = 0;      //压片错误置零
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //有错误置位暂停标志位
                Feng_Paused = 1;
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下
                MyDacai.SetButtonValue(6, 33, 1);
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 13, 0);     //压片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"压片回错误KF6！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 7:   //压片电机已复位，然后让吸片电机复位
    {
        MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
        MyWork.FLG_KaPian_WOK++;//下一步		
        break;
    }
    case 8:  //查询状态
    {
        MyWork.FLG_KaPian_WOK++;//下一步
        break;
    }
    case 9:   //判断状态
    {
        if (!MOT[MOTOXP].Get_States())
        {
            MyWork.FLG_KaPian_WOK++;//下一步
        }
        else
        {
            MyWork.FLG_KaPian_WOK = 8;
        }
        break;
    }
    case 10:   //判断复位信号
    {
        if (!MOT[MOTOXP].Rst_Read())//检测到了复位信号
        {
            Moto_Xi_Error = 0;
            MyWork.FLG_KaPian_WOK++;    //
        }
        else
        {
            if (Moto_Xi_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Xi_Error++;
                if (Moto_Xi_Error < 18)   //光重新问
                {
                    MyWork.FLG_KaPian_WOK = 9;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
                    Moto_Xi_Error = 0;
                    MyWork.FLG_KaPian_WOK = 8;
                }
            }
            else
            {
                MyWork.FLG_KaPian_WOK = 0xFD;
                Moto_Xi_Error = 0;      //压片错误置零
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //有错误置位暂停标志位
                Feng_Paused = 1;
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下
                MyDacai.SetButtonValue(6, 33, 1);
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 17, 0);     //吸片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"吸片回错误KF10！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 11:  //都复位完成，将推片推到终点位置,以喷胶速度   完成了
    {
        MOT[MOTOTP].Ctrl_Set(MyData.TPEND, MyData.TPSP3, 3);
        MyWork.FLG_KaPian_WOK = 0xFF;
        break;
    }
    case 16:  //推片入的动作，此时看看，然后点击继续工作
    {
        MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPSP3, 3);
        MyWork.FLG_KaPian_WOK = 0xFF;
        break;
    }
    }
}
/*************************************
*封片流程工作
*送到工作位置
*推片检测片子 有继续推，没有复位
*升降补偿，再送一片，再检测
*运行20片完成，提示取出架子，点击取架完成
*升降复位，叉子回到水平位置
*********************************************/
/*****************************************************
*检测推片函数
*
*****************************************************/
void FengWork::MotoChackTui(void)
{
    switch (MyWork.FLG_WRK_TPS)            //推片检测
    {
    case 1:
    {
        if (!MOT[MOTOTP].Get_States())
        {
            MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST, 3);//推片复位   按复位速度后退
            MyWork.FLG_WRK_TPS++;//下一步
        }
        break;
    }
    case 2:   //推片复位  获取推片电机状态
    {
        if (!MOT[MOTOTP].Get_States())
        {
            if (!MOT[MOTOTP].Rst_Read())//检测到了复位信号
            {
                Moto_Tui_Error = 0;     //推片错误置零
                MyWork.FLG_WRK_TPS++;//下一步
            }
            else
            {
                Moto_Tui_Error++;
                if (Moto_Tui_Error < 4) //再循环3次  第4次直接报警暂停
                {
                    MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST, 3);//推片复位   按复位速度后退
                }
                else
                {
                    MyWork.FLG_WRK_TPS = 0xFE;
                    Moto_Tui_Error = 0;      //推片错误置零
                    //有错误置位暂停标志位
                    Feng_Paused = 1;
                    //封片开始键按下显示暂停
                    MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下
                    MyDacai.SetButtonValue(6, 33, 1);
                    SoundC = MyFlag.WARNTIME;
                    WarningFlag = WarningFlag | 0x01;
                    //监控界面2 控件110 显示状态 
                    MyDacai.AnimationPlayFrame(18, 11, 0);     //推片电机故障
                    MyDacai.SetTextValue(18, 1, (uint8_t*)"推片回错误TP2！");
                    MyDacai.SetScreen(18);//监控状态详情界面
                }
            }
        }
        break;
    }
    case 3:   //检测被动复位信号 
    {
        if (!BDP_RET)//被动片复位
        {
            MyWork.FLG_WRK_TPS++;//下一步
        }
        else
        {
            //卡片故障了要处理，使能卡片处理的推片出和推片入
            MyDacai.SetControlEnable(18, 8, 1);      //监控界面 推片出
            MyDacai.SetControlEnable(18, 9, 1);      //监控界面 推片入
            MyWork.FLG_WRK_TPS = 0XFD;              //结束
            MyWork.FLG_RUN_MOD = 1;                 //停机模式
            Feng_Paused = 1;                        //暂停标志
            // //PENJAO(1);                             //关闭喷胶
            PenjiaoFlag = 0;
            //封片开始键按下显示暂停
            MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下
            MyDacai.SetButtonValue(6, 33, 1);
            //报警声
            SoundC = MyFlag.WARNTIME;
            WarningFlag = WarningFlag | 0x01;
            //监控界面2 控件110 显示状态 
            MyDacai.AnimationPlayFrame(18, 10, 0);     //卡片故障
            MyDacai.AnimationPlayFrame(18, 12, 1);   //封片完成
            MyDacai.SetTextValue(18, 1, (uint8_t*)"卡片故障TP3！");
            MyDacai.SetScreen(18);//监控状态详情界面
        }
        break;
    }
    case 4:  //判断状态复位
    {
        if (!MOT[MOTOSJ].Get_States())
        {
            MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);//升降复位
            MyWork.FLG_WRK_TPS++;//下一步	
        }
        break;
    }
    case 5:  //判断状态 查询复位信号
    {
        if (!MOT[MOTOSJ].Get_States())
        {
            if (!MOT[MOTOSJ].Rst_Read())//检测到了复位信号
            {
                Moto_Sheng_Error = 0;
                MyWork.FLG_WRK_TPS++;//下一步
            }
            else
            {
                Moto_Sheng_Error++;
                if (Moto_Sheng_Error < 4)   //光重新问
                {
                    MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);//升降复位
                }
                else
                {
                    MyWork.FLG_WRK_TPS = 0xFC;
                    Moto_Sheng_Error = 0;      //升降错误置零
                    //有错误置位暂停标志位
                    Feng_Paused = 1;
                    //封片开始键按下显示暂停
                    MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下
                    MyDacai.SetButtonValue(6, 33, 1);
                    SoundC = MyFlag.WARNTIME;
                    WarningFlag = WarningFlag | 0x01;
                    //监控界面2 控件110 显示状态 
                    MyDacai.AnimationPlayFrame(18, 15, 0);     //升降电机故障
                    MyDacai.SetTextValue(18, 1, (uint8_t*)"升降回错误TP5！");
                    MyDacai.SetScreen(18);//监控状态详情界面
                }
            }
        }
        break;
    }
    case 6:    //判断是否允许推片检测   到达垂直位置  处于要封片状态
    {
        if (MyWork.FLG_Cha_WOK == 2 && Fengpian_State == 2)
        {
            MyWork.FLG_WRK_TPS++;               //下一步
        }
        break;
    }
    case 7:   //开始工作，推送到推片位置
    {
        TPNUM = 0;      //清空	重新计数
        My_Dac.Set1((MyData.PFGPRES + PJBC[TPNUM]) * 40);               //设定比例阀的电压(当前压力加上喷胶补偿)
        MOT[MOTOSJ].Ctrl_Set(MyData.SJWRK, MyData.SJSPD, 3);//升降到工作位
        MyWork.FLG_WRK_TPS++;//下一步	
        break;
    }
    case 8:  //判断升降电机状态
    {
        if (!MOT[MOTOSJ].Get_States())
        {
            MyWork.FLG_WRK_TPS++;//下一步 
        }
        break;
    }



    case 9: //判断状态查询位置
    {
        if (!MOT[MOTOTP].Get_States())
        {
            MOT[MOTOTP].Ctrl_Set(MyData.TPCHK, MyData.TPSPD, 3);//推片检测 使用检测速度
            MyWork.FLG_WRK_TPS++;//下一步 
        }
        break;
    }
    case 10:  //判断状态  有片子继续 没片子复位
    {
        if (!MOT[MOTOTP].Get_States())
        {
            if (BDP_RET)//有片子
            {
                MyEnable.XPEnaFlag = 1;//允许吸片子	
                if (!MyWork.FLG_WRK_XYP)
                {
                    MyWork.FLG_WRK_XYP = 1;//启动吸片子
                }
                else if (MyWork.FLG_WRK_XYP == 101)
                {
                    MyWork.FLG_WRK_XYP = 10;//启动吸片子
                }
                MyFlag.PianEnflag = 0;
                MyWork.FLG_WRK_TPS++;  //下一步 			
            }
            else//没片子
            {
                MyFlag.PianEnflag = 1;
                MyWork.FLG_WRK_TPS = 55;//跳转 处理	
            }
        }
        break;
    }
    case 11:  //推片到喷胶位置
    {
        if ((MyWork.FLG_WRK_DJZ == 0xE0) || (MyWork.FLG_WRK_DJZ == 0xFF))//在点胶位
        {
            //需要前进的推片位置   喷胶位置 + 设定的喷胶位置 -检测位置
            MOT[MOTOTP].Ctrl_Set(MyData.TPPRE + MyData.PFGSTAT * LONGTHC - MyData.TPCHK, MyData.TPSP2, 3);//到喷胶位  工作位置
            MyWork.FLG_WRK_TPS++;//下一步
        }
        break;
    }
    case 12: //判断状态
    {
        if (!MOT[MOTOTP].Get_States())
        {
            MyWork.FLG_WRK_DJZ = 17;//去点胶位
            MyWork.FLG_WRK_TPS = 0xA0; //下一步
        }
        break;
    }
    case 0xA0:
    {
        if (MyWork.FLG_WRK_DJZ == 0xFF)
        {
            // //PENJAO(0);         //开始喷胶
            PenjiaoFlag = 1;
            MyDly.PQDLQ = 0;    //开始喷胶延时前计时
            MyWork.FLG_WRK_TPS = 13; //下一步
        }
        break;
    }

    case 13:   //喷胶等待下
    {
        //先判断下多长时间没有喷胶了
        if (Penjiao_timeAdd < MyData.TPTimeUP)   //喷胶计时小于设定的时长
        {
            if (MyDly.PQDLQ < MyData.TPDLY)
            {
                // //PENJAO(0);//开始喷胶
                PenjiaoFlag = 1;
                MyDly.PQDLQ++;
                delay_ms(1);
            }
            else
            {
                MyDly.PQDLQ = 0;        //清零
                Penjiao_timeAdd = 0;
                MyWork.FLG_WRK_TPS++;  //下一步
            }
        }
        else   //等于设定的时长
        {
            if (MyDly.PQDLQ < MyData.TPDLY1)
            {
                //PENJAO(0);//开始喷胶
                PenjiaoFlag = 1;
                MyDly.PQDLQ++;
                delay_ms(1);
            }
            else
            {
                MyDly.PQDLQ = 0;        //清零
                Penjiao_timeAdd = 0;
                MyWork.FLG_WRK_TPS++;  //下一步
            }
        }
        break;
    }
    case 14: //行走喷胶距离
    {
        MOT[MOTOTP].Ctrl_Set(MyData.FPGLTH * LONGTHC, MyData.TPSP3, 3);//喷胶长度 使用喷胶速度
        MyWork.FLG_WRK_TPS++;//下一步
        break;
    }
    case 15:  //判断位置
    {
        if (!MOT[MOTOTP].Get_States())
        {
            MyWork.FLG_WRK_TPS++;//下一步
        }
        break;
    }
    case 16:  //等待一会
    {
        if (MyDly.PQDLQ < MyData.TPAfterDLY)
        {
            MyDly.PQDLQ++;
            delay_ms(1);
        }
        else
        {
            MyDly.PQDLQ = 0; //清零
            //PENJAO(1);      //停止喷胶 
            PenjiaoFlag = 0;
            MOT[MOTMTDJ].SetMTSP(0x141, 0xA4, 0x00, MyData.DJSPD, MyData.DJTQW);//点胶抬起位置	

            //卡片时将推片电机终点限位失能
            //	      MOT[MOTOTP].SetEndCheck(0);
            MyWork.FLG_WRK_TPS++;//下一步
        }
        break;
    }
    case 17:  //走终点
    {
        //剩余步数=终止位置-喷胶距离-喷胶设定距离*40L-喷胶长度*40L
        if (MyData.TPEND > (MyData.TPPRE + MyData.PFGSTAT * LONGTHC + MyData.FPGLTH * LONGTHC))
        {
            MOT[MOTOTP].Ctrl_Set(MyData.TPEND - MyData.TPPRE - MyData.PFGSTAT * LONGTHC - MyData.FPGLTH * LONGTHC, MyData.TPSP2, 3);//终点
        }
        else
        {
            MOT[MOTOTP].Ctrl_Set(MyData.TPPRE + MyData.PFGSTAT * LONGTHC + MyData.FPGLTH * LONGTHC - MyData.TPEND, MyData.TPSP2, 3);//终点
        }
        MyWork.FLG_WRK_TPS++;
        break;
    }
    case 18:
    {
        if (!MOT[MOTOTP].Get_States())
        {
            //压片允许不允许判断推片最末尾是否到位
            if (!BDP_END)
            {
                MyEnable.YPEnaFlag = 1;//允许压片了
            }
            else   //没有检测到则不封片
            {
                MyWork.FLG_XYP_WOK = 1;
            }
            MyWork.FLG_WRK_TPS++;//下一步
        }
        break;
    }
    case 19: //等待盖片完成
    {
        if (MyWork.FLG_XYP_WOK)//盖片完成
        {
            MyWork.FLG_XYP_WOK = 0;//清空
            MyWork.FLG_WRK_TPS++;//下一步
            FengP_AllNum++;
            MyHisNew.HisData.WRKNUM++;      //封片数目增加	
            MyError.FPDUO = 0;
            MyDacai.SetTextValue(2, 127, FengP_AllNum);//载片架计数	
            if (!Modify_flag) //没有程序运行   只发送片数量
            {
                MyRanseMsg.NetRun_Data(Produc_WLUser, Produc_N, 0, &MyProgRun[0], FengP_AllNum);
            }
        }
        break;
    }
    case 20: //盖片完成，升降电机下降补偿
    {
        MOT[MOTOSJ].Ctrl_Set(-MyData.SJGAN, MyData.SJRST, 3);//下降补偿
        MyWork.FLG_WRK_TPS++;//下一步
        break;
    }
    case 21:
    {
        if (!MOT[MOTOSJ].Get_States())
        {
            MyWork.FLG_WRK_TPS++;//下一步	
        }
        break;
    }
    case 22:   //推片电机复位此时弄个变量判断是盖片完成复位还是没检查到片子复位
    {
        if (!MOT[MOTOTP].Get_States())
        {
            if (MyFlag.PianEnflag)   //如果没有片子复位按检测距离复位
            {
                MOT[MOTOTP].Ctrl_Set(-MyData.TPCHK, MyData.TPRST + 6, 3);//推片复位
            }
            else
            {
                MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST, 3);//推片复位
            }
            MyWork.FLG_WRK_TPS++;//下一步			
        }
        break;
    }
    case 23:  //获取状态 查询复位点
    {
        if (!MOT[MOTOTP].Get_States())
        {
            if (!MOT[MOTOTP].Rst_Read())//检测到了复位信号
            {
                Moto_Tui_Error = 0;      //推片错误置零
                MyFlag.PianEnflag = 0;
                MyWork.FLG_WRK_TPS++;//下一步
            }
            else
            {
                Moto_Tui_Error++;
                if (Moto_Tui_Error < 4) //再循环一次  第二次直接报警暂停
                {
                    if (MyFlag.PianEnflag)   //如果没有片子复位按检测距离复位
                    {
                        MOT[MOTOTP].Ctrl_Set(-MyData.TPCHK, MyData.TPRST + 20, 3);//推片复位
                    }
                    else
                    {
                        MOT[MOTOTP].Ctrl_Set(-MyData.TPEND, MyData.TPRST, 3);//推片复位
                    }
                }
                else
                {
                    MyWork.FLG_WRK_TPS = 0xFB;
                    Moto_Tui_Error = 0;      //推片错误置零
                    Feng_Paused = 1;                        //暂停标志
                    //封片开始键按下显示暂停
                    MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下
                    MyDacai.SetButtonValue(6, 33, 1);
                    SoundC = MyFlag.WARNTIME;
                    WarningFlag = WarningFlag | 0x01;
                    //监控界面2 控件110 显示状态 
                    MyDacai.AnimationPlayFrame(18, 11, 0);     //推片电机错误
                    MyDacai.SetTextValue(18, 1, (uint8_t*)"推片回错误TP23！");
                    MyDacai.SetScreen(18);//监控状态详情界面
                }
            }
        }
        break;
    }
    case 24:  //判断被动是否到位
    {
        if (!BDP_RET)//被动片复位
        {
            MyWork.FLG_WRK_TPS++;//下一步
        }
        else//故障
        {
            //卡片故障了要处理，使能卡片处理的推片出和推片入
            MyDacai.SetControlEnable(18, 8, 1);      //监控界面 推片出
            MyDacai.SetControlEnable(18, 9, 1);      //监控界面 推片入
            MyWork.FLG_WRK_TPS = 0XFA;              //结束
            MyWork.FLG_RUN_MOD = 1;                 //停机模式
            Feng_Paused = 1;                        //暂停标志
            //PENJAO(1);                             //关闭喷胶
            PenjiaoFlag = 0;
            //封片开始键按下显示暂停
            MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下
            MyDacai.SetButtonValue(6, 33, 1);
            //报警声
            SoundC = MyFlag.WARNTIME;
            WarningFlag = WarningFlag | 0x01;
            //监控界面2 控件110 显示状态 
            MyDacai.AnimationPlayFrame(18, 10, 0);     //卡片故障
            MyDacai.AnimationPlayFrame(18, 12, 1);   //封片完成
            MyDacai.SetTextValue(18, 1, (uint8_t*)"卡片故障TP24！");
            MyDacai.SetScreen(18);//监控状态详情界面
        }
        break;
    }
    case 25:  //上升一片
    {
        MOT[MOTOSJ].Ctrl_Set(MyData.SJONE, MyData.SJSPD, 3);//上升一片
        MyWork.FLG_WRK_TPS++;//下一步
        break;
    }
    case 26:  //判断状态
    {
        if (!MOT[MOTOSJ].Get_States())
        {
            MyWork.FLG_WRK_TPS++;//下一步	
        }
        break;
    }
    case 27:      //重复进行推片动作
    {
        if (TPNUM < 9)
        {
            TPNUM++;
            //				if(TPNUM%2==0)   //偶数
            //				{
            //					My_Dac.Set1((MyData.PFGPRES+PJBC[TPNUM/2-1])*40);               //设定比例阀的电压(当前压力加上喷胶补偿)
            //				}	
            MyWork.FLG_WRK_TPS = 9;//重新从推片开始检查				
        }
        else  //推片完成
        {
            MyWork.FLG_WRK_TPS++;
            Rx_Count = 0;
        }
        break;
    }
    case 28:   //升降电机送到终止位置  送架位置-工作位置-单片长度*20+单片补偿*20
    {
        MOT[MOTOSJ].Ctrl_Set(MyData.SJEND - MOT[MOTOSJ].Get_Position(), MyData.SJSPD, 3);//终点
        MyWork.FLG_WRK_TPS++;//下一步	
        break;
    }
    case 29:   //提示拿走架子
    {
        if (!MOT[MOTOSJ].Get_States())
        {
            MyWork.FLG_RUN_MOD = 1;//停机模式
            //PENJAO(1);           //关闭喷胶
            PenjiaoFlag = 0;
            His_Save();
//            CAR_EN_CTRL(1);
            CUGANG_DENG(1);
            Feng_Paused = 0;          //开始
            Fengpian_State = 0;         //封片状态置零，叉子到水平位置			
            MyWork.FLG_WRK_TPS++;
        }
        break;
    }
    case 30:                 //等待取架按键按下，升降电机复位
    {
        if (Fengpian_State == 4)   //按下取架按键
        {
            My_BEEP.Blink(5, 12, 2);//提示	
            MyWork.FLG_WRK_TPS++;//下一步	
        }
        break;
    }
    case 51:   //电机复位
    {
        MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);//升降复位
        MyWork.FLG_WRK_TPS++;//下一步	
        break;
    }
    case 52:   //查询状态
    {
        MyWork.FLG_WRK_TPS++;//下一步	
        break;
    }
    case 53:   //查询复位位置
    {
        if (!MOT[MOTOSJ].Get_States())
        {
            MyWork.FLG_WRK_TPS++;//下一步	
        }
        else
        {
            MyWork.FLG_WRK_TPS = 52;
        }
        break;
    }
    case 54:     //复位点
    {
        if (!MOT[MOTOSJ].Rst_Read())//检测到复位信号
        {
            MyWork.FLG_WRK_TPS = 0xB0;
        }
        else
        {
            if (Moto_Sheng_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Sheng_Error++;
                if (Moto_Sheng_Error < 18)   //光重新问
                {
                    MyFengMsg.SWNUM = 1;       //更新数据	封片数目	
                    MyWork.FLG_WRK_TPS = 1;    //一个流程结束 循环
                    MyWork.FLG_WRK_XYP = 1;//每完成一架吸压片复位一次
                    Fengpian_State = 0;   //封片状态置零，叉子到水平位置
                    MyEnable.XPEnaFlag = 0;//不允许吸片
                    MyEnable.YPEnaFlag = 0;//不允许压片
                    TPNUM = 0;//清空			
                    Moto_Sheng_Error = 0;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOSJ].Ctrl_Set(-MyData.SJEND, MyData.SJRST, 3);//升降复位
                    Moto_Sheng_Error = 0;
                    MyWork.FLG_WRK_TPS = 52;//下一步
                }
            }
            else
            {
                MyWork.FLG_WRK_TPS = 0xF0;
                Moto_Sheng_Error = 0;      //升降错误置零
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 15, 0);     //升降电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"升降回错误TP54！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 55:    //没检查到片子处理
    {
        MyWork.FLG_WRK_TPS = 20;//重复
        break;
    }
    case 56:
    {
        if (!MyWork.FLG_PAU_SED)//暂停消除
        {
            if (!BDP_RET)//被动片复位
            {
                My_BEEP.Blink(5, 12, 2);//提示			
                MyWork.FLG_WRK_TPS = 42;//下一步	
            }
        }
        break;
    }
    default: break;
    }
}
/*****************************************************
*吸片压片函数
*
*****************************************************/
uint8_t Check_State;  //重新传感器状态信号
void FengWork::MotoChackYa(void)
{
    switch (MyWork.FLG_WRK_XYP)        //
    {
    case 0:
    {
        if (MyError.NOPIANJS > 0)
        {
            MyError.NOPIANJS = 0;//清空片子吸不到计数
        }
        break;
    }
    case 1:    //压片电机复位
    {
        Check_State = 0;
        MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 2:   //获取状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 3: //判断状态  复位点
    {
        if (!MOT[MOTOYP].Get_States())
        {
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 2;
        }
        break;
    }
    case 4:   //检测到复位信号
    {
        if (!MOT[MOTOYP].Rst_Read())//检测到了复位信号
        {
            Moto_Ya_Error = 0;
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            if (Moto_Ya_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Ya_Error++;
                if (Moto_Ya_Error < 18)   //光重新问
                {
                    MyWork.FLG_WRK_XYP = 3;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
                    Moto_Ya_Error = 0;
                    MyWork.FLG_WRK_XYP = 2;//从第二步开始
                }
            }
            else
            {
                MyWork.FLG_WRK_XYP = 0xFE;
                Moto_Ya_Error = 0;      //压片错误置零
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 13, 0);     //压片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"压片回错误YP4！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 5:  //吸片电机复位
    {
        MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
        MyWork.FLG_WRK_XYP++;//下一步		
        break;
    }
    case 6:  //查询吸片电机状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 7:  //判断状态  再查询复位信号
    {
        if (!MOT[MOTOXP].Get_States())
        {
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 6;
        }
        break;
    }
    case 8:   //判断复位信号
    {
        if (!MOT[MOTOXP].Rst_Read())//检测到了复位信号
        {
            if (MyError.NOPIANJS > 2)//3次吸不到
            {
                MyError.NOPIANJS = 0;
                //							MyWork.FLG_WRK_XYP = 50;//报故障 停止//////////////////////////////////////////
                Moto_Xi_Error = 0;
                MyWork.FLG_WRK_XYP = 0;//结束流程
                MyFengWok.Moto_Xi_ER = 1;
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下	
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 16, 0);     //盖玻片缺失
                MyDacai.AnimationPlayFrame(18, 12, 1);   //封片完成
                MyDacai.SetTextValue(18, 1, (uint8_t*)"盖片片缺失YP8！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
            else
            {
                Moto_Xi_Error = 0;
                MyWork.FLG_WRK_XYP++;    //询问吸片位置
            }
        }
        else
        {
            if (Moto_Xi_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Xi_Error++;
                if (Moto_Xi_Error < 18)   //光重新问
                {
                    MyWork.FLG_WRK_XYP = 7;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
                    Moto_Xi_Error = 0;
                    MyWork.FLG_WRK_XYP = 6;//从第六步重新检测
                }
            }
            else
            {
                MyWork.FLG_WRK_XYP = 0xFD;
                Moto_Xi_Error = 0;
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下	
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 17, 0);     //吸片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"吸片回错误YP8！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 9:   //查询当前位置
    {
        MyWork.FLG_WRK_XYP++;
        Rx_Count = 0;
        break;
    }
    case 10:  //走位到吸片位置   都复位了没必要再查询位置了
    {
        MOT[MOTOXP].Ctrl_Set(MyData.XPXPD - MOT[MOTOXP].Get_Position(), MyData.XPSPD, 3);//吸片位置
        MyWork.FLG_WRK_XYP++;
        break;
    }
    case 11:   //查询状态是否运动停止
    {
        MyWork.FLG_WRK_XYP++;//下一步	
        break;
    }
    case 12:    //判断状态
    {
        if (!MOT[MOTOXP].Get_States())
        {
            if (MyEnable.XPEnaFlag)             //如果允许吸片
            {
                MyWork.FLG_WRK_XYP++;          //下一步	
            }
        }
        else
        {
            MyWork.FLG_WRK_XYP = 11;
        }
        break;
    }
    case 13:    //到底吸片位置了，没有必要查询压片位置，因为在复位位置，这地方改为使能压片end检测
    {
        MOT[MOTOYP].SetEndCheck(1);
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 14:   //压片电机下去吸片
    {
        XP_A(0);   //吸盘A开启
        XP_B(0);   //吸盘B开启
        ZHENKONG_MOTO(0);  //真空泵开启
        MOT[MOTOYP].Ctrl_Set(MyData.YPALL, MyData.YPSPD, 3);//压片电机下去吸片
        MyWork.FLG_WRK_XYP++;
        break;
    }
    case 15:   //压片电机停止 询问终点  压片传感
    {
        if (!MOT[MOTOYP].Get_States())
        {
            MyWork.FLG_WRK_XYP++;//下一步
        }
        break;
    }
    case 16:  //检测到片子信号
    {
        if (!MOT[MOTOYP].End_Read())//检测到了片子信号    ？？ 
        {
            XP_A(0);   //吸盘A开启
            XP_B(0);   //吸盘B开启
            ZHENKONG_MOTO(0);  //真空泵开启
            MyDly.XPDLY = MyData.XPDLY;     //先清零
            Check_State = 0;
            MyWork.FLG_WRK_XYP++;//下一步	
        }
        else//没片子或者位置不对    再重新查询一下别着急从头开始
        {
            Check_State++;              //查询的状态++
            if (Check_State > 10)
            {
                Check_State = 0;
                MyError.NOPIANJS++;
                MyWork.FLG_WRK_XYP = 1;    //从头开始
            }
            else       //再重新检测一下片子信号
            {
                MyWork.FLG_WRK_XYP = 15;//重新判断
            }
        }
        break;
    }
    case 17:  //检测到位置了  吸片延时一下（这地方死循环延时有点危险）
    {
        if (!MyDly.XPDLY)//细片延时处理
            MyWork.FLG_WRK_XYP++;//下一步					
        break;
    }
    case 18:  //压片复位
    {
        MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 19:   //查询状态
    {
        MyWork.FLG_WRK_XYP++;//下一步	
        break;
    }
    case 20:  //判断状态 查询复位值
    {
        if (!MOT[MOTOYP].Get_States())
        {
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 19;
        }
        break;
    }
    case 21:
    {
        if (!MOT[MOTOYP].Rst_Read())//检测到了复位信号
        {
            Moto_Ya_Error = 0;
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            if (Moto_Ya_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Ya_Error++;
                if (Moto_Ya_Error < 18)   //光重新问
                {
                    MyWork.FLG_WRK_XYP = 20;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
                    Moto_Ya_Error = 0;
                    MyWork.FLG_WRK_XYP = 19;//从第19步开始
                }
            }
            else
            {
                MyWork.FLG_WRK_XYP = 0xFC;
                Moto_Ya_Error = 0;      //压片错误置零
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 128, 1);       //封片开始暂停键按下	
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 13, 0);     //压片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"压片回错误YP21！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 22:   //压片复位，此时判断盖玻片
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 23:   //判断是否是废片
    {
        if (!MOT[MOTOYP].End_Read())//检测到了片子信号
        {
            MyError.NOPIANJS = 0;//先清零 没有片子计数
            FeipianS = 0;
            MyWork.FLG_WRK_XYP++;//下一步 等待压片
        }
        else//坏片子或者片子掉了
        {
            FeipianS = 1;               //吸片位置非片
            MyWork.FLG_WRK_XYP = 50;//跳转	到费片处理
        }
        break;
    }
    case 24:  //询问吸片的位置   不用反馈的位置
    {
        MyWork.FLG_WRK_XYP++;
        Rx_Count = 0;
        break;
    }
    case 25://吸片电机到压片位置
    {
        MOT[MOTOXP].Ctrl_Set(MyData.XPWRK - MyData.XPXPD, MyData.XPSPD, 3);
        MyWork.FLG_WRK_XYP++;
        break;
    }
    case 26: //查询电机状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 27: //判断状态  可以允许压片
    {
        if (!MOT[MOTOXP].Get_States())
        {
            if (MyEnable.YPEnaFlag)//允许压片
            {
                if (!MOT[MOTOYP].End_Read())//检测到了片子信号
                {
                    FeipianS = 0;
                    MyEnable.YPEnaFlag = 0;
                    MyWork.FLG_WRK_XYP++;//下一步
                }
                else//坏片子或者片子掉了
                {
                    FeipianS = 2;               //吸片位置工作位置
                    MyEnable.YPEnaFlag = 1;
                    MyWork.FLG_WRK_XYP = 50;//跳转	到费片处理
                }
            }
        }
        else
        {
            MyWork.FLG_WRK_XYP = 26;
        }
        break;
    }
    case 28:   //不检测限位
    {
        MOT[MOTOYP].SetEndCheck(0);//设置不检测限位
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 29:  //询问压片位置
    {
        MyWork.FLG_WRK_XYP++;
        Rx_Count = 0;
        break;
    }
    case 30:  //先依压片的工作速度下降到压片位置
    {
        MOT[MOTOYP].Ctrl_Set(MyData.YPWRK, MyData.YPSPD, 3);//压片位置
        MyWork.FLG_WRK_XYP++;
        break;
    }
    case 31: //查询状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 32:  //判断状态
    {
        if (!MOT[MOTOYP].Get_States())
        {
            XP_A(1);            //关吸盘A
            MyDly.YPDLY = 0;      //先清空
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 31;
        }
        break;
    }
    case 33:  //压片延时处理
    {
        if (MyDly.YPDLY < MyData.YPDLY)//压片延时处理
        {
            MyDly.YPDLY++;
            delay_ms(100);
        }
        else
        {
            MyDly.YPDLY = 0;//清零
            XP_A(1);//关吸盘A
            MyWork.FLG_WRK_XYP++;//下一步					
        }
        break;
    }
    case 34:   //获取压片位置，继续压片
    {
        MyWork.FLG_WRK_XYP++;
        Rx_Count = 0;
        break;
    }
    case 35:  //以压片速度压片
    {
        MOT[MOTOYP].Ctrl_Set(MyData.YPEND - MyData.YPWRK, MyData.YPYPSPD, 3);//压片结束位置 
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 36:  //询问状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 37:
    {
        if (!MOT[MOTOYP].Get_States())
        {
            XP_A(1);   //关吸盘A
            XP_B(1);   //关吸盘B
            ZHENKONG_MOTO(1);  //关真空泵
            MyDly.YPDLY = 0;//先清空
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 36;
        }
        break;
    }
    case 38:  //压片延时
    {
        if (MyDly.YPDLY < MyData.YPDLY)//压片延时处理
        {
            MyDly.YPDLY++;
            delay_ms(100);
        }
        else
        {
            MyDly.YPDLY = 0;//清零
            MyWork.FLG_WRK_XYP++;//下一步					
        }
        break;
    }
    case 39:    //使能压片传感器控制
    {
        XP_A(1);    //关吸盘A
        XP_B(1);    //关吸盘B
        ZHENKONG_MOTO(1);    //关真空泵
        MOT[MOTOYP].SetEndCheck(1);
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 40:   //压片电机复位
    {
        MOT[MOTOYP].Ctrl_Set(-MyData.YPEND, MyData.YPSPD, 3);//压片复位
        MyWork.FLG_WRK_XYP++;
        break;
    }
    case 41:  //查询压片电机状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 42:  //判断状态
    {
        if (!MOT[MOTOYP].Get_States())
        {
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 41;
        }
        break;
    }
    case 43:  //判断复位
    {
        if (!MOT[MOTOYP].Rst_Read())//检测到了复位信号
        {
            MyWork.FLG_XYP_WOK = 1;//盖片完成
            Moto_Ya_Error = 0;
            MyWork.FLG_WRK_XYP = 45;//去掉查询吸片位置，因为反馈不准确
        }
        else
        {
            if (Moto_Ya_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Ya_Error++;
                if (Moto_Ya_Error < 18)   //光重新问
                {
                    MyWork.FLG_WRK_XYP = 42;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
                    Moto_Ya_Error = 0;
                    MyWork.FLG_WRK_XYP = 41;//从第41步开始
                }
            }
            else
            {
                MyWork.FLG_WRK_XYP = 0xFB;
                Moto_Ya_Error = 0;      //压片错误置零
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下	
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 13, 0);     //压片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"压片回错误YP43！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 45:  //从工作位置到吸片位置  （吸片位置-工作位置）
    {
        MOT[MOTOXP].Ctrl_Set(MyData.XPXPD - MyData.XPWRK, MyData.XPSPD, 3);//吸片位置
        MyWork.FLG_WRK_XYP++;
        break;
    }
    case 46:
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 47:  //判断状态
    {
        if (!MOT[MOTOXP].Get_States())
        {
            MyWork.FLG_WRK_XYP = 101;//完成一片
        }
        else
        {
            MyWork.FLG_WRK_XYP = 46;
        }
        break;
    }
    case 50:     //废片处理  压片复位
    {
        MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
        MyWork.FLG_WRK_XYP++;//下一步	
        break;
    }
    case 51:  //查询状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 52: //判断状态
    {
        if (!MOT[MOTOYP].Get_States())
        {
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 51;
        }
        break;
    }
    case 53:
    {
        if (!MOT[MOTOYP].Rst_Read())//检测到了复位信号
        {
            Moto_Ya_Error = 0;
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            if (Moto_Ya_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Ya_Error++;
                if (Moto_Ya_Error < 18)   //光重新问
                {
                    MyWork.FLG_WRK_XYP = 52;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOYP].Ctrl_Set(-MyData.YPALL, MyData.YPSPD, 3);//压片复位
                    Moto_Ya_Error = 0;
                    MyWork.FLG_WRK_XYP = 51;//从第51步开始
                }
            }
            else
            {
                MyWork.FLG_WRK_XYP = 0xFA;
                Moto_Ya_Error = 0;      //压片错误置零
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下	
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 13, 0);     //压片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"压片回错误YP53！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    case 54:  //查询吸片位置，扔废片
    {
        MyWork.FLG_WRK_XYP++;
        Rx_Count = 0;
        break;
    }
    case 55:  //去废片位置
    {
        if (FeipianS == 1)             //非片位置在吸片位置
        {
            MOT[MOTOXP].Ctrl_Set(MyData.XPFPD - MyData.XPXPD, MyData.XPSPD, 3);//费片位置						
        }
        else if (FeipianS == 2)       //在工作位置
        {
            MOT[MOTOXP].Ctrl_Set(MyData.XPFPD - MyData.XPWRK, MyData.XPSPD, 3);//费片位置	
        }
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 56:  //查询吸片电机状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 57:  //判断状态
    {
        if (!MOT[MOTOXP].Get_States())
        {
            XP_A(1);     //关吸盘A
            XP_B(1);     //关吸盘B
            ZHENKONG_MOTO(1);    //关吸盘
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 56;
        }
        break;
    }
    case 58:
    {
        MyError.FPDUO++;
        if (MyError.FPDUO > 3)
        {
            MyError.FPDUO = 0;
            My_BEEP.Blink(5, 12, 3);//提示
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 1;//重复
        }
        break;
    }
    case 59:  //碎片太多或者有问题，吸片电机复位
    {
        MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 60:  //询问状态
    {
        MyWork.FLG_WRK_XYP++;//下一步
        break;
    }
    case 61:  //判断状态
    {
        if (!MOT[MOTOXP].Get_States())
        {
            MyWork.FLG_WRK_XYP++;//下一步
        }
        else
        {
            MyWork.FLG_WRK_XYP = 60;
        }
        break;
    }
    case 62: //判读复位点
    {
        if (!MOT[MOTOXP].Rst_Read())//检测到了复位信号
        {
            Moto_Xi_Error = 0;
            MyWork.FLG_WRK_XYP = 0;//结束流程
            MyFengWok.Moto_Xi_ER = 1;
            Feng_Paused = 1;                        //暂停标志
            //封片开始键按下显示暂停
            MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下	
            MyDacai.SetButtonValue(6, 33, 1);
            SoundC = MyFlag.WARNTIME;
            WarningFlag = WarningFlag | 0x01;
            //监控界面2 控件110 显示状态 
            MyDacai.AnimationPlayFrame(18, 16, 0);     //盖玻片缺失
            MyDacai.AnimationPlayFrame(18, 12, 1);   //封片完成
            MyDacai.SetTextValue(18, 1, (uint8_t*)"盖片片缺失YP62！");
            MyDacai.SetScreen(18);//监控状态详情界面
        }
        else
        {
            if (Moto_Xi_Error < 20) //再循环一次  第二次直接报警暂停
            {
                Moto_Xi_Error++;
                if (Moto_Xi_Error < 18)   //光重新问
                {
                    MyWork.FLG_WRK_XYP = 61;
                }
                else  //再重新复位一下
                {
                    MOT[MOTOXP].Ctrl_Set(-MyData.XPXPD, MyData.XPRST, 3);//吸片复位
                    Moto_Xi_Error = 0;
                    MyWork.FLG_WRK_XYP = 60;//从第60步重新检测
                }
            }
            else
            {
                MyWork.FLG_WRK_XYP = 0xEF;
                Moto_Xi_Error = 0;      //压片错误置零
                Feng_Paused = 1;                        //暂停标志
                //封片开始键按下显示暂停
                MyDacai.SetButtonValue(2, 159, 1);       //封片开始暂停键按下	
                MyDacai.SetButtonValue(6, 33, 1);
                SoundC = MyFlag.WARNTIME;
                WarningFlag = WarningFlag | 0x01;
                //监控界面2 控件110 显示状态 
                MyDacai.AnimationPlayFrame(18, 17, 0);     //吸片电机故障
                MyDacai.SetTextValue(18, 1, (uint8_t*)"吸片回错误YP62！");
                MyDacai.SetScreen(18);//监控状态详情界面
            }
        }
        break;
    }
    default: break;
    }
}




/*******************************************************************
*历史记录读函数   读历史记录倒序读取，最新时间在前面
*第5块第80页
*循环6898次，当ID为0XFFFF时终止
*读一次写一次，最后写当天的结构体
********************************************************************/
void FengWork::Read_History(uint16_t  num)
{
    uint32_t Read_Addr;         //要读取的数据地址
    static uint16_t d = 0;                  //
    d = 0;
    //看看有多少历史记录
    if (HisIDNum < 7300)            //先判读历史记录是否有 总结可读取7300条数据
    {
        if (num > HisIDNum)           //如果输入的显示条数大于总的历史记录
        {
            num = HisIDNum;
        }
        for (int16_t i = MyFengWok.HisIDNum; (i >= (MyFengWok.HisIDNum - num + 1)) && (i >= 1); i--)          //倒序  读取的起始地址就从选择的页数开始
        {
            //计算地址   先判断在哪个块上，然后判断在哪个块的那个地址上，然后每8个地址循环一次
            Read_Addr = ((i - 1) % 512) * 8 + (80 + ((i - 1) / 512)) * 4096;
            //先读取数据8个字节
            My_Flash.W25QXX_Read(MyHisOld.U8Data, Read_Addr, 8); //读取Flash	
            //判断数据是否是当天数据   年月日都相同  记录当前储存的位置
            if ((MyHisOld.HisData.YEAR == D_Year) && (MyHisOld.HisData.MONTH == D_Month) && (MyHisOld.HisData.DATE == D_Day))
            {
                if (!Cha_Flag)
                {
                    d = 1;              //表示已经有程序了		
                    FengP_AllNum = MyHisOld.HisData.WRKNUM + FengP_AllNum;      //当日的总制片数			
                    MyHisNew.HisData.ID_Num = MyHisOld.HisData.ID_Num;
                    //制作片数
                    MyHisNew.HisData.WRKNUM = MyHisOld.HisData.WRKNUM;
                    //制片架数
                    MyHisNew.HisData.WRKJNUM = MyHisOld.HisData.WRKJNUM;
                    //年
                    MyHisNew.HisData.YEAR = D_Year;
                    //月
                    MyHisNew.HisData.MONTH = D_Month;
                    //日
                    MyHisNew.HisData.DATE = D_Day;
                    Cha_Flag = 1;
                }
            }
            //显示数据    先判断一下时间是否正确
            if ((MyHisOld.HisData.YEAR < 100) && (MyHisOld.HisData.MONTH < 13) && (MyHisOld.HisData.DATE < 32))
            {
                MyRanseMsg.SHowHisList(ShowData, &MyHisOld.HisData);
                MyDacai.DataList_add(5, 5, (uint8_t*)ShowData);
            }
        }
        MyDacai.SetTextValue(2, 127, FengP_AllNum);//载片架计数	
    }
    if (!d)     //表示没有当天的记录
    {
        if (!Cha_Flag)
        {
            MyHisNew.HisData.ID_Num = HisIDNum < 7300 ? HisIDNum + 1 : 1;
            My_I2C.WriteTwoByte(Add_HisNum, MyHisNew.HisData.ID_Num);//写
            //制作片数
            MyHisNew.HisData.WRKNUM = 0;
            //制作架数
            MyHisNew.HisData.WRKJNUM = 0;
            //年
            MyHisNew.HisData.YEAR = D_Year;
            //月
            MyHisNew.HisData.MONTH = D_Month;
            //日
            MyHisNew.HisData.DATE = D_Day;
            FengP_AllNum = MyHisNew.HisData.WRKNUM;    //当日的总制片数
            MyDacai.SetTextValue(2, 127, FengP_AllNum);//载片架计数
            His_Save();
            Cha_Flag = 1;
        }
    }
}
/*****************************************************
*滴胶函数
*
*****************************************************/
void FengWork::DropGlue(void)
{
    switch (MyWork.FLG_WRK_DJZ)        //
    {
    case 1:    //查询点胶电机的当前位置
    {
        MOT[MOTMTDJ].AskMTAngle();
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            MOT[MOTMTDJ].SetMTMotFlag = 0;
            MyWork.FLG_WRK_DJZ++;
            Rx_Count = 0;
        }
        break;
    }
    case 2:   //去废液瓶位置点胶
    {
        if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000)))   //就在废胶位置
        {
            if (CtrlPenBtnFlag == 1)//是监控界面喷胶按钮
            {
                //PENJAO(0);          //开始喷胶
                CtrlPenBtnFlag = 0;
                MyWork.FLG_WRK_DJZ = 0xFF;//结束
            }
            else if (CtrlPenBtnFlag == 2)//设置界面的取瓶按钮
            {
                CtrlPenBtnFlag = 0;
                MyWork.FLG_WRK_DJZ = 0xFF;//结束
            }
            else
            {
                //PENJAO(0);          //开始喷胶
                if (!MyDly.PQDLY)
                    MyDly.PQDLY = 1;
                MyWork.FLG_WRK_DJZ++;//下一步
            }
        }
        else
        {
            MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJSPD, MyData.DJFJW);  //工作速度去废胶瓶位置
            if (MOT[MOTMTDJ].SetMTMotSucFlag)
            {
                MyWork.FLG_WRK_DJZ++;//下一步
            }
        }
        break;
    }
    case 3:
    {
        MOT[MOTMTDJ].AskMTAngle();
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            MyWork.FLG_WRK_DJZ++;
            Rx_Count = 0;
        }
        break;
    }
    case 4:   //去废液瓶位置点胶
    {
        if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000)))   //就在废胶位置
        {
            if (CtrlPenBtnFlag == 1)//是监控界面喷胶按钮
            {
                //PENJAO(0);          //开始喷胶
                CtrlPenBtnFlag = 0;  //
                MyWork.FLG_WRK_DJZ = 0xFF;//结束
            }
            else if (CtrlPenBtnFlag == 2)//设置界面的喷胶
            {
                CtrlPenBtnFlag = 0;
                MyWork.FLG_WRK_DJZ = 0xFF;//结束
            }
            else
            {
                //PENJAO(0);          //开始喷胶
                if (!MyDly.PQDLY)
                    MyDly.PQDLY = 1;
                MyWork.FLG_WRK_DJZ++;//下一步
            }
        }
        else
        {
            MyWork.FLG_WRK_DJZ = 3;
        }
        break;
    }
    case 5:
    {
        if (!MyDly.PQDLY)//喷胶结束，去浸泡位置
        {
            //PENJAO(1);          //关闭喷胶
            FJPenEndDelay = MyData.powerOnGlueDelay;
            MOT[MOTMTDJ].SetMTMotFlag = 0;
            MyWork.FLG_WRK_DJZ++;
        }
        break;
    }
    case 6:
    {
        if (!FJPenEndDelay)
        {
            MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJSPD, MyData.DJJZW);//开机到浸针位置
            MyWork.FLG_WRK_DJZ++;
        }
        break;
    }
    case 7:
    {
        if (MOT[MOTMTDJ].SetMTMotSucFlag)
        {
            MyWork.FLG_WRK_DJZ++;
        }
        else
        {
            MyWork.FLG_WRK_DJZ--;
        }
        break;
    }
    case 8:
    {
        MOT[MOTMTDJ].AskMTAngle();
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            if ((MOT[MOTMTDJ].Code > (MyData.DJJZW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJJZW + 1000)))
            {
                MyWork.FLG_WRK_DJZ = 0xFF;
            }
            else
                MyWork.FLG_WRK_DJZ = 6;
        }
        break;
    }
    //盖片工作
    case 11:
    {
        MOT[MOTMTDJ].SetMTMotFlag = 0;
        MyWork.FLG_WRK_DJZ = 0xB0;
        break;
    }
    case 0xB0:
    {
        MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJSPD, MyData.DJFJW);//点胶的时候先到废液瓶位置
        MyWork.FLG_WRK_DJZ = 12;
        break;
    }
    case 12:
    {
        if (MOT[MOTMTDJ].SetMTMotSucFlag)
        {
            MOT[MOTMTDJ].AskMTAngle();
            MyWork.FLG_WRK_DJZ++;
        }
        else
        {
            MyWork.FLG_WRK_DJZ = 0xB0;
        }
        break;
    }
    case 13:
    {
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            if ((MOT[MOTMTDJ].Code > (MyData.DJFJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJFJW + 1000)))
            {
                FJPenDelay = MyData.DJFJYT;
                //PENJAO(0);          //开始喷胶
                MyWork.FLG_WRK_DJZ++;
            }
            else
            {
                MyWork.FLG_WRK_DJZ--;
            }
        }
        else
        {
            MyWork.FLG_WRK_DJZ--;
        }
        break;
    }
    case 14:
    {
        if (!FJPenDelay)//废胶倒计时结束结束
        {
            //PENJAO(1);          //关闭喷胶
            MyWork.FLG_WRK_DJZ++;
            MOT[MOTMTDJ].SetMTMotFlag = 0;
        }
        break;
    }
    case 15:
    {
        MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJSPD, MyData.DJTQW);//点胶电机去点抬起胶位置。
        if (MOT[MOTMTDJ].SetMTMotSucFlag)
        {
            MyData.MTSendTim = 1;
            MOT[MOTMTDJ].AskMTAngleFlag = 0;
            MyWork.FLG_WRK_DJZ++; //下一步
        }
        break;

    }
    case 16:
    {
        MOT[MOTMTDJ].AskMTAngle();
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            if ((MOT[MOTMTDJ].Code > (MyData.DJTQW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJTQW + 1000)))
            {

                MyWork.FLG_WRK_DJZ = 0xE0;
                MyData.MTSendTim = 0;
            }
        }

        else  //5S还没到就重新发送一遍
        {
            if (MyData.MTSendTim > 4)
            {
                MyData.MTSendTim = 0;
                MOT[MOTMTDJ].SetMTMotFlag = 0;
                MyWork.FLG_WRK_DJZ = 15;
            }

        }
        break;
    }
    case 17:
    {
        MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJSPD, MyData.DJDJW);//点胶电机去点抬起胶位置。
        if (MOT[MOTMTDJ].SetMTMotSucFlag)
        {
            MyData.MTSendTim = 1;
            MOT[MOTMTDJ].AskMTAngleFlag = 0;
            MyWork.FLG_WRK_DJZ++; //下一步
        }
        break;

    }
    case 18:
    {
        MOT[MOTMTDJ].AskMTAngle();
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            if ((MOT[MOTMTDJ].Code > (MyData.DJDJW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJDJW + 1000)))
            {
                MyWork.FLG_WRK_DJZ = 0xFF;
                MyData.MTSendTim = 0;
            }
        }
        else  //5S还没到就重新发送一遍
        {
            if (MyData.MTSendTim > 4)
            {
                MyData.MTSendTim = 0;
                MOT[MOTMTDJ].SetMTMotFlag = 0;
                MyWork.FLG_WRK_DJZ = 17;
            }
        }
        break;
    }
    //点胶针复位
    case 21:     //点胶针电机先复位
    {
        //MTSetMot(u8 cmd,u8 dir,u16 speed,u16 Angle)
        Rx_Count = 0;
        MOT[MOTMTDJ].SetMTMotFlag = 0;
        MyWork.FLG_WRK_DJZ = 0xA0;
        break;
    }
    case 0xA0:
    {
        MOT[MOTMTDJ].MTSetMot(0xA4, 0x00, MyData.DJRST, MyData.DJJZW);//开机到浸针位置
        MyWork.FLG_WRK_DJZ = 22;
        break;
    }
    case 22:  //发生成功查询电机角度
    {
        if (MOT[MOTMTDJ].SetMTMotSucFlag)     //接收成功
        {
            MOT[MOTMTDJ].AskMTAngle();
            MyWork.FLG_WRK_DJZ++;
        }
        else
        {
            MyWork.FLG_WRK_DJZ = 0xA0;       //重新查询编码器值
        }
        break;
    }
    case 23:
    {
        if (MOT[MOTMTDJ].AskMTAngleSuFlag)
        {
            if ((MOT[MOTMTDJ].Code > (MyData.DJJZW - 1000)) && (MOT[MOTMTDJ].Code < (MyData.DJJZW + 1000)))
            {
                MyWork.FLG_WRK_DJZ = 0xFF;
            }
            else
            {
                MyWork.FLG_WRK_DJZ = 21;
            }
        }
        else
        {
            MyWork.FLG_WRK_DJZ = 22;       //重新查询编码器值
        }
        break;
    }
    default: break;
    }
}
/***************************************************
*历史记录存储
*这里就是直接存储也不筛选，ID是多少就直接存在这个扇区
****************************************************/
void FengWork::His_Save(void)
{
    MyDacai.ReadRTCTime();
    delay_ms(100);
    if ((D_Year < 100) && (D_Month < 13) && (D_Day < 32))
    {
        MyHisNew.HisData.YEAR = D_Year;
        //月
        MyHisNew.HisData.MONTH = D_Month;
        //日
        MyHisNew.HisData.DATE = D_Day;
    }
    delay_ms(100);
    My_Flash.W25QXX_Write(MyHisNew.U8Data, ((MyHisNew.HisData.ID_Num - 1) % 512) * 8 + (80 + ((MyHisNew.HisData.ID_Num - 1) / 512)) * 4096, 8);
    delay_ms(100);
    //NET历史记录
    MyRanseMsg.NetHistory_Data(Produc_WLUser, Produc_N, &MyHisNew.HisData);
}

/****************************************************
*封片测试函数，只有在root1界面时调用
*吸片电机复位、压片电机复位、盖片检测、升降复位
*叉子复位、推片复位、点胶针、载玻片检测
*
******************************************************/
void FengWork::FengpianIN_Test(void)
{
    //首先判断是否在root1界面
    if (Roor1_Flag == 1)
    {
        //查询吸片电机复位  直接判断
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOXP].Rst_Read())//没有吸片复位信号
        {
            MyDacai.AnimationPlayFrame(6, 11, 1);
        }
        else              //有吸片复位信号
        {
            MyDacai.AnimationPlayFrame(6, 11, 0);
        }
        //查询压片电机复位 
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOYP].Rst_Read())
        {
            MyDacai.AnimationPlayFrame(6, 12, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 12, 0);
        }
        //压片的盖片检测
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOYP].End_Read())//检测到了片子信号
        {
            MyDacai.AnimationPlayFrame(6, 13, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 13, 0);
        }
        //推片终点
        delay_ms(10);    //延时10ms判断状态
        if (!BDP_END)                    //推片后检测
        {
            MyDacai.AnimationPlayFrame(6, 14, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 14, 0);
        }
//        //取架信号
//        delay_ms(10);    //延时10ms判断状态
//        if (!Qujia_IN)                    //取架信号
//        {
//            MyDacai.AnimationPlayFrame(6, 15, 1);
//        }
//        else
//        {
//            MyDacai.AnimationPlayFrame(6, 15, 0);
//        }
        //升降电机复位
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOSJ].Rst_Read())
        {
            MyDacai.AnimationPlayFrame(6, 16, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 16, 0);
        }
        //叉子电机复位
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOCZ].Rst_Read())
        {
            MyDacai.AnimationPlayFrame(6, 17, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 17, 0);
        }
        //推片电机复位
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOTP].Rst_Read())
        {
            MyDacai.AnimationPlayFrame(6, 18, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 18, 0);
        }
        //点胶针信号
        //		if(!Dj_IN)                    //判断点胶针是否放上
        //		{
        //			MyDacai.AnimationPlayFrame(6,19,1);
        //		}	
        //        else
        //		{
        //			MyDacai.AnimationPlayFrame(6,19,0);
        //		}


        // //罩子检测

        // if (Zhaozi)                    //判断罩子是否合上\/
        // {
        //     MyDacai.AnimationPlayFrame(6, 20, 1);
        // }
        // else
        // {
        //     MyDacai.AnimationPlayFrame(6, 20, 0);
        // }

        //小车电机复位
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOCar].Rst_Read())
        {
            MyDacai.AnimationPlayFrame(6, 21, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 21, 0);
        }
        //小车终点检测
        delay_ms(10);    //延时10ms判断状态
        if (!MOT[MOTOCar].End_Read())//检测到了片子信号
        {
            MyDacai.AnimationPlayFrame(6, 22, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 22, 0);
        }
        //取架时架子检测
        delay_ms(10);    //延时10ms判断状态
        // if (!JiaQ_IN)                    //架子在位信号
        // {
        //     MyDacai.AnimationPlayFrame(6, 23, 1);
        // }
        // else
        // {
        //     MyDacai.AnimationPlayFrame(6, 23, 0);
        // }
        delay_ms(10);    //延时10ms判断状态
        //载玻片检测
        if (!BDP_RET)
        {
            MyDacai.AnimationPlayFrame(6, 24, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(6, 24, 0);
        }
    }
}



