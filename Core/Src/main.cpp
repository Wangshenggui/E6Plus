/*
 ****************************************************************************************************
 *E6PlusH7全自动染色封片机主控程序
 ****************************************************************************************************
 */
 #ifdef __cplusplus
 extern "C" {
 #endif
 #include "delay.h"
 /* #include "ff.h" */  
 /* #include "diskio.h" */		      /* FatFs lower layer API */
 /* #include "exfuns.h" */
 #ifdef __cplusplus
 }
 #endif
 #include "main.h"
 #include "FengpianMsg.h"
 #include "usart.h"
 #include "FluidPath.h"
 
 // BSP
 #include "DigitalInput.h"
 // MID
 #include "DI_fsm.h"
 #include "MotorReset_fsm.h"
 // APP
 #include "DI_control.h"
 #include "MotorReset.h"
 #include "InOutVat.h"
 
 //////////////////C++对象实例化/////////////////////////////
Uart USBTTL_uart1;
Uart Dacai_uart2;
Uart My485_uart3;
Uart My232_uart4;
Uart My485_uart6;
Uart MyNet_uart7;
Uart MyM2_uart8;
Timr My_APP_Tim;
Indicator My_LED, My_BEEP, My_RGBLED1, My_RGBLED2;
Softi2c MYRTC;
EESofti2c My_I2C;
Spi My_Flash;
MSG SoundMsg;
Adc My_Adc;
Dac My_Dac;
MOTO MOT[15];
Code CODE1, CODE2;
Can MyRcan1, MyFcan2;
struct TIME NowTM;
struct CLK_Time SetNowTM;
DACAI MyDacai;
RanseMsg MyRanseMsg;
FengWork MyFengWok;
DATA_Str MyData;
ErrorFlag MyError;
WRK_Str MyWork;
Flag_Str MyFlag;
RST_Str MyRst;
Page_Str MyFengMsg;
Hand_Str MyHand;
Dly_Str MyDly;
Enable_Str MyEnable;
ProgRun_Str MyProgRun[RunALL];
Zhan_Str MyZhan[GangALL];
History_StrUni MyHisNew;
History_StrUni MyHisOld;

 //////////////////变量定义/////////////////////////////
uint8_t Count100ms = 0;
uint16_t Count1S = 0;
uint8_t Key_Count = 0, Key_Processed = 0;
uint8_t Key_Count1 = 0, Key1_Processed = 0;
uint16_t Show1S = 0;
uint8_t Count5S = 0;
u8 Beng1CountS;
u8 Beng2CountS;
uint16_t Beng1CloseDelay;
uint16_t Beng2CloseDelay;
uint8_t FengCount10S;
u8 AllSuspend, AllStart;
u8 SuspendFlag;
u8 WarnMoto;
uint16_t Ran_Paused = 0;
uint16_t Feng_Paused = 0;
uint16_t RunPage = 0;
uint8_t ShowData[RXDATA_MAX_SIZE];
uint8_t Pag_Num;
uint16_t Chexiao1 = 0;
u8 RxTx;
u8 Q_StartFlag, StartFlag, StartFlag1;
u8 MotSet;
u8 DealFlag;
uint8_t Fengpian_State;
uint8_t RanseFengJia_Flag;
uint16_t Location_long;
uint8_t SoundTCount;
int8_t SoundC;
uint8_t WarningFlag;
uint8_t WarningFlag1;
uint16_t ADCTemp[5];
uint8_t ADCcount = 0;
uint8_t ADCEndFlag;
uint8_t sendFlag;
uint8_t D_Year, D_Month, D_Day, D_Hour, D_Min, D_S;
uint8_t TimeData[6];
uint8_t WaterError;
uint8_t WaterError1;
uint8_t Water_OpenFlag;
uint8_t Waterdata1, Waterdata2;
uint8_t WaterErrorCNT;
uint8_t Roor1_Flag;
uint16_t FengP_AllNum;
uint8_t ChaZiErrorFlag;
uint8_t ChaZiErrorFlag1;
uint8_t ChaZiErrorCount;
uint8_t Modify_flag;
uint8_t First_boot_flag;
uint8_t Sendflag;
uint8_t IN_Gang_Num;
uint8_t PD_Data[42];
uint8_t Power_Down_flag;
uint8_t Power_Pro_Num;
uint8_t Heat1_Warn_flag;
uint8_t Heat2_Warn_flag;
uint16_t Penjiao_timeAdd;
uint8_t CarZhan;
uint8_t CarRanZhan;
uint8_t D_Week;
uint16_t Timer_Speed;
uint16_t TempSpeed;
uint8_t Cha_Flag;
uint16_t XiaoShow;
uint8_t XiaoYShow;
uint16_t Feng_Run;
uint16_t Net_Run;
uint16_t Ran_Run;
uint16_t Rset_Flag;
uint16_t MachError;
uint8_t FengOnlyFlag;
uint16_t Produc_N;
uint16_t Produc_WLUser;
uint8_t ChangUserEn;
uint8_t PJBC[10];
uint8_t CZLYTim, CZLYTemp;
u16 GangUsenum[28];
uint8_t Reg_ContrlNum;
u8 ProgPag;
u8 PGNum;
u8 GangSeN;
u8 ARSGangSeN;
u8 JiaZiFlag;
u8 BP_FAN_EnFlag;
u8 NetRealTimFlag;
u8 XYZMOTOEFlag;
uint8_t CtrlPenBtnFlag;
uint16_t FJPenEndDelay;
uint16_t FJPenDelay;
uint16_t MTJDZH;
int32_t LSCode;
volatile uint8_t Ranse_Count_Num;
uint8_t Test_Start;

