#ifndef __RanseMsg_H__
#define __RanseMsg_H__
//基本功能
#ifdef __cplusplus
extern "C" {
#endif
	
#include "sys.h"		
#include "Interface.h"
#include "dacai.h"
#include "delay.h"
#include <string.h> 
#include "Auxiliary.h"
#include "features.h"
	
#define IsPrime(year) 	((year%4==0&&year%100!=0)||(year%400==0))	
class RanseMsg
{
	private:
		uint8_t longth;//发送数据长度		
		uint8_t PausedOld;//之前的暂停状态
		uint8_t CansedOld;//之前的撤销状态
		uint8_t Tempi;    //临时变量
		uint8_t Tempj;    //临时变量
		uint8_t Tempk;    //临时变量	
		uint8_t TempData[RXDATA_MAX_SIZE];//临时变量
		uint8_t DelayCount;
		uint8_t PaixuCount;
		uint16_t Rx_Count;   //接收数据计数
		uint8_t CanWork;//允许运行 0 否 1-RunALL
	
		void Reagent_list();  //试剂列表，第一次启动，填充到试剂列表里，大彩试剂列表开启屏幕储蓄
		void RestZ(void);     //Z轴复位
		void RestY(void);     //Y轴复位
		void RestX(void);     //X轴复位
	public:
		uint8_t CodeSetK;//参数设置码
		uint8_t Cansed;//是否撤销
		uint8_t ProgNum;//程序数量
		uint8_t ProgButton[20]; //当前程序按键代表的多少扇区
		uint8_t Prog_Index;//程序编号
		uint8_t Gang_Index;//选择的缸位编号
		uint8_t GangNum;  //定义一个临时的缸位号
	    uint8_t ZZero;    //Z轴零点保存状态位
	    uint8_t YZero;    //Y轴零点保存状态位
	    uint8_t XZero;    //X轴零点保存状态位
		uint8_t Xrst;     //X复位函数	
		uint8_t Yrst;     //Y复位函数	
		uint8_t Zrst;     //Y复位函数
		uint8_t XYZrst;   //选择单独复位还是全部复位
		uint8_t UpDown;   //后退升起
		uint8_t Goto;     //去抓
		uint8_t Move;     //去放
		uint8_t Xytest;   //测试XY
		uint8_t Xytest1;   //测试XY
		uint8_t Zwok;     //Z运动测试函数
		uint8_t CZtest;   //叉子运动动作
		uint8_t LMOut;    //装载小车出仓函数	
		uint8_t  Step;    //临时步骤
		uint8_t WarnClearStep;//解除报警步骤
		uint8_t UpDown_ER;  //错误  后退上升
		uint8_t ZER_Count;  //Z轴错误计数
		uint8_t Goto_ER;   //错误  去抓取
		uint8_t Check_Code;                //重新查询编码器的值
		uint8_t Move_ER;   //错误  去放
		uint8_t Water_Num;   //判断有几个水缸
		uint8_t WaterFa[12]; //最多12个水阀
		uint8_t WaterFlag;   //水阀标志
		uint16_t SendCount;   //发送次数
		uint8_t RstWarnCount;   //复位报警次数
	    uint8_t  Prog_Select_Flag;   //程序选择标志位
	    Gang_Str SYS_GANG[19];  //缸位坐标19个位置包括小车位置
		GANG_Uni MyGang;       //缸属性 共19个缸  试剂名称，使用片数，更换时间
		PROG_Uni MyProg[21];//程序信息 共21个程序   有最后一个程序是出缸到叉子的程序
	    Reag_NameUni MyReagName;  //储存的试剂信息22扇区
		uint8_t Reag_Y[StepALL]; //染色程序和缸位信息是否一致
		//变量定义
		uint8_t JQList[RunALL];//精确步骤排序
		uint8_t YXList[RunALL];//优先步骤排序
		uint8_t PTList[RunALL];//普通步骤排序
		uint8_t JingQue,YouXian,PuTong;
		STEP_Str TempStep[RunALL];//排序筛选用
		uint8_t JingX[5],TempSW;//精确步骤缓存 最多连续5步
		uint16_t OneDayRunNum;//一天的运行量
		uint8_t  RunProNum;   //还有多少在运行
		void ZeroMZ(void);       //Z轴零点保存
		void ZeroMY(void);       //Y轴零点保存
		void ZeroMX(void);       //X轴零点保存
	    void ReadGang_data();  //读取flash更新缸位信息
  	    void Gang_first_boot();  //第一次启动缸位布局  
	    void First_boot();   //第一次启动，或者恢复出厂设置
		void First_Data_Boot();  //第一次开机将所有的数据保存一边
	    void ProgUniRead(uint8_t Prog);   //读程序
	    void ProgUniWrite(uint8_t Prog);  //写程序
		void DacaiprogRead();             //读取flash到程序界面
	    void DacaiReagNameRead();        //22扇区缓存的试剂名
		void QuickPosition();             //快速定位21个缸的XYZ      
	    void RestXYZ(uint8_t i);          //复位ZYX      
		void DownZ(void);
		void MoveUpDown(void);   //后退升起
		void MoveGoto(void);      //去抓取
		void MoveMove(void);      //去放动作
		void TestXY(void);        //XY定位函数
		void TestXY1(void);        //XY1定位函数
		void CZTest(void);
		void WarningClear(uint8_t motor);//消除报警
		void VoiseRead(uint8_t viose);
		void SHowStepList(uint8_t *Out,STEP_Str *List); //显示步骤详情
		void SHowRunList(uint8_t *Out,uint8_t Num,ProgRun_Str *Run);  //运行信息专用
		void SHowHisList(uint8_t *Out,History_Str *His);              //历史信息专用
		void SHowReagList(uint8_t *Out,uint8_t *Data,uint8_t *Reag);   //显示缺少什么试剂
		void CopyProgList(uint8_t *Out,uint8_t *ProgN);               //程序复制名称
		void SHowReagNameList(uint8_t Page,uint8_t Num); //显示试剂列表
		void SHowStepList(uint8_t Prog,uint8_t Page,uint8_t Num);
	    void HandWork(void);   //机械手调度
	    void ProgWork(void);//未被占用 或者 被自己占用
        void PaiXu(void);   //倒计时排序
		uint8_t FindChack(uint8_t Gang,uint8_t Zhan); //寻找匹配的试剂
        void TianKong(uint8_t Num);
		uint8_t FindGangByName(const char* reagentName); //根据试剂名称查找缸位号
		void SetProgramStep(uint8_t progIdx, uint8_t stepIdx, const char* reagentName, 
		                    uint8_t mode, uint16_t time, uint8_t jiao, uint8_t shuai, uint8_t liye); //设置程序步骤
		void DelayWork(void);
		void Creat_Ranse(void);
        void Creat_Ranse(uint8_t  Ran_num);
		void RanseIN_Test(void);
		void Power_ON_Continue(void);
		void Net_GangData(u16 Usernum,u16 EquipNum,u16 FipianNum);               //网络发送缸位数据 
		void NetRun_Data(u16 Usernum,u16 EquipNum,uint8_t Num,ProgRun_Str *Run,u16 FipianNum);  //运行的设备信息   设备编号  运行信息   片数
		void NetHistory_Data(u16 Usernum,u16 EquipNum,History_Str *His);              //历史运行的信息   设备号 和历史结构体
		
		void Creat_1to19(uint8_t  Ran_num);
};

extern Spi   My_Flash;           //Flash 存储
extern RanseMsg MyRanseMsg;      //染色处理部分
extern DACAI MyDacai;             //大彩屏数据
extern MOTO MOT[15];             //定义15个电机
extern Hand_Str MyHand;          //机械手位置状态
extern RST_Str MyRst;            //电机复位完成标志
extern ProgRun_Str MyProgRun[RunALL];//程序运行结构体
extern Zhan_Str MyZhan[GangALL];//缸占用状态
extern uint8_t  Fengpian_State;              //封片状态
extern uint8_t  RanseFengJia_Flag;          //染色放叉子里的标志位
extern int8_t  SoundC;                   //每次报警次数
extern uint8_t  WarningFlag;             //报警标志位   0x01 是错误报警   0x02 是染色完成报警   0没有错误
extern uint8_t Water_OpenFlag;         //水开阀标志位
extern uint8_t  Roor2_Flag;                //进染色调试界面的标志位
extern History_StrUni MyHisNew;         //创建的新的历史记录结构体
extern History_StrUni MyHisOld;         //旧的历史记录结构体
extern uint8_t  ChaZiErrorFlag;            //叉子报警检测标志位
extern uint8_t  ChaZiErrorFlag1;            //叉子报警检测标志位
extern uint8_t  ChaZiErrorCount;           //叉子错误计数
extern uint8_t  Modify_flag;                //可以修改标志位
extern uint8_t  First_boot_flag;                 //第一次启动
extern uint8_t  IN_Gang_Num;                //进缸号
extern uint8_t  Power_Pro_Num;              //断电判断是否还有程序
extern uint8_t  PD_Data[42];                //掉电要存的数据  一个运行的程序号 和当前步数
extern uint8_t CarZhan;      //小车占用  
extern uint8_t CarRanZhan;   //小车被染色占用，单独封片不能用
extern uint8_t FengOnlyFlag;   //单独封片标志位
extern Uart My485_uart3;       //485串口3  网络模块接口
extern Uart My485_uart6;       //485通信温控器模块
extern uint16_t Produc_N;      //设备的设备编号
extern uint16_t Produc_WLUser;
extern u16 GangUsenum[28];      //27个缸使用次数
extern u8 ProgPag;                  //手动选择界面第几页
extern u8 PGNum;                  //总计有几套程序
extern uint8_t ShowData[RXDATA_MAX_SIZE];
extern u8 WarnMoto;//报警电机
extern uint8_t  Roor1_Flag;                //进封片调试界面的标志位
extern u8 XYZMOTOEFlag;             //XYZ电机故障标志位
extern volatile uint8_t Ranse_Count_Num ;  //染色执行计数
#ifdef __cplusplus
}
#endif	

#endif
