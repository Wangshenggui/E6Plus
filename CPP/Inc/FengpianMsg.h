#ifndef __FENGPIANMSG_H__
#define __FENGPIANMSG_H__
#include <string.h> 
#include "Auxiliary.h"              //变量头文件
#include "RanseMsg.h"

class FengWork{	
	private:
		u8 DealFlag;//显示处理函数中判断电机是否已经查询位置标志位
	  uint16_t Rx_Count;   //接收数据计数
	  u8 TPNUM;            //推片记录
	  u8 FeipianS;           //非片位置
	public:
	  u8  Moto_Cha_Error;             //叉子错误标志位
	  u8  Moto_Tui_Error;            //推片错误标志位
	  u8  Moto_Sheng_Error;           //升降错误标志位
	  u8  Moto_Ya_Error;              //压片错误标志位
	  u8  Moto_Xi_Error;              //吸片错误标志位
	  u8  Moto_Xi_ER;                 //吸片电机盖玻片缺失标记
		uint16_t  HisIDNum;                 //历史序号记录数据  存在IIC里
	  uint16_t  His_PagAll,His_Pag;        //历史界面几个页面
	  u8  PenjiaoFlag;                     //喷胶标志位
		u8  HandFengFlag;                     //手动封片标志位
		void PageMotoCtrlFeng(uint8_t Cmd);//*封片机电机控制页面按键响应
		void MotoChackJia(uint8_t ChaJia); //叉子运动
	  void MotoKaPian(void);             //卡片处理函数
		void MotoChackTui(void);           //检测推片
		void MotoChackYa(void);            //检测压片
	  void Read_History(uint16_t  num);           //读取历史记录
	  void His_Save(void);               //存储历史记录
	  void FengpianIN_Test(void);         //Root1界面检测信号
		 void DropGlue(void);               //点胶函数
	void MaiTaRest(void);				//脉塔复位函数

}; 
extern ErrorFlag MyError;       //错误系统错误标志
extern Enable_Str MyEnable;     //允许变量	
extern RanseMsg MyRanseMsg;      //染色处理部分
extern FengWork MyFengWok;      //封片机操作
extern RST_Str MyRst;           //电机复位完成标志
extern Dly_Str MyDly;						//延时结构体
extern DACAI MyDacai;             //大彩屏数据
extern Zhan_Str MyZhan[GangALL];//缸占用状态
extern uint8_t  Fengpian_State;              //封片状态
extern uint8_t  RanseFengJia_Flag;          //染色放叉子里的标志位
extern uint16_t Feng_Paused;      //封片机暂停
extern uint16_t Location_long;         //位置距离
extern int8_t  SoundC;                   //每次报警次数
extern uint8_t  WarningFlag;             //报警标志位   0x01 是错误报警   0x02 是染色完成报警   0没有错误
extern uint8_t  WarningFlag1;             //报警标志位   1 封片存储满
extern History_StrUni MyHisNew;         //创建的新的历史记录结构体
extern History_StrUni MyHisOld;         //旧的历史记录结构体
extern uint16_t  FengP_AllNum;             //今天的封片总数
extern uint8_t ShowData[RXDATA_MAX_SIZE];
extern uint8_t  D_Year;
extern uint8_t  D_Month;
extern uint8_t  D_Day;
extern uint8_t  Roor1_Flag;                //进封片调试界面的标志位
extern uint8_t  Cha_Flag;                  //查询标志位
extern uint16_t His_ND_ProgNum[];       //历史记录记录当天的运行的程序数量有几个  
extern uint16_t Penjiao_timeAdd;            //喷胶计时器
extern uint8_t CarZhan;
extern u8 JiaZiFlag;                //架子提示标志位
extern uint8_t  sendFlag;                //开机显示标志位
extern uint16_t FJPenDelay;              //废胶喷胶时长
extern uint16_t  MTJDZH;   //脉塔角度转换
#endif