//////////////////HAL句柄和缓冲区定义/////////////////////////////
UART_HandleTypeDef USART1_Handler;
u8 usart1_send_flag;
uint8_t len2;
DMA_HandleTypeDef HAL_DMA_USART1_RX_Handle;
DMA_HandleTypeDef HAL_DMA_USART1_TX_Handle;
u8 USART1_RX_BUF[200];
// g_tim5_handle, g_tim7_handle 在 Interface.cpp 中定义
// g_fdcan1x_handle, g_fdcan2x_handle 在 Interface.cpp 中定义
// g_fdcan1x_rxheade, g_fdcan2x_rxheade 在 Interface.cpp 中定义
// UART_HandleTypeDef g_uart1_handle;
// UART_HandleTypeDef g_uart2_handle;
// UART_HandleTypeDef g_uart3_handle;
// UART_HandleTypeDef g_uart4_handle;
// UART_HandleTypeDef g_uart6_handle;
// UART_HandleTypeDef g_uart7_handle;
// UART_HandleTypeDef g_uart8_handle;
// uint8_t g_rx1_buffer[200];
// uint8_t g_rx2_buffer[200];
// uint8_t g_rx3_buffer[1];
// uint8_t g_rx4_buffer[1];
// uint8_t g_rx6_buffer[1];
// uint8_t g_rx7_buffer[1];
// uint8_t g_rx8_buffer[1];
 
 //////////////////函数声明/////////////////////////////
 //接收从板反馈处理
 void CmdProcess(void);
 //清空命令内容
 void ClearCmd(void);
 /*****************************************************
 *开机读取显示信息
 *更新显示屏数据，更新程序结构体数据
 *****************************************************/
 void OpenShowData(void);
 void Warn_Sound(void);
 void Task100ms(void);
 void IN_KEY_Control(void);    //流水检测
 void CanRProcessSlave(void);  //染色部分从板CAN信息处理
 void CanFProcessSlave(void);  //从板CAN信息处理
 void Cmd485Process(void);     //485通信
 void TestRanse(void);
 /********************
 整体复位函数
 ***************************/
 void MotoAllRest(void);
 u16 temp = 1, test;
 u16 TEST1, POSITION2;
 
 void InfoShowCtrl(void);//页面处理函数
 extern void PageMotoCtrlFeng(uint8_t Cmd);//*封片机电机控制页面按键响应
 
 
 extern uint8_t abc;
 /********************************************************
 **主函数
 **主入口函数
 *********************************************************/
 int main(void)
 {
//     u32 total, free;
     sys_cache_enable();                            /* 打开L1-Cache 一级缓存 */
     HAL_Init();                                    /* 初始化HAL库 */
     sys_stm32_clock_init(160, 5, 2, 4);            /* 设置时钟, 400Mhz */
     delay_init(400);                               /* 延时初始化 */
     USBTTL_uart1.Begin(1, 115200);                   //大彩屏（原电脑接口CH340），波特率改为57600
     // Dacai_uart2.Begin(2, 115200);                 //串口2已改为备用，原屏幕功能移至串口1
     My485_uart3.Begin(3, 115200);                   //485 串口3通讯   网络模块
     My232_uart4.Begin(4, 9600);                     //232 串口4通讯
     My485_uart6.Begin(6, 9600);                     //485 串口6通讯   连接温控器
     MyNet_uart7.Begin(7, 115200);                   //NET转串口7通讯
     My_APP_Tim.BeginUs(5);                         //10us
     My_APP_Tim.BeginMs(10);                        //10MS  
     IN_GPIO_Init();                                //输入配置
     EXTIX_Init();                                  //断电外部中断配置
     OUT_GPIO_Init();                               //输出配置
     MYRTC.Begin();                                 //IIC RTC引脚和EEPROM引脚初始化
     My_Flash.Begin();                              //FLASH 初始化
     My_LED.Begin(0);                               //LED
     My_BEEP.Begin(10);                             //BEEP
     MyDacai.begin(&USBTTL_uart1);              //大彩屏，使用串口1（USART1）
     if (My_I2C.Check())
     {
         My_LED.Blink(20, 50);
         My_BEEP.Blink(10, 28, 3);
     }
     My_Adc.Begin();                                //ADC初始化
     My_Dac.Begin();                                //DAC初始化
     MYRTC.RTC_Get_Time(&NowTM);                     //获取当前系统时间
     MyDacai.SetTextValue(0, 3, (uint8_t*)"读取时间...");//显示程序修改的月份也代表程序版本了
     while (!MyDacai.TMIER)//读取时间
     {
         MyDacai.ReadRTCTime();
         delay_ms(100);
     }
     CODE1.Begin(3);                                 //编码器1
     CODE2.Begin(4);                                 //编码器2
     MyRcan1.Begin(1);                               //MyCan1初始化
     MyFcan2.Begin(2);                               //MyCan2初始化
     MAITA_POW(0); //开机点胶针供电
     RS_485_TX6_ENABLE();
     First_boot_flag = 0;                             //第一次开机标志位
     OpenShowData();
     ChangUserEn = 0;
     My485_uart6.Light(0x03);                       //开机完成显示蓝灯待机
 
     MyDacai.SetScreen(0);
     MyDacai.SetScreen(0);
     delay_ms(100);
     MyDacai.SetScreen(0);
 //	My_Flash.W25QXX_Erase_Chip();
 //	My_Flash.W25QXX_Erase_Sector(0);
 //	My_Flash.W25QXX_Erase_Sector(1);
 //	My_Flash.W25QXX_Erase_Sector(2);
     
 //	My_Flash.W25QXX_Erase_Sector(3);
    //  MyRanseMsg.Gang_first_boot();
    //  MyRanseMsg.ReadGang_data();
    // MyRanseMsg.First_boot();

    
    // while(1)
    // {
    //     Valve_CtrlPath(PPumpSourceXYLENE, PPumpDestPump);
    // }
     
 //	while(1)
 //	{
 //	CUGANG_DENG(1);
 //		delay_ms(200);
 //		CUGANG_DENG(0);
 //		delay_ms(200);
 //	}
     /////////////////////////////////////////////////////
     /*********** 初始化BSP ************/
     // 初始化KEY
      DI_Init();
      
     /*********************************/
     /*********** 初始化MID ************/
     
     /*********************************/
     /*********** 初始化APP ************/
     // 初始化按键
      app_di_fsm_init();
     /*********************************/
      
     
     /* 电机复位初始化 */
     MotorRest_Init();
 
     // 先复位电机
     while ((MyRst.FLG_RST_FALL != 0x80) || (MyRst.FLG_RST_RALL != 0xff))             //封片总复位   染色总复位
     {
         CanFProcessSlave();                           //封片部分CAN2通讯数据处理
         CanRProcessSlave();                         //染色部分CAN1通讯数据处理
 
         uint32_t tick = HAL_GetTick();
         // 运行电机复位状态机
         Motor_Rest_FSM_Run(tick);
         
         // 脉塔点胶复位，移动到浸针位
         MyFengWok.MaiTaRest();
         
         MyRanseMsg.RestXYZ(4);
         MyRanseMsg.WarningClear(WarnMoto);//解除故障
         if (Ran_Paused == 1)    //暂停
         {
             Ran_Paused = 2;
         }
         else if (Ran_Paused == 3)   //继续运行   
         {
             MyRanseMsg.WarnClearStep = 1;
             MyRanseMsg.RstWarnCount = 0;
             Ran_Paused = 0;
             WarningFlag = WarningFlag & 0x02;           //将错误消除
             MyDacai.AnimationPlayFrame(18, 19, 1);     //Z轴错误
             MyDacai.AnimationPlayFrame(18, 21, 1);     //X轴错误
             MyDacai.AnimationPlayFrame(18, 23, 1);     //Y轴错误	
             MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息！");//显示运行信息
         }
     }
     My_I2C.WriteTwoByte(Add_Z_JB_SPD, (uint16_t)20000);
     while (1)
     {
         InfoShowCtrl();
         Cmd485Process();                              //485温控器
         CanFProcessSlave();                           //封片部分CAN2通讯数据处理
         CanRProcessSlave();                         //染色部分CAN1通讯数据处理
         
         uint32_t tick = HAL_GetTick();
         
         // 运行数字输入状态机，检测按键和光电门
         app_di_fsm_run(tick);
         // 运行进出缸程序状态机
         InOutVat_Fsm(tick);
 
        //  static uint32_t test_tick = 0;
        //  static uint8_t flag = 0;
        //  // 进缸检测
        //  if ((!JIAGANG_IN) && (flag == 0) && (JINGANG_IN))
        //  {
        //      delay_ms(5);
        //      if (!JIAGANG_IN)
        //      {
        //          flag = 1;
        //          test_tick = HAL_GetTick();
        //      }
        //  }
        //  // 一秒内视为进缸
        //  if (HAL_GetTick() - test_tick <= 1000)
        //  {
        //      if ((flag == 1) && (!JINGANG_IN))
        //      {
        //          flag = 0;
        //          JINGANG_DENG(0);     // Start按键灯亮
        //          Test_Start = 1;
        //      }
        //  }
        //  else if (HAL_GetTick() - test_tick >= 1500)
        //  {
        //      flag = 0;
        //  }
 
        //  if (Test_Start == 1) {
        //      Test_Start = 0;
        //      TestRanse();
        //  }
 
 
        //  if (BP_FAN_EnFlag)    //玻片吹风打开才可以吹风
        //  {
        //      if (!JiaQ_IN && Fengpian_State == 1)//检测到架子且工位架子数大于0
        //      {
        //         //  FengChuiJia(0);//风扇吹架开
        //      }
        //      else
        //      {
        //         //  FengChuiJia(1);//风扇吹架关					
        //      }
        //  }
 //        if (!Qujia_IN)    //检测到架子且工位架子数大于0
 //        {
 //            WarningFlag1 = 0;
 //            if (JiaQ_IN)     //没有架子而且小车没有占用
 //            {
 //                if (((!CarRanZhan) && (!CarZhan)))
 //                {
 //                    //小车使能
 //                    CAR_EN_CTRL(1);
 //                    CUGANG_DENG(1);
 //                    if ((MyWork.FLG_Cha_WOK != 1) && (Fengpian_State == 3))    //叉子不在水平位置
 //                    {
 //                        CUGANG_DENG(1);
 //                        Feng_Paused = 0;          //开始
 //                        MyDacai.AnimationPlayFrame(18, 12, 1);     //
 //                        MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息
 //                        CarRanZhan = 0;
 //                        if (Modify_flag == 0)  //没有任务
 //                        {
 //                            My485_uart6.Light(0x03);            //蓝灯  
 //                        }
 //                        else
 //                        {
 //                            My485_uart6.Light(0x02);            //绿灯
 //                        }
 //                        Fengpian_State = 0;         //封片状态置零，叉子到水平位置									 
 //                    }
 //                    else
 //                    {
 //                        CUGANG_DENG(1);
 //                        Feng_Paused = 0;          //开始
 //                        MyDacai.AnimationPlayFrame(18, 12, 1);     //
 //                        MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息
 //                        WarningFlag = WarningFlag & 0x01;      //将封片完成报警清空
 //                        if (Modify_flag == 0)  //没有任务
 //                        {
 //                            My485_uart6.Light(0x03);            //蓝灯  
 //                        }
 //                        else
 //                        {
 //                            My485_uart6.Light(0x02);            //绿灯
 //                        }
 //                        //CarRanZhan=0;
 //                    }
 //                    if (JiaZiFlag)
 //                    {
 //                        MyDacai.SetScreen(2);//返回监控界面	
 //                        JiaZiFlag = 0;
 //                    }
 //                }
 //            }
 //            else  //取架检测位置有信号
 //            {
 //                JiaZiFlag = 1;
 //                MyDacai.SetScreen(21);//提示界面
 //            }
 //        }
 
         MyRanseMsg.RestXYZ(MyRanseMsg.XYZrst); //XYZ复位
         if (!Ran_Paused)   //不是染色机暂停状态
         {
             MyRanseMsg.MoveUpDown();//后退升起
             MyRanseMsg.MoveGoto();//去抓
             MyRanseMsg.MoveMove();//去放
             MyRanseMsg.TestXY();//测试XY
             MyRanseMsg.TestXY1();//测试XY
             MyRanseMsg.DownZ();  //Z轴下降
             MyRanseMsg.CZTest(); //放入叉子	
             MyRanseMsg.HandWork();//先运行
             MyRanseMsg.ProgWork();//再分配
             //					MyRanseMsg.ZeroMX();  //X轴零点保存
             //					MyRanseMsg.ZeroMY();  //Y轴零点保存
             //					MyRanseMsg.ZeroMZ();  //Z轴零点保存
             if (WarnMoto != 0)
             {
                 MyRanseMsg.WarningClear(WarnMoto);//解除故障	
             }
         }
         else
         {
             if (Ran_Paused == 1)    //暂停
             {
                 Ran_Paused = 2;
                 if (Modify_flag == 0)  //没有任务
                 {
                     My485_uart6.Light(0x03);            //蓝灯  
                 }
                 else
                 {
                     My485_uart6.Light(0x02);            //绿灯
                 }
             }
             else if (Ran_Paused == 3)   //继续运行   
             {
                 if (WaterError1)   //如果是水报警
                 {
                     Waterdata1 = 0;
                     Waterdata2 = 0;
                     WaterError1 = 0;
                 }
                 else
                 {
                     MyRanseMsg.WarnClearStep = 1;
                 }
                 MyRanseMsg.SendCount = 0;
                 Ran_Paused = 0;
                 WarningFlag = WarningFlag & 0x02;            //将错误消除
                 MyDacai.AnimationPlayFrame(18, 18, 1);     //进水异常
                 MyDacai.AnimationPlayFrame(18, 19, 1);       //Z轴错误
                 MyDacai.AnimationPlayFrame(18, 20, 1);     //排水异常
                 MyDacai.AnimationPlayFrame(18, 21, 1);     //X轴错误
                 MyDacai.AnimationPlayFrame(18, 22, 1);     //缺少试剂
                 MyDacai.AnimationPlayFrame(18, 23, 1);     //Y轴错误	
                 My485_uart6.Light(0x02);                 //绿灯
                 MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息！");//显示运行信息
             }
         }
         if (!Feng_Paused)   //不是封片机暂停状态
         {
             MyFengWok.MotoChackJia(1);
             MyFengWok.MotoChackTui();
             MyFengWok.MotoChackYa();
             MyFengWok.DropGlue();
         }
         else
         {
             MyFengWok.MotoKaPian();
             if (Feng_Paused == 1)    //暂停
             {
                 if (MyFengWok.PenjiaoFlag)  //喷胶标志位电磁阀是打开的
                 {
                    //  //PENJAO(1);           //停止喷胶
                 }
                 Feng_Paused = 2;
             }
             else if (Feng_Paused == 3)   //继续运行   
             {
                 WarningFlag = WarningFlag & 0x02;      //将错误消除
                 Feng_Paused = 0;
                 if (MyFengWok.PenjiaoFlag)  //喷胶标志位电磁阀是打开的
                 {
                    //  //PENJAO(0);              //继续喷胶
                     MyFengWok.PenjiaoFlag = 0;
                 }
                 MyDacai.AnimationPlayFrame(18, 10, 1);     //卡片故障
                 MyDacai.AnimationPlayFrame(18, 11, 1);     //推片电机故障
                 MyDacai.AnimationPlayFrame(18, 13, 1);     //压片电机故障
                 MyDacai.AnimationPlayFrame(18, 15, 1);     //升降电机故障
                 MyDacai.AnimationPlayFrame(18, 16, 1);     //盖玻片缺失
                 MyDacai.AnimationPlayFrame(18, 17, 1);     //吸片电机故障
                 if (MyWork.FLG_WRK_CCD == 0xFE)       //叉子回错误，然后继续返回，
                 {
                     MyWork.FLG_WRK_CCD = 7;
                     RanseFengJia_Flag = 1;    //放入叉子
                 }
                 else if (MyWork.FLG_WRK_CCD == 0xFC)       //转运车不到位
                 {
                     MyWork.FLG_WRK_CCD = 3;
                     RanseFengJia_Flag = 1;    //放入叉子
                 }
                 if (MyWork.FLG_WRK_TPS == 0xFE)    //推片回错误 
                 {
                     MyWork.FLG_WRK_TPS = 1;       //从1重新开始
                 }
                 else if (MyWork.FLG_WRK_TPS == 0xFD)  //卡片了
                 {
                     MyWork.FLG_WRK_TPS = 1;       //从1重新开始
                 }
                 else if (MyWork.FLG_WRK_TPS == 0xFC)  //升降回错误
                 {
                     MyWork.FLG_WRK_TPS = 4;       //从4重新开始
                 }
                 else if (MyWork.FLG_WRK_TPS == 0xFB)  //推片回错误
                 {
                     MyWork.FLG_WRK_TPS = 23;       //从23重新开始
                 }
                 else if (MyWork.FLG_WRK_TPS == 0xFA)	//卡片故障
                 {
                     MyWork.FLG_WRK_TPS = 24;       //从42重新开始
                     MyWork.FLG_WRK_XYP = 0;
                 }
                 else if (MyWork.FLG_WRK_TPS == 0xF0) //升降复位错误
                 {
                     MyWork.FLG_WRK_TPS = 51;       //从51重新开始
                 }
                 //吸片压片电机错误
                 if (MyWork.FLG_WRK_XYP == 0xFE)   //压片回错误
                 {
                     MyWork.FLG_WRK_XYP = 1;        //从第一步开始
                 }
                 else if (MyWork.FLG_WRK_XYP == 0xFD)  //吸片回错误
                 {
                     MyWork.FLG_WRK_XYP = 5;        //从第5步开始
                 }
                 else if (MyFengWok.Moto_Xi_ER == 0x01)  //没有盖玻片了
                 {
                     MyFengWok.Moto_Xi_ER = 0;
                     MyWork.FLG_WRK_XYP = 1;        //加上盖玻片从第1步开始
                 }
                 //卡片故障
                 if (MyWork.FLG_KaPian_WOK == 0xFE)   //压片回错误
                 {
                     MyWork.FLG_KaPian_WOK = 1;        //从第一步开始
                 }
                 else if (MyWork.FLG_KaPian_WOK == 0xFD) //吸片回错误
                 {
                     MyWork.FLG_KaPian_WOK = 7;        //从第7步开始
                 }
                 //取架故障
                 if (MyWork.FLG_WRK_CCD == 0xFD)
                 {
                     MyWork.FLG_WRK_CCD = 13;            //重新复位
                 }
                 //小车入错误
                 if (ChaZiErrorFlag1)
                 {
                     ChaZiErrorFlag1 = 0;
                     MyRanseMsg.CZtest = 4;
                 }
             }
         }
         if (Show1S >= 100)     //1S到了 该刷新屏幕了
         {
             if (Pag_Num == 3)      //在运行界面
             {  //刷新运行显示界面
                 if (!RunPage)     //第一页
                 {
                     for (uint8_t i = 0;i < 14;i++)    //运行页能显示14个程序
                     {
                         if (MyProgRun[i].progNum)   //有程序运行
                         {
                             if (MyProgRun[i].chexiao)    //如果本程序需要撤销
                             {
                                 MyDacai.SetTextValue(3, 6 + i, (uint8_t*)"等待撤销...");
                             }
                             else
                             {
                                 MyRanseMsg.SHowRunList(ShowData, i + 1, &MyProgRun[i]);//数据处理	
                                 MyDacai.SetTextValue(3, 6 + i, ShowData);//显示运行信息
                             }
                         }
                         else//空
                         {
                             MyDacai.SetTextValue(3, 6 + i, (uint8_t*)"    ");//显示运行信息
                         }
                     }
                 }
             }
             if (NetRealTimFlag == 1)
             {
                 //发送NET运行信息
                 for (uint8_t i = 0;i < 14;i++)
                 {
                     if (MyProgRun[i].progNum)   //有程序运行   设备号  ID 运行结构  封片数量
                     {
                         MyRanseMsg.NetRun_Data(Produc_WLUser, Produc_N, i + 1, &MyProgRun[i], FengP_AllNum);
                     }
                 }
             }
             //语音处理
             if ((WarningFlag || WarningFlag1) && (!SoundC))     //有要提示的了
             {
                 SoundTCount++;
                 if (SoundTCount > MyFlag.WARNINTER)
                 {
                     SoundTCount = 0;
                     SoundC = MyFlag.WARNTIME;
                 }
             }
             Warn_Sound();
             if (Modify_flag == 0)  //没有任务
             {
                 My485_uart6.Light(0x03);            //蓝灯  
             }
             else
             {
                 My485_uart6.Light(0x02);            //绿灯
             }
             //		}
             IN_KEY_Control();
             MyFengWok.FengpianIN_Test();
             MyRanseMsg.RanseIN_Test();
             if (!MyFengWok.PenjiaoFlag)  //喷胶标志位电磁阀是关闭的
             {
                 if (Penjiao_timeAdd < MyData.TPTimeUP)   //计时大于喷胶计时上限
                 {
                     Penjiao_timeAdd++;  //喷胶间隔时间计时
                 }
                 else if (Penjiao_timeAdd != MyData.TPTimeUP)
                 {
                     Penjiao_timeAdd = MyData.TPTimeUP;
                 }
             }
             //试剂加热控制
             //加热条件浮子要有信号  加热输入有信号  是否需要加热
             if (MyData.Kaogang_Heat)    //如果染色流程需要烤缸，则标志位置1
             {
                 if (!JINGANG_IN)
                 {
                     Kaogang(1);
                 }
                 else
                 {
                     Kaogang(0);
                 }
             }
             else//烤缸关的时候延时10s关风扇
             {
                 FengCount10S > 0 ? FengCount10S-- : 0;
                 if (FengCount10S == 0)
                 {
                    //  KGFengsan(1);//关风扇
                    //  KGFengsan1(1);
                 }
             }
             //试剂加热控制
             //加热条件浮子要有信号  加热输入有信号  是否需要加热
             if ((!SJ_FUZI_IN) && (MyData.Reag1_Heat))
             {
                 if (Heat1_Warn_flag == 1)
                 {
                     MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息");
                     WarningFlag = WarningFlag & 0x02;      //将错误消除
                     Beng1CloseDelay = 5;
                     Heat1_Warn_flag = 2;
                     if (Modify_flag == 0)  //没有任务
                     {
                         My485_uart6.Light(0x03);            //蓝灯  
                     }
                     else
                     {
                         My485_uart6.Light(0x02);            //绿灯
                     }
                 }
                 else
                 {
                     if (Beng1CloseDelay == 0)
                     {
                         BengRightM20(1);//右侧补液关闭刹车刹车---M20(1)M21(1)
                         BengRightM21(1);           //关闭注水泵
                     }
                 }
                 if (!SJ_FUZI_IN)
                 {
                     ReagHeat1(1);
                 }
                 else
                 {
                     ReagHeat1(0);
                 }
             }
             else if (MyData.Reag1_Heat)     //如果加热打开了 又没水了得提示一下
             {
                 if (SJ_FUZI_IN)      //缺水了要提示一下  先关了加热
                 {
                     Heat1_Warn_flag = 1;
                     Beng1CountS++;
                     BengRightM20(1);      //右侧泵正转补水 正转---M20(1)M21(0)
                     BengRightM21(0);      //打开注水泵
                     ReagHeat1(0);
                     if (Beng1CountS > 90)//加水大于5分钟
                     {
                         Beng1CountS = 0;
                         SoundC = MyFlag.WARNTIME;
                         WarningFlag = WarningFlag | 0x01;
                         MyDacai.SetTextValue(18, 2, (uint8_t*)"加热水位低,泵故障！");
                         MyDacai.SetScreen(18);//提示界面 
                         MyData.Reag1_Heat = 0;
                         ReagHeat1(0);
                         BengRightM20(1);           //关闭进注水泵刹车 刹车---M20(1)M21(1)
                         BengRightM21(1);
                         My_I2C.WriteOneByte(Add_Reag1_Heat, 0);//写
                         MyDacai.AnimationPlayFrame(18, 5, 0);
                         MyDacai.AnimationPlayFrame(18, 6, 1);
                     }
                 }
             }
             //加热条件浮子要有信号  加热输入有信号  是否需要加热
             if ((!JIAGANG_IN) && (MyData.Reag2_Heat))
             {
                 if (Heat2_Warn_flag == 1)
                 {
                     MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息");
                     WarningFlag = WarningFlag & 0x02;      //将错误消除
                     Beng2CloseDelay = 5;
                     Heat2_Warn_flag = 2;    //左侧补液关闭刹车刹车---M10(1)M11(1)
                     if (Modify_flag == 0)  //没有任务
                     {
                         My485_uart6.Light(0x03);            //蓝灯  
                     }
                     else
                     {
                         My485_uart6.Light(0x02);            //绿灯
                     }
                 }
                 else
                 {
                     if (Beng2CloseDelay == 0)
                     {
                         BengLeftM10(1);
                         BengLeftM11(1);           //关闭注水泵
                     }
                 }
                //  if (!Rg2_HeatIN)
                //  {
                //      ReagHeat2(1);
                //  }
                //  else
                //  {
                //      ReagHeat2(0);
                //  }
             }
             else if (MyData.Reag2_Heat)        //如果说加热打开了 但是试剂2没水了
             {
                 if (JIAGANG_IN)        //没水了
                 {
                     Beng2CountS++;
                     Heat2_Warn_flag = 1;
                     BengLeftM10(1);     //左侧泵正转补水 正转---M10(1)M11(0)
                     BengLeftM11(0);     //打开注水泵
                     ReagHeat2(0);
                     if (Beng2CountS > 90)//泵开3分钟
                     {
                         Beng2CountS = 0;
                         SoundC = MyFlag.WARNTIME;
                         WarningFlag = WarningFlag | 0x01;
                         MyDacai.SetTextValue(18, 2, (uint8_t*)"加热水位低,泵故障！");
                         MyDacai.SetScreen(18);//提示界面
                         MyData.Reag2_Heat = 0;
                         ReagHeat2(0);
                         BengLeftM10(1);           //关闭注水泵刹车 刹车---M10(1)M11(1)
                         BengLeftM11(1);
                         My_I2C.WriteOneByte(Add_Reag2_Heat, 0);//写
                         MyDacai.AnimationPlayFrame(18, 7, 0);
                         MyDacai.AnimationPlayFrame(18, 64, 1);
                     }
                 }
             }
             //5S查询温度
             Count5S++;
             if (Count5S == 5)
             {
                 Count5S = 0;
                 My485_uart6.FindTemp(0, 3);  //查询三路温度
             }
             Beng1CloseDelay > 0 ? Beng1CloseDelay-- : 0;
             Beng2CloseDelay > 0 ? Beng2CloseDelay-- : 0;
             FJPenDelay > 0 ? FJPenDelay-- : 0; //废胶喷胶时长倒计时
             Show1S = 0;//刷新完屏幕再清零
         }
     }
 }
 
 extern "C"
 {
     //串口1中断服务函数    USB转TTL通讯CH340
    //串口1中断服务函数    大彩屏串口232通讯
    void USART1_IRQHandler(void)
    {
//         uint32_t temp;
        if (__HAL_UART_GET_FLAG(&g_uart1_handle, UART_FLAG_IDLE) != RESET)
        {
            __HAL_UART_CLEAR_IDLEFLAG(&g_uart1_handle);            //清除标志位
            len2 = 200 - (&g_uart1_handle)->RxXferCount;               //获取接收的数据大小
            if (len2 > 0)
            {
                for (uint8_t i = 0;i < len2;i++)
                {
                    MyDacai.queue_push(g_rx1_buffer[i]);
                }
            }
            memset(g_rx1_buffer, 0, 200);
            len2 = 0;
            temp = (&g_uart1_handle)->Instance->ISR;  //清除状态寄存器SR,读取SR寄存器可以实现清除SR寄存器的功能
            temp = (&g_uart1_handle)->Instance->RDR; //读取数据寄存器中的数据
            HAL_UART_AbortReceive(&g_uart1_handle);                          /* 传输完成以后关闭串口DMA */
            HAL_UART_Receive_IT(&g_uart1_handle, (uint8_t*)g_rx1_buffer, 80);
        }
        else if (__HAL_UART_GET_FLAG(&g_uart1_handle, UART_FLAG_ORE) != RESET)
        {
            __HAL_UART_CLEAR_IT(&g_uart1_handle, UART_FLAG_ORE);
        }
        else
        {
            HAL_UART_IRQHandler(&g_uart1_handle);
        }
    }
    //串口2中断服务函数   USB转TTL通讯CH340（原屏幕串口）
    void USART2_IRQHandler(void)
    {
        HAL_UART_IRQHandler(&g_uart2_handle);
    }
     void USART3_IRQHandler(void)
     {
         HAL_UART_IRQHandler(&g_uart3_handle); /* 调用HAL库中断处理公用函数 */
     }
     //串口4中断服务函数   232通讯
     void UART4_IRQHandler(void)
     {
         HAL_UART_IRQHandler(&g_uart4_handle); /* 调用HAL库中断处理公用函数 */
     }
     //串口6中断服务函数    485-1通讯
     void USART6_IRQHandler(void)
     {
         HAL_UART_IRQHandler(&g_uart6_handle); /* 调用HAL库中断处理公用函数 */
     }
     //串口7中断服务函数    网口通讯
     void UART7_IRQHandler(void)
     {
         HAL_UART_IRQHandler(&g_uart7_handle); /* 调用HAL库中断处理公用函数 */
     }
     //串口8中断服务函数   香蕉派M2（全志H3）通讯
     void UART8_IRQHandler(void)
     {
         HAL_UART_IRQHandler(&g_uart8_handle); /* 调用HAL库中断处理公用函数 */
     }
     /**
      * @brief       Rx传输回调函数
      * @param       huart: UART句柄类型指针
      * @retval      无
      */
     uint8_t len;
     void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
     {
         if (huart->Instance == USART1)                             /* 如果是串口1 USB转TTL通讯CH340*/
         {
             HAL_UART_Receive_IT(&g_uart1_handle, (uint8_t*)g_rx1_buffer, 1);
         }
         if (huart->Instance == USART2)                             /* 如果是串口2 大彩屏串口232通讯*/
         {
             HAL_UART_Receive_IT(&g_uart2_handle, (uint8_t*)g_rx2_buffer, 200);
         }
         if (huart->Instance == USART3)                             /* 如果是串口3 485通讯*/
         {
             HAL_UART_Receive_IT(&g_uart3_handle, (uint8_t*)g_rx3_buffer, 1);
         }
         if (huart->Instance == UART4)                             /* 如果是串口4 232通讯*/
         {
             My232_uart4.Write((uint8_t*)g_rx4_buffer, 1);
             HAL_UART_Receive_IT(&g_uart4_handle, (uint8_t*)g_rx4_buffer, 1);
         }
         if (huart->Instance == USART6)                             /* 如果是串口6 485通讯-温控器*/
         {
             HAL_UART_Receive_IT(&g_uart6_handle, (uint8_t*)g_rx6_buffer, 1);
             My485_uart6.Queue_push(g_rx6_buffer[0]);
         }
         if (huart->Instance == UART7)                             /* 如果是串口7 网口通讯*/
         {
             HAL_UART_Receive_IT(&g_uart7_handle, (uint8_t*)g_rx7_buffer, 1);
         }
         if (huart->Instance == UART8)                             /* 如果是串口8 香蕉派M2（全志H3）通讯*/
         {
             HAL_UART_Receive_IT(&g_uart8_handle, (uint8_t*)g_rx8_buffer, 1);
         }
     }
 
     //基本定时器TIM5中断服务函数
     void TIM5_IRQHandler(void)
     {
         HAL_TIM_IRQHandler(&g_tim5_handle);                         /* 定时器回调函数 */
     }
     //基本定时器TIM7中断服务函数
     void TIM7_IRQHandler(void)
     {
         HAL_TIM_IRQHandler(&g_tim7_handle);                         /* 定时器回调函数 */
     }
     //回调函数，定时器中断服务函数调用
     void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
     {
         if (htim->Instance == TIM7)
         {
             MOT[MOTOCZ].Ctrl_Callback();      //叉子电机0
             MOT[MOTOYP].Ctrl_Callback();      //压片电机1
             MOT[MOTOXP].Ctrl_Callback();      //吸片电机2
             MOT[MOTOTP].Ctrl_Callback();      //推片电机3
             MOT[MOTOCar].Ctrl_Callback();     //小车电机4
             MOT[MOTOSJ].Ctrl_Callback();      //升降电机6
 
             MOT[MOTOJG].Ctrl_Callback();    //进缸电机
             MOT[MOTOCG].Ctrl_Callback();    //出缸电机

             MOT[MOTOZSB].Ctrl_Callback();    //柱塞泵电机
         }
         if (htim->Instance == TIM5)
         {
             //读取一下快速按键的按键值，如果按下就++
             if (!HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_9))
             {
                 if (Key_Count < 20)
                 {
                     Key_Count++;
                 }
             }
             if (Show1S < 100)
             {
                 Show1S++;
             }
             if (Count1S < 100)
             {
                 Count1S++;
             }
             else
             {
                 Count1S = 0;
                 MyRanseMsg.DelayWork();     //染色任务倒计时
                 if (CZLYTemp > 0)          //叉子沥液等待
                 {
                     CZLYTemp--;
                 }
                 else
                 {
                     CZLYTemp = 0;
                 }
             }
             if (Count100ms < 10)
             {
                 Count100ms++;
             }
             else
             {
                 MyDly.XPDLY > 0 ? MyDly.XPDLY-- : 0;
                 Task100ms();
             }
 //            if (!Qujia_IN)     //如果去架子按键按下
 //            {
 //                WarningFlag1 = 0;
 //                if (JiaQ_IN)      //取架位置没有信号
 //                {
 //                    if (((!CarRanZhan) && (!CarZhan)))
 //                    {
 //                        //小车使能
 //                        CAR_EN_CTRL(1);
 //                        CUGANG_DENG(1);
 //                        if ((MyWork.FLG_Cha_WOK != 1) && (Fengpian_State == 3))    //叉子不在水平位置
 //                        {
 //                            CarRanZhan = 0;
 //                            CUGANG_DENG(1);
 //                            Feng_Paused = 0;          //开始
 //                            Fengpian_State = 0;         //封片状态置零，叉子到水平位置	
 //                            MyDacai.AnimationPlayFrame(18, 12, 1);     //
 //                            MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息					 
 //                        }
 //                        else
 //                        {
 //                            //CarRanZhan=0;
 //                            CUGANG_DENG(1);
 //                            Feng_Paused = 0;          //开始
 //                            MyDacai.AnimationPlayFrame(18, 12, 1);     //
 //                            MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息
 //                            WarningFlag = WarningFlag & 0x01;      //将封片完成报警清空
 //                        }
 //                        if (JiaZiFlag)
 //                        {
 //                            MyDacai.SetScreen(2);//返回监控界面			
 //                            JiaZiFlag = 0;
 //                        }
 //                    }
 //                }
 //                else  //取架检测位置有信号
 //                {
 //                    JiaZiFlag = 1;
 //                    MyDacai.SetScreen(21);//提示界面
 //                }
 //            }
             //每10ms检测一下水洗
             if (MyFlag.CHECKWATER && Water_OpenFlag)//判断是否开启水洗且进水时
             {
                 if ((Waterdata1 | Waterdata2) != 0x03)
                 {
                     if (!SHUILIU_IN)//有水流信号
                     {
                         Waterdata1 |= 0x01;
                     }
                     if (SHUILIU_IN)
                     {
                         Waterdata2 |= 0x02;
                     }
                 }
             }
             MyDacai.Cmd_process();//屏幕数据处理	
             My_LED.Indic_task();
             My_BEEP.Indic_task();
         }
     }
     void EXTI9_5_IRQHandler(void)
     {
         HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_5);         /* 调用中断处理函数,清除中断标志位 */
         __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_5);         /* 退出时再清一次中断，避免按键抖动误触发 */
     }
     /**
    * @brief       中断服务程序中需要做的事情
                   在HAL库中所有的外部中断服务函数都会调用此函数
    * @param       GPIO_Pin:中断引脚号
    * @retval      无
    */
     void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
     {
         switch (GPIO_Pin)
         {
         case GPIO_PIN_5:
         {
             //判断是否是非正常断电
             if (Power_Pro_Num)    //有运行的程序
             {
                 My_I2C.WriteOneByte(Add_Power_Down, 0x44);//写  
                 for (uint8_t i = 0;i < RunALL;i++)     //循环14个程序
                 {
                     if (MyProgRun[i].progNum)    //不为0 说明有程序运行
                     {
                         PD_Data[i * 3] = MyProgRun[i].progNum;     //当前运行的程序编号
                         PD_Data[i * 3 + 1] = MyProgRun[i].nowStep;   //当前第几步
                         PD_Data[i * 3 + 2] = MyProgRun[i].nowGang;   //当前所在的缸位
                     }
                     else
                     {
                         break;
                     }
                 }
                 My_Flash.W25QXX_Write(PD_Data, 24 * 4096, 42);
             }
             My_BEEP.Blink(10, 28, 10);
             break;
         }
         default: break;
         }
     }
     //FDCAN0中断服务函数
     void FDCAN1_IT0_IRQHandler(void)
     {
         HAL_FDCAN_IRQHandler(&g_fdcan1x_handle);
     }
     //FDCAN1中断服务函数
     void FDCAN2_IT0_IRQHandler(void)
     {
         HAL_FDCAN_IRQHandler(&g_fdcan2x_handle);
     }
     /**
      * @brief       FIFO0回调函数
      * @param       hfdcan:FDCAN句柄
      * @param       RxFifo0ITs:接收FIFO
      * @retval      无;
      */
     uint8_t rxdata[8];
     uint8_t rxdata1[8];
     uint8_t j = 0;
 
     void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef* hfdcan, uint32_t RxFifo0ITs)
     {
//         uint8_t i = 0;
         if ((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)    /* FIFO1新数据中断 */
         {
             /* 提取FIFO0中接收到的数据 */
             if (hfdcan->Instance == FDCAN1)     //CAN1
             {
                 HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &g_fdcan1x_rxheade, rxdata);
                 HAL_FDCAN_ActivateNotification(hfdcan, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
                 MyRcan1.Queue_push(0x55);
                 MyRcan1.Queue_push(0xAA);
                 MyRcan1.Queue_push((g_fdcan1x_rxheade.Identifier >> 8) & 0xFF);
                 MyRcan1.Queue_push(g_fdcan1x_rxheade.Identifier & 0xFF);
                 for (u8 i = 0;i < 8;i++)
                 {
                     MyRcan1.Queue_push(rxdata[i]);
                 }
                 MyRcan1.Queue_push(0xFE);
                 MyRcan1.Queue_push(0xFF);
             }
         }
     }
     void HAL_FDCAN_RxFifo1Callback(FDCAN_HandleTypeDef* hfdcan, uint32_t RxFifo1ITs)
     {
         if ((RxFifo1ITs & FDCAN_IT_RX_FIFO1_NEW_MESSAGE) != RESET)    /* FIFO1新数据中断 */
         {
             if (hfdcan->Instance == FDCAN2)     //CAN2
             {
                 HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO1, &g_fdcan2x_rxheade, rxdata1);
                 HAL_FDCAN_ActivateNotification(hfdcan, FDCAN_IT_RX_FIFO1_NEW_MESSAGE, 0);
                 MyFcan2.Queue_push(0x55);
                 MyFcan2.Queue_push(0xAA);
                 MyFcan2.Queue_push((g_fdcan2x_rxheade.Identifier >> 8) & 0xFF);
                 MyFcan2.Queue_push(g_fdcan2x_rxheade.Identifier & 0xFF);
                 for (j = 0;j < 8;j++)
                 {
                     MyFcan2.Queue_push(rxdata1[j]);
                 }
                 MyFcan2.Queue_push(0xFE);
                 MyFcan2.Queue_push(0xFF);
             }
         }
     }
 }
 /*********************************
 **X轴addr-13----对应ID0x581---1396
 **Y轴addr-14----对应ID0x582---1396
 **Z轴addr-15----对应ID0x583---1396
 *********************************/
 void CanRProcessSlave(void)//染色部分从板CAN信息处理
 {
     if ((MyRcan1.Process1()) && (MyRcan1.Can1Data.Cmd != 0x80))    //CAN1通讯有数据  返回来的是错误的那就0x80  正确的
     {
         switch (MyRcan1.Can1Data.Mide)      //判断主索引
         {
         case RunMaxS:              //0x6081  最大速度设定
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotSpeedSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
             break;
         }
         // 暂时不处理加速度，设置速度时加上加速度设定
 //        case RunAcc:              //0x6083  加速度设定
 //        {
 //            MOT[MyRcan1.Can1Data.Add - 1397].SetMotSpeedSucFlag = 1;
 //            MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
 //            break;
 //        }
 //        case RunDec:              //0x6084  减速度设定
 //        {
 //            MOT[MyRcan1.Can1Data.Add - 1397].SetMotSpeedSucFlag = 1;
 //            MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
 //            break;
 //        }
 //        case RunQStop:              //0x6085  急停减速度设定
 //        {
 //            MOT[MyRcan1.Can1Data.Add - 1397].SetMotSpeedSucFlag = 1;
 //            MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
 //            break;
 //        }
         case BackS0:              //0x6099  回零速度设定
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotSpeedSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
             break;
         }
         case BackSU:              //0x609A  回零加速度设定
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotSpeedSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
             break;
         }
         case Back0Mod:             //0x6098   回零模式
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotModeSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
             break;
         }
         case RunMode:             //0x6060   运动模式控制寄存器    数据位06回原点模式    2F
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotModeSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
             break;
         }
         case RunModeB:             //0x6061   运动模式控制寄存器反馈  01 位置模式  03速度模式 06原点模式
         {
             MOT[MyRcan1.Can1Data.Add - 1397].RunModBac = MyRcan1.Can1Data.Data[0];
             MOT[MyRcan1.Can1Data.Add - 1397].AskMotStaSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
             break;
         }
         case MotState:             //0x6041   电机状态字查询
         {
             MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M = MyRcan1.Can1Data.Data[1] << 8 | MyRcan1.Can1Data.Data[0];
             MOT[MyRcan1.Can1Data.Add - 1397].PZ15Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 15) & 0x01;
             MOT[MyRcan1.Can1Data.Add - 1397].PZ14Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 14) & 0x01;
             MOT[MyRcan1.Can1Data.Add - 1397].PZ13Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 13) & 0x01;
             MOT[MyRcan1.Can1Data.Add - 1397].PZ12Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 12) & 0x01;
             MOT[MyRcan1.Can1Data.Add - 1397].PZ10Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 10) & 0x01;
             MOT[MyRcan1.Can1Data.Add - 1397].PZ6Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 6) & 0x01;		//驱动器准备好
             MOT[MyRcan1.Can1Data.Add - 1397].PZ7Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 7) & 0x01;
             MOT[MyRcan1.Can1Data.Add - 1397].PZ3Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 3) & 0x01;
             MOT[MyRcan1.Can1Data.Add - 1397].PZ2Suc = (MOT[MyRcan1.Can1Data.Add - 1397].Sta6041M >> 2) & 0x01;    //驱动运行
             MOT[MyRcan1.Can1Data.Add - 1397].AskMotStaSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;           //接收从板数据成功
             break;
         }
         case CodeVl:              //0x6064   电机编码器的实时值
         {
             MOT[MyRcan1.Can1Data.Add - 1397].Code = MyRcan1.Can1Data.Data[3] << 24 | MyRcan1.Can1Data.Data[2] << 16 | MyRcan1.Can1Data.Data[1] << 8 | MyRcan1.Can1Data.Data[0];
             MOT[MyRcan1.Can1Data.Add - 1397].AskMotStaSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;          //接收从板数据成功
             break;
         }
         case RunPUL:             //0x607A  运动脉冲
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotRPulSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;          //接收从板数据成功
             break;
         }
         case OffsetZO:             //0x607C  零点位置偏移
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotRPulSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;           //接收从板数据成功
             break;
         }
         case MotoCTL:             //0x6040   电机状态控制寄存器    数据位06回原点模式    2F
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotEnSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;         //接收从板数据成功
             break;
         }
         case Directions:              //0X2005    电机默认转动方向           2B         (00默认方向 01反向)
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotDirSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;
             break;
         }
         case IN_state:               //0x2003   输入信号状态
         {
             MOT[MyRcan1.Can1Data.Add - 1397].Rst = (MyRcan1.Can1Data.Data[0] >> 2) & 0x01;   //Bit2：负限位信号
             MOT[MyRcan1.Can1Data.Add - 1397].AskMotStaSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;
             break;
         }
         case DZMSat:              //0X2030    电机端子控制端
         {
             MOT[MyRcan1.Can1Data.Add - 1397].SetMotDzSucFlag = 1;
             MOT[MyRcan1.Can1Data.Add - 1397].Rx_SucFlag = 1;
             break;
         }
         default:break;
         }
     }
 }
 //封片Can通信数据处理
 void CanFProcessSlave(void)//从板CAN信息处理
 {
     if ((MyFcan2.Process()) && (MyFcan2.Data_Ctrl.Add == 0x0141 || MyFcan2.Data_Ctrl.Add == 0x0241))    //CAN1通讯有数据
     {
         switch (MyFcan2.Data_Ctrl.Cmd)
         {
         case 0x92://读取多圈角度命令
         {
             MOT[MyFcan2.Data_Ctrl.Add - 568].AskMTAngleSuFlag = 1;
             MOT[MyFcan2.Data_Ctrl.Add - 568].Code = (MyFcan2.Data_Ctrl.Data[6] << 24) | (MyFcan2.Data_Ctrl.Data[5] << 16) | (MyFcan2.Data_Ctrl.Data[4] << 8) | MyFcan2.Data_Ctrl.Data[3];
             MyData.MTAngle = MOT[MyFcan2.Data_Ctrl.Add - 568].Code / 100;
             break;
         }
         case 0x94://读取单圈角度命令
         {
             MOT[MyFcan2.Data_Ctrl.Add - 568].AskMTAngleSuFlag = 1;
             MOT[MyFcan2.Data_Ctrl.Add - 568].Code = (MyFcan2.Data_Ctrl.Data[6] << 8) | MyFcan2.Data_Ctrl.Data[5];
             MyData.MTAngle = MOT[MyFcan2.Data_Ctrl.Add - 568].Code / 100;
             break;
         }
         case 0xA4:  //绝对位置控制
         {
             MOT[MyFcan2.Data_Ctrl.Add - 568].SetMTMotSucFlag = 1;         //接收从板数据成功  
             break;
         }
         case 0xA6:  //单圈位置控制
         {
             MOT[MyFcan2.Data_Ctrl.Add - 568].SetMTMotSucFlag = 1;         //接收从板数据成功  
             break;
         }
         case 0x9C:
         {
             MOT[MyFcan2.Data_Ctrl.Add - 568].AskMTStateSuFlag = 1;         //接收从板数据成功   
             MOT[MyFcan2.Data_Ctrl.Add - 568].MTStateFlag = (MyFcan2.Data_Ctrl.Data[4] << 8) | MyFcan2.Data_Ctrl.Data[3];
             break;
         }
         case 0xA8:  //增量位置控制
         {
             MOT[MyFcan2.Data_Ctrl.Add - 568].SetMTMotSucFlag = 1;         //接收从板数据成功  
             break;
         }
         default:break;
         }
     }
 }
 /***************************************************
 **收到485信息处理并反馈
 **0x00 地址是温度控制器
 **0x02 废气模块1前端
 **0x03 废气模块2后端
 **********************************************************/
 void Cmd485Process(void)
 {
//     u8 i;
     if (My485_uart6.Receive485Cmd())
     {
         switch (My485Cmd.Add)
         {
         case 0x00://温度控制器
         {
             switch (My485Cmd.Cmd)
             {
             case 0x04://温度读取
             {
                 MyData.KaogangNowT = (My485Cmd.Data[0] << 8 | My485Cmd.Data[1]) / 10;//实时温度
                 MyData.Reag1NowT = (My485Cmd.Data[2] << 8 | My485Cmd.Data[3]) / 10;
                 MyData.Reag2NowT = (My485Cmd.Data[4] << 8 | My485Cmd.Data[5]) / 10;
                 MyDacai.SetTextValue(2, 136, MyData.KaogangNowT); //实时温度显示 
                 MyDacai.SetTextValue(2, 137, MyData.Reag1NowT);
                 //						MyDacai.SetTextValue(2,144,MyData.Reag2NowT);  
                 break;
             }
             case 0x03:  //设备寄存器的值
             {
                 if (Reg_ContrlNum == 0)    //烤缸设置的温度
                 {
                     MyDacai.SetTextValue(18, 3, (My485Cmd.Data[0] << 8 | My485Cmd.Data[1]) / 10);
                 }
                 if (Reg_ContrlNum == 1)    //试剂1设置的温度
                 {
                     MyDacai.SetTextValue(18, 35, (My485Cmd.Data[0] << 8 | My485Cmd.Data[1]) / 10);
                 }
                 if (Reg_ContrlNum == 2)    //试剂2设置的温度
                 {
                     MyDacai.SetTextValue(18, 36, (My485Cmd.Data[0] << 8 | My485Cmd.Data[1]) / 10);
                 }
                 if (Reg_ContrlNum == 3)    //烤缸温度误差SC
                 {
                     int16_t temp = My485Cmd.Data[0] << 8 | My485Cmd.Data[1];
                     MyDacai.SetTextValue(13, 12, temp / 10);
                 }
                 if (Reg_ContrlNum == 4)    //试剂1温度误差SC
                 {
                     int16_t temp = My485Cmd.Data[0] << 8 | My485Cmd.Data[1];
                     MyDacai.SetTextValue(13, 27, temp / 10);
                 }
                 if (Reg_ContrlNum == 5)    //试剂2温度误差SC
                 {
                     int16_t temp = My485Cmd.Data[0] << 8 | My485Cmd.Data[1];
                     MyDacai.SetTextValue(13, 28, temp / 10);
                 }
                 break;
             }
             case 0x06:
             {
                 break;
             }
             default:break;
             }
             break;
         }
         case 0x02://前端废气模块1   0x94
         {
             //			 if(fq1!=My485Cmd.Data[0])
             //				{
             //          fq1=My485Cmd.Data[0];
             //					My_Uart3.FPBackRegData(0x94,My485Cmd.Data[0]);
             //				}
             break;
         }
         case 0x03://后端废气模块2  0x95
         {
             //			 if(fq2!=My485Cmd.Data[0])
             //				{
             //          fq2=My485Cmd.Data[0];
             //					My_Uart3.FPBackRegData(0x95,My485Cmd.Data[0]);
             //				}
             break;
         }
         default:break;
         }
         ClearCmd();
     }
 }
 
 //清空命令内容
 void ClearCmd(void)
 {
     u8 i;
     if (MyCmd.Lth > 0)
     {
         MyCmd.Cmd = 0;
         MyCmd.Add = 0;
         for (i = 0;i < MyCmd.Lth;i++)
         {
             MyCmd.Data[i] = 0;
         }
         MyCmd.Lth = 0;
     }
     else if (My485Cmd.Lth > 0)
     {
         My485Cmd.Cmd = 0;
         My485Cmd.Add = 0;
         for (i = 0;i < My485Cmd.Lth;i++)
         {
             My485Cmd.Data[i] = 0;
         }
         My485Cmd.Lth = 0;
     }
 }
 void OpenShowData(void)
 {
     MyDacai.SetTextValue(0, 3, (uint8_t*)"数据初始化...");//显示程序修改的月份也代表程序版本了
     for (uint8_t i = 0;i < 16;i++)//电机初始化
     {
         MOT[i].Begin(i);
     }
     MOT[MOTOCZ].Speed(1, 300);      //叉子电机0
     MOT[MOTOYP].Speed(1, 300);      //压片电机1
     MOT[MOTOXP].Speed(1, 300);      //吸片电机2
     MOT[MOTOTP].Speed(1, 300);      //推片电机3
     MOT[MOTOCar].Speed(1, 300);     //小车电机4
     MOT[MOTOSJ].Speed(1, 300);      //升降电机6	
     MOT[MOTOJG].Speed(1, 300);     // 进缸电机5
     MOT[MOTOCG].Speed(1, 300);     // 出缸电机7
     MOT[MOTOZSB].Speed(1, 300);     // 柱塞泵电机8
     //开机写入软件版本号  机器编码
     MyDacai.SetTextValue(13, 30, (uint8_t*)"E6PV1.0W-20260623");//显示程序修改的月份也代表程序版本了
     MyDacai.SetTextValue(13, 42, (uint8_t*)"E6PLUSMC-V1.0");//显示主板硬件版本
     MyDacai.SetTextValue(13, 31, My_I2C.ReadOneByte(Add_Produc));         //生产地
     MyDacai.SetTextValue(13, 33, My_I2C.ReadTwoByte(Add_Data_P));         //生产日
     Produc_N = My_I2C.ReadTwoByte(Add_Produc_N);
     MyDacai.SetTextValue(13, 34, Produc_N);         //当前第几台
     Produc_WLUser = My_I2C.ReadTwoByte(Add_WL_num);
     MyDacai.SetTextValue(13, 13, Produc_WLUser);         //物联网用户第几台
     //先判断是否恢复出厂设置是否第一次开机
     MyFlag.FIRSTFLAG = My_I2C.ReadOneByte(Add_FIRSTFLAG);//恢复出厂设置标志位
     MyData.OPEN_PRO = My_I2C.ReadOneByte(Add_OPEN_PRO);//读开启罩子是否保护
     if (MyFlag.FIRSTFLAG == 0xFF)    //深度复位直接坐标啥的都改变
     {
         MyRanseMsg.Gang_first_boot();  //缸位初始化
         MyRanseMsg.First_Data_Boot();  //储存所有已知数据
         MyRanseMsg.First_boot();       //初始化一个程序列表
         MyRanseMsg.Net_GangData(Produc_WLUser, Produc_N, 0);    //第一次配置网络发送缸位数据   设备编号   片数
         My_I2C.WriteOneByte(Add_FIRSTFLAG, 0x88);//写发发发
     }
     else if (MyFlag.FIRSTFLAG == 0xFE)  //浅度复位，只复位程序，缸位，试剂名
     {
         MyRanseMsg.Gang_first_boot();  //缸位初始化
         MyRanseMsg.First_boot();       //初始化一个程序列表
         My_I2C.WriteOneByte(Add_FIRSTFLAG, 0x88);//写发发发
     }
     //染色程序
     MyFlag.REAWARN = My_I2C.ReadOneByte(Add_REAWARN);//试剂提醒
     if (MyFlag.REAWARN)   //开启试剂提醒，ICON 11播放1帧
     {
         MyDacai.AnimationPlayFrame(4, 11, 1);
         MyDacai.AnimationPlayFrame(4, 12, 0);
     }
     else
     {
         MyDacai.AnimationPlayFrame(4, 11, 0);
         MyDacai.AnimationPlayFrame(4, 12, 1);
     }
     //自动染色
     MyFlag.Auto_Ranse = My_I2C.ReadOneByte(Add_Auto_Ranse);//试剂提醒
     if (MyFlag.Auto_Ranse)   //开启自动染色
     {
         MyDacai.AnimationPlayFrame(4, 40, 1);
         MyDacai.AnimationPlayFrame(4, 41, 0);
     }
     else
     {
         MyDacai.AnimationPlayFrame(4, 40, 0);
         MyDacai.AnimationPlayFrame(4, 41, 1);
     }
     MyFlag.REANUM = My_I2C.ReadOneByte(Add_REANUM);//多少片提醒
     MyDacai.SetTextValue(4, 16, MyFlag.REANUM);
     ProgPag = 0;                      //第1页
     PGNum = 0;                      //0个程序
     MyRanseMsg.ReadGang_data();     //读取缸位信息更新监控列表
     MyRanseMsg.DacaiprogRead();     //读取程序列表更改程序界?
 //    MyRanseMsg.ChuCha_Pro();        //出缸到叉子的一个程序
     MyData.ReagNameNum = My_I2C.ReadTwoByte(Add_ReagNameNum);//读
     MyRanseMsg.DacaiReagNameRead();  //读取22扇区的试剂名
     MyData.XTOLD = My_I2C.ReadOneByte(Add_SYSPRES);//读系统气压初始值
     MyDacai.SetTextValue(4, 9, MyData.XTOLD);//系统压力显示
 
     MyData.MODE = My_I2C.ReadOneByte(Add_MODE);//喷胶模式选择
     if (MyData.MODE == 0)//喷胶模式1      A
     {
         MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MAPFGSTAT);//喷胶起始位置
         MyData.FPGLTH = My_I2C.ReadOneByte(Add_MAFPGLTH);//喷胶长度
         MyData.PFGPRES = My_I2C.ReadOneByte(Add_MAPFGPRES);//喷胶压力
         MyDacai.SetButtonValue(4, 2, 1);//显示  1
         MyDacai.SetButtonValue(4, 3, 0);//显示  2
         MyDacai.SetButtonValue(4, 4, 0);//显示  3
         MyDacai.SetButtonValue(4, 5, 0);//显示  4
         MyDacai.SetButtonValue(4, 42, 0);//显示 5
         MyDacai.SetButtonValue(4, 43, 0);//显示 6
         MyDacai.SetTextValue(4, 6, MyData.PFGSTAT);//
         MyDacai.SetTextValue(4, 7, MyData.FPGLTH);//
         MyDacai.SetTextValue(4, 8, MyData.PFGPRES);//
     }
     else if (MyData.MODE == 1)  //喷胶模式2   B
     {
         MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MBPFGSTAT);//喷胶起始位置
         MyData.FPGLTH = My_I2C.ReadOneByte(Add_MBFPGLTH);//喷胶长度
         MyData.PFGPRES = My_I2C.ReadOneByte(Add_MBPFGPRES);//喷胶压力
         MyDacai.SetButtonValue(4, 2, 0);//显示  1
         MyDacai.SetButtonValue(4, 3, 1);//显示  2
         MyDacai.SetButtonValue(4, 4, 0);//显示  3
         MyDacai.SetButtonValue(4, 5, 0);//显示  4
         MyDacai.SetButtonValue(4, 42, 0);//显示 5
         MyDacai.SetButtonValue(4, 43, 0);//显示 6
         MyDacai.SetTextValue(4, 6, MyData.PFGSTAT);//
         MyDacai.SetTextValue(4, 7, MyData.FPGLTH);//
         MyDacai.SetTextValue(4, 8, MyData.PFGPRES);//
     }
     else if (MyData.MODE == 2) //喷胶模式3    C
     {
         MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MCPFGSTAT);//喷胶起始位置
         MyData.FPGLTH = My_I2C.ReadOneByte(Add_MCFPGLTH);//喷胶长度
         MyData.PFGPRES = My_I2C.ReadOneByte(Add_MCPFGPRES);//喷胶压力
         MyDacai.SetButtonValue(4, 2, 0);//显示  1
         MyDacai.SetButtonValue(4, 3, 0);//显示  2
         MyDacai.SetButtonValue(4, 4, 1);//显示  3
         MyDacai.SetButtonValue(4, 5, 0);//显示  4
         MyDacai.SetButtonValue(4, 42, 0);//显示 5
         MyDacai.SetButtonValue(4, 43, 0);//显示 6
         MyDacai.SetTextValue(4, 6, MyData.PFGSTAT);//
         MyDacai.SetTextValue(4, 7, MyData.FPGLTH);//
         MyDacai.SetTextValue(4, 8, MyData.PFGPRES);//
     }
     else if (MyData.MODE == 3) //喷胶模式4   D
     {
         MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MDPFGSTAT);//喷胶起始位置
         MyData.FPGLTH = My_I2C.ReadOneByte(Add_MDFPGLTH);//喷胶长度
         MyData.PFGPRES = My_I2C.ReadOneByte(Add_MDPFGPRES);//喷胶压力
         MyDacai.SetButtonValue(4, 2, 0);//显示  1
         MyDacai.SetButtonValue(4, 3, 0);//显示  2
         MyDacai.SetButtonValue(4, 4, 0);//显示  3
         MyDacai.SetButtonValue(4, 5, 1);//显示  4
         MyDacai.SetButtonValue(4, 42, 0);//显示 5
         MyDacai.SetButtonValue(4, 43, 0);//显示 6
         MyDacai.SetTextValue(4, 6, MyData.PFGSTAT);//
         MyDacai.SetTextValue(4, 7, MyData.FPGLTH);//
         MyDacai.SetTextValue(4, 8, MyData.PFGPRES);//
     }
     else if (MyData.MODE == 4) //喷胶模式5   E
     {
         MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MEPFGSTAT);//喷胶起始位置
         MyData.FPGLTH = My_I2C.ReadOneByte(Add_MEFPGLTH);//喷胶长度
         MyData.PFGPRES = My_I2C.ReadOneByte(Add_MEPFGPRES);//喷胶压力
         MyDacai.SetButtonValue(4, 2, 0);//显示  1
         MyDacai.SetButtonValue(4, 3, 0);//显示  2
         MyDacai.SetButtonValue(4, 4, 0);//显示  3
         MyDacai.SetButtonValue(4, 5, 0);//显示  4
         MyDacai.SetButtonValue(4, 42, 1);//显示 5
         MyDacai.SetButtonValue(4, 43, 0);//显示 6
         MyDacai.SetTextValue(4, 6, MyData.PFGSTAT);//
         MyDacai.SetTextValue(4, 7, MyData.FPGLTH);//
         MyDacai.SetTextValue(4, 8, MyData.PFGPRES);//
     }
     else if (MyData.MODE == 5) //喷胶模式6   F
     {
         MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MFPFGSTAT);//喷胶起始位置
         MyData.FPGLTH = My_I2C.ReadOneByte(Add_MFFPGLTH);//喷胶长度
         MyData.PFGPRES = My_I2C.ReadOneByte(Add_MFPFGPRES);//喷胶压力
         MyDacai.SetButtonValue(4, 2, 0);//显示  1
         MyDacai.SetButtonValue(4, 3, 0);//显示  2
         MyDacai.SetButtonValue(4, 4, 0);//显示  3
         MyDacai.SetButtonValue(4, 5, 0);//显示  4
         MyDacai.SetButtonValue(4, 42, 0);//显示 5
         MyDacai.SetButtonValue(4, 43, 1);//显示 6
         MyDacai.SetTextValue(4, 6, MyData.PFGSTAT);//
         MyDacai.SetTextValue(4, 7, MyData.FPGLTH);//
         MyDacai.SetTextValue(4, 8, MyData.PFGPRES);//
     }
     My_Dac.Set1(MyData.PFGPRES * 40);               //设定比例阀的电压
     MyFlag.PRONUM = My_I2C.ReadOneByte(Add_ProNum);//储存的染色流程
     if (MyFlag.PRONUM > 21)
     {
         MyFlag.PRONUM = 1;
     }
     MyDacai.SetTextValue(4, 15, MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.Name);
     MyFlag.PRETIME = My_I2C.ReadOneByte(Add_PRETIME);//提前开阀时间
     MyDacai.SetTextValue(4, 26, MyFlag.PRETIME);//
     MyFlag.CHECKWATER = My_I2C.ReadOneByte(Add_CHECKWATER);//是否开启流水检测
     if (MyFlag.CHECKWATER)   //开启流水检测，ICON 22播放1帧
     {
         MyDacai.AnimationPlayFrame(4, 22, 1);
         MyDacai.AnimationPlayFrame(4, 23, 0);
     }
     else
     {
         MyDacai.AnimationPlayFrame(4, 22, 0);
         MyDacai.AnimationPlayFrame(4, 23, 1);
     }
     MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);//提示选择
     if (!MyFlag.WARNCLASS)   //不开启提示
     {
         MyDacai.AnimationPlayFrame(4, 27, 0);
         MyDacai.AnimationPlayFrame(4, 28, 0);
     }
     else if (MyFlag.WARNCLASS == 0x01)  //只开启染色完成
     {
         MyDacai.AnimationPlayFrame(4, 27, 0);
         MyDacai.AnimationPlayFrame(4, 28, 1);
         MyDacai.SetButtonValue(4, 30, 1);
     }
     else if (MyFlag.WARNCLASS == 0x02)  //只开启警告报警
     {
         MyDacai.AnimationPlayFrame(4, 27, 1);
         MyDacai.AnimationPlayFrame(4, 28, 0);
         MyDacai.SetButtonValue(4, 29, 1);
     }
     else                                //都开启
     {
         MyDacai.AnimationPlayFrame(4, 27, 1);
         MyDacai.AnimationPlayFrame(4, 28, 1);
         MyDacai.SetButtonValue(4, 29, 1);
         MyDacai.SetButtonValue(4, 30, 1);
     }
     MyFlag.VOLUME = My_I2C.ReadOneByte(Add_VOLUME);//音量大小
     MyDacai.SetSliderValue(4, 17, MyFlag.VOLUME);//设定音量大小进度条
     MyFlag.VOLUME = ((MyFlag.VOLUME - 1 + 0xE0) > 0xEF) ? 0xEF : (MyFlag.VOLUME - 1 + 0xE0);  //开机语音芯片音量大小需要设置，不然重新上电默认最大
     if (My_I2C.ReadOneByte(Add_FANONOFF) == 0)   //关闭风扇
     {
        //  FanOnOff(1);
     }
     else
     {
        //  FanOnOff(0);
     }
     //报警
     SoundMsg.JQCWarn(MyFlag.VOLUME);
     MyFlag.WARNINTER = My_I2C.ReadOneByte(Add_WARNINTER);//报警间隔
     MyDacai.SetTextValue(4, 31, MyFlag.WARNINTER);//
     MyFlag.WARNTIME = My_I2C.ReadOneByte(Add_WARNTIME);//报警次数
     MyDacai.SetTextValue(4, 32, MyFlag.WARNTIME);//
 
     SoundC = MyFlag.WARNTIME;
     MyData.XTOLD = My_I2C.ReadTwoByte(Add_XTOLD);//读 系统气压初始值
     BP_FAN_EnFlag = My_I2C.ReadOneByte(Add_BP_FAN_En);//读取玻片架子风扇
    //  FengChuiJia(1);//风扇吹架关		
     //Root1 封片数据
     MyData.SYSPRES = My_I2C.ReadOneByte(Add_SYSPRES);//设定系统压力
     MyDacai.SetTextValue(6, 27, MyData.SYSPRES);//
     MyData.PLAPRES = My_I2C.ReadOneByte(Add_PLAPRES);//矫正系数
     MyDacai.SetTextValue(6, 28, MyData.PLAPRES);//
     //吸片电机
     MyData.XPRST = My_I2C.ReadTwoByte(Add_XPRST);//吸片电机复位速度
     MyDacai.SetTextValue(7, 5, MyData.XPRST);//
     MyData.XPSPD = My_I2C.ReadTwoByte(Add_XPSPD);//吸片电机工作速度
     MyDacai.SetTextValue(7, 6, MyData.XPSPD);//
     MyData.XPWRK = My_I2C.ReadTwoByte(Add_XPWRK);//吸片电机工作位置
     MyDacai.SetTextValue(7, 7, MyData.XPWRK);//
     MyData.XPXPD = My_I2C.ReadTwoByte(Add_XPXPD);//吸片位置
     MyDacai.SetTextValue(7, 8, MyData.XPXPD);//
     MyData.XPFPD = My_I2C.ReadTwoByte(Add_XPFPD);//废片位置
     MyDacai.SetTextValue(7, 9, MyData.XPFPD);//
     MyData.XPDLY = My_I2C.ReadTwoByte(Add_XPDLY);//吸片延时
     MyDacai.SetTextValue(7, 10, MyData.XPDLY);//
     //压片电机
     MyData.YPRST = My_I2C.ReadTwoByte(Add_YPRST);//压片电机复位速度
     MyDacai.SetTextValue(8, 5, MyData.YPRST);//
     MyData.YPSPD = My_I2C.ReadTwoByte(Add_YPSPD);//压片电机工作速度
     MyDacai.SetTextValue(8, 6, MyData.YPSPD);//
     MyData.YPYPSPD = My_I2C.ReadTwoByte(Add_YPYPSPD);//压片电机压片速度
     MyDacai.SetTextValue(8, 7, MyData.YPYPSPD);//
     MyData.YPWRK = My_I2C.ReadTwoByte(Add_YPWRK);//压片电机压片位置
     MyDacai.SetTextValue(8, 8, MyData.YPWRK);//
     MyData.YPALL = My_I2C.ReadTwoByte(Add_YPALL);//压片最大位置
     MyDacai.SetTextValue(8, 9, MyData.YPALL);//
     MyData.YPEND = My_I2C.ReadTwoByte(Add_YPEND);//压片距离
     MyDacai.SetTextValue(8, 10, MyData.YPEND);//
     MyData.YPDLY = My_I2C.ReadTwoByte(Add_YPDLY);//压片延时
     MyDacai.SetTextValue(8, 11, MyData.YPDLY);//
     //推片电机
     MyData.TPRST = My_I2C.ReadTwoByte(Add_TPRST);//推片电机复位速度
     MyDacai.SetTextValue(9, 5, MyData.TPRST);//
     MyData.TPSPD = My_I2C.ReadTwoByte(Add_TPSPD);//推片电机检测速度
     MyDacai.SetTextValue(9, 6, MyData.TPSPD);//
     MyData.TPSP2 = My_I2C.ReadTwoByte(Add_TPSP2);//推片电机工作速度
     MyDacai.SetTextValue(9, 7, MyData.TPSP2);//
     MyData.TPSP3 = My_I2C.ReadTwoByte(Add_TPSP3);//推片电机喷胶速度
     MyDacai.SetTextValue(9, 8, MyData.TPSP3);//
     MyData.TPCHK = My_I2C.ReadTwoByte(Add_TPCHK);//推片检测位置
     MyDacai.SetTextValue(9, 9, MyData.TPCHK);//
     MyData.TPPRE = My_I2C.ReadTwoByte(Add_TPPRE);//推片喷胶位置
     MyDacai.SetTextValue(9, 10, MyData.TPPRE);//
     MyData.TPEND = My_I2C.ReadTwoByte(Add_TPEND);//推片终点位置
     MyDacai.SetTextValue(9, 11, MyData.TPEND);//
     MyData.TPDLY = My_I2C.ReadTwoByte(Add_TPDLY);//推片喷胶延时
     MyDacai.SetTextValue(9, 12, MyData.TPDLY);//
     MyData.TPDLY1 = My_I2C.ReadTwoByte(Add_TPDLY1);//推片喷胶延时  特殊的
     MyDacai.SetTextValue(9, 22, MyData.TPDLY1);//
     MyData.TPTimeUP = My_I2C.ReadTwoByte(Add_TPTimeUP);//推片多上时间没喷胶时间上限
     MyDacai.SetTextValue(9, 23, MyData.TPTimeUP);//
     MyData.TPAfterDLY = My_I2C.ReadTwoByte(Add_TPAfterDLY);//推片多上时间没喷胶时间上限
     MyDacai.SetTextValue(9, 24, MyData.TPAfterDLY);//
     MyData.TPSTARTDLY = My_I2C.ReadTwoByte(Add_OPEN_TPDLY);//推片开机喷胶延时
     MyDacai.SetTextValue(9, 25, MyData.TPSTARTDLY);//
     //升降电机
     MyData.SJRST = My_I2C.ReadTwoByte(Add_SJRST);//升降电机复位速度
     MyDacai.SetTextValue(10, 5, MyData.SJRST);//
     MyData.SJSPD = My_I2C.ReadTwoByte(Add_SJSPD);//升降电机工作速度
     MyDacai.SetTextValue(10, 6, MyData.SJSPD);//
     MyData.SJWRK = My_I2C.ReadTwoByte(Add_SJWRK);//升降电机工作位置
     MyDacai.SetTextValue(10, 7, MyData.SJWRK);//
     MyData.SJONE = My_I2C.ReadTwoByte(Add_SJONE);//升降电机单片长度
     MyDacai.SetTextValue(10, 8, MyData.SJONE);//
     MyData.SJGAN = My_I2C.ReadTwoByte(Add_SJGAN);//升降电机单片补偿
     MyDacai.SetTextValue(10, 9, MyData.SJGAN);//
     MyData.SJEND = My_I2C.ReadTwoByte(Add_SJEND);//升降电机送架位置
     MyDacai.SetTextValue(10, 10, MyData.SJEND);//
     //玻片架储存电机
     MyData.CCQHRS = My_I2C.ReadTwoByte(Add_CCQHRS);//储存前后复位速度
     MyDacai.SetTextValue(30, 1, MyData.CCQHRS);//
     MyData.CCQHWS = My_I2C.ReadTwoByte(Add_CCQHWS);//储存前后工作速度
     MyDacai.SetTextValue(30, 2, MyData.CCQHWS);//
     MyData.CCQHRD = My_I2C.ReadTwoByte(Add_CCQHRD);//储存前后复位距离
     MyDacai.SetTextValue(30, 3, MyData.CCQHRD);//
     MyData.CCQHD1 = My_I2C.ReadTwoByte(Add_CCQHD1);//储存前后储存位置1
     MyDacai.SetTextValue(30, 4, MyData.CCQHD1);//
     MyData.CCQHD2 = My_I2C.ReadTwoByte(Add_CCQHD2);//储存前后储存位置2
     MyDacai.SetTextValue(30, 5, MyData.CCQHD2);//
     MyData.CCQHD3 = My_I2C.ReadTwoByte(Add_CCQHD3);//储存前后储存位置3
     MyDacai.SetTextValue(30, 6, MyData.CCQHD3);//
     MyData.CCQHD4 = My_I2C.ReadTwoByte(Add_CCQHD4);//储存前后储存位置3
     MyDacai.SetTextValue(30, 7, MyData.CCQHD4);//
     //点胶针电机
     MyData.powerOnGlueDelay = My_I2C.ReadTwoByte(Add_powerOnGlueDelay);//读
     MyDacai.SetTextValue(26, 20, MyData.powerOnGlueDelay);//显示
     MyData.DJRST = My_I2C.ReadTwoByte(Add_DJRST);
     MyDacai.SetTextValue(26, 5, MyData.DJRST);//显示
 
     MyData.DJSPD = My_I2C.ReadTwoByte(Add_DJSPD);//读
     MyDacai.SetTextValue(26, 6, MyData.DJSPD);//显示
 
     MyData.DJJZW = My_I2C.ReadTwoByte(Add_DJJZW);//读
     MyDacai.SetTextValue(26, 7, MyData.DJJZW);//显示
 
     MyData.DJFJW = My_I2C.ReadTwoByte(Add_DJFJW);//读
     MyDacai.SetTextValue(26, 8, MyData.DJFJW);//显示
 
     MyData.DJDJW = My_I2C.ReadTwoByte(Add_DJDJW);//读
     MyDacai.SetTextValue(26, 9, MyData.DJDJW);//显示
 
     MyData.DJFJYT = My_I2C.ReadTwoByte(Add_DJFJYT);//读
     MyDacai.SetTextValue(26, 10, MyData.DJFJYT);//显示
 
     MyData.DJFJHYT = My_I2C.ReadTwoByte(Add_DJFJHYT);//读
     MyDacai.SetTextValue(26, 21, MyData.DJFJHYT);//显示
 
     MyData.DJTQW = My_I2C.ReadTwoByte(Add_DJTQW);//读
     MyDacai.SetTextValue(26, 27, MyData.DJTQW);//显示
 
 
     //叉子电机
     MyData.CZRST = My_I2C.ReadTwoByte(Add_CZRST);//叉子电机复位速度
     MyDacai.SetTextValue(11, 5, MyData.CZRST);//
     MyData.CZSPD = My_I2C.ReadTwoByte(Add_CZSPD);//叉子电机速度
     MyDacai.SetTextValue(11, 6, MyData.CZSPD);//
     MyData.H_CZHA_DIS = My_I2C.ReadTwoByte(Add_H_CZHA_DIS);//叉子在小车位置稍微抬起来的位置
     MyDacai.SetTextValue(11, 7, MyData.H_CZHA_DIS);//
     MyData.CZEND = My_I2C.ReadTwoByte(Add_CZEND);//叉子水平位置
     MyDacai.SetTextValue(11, 11, MyData.CZEND);//
     //进缸电机
     MyData.JGRST = My_I2C.ReadTwoByte(Add_JGRST);//进缸电机复位速度
     MyDacai.SetTextValue(32, 2, MyData.JGRST);//
     MyData.JGSPD = My_I2C.ReadTwoByte(Add_JGSPD);//进缸电机速度
     MyDacai.SetTextValue(32, 6, MyData.JGSPD);//
     MyData.JGEND = My_I2C.ReadTwoByte(Add_JGEND);//进缸-出位置
     MyDacai.SetTextValue(32, 10, MyData.JGEND);//
     //出缸电机
     MyData.CGRST = My_I2C.ReadTwoByte(Add_CGRST);//出缸电机复位速度
     MyDacai.SetTextValue(32, 4, MyData.CGRST);//
     MyData.CGSPD = My_I2C.ReadTwoByte(Add_CGSPD);//出缸电机速度
     MyDacai.SetTextValue(32, 8, MyData.CGSPD);//
     MyData.CGEND = My_I2C.ReadTwoByte(Add_CGEND);//出缸-出位置
     MyDacai.SetTextValue(32, 12, MyData.CGEND);//
 //    MyData.H_CZHA_DIS = My_I2C.ReadTwoByte(Add_H_CZHA_DIS);//叉子在小车位置稍微抬起来的位置
 //    MyDacai.SetTextValue(11, 7, MyData.H_CZHA_DIS);//
 //    MyData.CZEND = My_I2C.ReadTwoByte(Add_CZEND);//叉子水平位置
 //    MyDacai.SetTextValue(11, 11, MyData.CZEND);//
     //小车电机
     MyData.CARRST = My_I2C.ReadOneByte(Add_CARRST);//小车电机复位速度
     MyDacai.SetTextValue(11, 18, MyData.CARRST);   //
     MyData.CARSPD = My_I2C.ReadTwoByte(Add_CARSPD);//小车电机工作速度
     MyDacai.SetTextValue(11, 19, MyData.CARSPD);   //
     MyData.CAREND = My_I2C.ReadTwoByte(Add_CAREND);//小车工作位置
     MyDacai.SetTextValue(11, 20, MyData.CAREND);   //
     //ROOT2染色X Y Z 配置
     MyData.XREST = My_I2C.ReadTwoByte(Add_XREST);//X电机复位值
     MyDacai.SetTextValue1(12, 10, MyData.XREST);//
     MyData.X_EMPTY_SPD = My_I2C.ReadTwoByte(Add_X_EMPTY_SPD);//X电机空架速度
     MyDacai.SetTextValue1(12, 11, MyData.X_EMPTY_SPD);//
     MyData.X_OCC_SPD = My_I2C.ReadTwoByte(Add_X_OCC_SPD);//电机带架速度
     MyDacai.SetTextValue1(12, 12, MyData.X_OCC_SPD);//
     MyData.X_ZHA_SPD = My_I2C.ReadTwoByte(Add_X_ZHA_SPD);//X电机抓取速度
     MyDacai.SetTextValue1(12, 13, MyData.X_ZHA_SPD);//
     MyData.X_ZHA_DIS = My_I2C.ReadTwoByte(Add_X_ZHA_DIS);//X电机抓取距离
     MyDacai.SetTextValue1(12, 14, MyData.X_ZHA_DIS);//
     MyData.X_ZQ_GAIN = My_I2C.ReadTwoByte(Add_X_ZQ_GAIN);//X电机抓取距离补偿
     MyDacai.SetTextValue1(12, 32, MyData.X_ZQ_GAIN);//
     MyData.YREST = My_I2C.ReadTwoByte(Add_YREST);//Y电机复位值	
     MyDacai.SetTextValue1(12, 15, MyData.YREST);//
     MyData.Y_EMPTY_SPD = My_I2C.ReadTwoByte(Add_Y_EMPTY_SPD);//Y电机空架速度	
     MyDacai.SetTextValue1(12, 16, MyData.Y_EMPTY_SPD);//
     MyData.Y_OCC_SPD = My_I2C.ReadTwoByte(Add_Y_OCC_SPD);//Y电机带架速度
     MyDacai.SetTextValue1(12, 17, MyData.Y_OCC_SPD);//
     MyData.ZREST = My_I2C.ReadTwoByte(Add_ZREST);//Z电机复位值	
     MyDacai.SetTextValue1(12, 18, MyData.ZREST);//
     MyData.Z_RUN_SPD = My_I2C.ReadTwoByte(Add_Z_RUN_SPD);//Z电机空架速度	
     MyDacai.SetTextValue1(12, 19, MyData.Z_RUN_SPD);//
     MyData.Z_SLW_SPD = My_I2C.ReadTwoByte(Add_Z_SLW_SPD);//Z电机带架速度
     MyDacai.SetTextValue1(12, 20, MyData.Z_SLW_SPD);//
     MyData.Z_LYWAIT = My_I2C.ReadTwoByte(Add_Z_LYWAIT);//z电机沥液位置	
     MyDacai.SetTextValue1(12, 21, MyData.Z_LYWAIT);//
     MyData.Z_SPPO = My_I2C.ReadTwoByte(Add_Z_SPPO);//Z甩片位置
     MyDacai.SetTextValue1(12, 22, MyData.Z_SPPO);//
     MyData.Z_JBPO = My_I2C.ReadTwoByte(Add_Z_JBPO);//z电机搅拌位置 
     MyDacai.SetTextValue1(12, 23, MyData.Z_JBPO);//
     MyData.Z_JB_SPD = My_I2C.ReadTwoByte(Add_Z_JB_SPD);//z电机搅拌速度 
     MyDacai.SetTextValue(12, 31, MyData.Z_JB_SPD);//
     //读取19个缸的XYZ坐标
     for (uint8_t i = 0;i < 19;i++)
     {
         MyRanseMsg.SYS_GANG[i].X = My_I2C.ReadTwoByte(i * 6 + 0x60);
         MyRanseMsg.SYS_GANG[i].Y = My_I2C.ReadTwoByte(i * 6 + 0x62);
         MyRanseMsg.SYS_GANG[i].Z = My_I2C.ReadTwoByte(i * 6 + 0x64);
     }
     MyDacai.SetTextValue(13, 2, MyRanseMsg.SYS_GANG[0].X);//1号缸X轴位置
     MyDacai.SetTextValue(13, 3, MyRanseMsg.SYS_GANG[0].Y);//1号缸Y轴位置
     MyDacai.SetTextValue(13, 4, MyRanseMsg.SYS_GANG[0].Z);//1号缸Z轴位置
     MyRst.FLG_RST_FALL = 1;      //封片复位开始赋值1
     MyRanseMsg.Xrst = 1;
     MyRanseMsg.Yrst = 1;
     MyRanseMsg.Zrst = 1;
     MyFlag.RanseMODE = My_I2C.ReadOneByte(Add_RanseMODE);     //染色模式  0是标准染色 1是ARS智能染色  
     MyDacai.AnimationPlayFrame(29, 62, MyFlag.RanseMODE);		//ARS开启
     MyDacai.AnimationPlayFrame(29, 64, !MyFlag.RanseMODE);  //ARS关闭
     //ARS计数模式
     MyFlag.DayCnt = My_I2C.ReadOneByte(Add_DayCnt);// 1 天数    2 次数
     if (MyFlag.DayCnt == 1)   //天数提醒
     {
         MyDacai.AnimationPlayFrame(29, 65, 0);
         MyDacai.AnimationPlayFrame(29, 66, 1);
     }
     else if (MyFlag.DayCnt == 2)   //次数提醒
     {
         MyDacai.AnimationPlayFrame(29, 65, 1);
         MyDacai.AnimationPlayFrame(29, 66, 0);
     }
     else   //没有
     {
         MyDacai.AnimationPlayFrame(29, 65, 0);
         MyDacai.AnimationPlayFrame(29, 66, 0);
     }
     //ARS管理界面
     for (uint8_t i = 0;i < 10;i++)    //试剂名称
     {
         MyFlag.ARS_GangNum[i] = My_I2C.ReadOneByte(0x200 + 6 * i);
         if ((MyFlag.ARS_GangNum[i] >= 1) && (MyFlag.ARS_GangNum[i] <= 19))
         {
             MyDacai.SetTextValue(29, 1 + i, MyFlag.ARS_GangNum[i]);//显示
             MyDacai.SetTextValue(29, 11 + i, (uint8_t*)MyRanseMsg.MyGang.GangData[MyFlag.ARS_GangNum[i] - 1].Name);//显示
         }
         else
         {
             MyDacai.SetTextValue(29, 1 + i, (uint8_t*)"**");//显示
             MyDacai.SetTextValue(29, 11 + i, (uint8_t*)"***");//显示
         }
     }
     for (uint8_t i = 0;i < 10;i++)    //多少次 多少天后
     {
         MyFlag.ARS_GAfterp[i] = My_I2C.ReadTwoByte(0x201 + 6 * i);
         if (MyFlag.ARS_GAfterp[i] != 0xFFFF)
         {
             MyDacai.SetTextValue(29, 21 + i, MyFlag.ARS_GAfterp[i]);//显示
         }
         else
         {
             MyDacai.SetTextValue(29, 21 + i, (uint8_t*)"***");//显示
         }
     }
     for (uint8_t i = 0;i < 10;i++)    //每隔多少天 每隔多少次
     {
         MyFlag.ARS_GEvery[i] = My_I2C.ReadTwoByte(0x203 + 6 * i);
         if (MyFlag.ARS_GEvery[i] != 0xFFFF)
         {
             MyDacai.SetTextValue(29, 31 + i, MyFlag.ARS_GEvery[i]);//显示
         }
         else
         {
             MyDacai.SetTextValue(29, 31 + i, (uint8_t*)"***");//显示
         }
     }
     for (uint8_t i = 0;i < 10;i++)    //增加多少秒
     {
         MyFlag.ARS_GTimAdd[i] = My_I2C.ReadOneByte(0x205 + 6 * i);
         if (MyFlag.ARS_GTimAdd[i] != 0xFF)
         {
             MyDacai.SetTextValue(29, 41 + i, MyFlag.ARS_GTimAdd[i]);//显示
         }
         else
         {
             MyDacai.SetTextValue(29, 41 + i, (uint8_t*)"***");//显示
         }
     }
     //失能快速定位按键
     MyDacai.SetControlEnable(13, 7, 0);
     //读取温度管理数据
     MyData.KaogangT = My_I2C.ReadOneByte(Add_KaogangT);       //烤缸温度
     MyDacai.SetTextValue(18, 3, MyData.KaogangT);
     MyData.Reag1T = My_I2C.ReadOneByte(Add_Reag1T);       //试剂1温度
     MyDacai.SetTextValue(18, 35, MyData.Reag1T);
     MyData.Reag2T = My_I2C.ReadOneByte(Add_Reag2T);       //试剂2温度
     MyDacai.SetTextValue(18, 36, MyData.Reag2T);
     MyData.Kaogang_Heat = My_I2C.ReadOneByte(Add_Kaogang_Heat);       //试剂1加热标志位
     if (MyData.Kaogang_Heat)   //开启试剂1加热
     {
         Kaogang(1);
        //  KGFengsan(0);     //开风扇
        //  KGFengsan1(0);     //开风扇
         MyDacai.AnimationPlayFrame(18, 4, 1);
         MyDacai.AnimationPlayFrame(18, 39, 0);
     }
     else
     {
         //显示灰色
         Kaogang(0);
        //  KGFengsan(1);     //关风扇
        //  KGFengsan1(1);     //关风扇
         MyDacai.AnimationPlayFrame(18, 4, 0);
         MyDacai.AnimationPlayFrame(18, 39, 1);
     }
     MyData.Reag1_Heat = My_I2C.ReadOneByte(Add_Reag1_Heat);       //试剂1加热标志位
     if (MyData.Reag1_Heat)   //开启试剂1加热
     {
         MyDacai.AnimationPlayFrame(18, 5, 1);
         MyDacai.AnimationPlayFrame(18, 6, 0);
     }
     else
     {
         //显示灰色
         ReagHeat1(0);
         MyDacai.AnimationPlayFrame(18, 5, 0);
         MyDacai.AnimationPlayFrame(18, 6, 1);
     }
     MyData.Reag2_Heat = My_I2C.ReadOneByte(Add_Reag2_Heat);       //试剂2加热标志位
     if (MyData.Reag2_Heat)   //开启试剂2加热
     {
         MyDacai.AnimationPlayFrame(18, 7, 1);
         MyDacai.AnimationPlayFrame(18, 64, 0);
     }
     else
     {
         //显示灰色
         ReagHeat2(0);
         MyDacai.AnimationPlayFrame(18, 7, 0);
         MyDacai.AnimationPlayFrame(18, 64, 1);
     }
     //智能封片喷胶压力
     for (u8 i = 0;i < 10;i++)
     {
         PJBC[i] = My_I2C.ReadOneByte(Add_PJBC1 + i);
         PJBC[i] = PJBC[i] > 100 ? 0 : PJBC[i];
         MyDacai.SetTextValue(27, 1 + i, PJBC[i]);     //喷胶补偿
     }
     CZLYTim = My_I2C.ReadOneByte(Add_CZLY);   //叉子等待沥液时间
     CZLYTim = CZLYTim > 100 ? 0 : CZLYTim;
     MyDacai.SetTextValue(11, 21, CZLYTim);
     //隐藏所以封片信息控件
     MyDacai.AnimationPlayFrame(18, 10, 1);   //卡片故障
     MyDacai.AnimationPlayFrame(18, 11, 1);   //推片电机故障
     MyDacai.AnimationPlayFrame(18, 12, 1);   //封片完成
     MyDacai.AnimationPlayFrame(18, 13, 1);   //压片电机故障
     //	MyDacai.AnimationPlayFrame(18,14,1);   //点胶针
     MyDacai.AnimationPlayFrame(18, 15, 1);   //升降电机故障
     MyDacai.AnimationPlayFrame(18, 16, 1);   //盖玻片缺失
     MyDacai.AnimationPlayFrame(18, 17, 1);   //吸片电机故障
     MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息");
     //隐藏所有染色信息提示控件
     MyDacai.AnimationPlayFrame(18, 18, 1);     //进水异常
     MyDacai.AnimationPlayFrame(18, 19, 1);     //Z轴故障
     MyDacai.AnimationPlayFrame(18, 20, 1);     //排水异常
     MyDacai.AnimationPlayFrame(18, 21, 1);     //X轴故障
     MyDacai.AnimationPlayFrame(18, 22, 1);     //缺失试剂
     MyDacai.AnimationPlayFrame(18, 23, 1);     //Y轴故障
     MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息");
     MyRanseMsg.OneDayRunNum = 0;
     //运行界面清空  按键隐藏
     for (uint8_t i = 0;i < 14;i++)
     {
         MyDacai.SetTextValue(3, 6 + i, (uint8_t*)"       ");
         MyDacai.SetControlVisiable(3, 20 + i, 0);
     }
     MyFengWok.HisIDNum = My_I2C.ReadTwoByte(Add_HisNum);  //历史记录数据
     //如果历史记录存了20年 7300天（条）数据就自动清空块数
     if (MyFengWok.HisIDNum > 7300)
     {
         for (uint8_t i = 80;i < 96;i++)
         {
             My_Flash.W25QXX_Erase_Sector(i);
         }
     }
     //历史界面清空
     for (uint8_t i = 0;i < 13;i++)
     {
         MyDacai.SetTextValue(5, 5 + i, (uint8_t*)"       ");;
     }
     //开机失能卡片处理的推片出 推片入
     MyDacai.SetControlEnable(18, 8, 0);        //监控状态详情 推片出
     MyDacai.SetControlEnable(18, 9, 0);        //监控状态详情 推片入
     //读取是否正常断电
     Power_Down_flag = My_I2C.ReadOneByte(Add_Power_Down);//是否正常断电
     if (Power_Down_flag == 0x44) //非正常断电
     {
         My_I2C.WriteOneByte(Add_Power_Down, 0xFF);    //
         //如果非正常断电则复位以后不弹出喷胶界面，直接弹出断电是否继续运行界面
         First_boot_flag = 2;
         //读取断电存储的数据
         My_Flash.W25QXX_Read(PD_Data, 24 * 4096, 42);
     }
     NetRealTimFlag = My_I2C.ReadOneByte(Add_NetRealTim);
     MyRanseMsg.RunProNum = 0;
     Modify_flag = 0;
     CarRanZhan = 0;
     MyRanseMsg.Goto = 0;
     MyRanseMsg.Move = 0;
     MyRanseMsg.UpDown = 0;
     MyRanseMsg.Xytest = 0;
     MyRanseMsg.Xytest1 = 0;
     MyRanseMsg.CZtest = 0;
     MyDacai.SetTextValue(19, 3, MyData.powerOnGlueDelay);//显示
     MyDacai.SetControlVisiable(5, 6, 0);
     MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取30条信息
 }
 /*****************************************************
 *报警函数
 *
 ******************************************************/
 void Warn_Sound(void)
 {
     //是否有语音报警
     if (WarningFlag || WarningFlag1)
     {
         //判断报警次数是否大于1
         if (SoundC > 0)
         {
             if ((WarningFlag == 0x01) || (WarningFlag == 0x03))     //此时是故障报警或者提示报警
             {
                 //再次判断警告是否允许
                 if ((MyFlag.WARNCLASS == 0x02) || (MyFlag.WARNCLASS == 0x03))
                 {
                     //报警
                     My485_uart6.Light(0x01);  //显示红色报警
                     SoundMsg.JQCWarn(ERRADRR1);
                 }
             }
             else if ((WarningFlag == 0x02) || (WarningFlag == 0x03))  //染色完成报警
             {
                 //再次判断染色完成是否允许
                 if ((MyFlag.WARNCLASS == 0x01) || (MyFlag.WARNCLASS == 0x03))
                 {
                     //报警
                     My485_uart6.Light(0x04);   //绿灯闪烁染色完成
                     SoundMsg.JQCWarn(ERRADRR2);
                 }
             }
             if (WarningFlag1 == 1)                   //封片存储满请及时处理
             {
                 //再次判断染色完成是否允许
                 if ((MyFlag.WARNCLASS == 0x01) || (MyFlag.WARNCLASS == 0x03))
                 {
                     //报警
                     My485_uart6.Light(0x04);   //绿灯闪烁储存满
                     SoundMsg.JQCWarn(ERRADRR3);
                 }
             }
         }
     }
 }
 /*******************************************************************************
 *函数         :  void IN_KEY_Control(void)
 *功能         :   输入信号处理，罩子，水阀等
 *参数         :
 *返回         :
 *作者         :   lyh
 *时间         :   2019-09-26
 *最后修改时间 :   2019-09-26
 *说明         :
 *******************************************************************************/
 void IN_KEY_Control(void)
 {
     //水洗管理，是否有水，是否水溢出
     //没水染色机报警暂停，溢水报警提示不暂停
     if (Water_OpenFlag)      //只有开阀的时候才判断
     {
         //水洗有
         if (SX_FUZI_IN)                    //水太多了溢出
         {
             WaterError = 0;          //溢出
         }
         else if (WaterError != 3)   //水正常
         {
             WaterError = 1;
         }
         if (!WaterError)   //有水溢出   报警提示不暂停
         {
             WaterError = 2;
             SHUIXI_JINSHUI(1);                    //关水阀
             SoundC = MyFlag.WARNTIME;
             WarningFlag = WarningFlag | 0x01;
             MyDacai.AnimationPlayFrame(18, 20, 0);   //排水异常
             MyDacai.SetTextValue(18, 2, (uint8_t*)"排水异常！");
             MyDacai.SetScreen(18);//监控状态详情界面			
         }
         else if (WaterError == 1)  //水正常了
         {
             WaterError = 3;
             SHUIXI_JINSHUI(0);                         //开水阀
             WarningFlag = WarningFlag & 0x02;      //将错误消除
             MyDacai.SetTextValue(18, 2, (uint8_t*)"已运行");
         }
         //进水报警 
         if (MyFlag.CHECKWATER)
         {
             // 1. 核心防抖逻辑：有水则清零，无水则累加
             if ((Waterdata1 | Waterdata2) == 0x03)
             {
                 Waterdata1 = 0;
                 Waterdata2 = 0;
                 WaterErrorCNT = 0;
             }
             else
             {
                 // 没有水，累加计数器
                 if (WaterErrorCNT < 255) WaterErrorCNT++; // 防止溢出
                 // 2. 达到阈值且尚未报警时，执行报警动作
                 // 假设1秒进一次，10次就是10秒防抖。您可以根据实际水流情况调整这个值
                 if (WaterErrorCNT > 10 && !WaterError1)
                 {
                     WaterError1 = 1; // 标记已报警，防止重复进入
                     // --- 执行报警动作 ---
                     Waterdata1 = 0;
                     Waterdata2 = 0;
                     Ran_Paused = 1;
                     SoundC = MyFlag.WARNTIME;
                     WarningFlag |= 0x01;
                     MyDacai.AnimationPlayFrame(18, 18, 0);     // 进水异常动画
                     MyDacai.SetTextValue(18, 2, (uint8_t*)"进水异常！");
                     MyDacai.SetButtonValue(2, 157, 1);         // 暂停键按下
                     MyDacai.SetScreen(18);                     // 切换到监控状态详情界面
                 }
             }
         }
     }
    //  //罩子开关
    //  if (Zhaozi)                     //罩子闭合
    //  {
    //      if (Sendflag != 1)   //没有发送罩子状态则发送
    //      {
    //          Sendflag = 1;     //不连续发送
    //          //是否暂停
    //          if (MyData.OPEN_PRO)   //运行开始
    //          {
    //              Ran_Paused = 3;
    //              MyDacai.SetButtonValue(2, 157, 0);//弹起
    //              MyDacai.SetTextValue(18, 2, (uint8_t*)"已运行!");//
    //              WarningFlag = WarningFlag & 0x02;//将错误消除
    //          }
    //      }
    //  }
    //  else
    //  {
    //      if (Sendflag != 2)   //没有发送罩子状态则发送
    //      {
    //          Sendflag = 2;     //不连续发送
    //          //反馈罩子打开
    //          if (MyData.OPEN_PRO)   //运行开始
    //          {
    //              Ran_Paused = 1;
    //              MyDacai.SetButtonValue(2, 157, 1);//按下
    //              MyDacai.SetTextValue(18, 2, (uint8_t*)"暂停运行");//soundC=MyFlag.WARNTIME;
    //              WarningFlag = WarningFlag & 0x01;
    //          }
    //      }
    //  }
 }
 
 /*****************************************************
 *循环延时函数
 *
 *****************************************************/
 void Task100ms(void)
 {
     Count100ms = 0;
     //每100mS采集一次数据循环检测
     if (My_Adc.Get())//转换结束 查询方式
     {
         if (ADCcount < 4)
         {
             ADCTemp[ADCcount] = My_Adc.Get() & 0xFFFF;	//最近一次ADC1规则组的转换结果	
             ADCcount++;
         }
         else
         {
             ADCTemp[ADCcount] = My_Adc.Get() & 0xFFFF;	//最近一次ADC1规则组的转换结果	
             ADCcount = 0;
             MyData.XTNOW = My_Adc.Filter(ADCTemp);//滤波
             ADCEndFlag = 1;                        //ADC转换完成标志
         }
         My_Adc.Get();		//使能指定的ADC1的软件转换启动功能
     }
     else
     {
         My_Adc.Get();		//使能指定的ADC1的软件转换启动功能
     }
 }
 /********************************************
 页面处理响应
 *******************************************************/
 void InfoShowCtrl(void)
 {
     if (MyFengMsg.CTRLB)
     {
         MyFengWok.PageMotoCtrlFeng(MyFengMsg.CTRLB);//响应
     }
 }
 
 
 void TestRanse()
 {
 
 
     if (MyZhan[4].Zhan == 0 && MyZhan[4].InUse == 0)  //如果进缸空闲 则可以创建  目前不支持换缸
     {
         // if (Ranse_Count_Num < 7)
         {
             MyRanseMsg.Creat_Ranse();
 
         }
     }
 }
 
 