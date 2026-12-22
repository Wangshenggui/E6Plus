#ifndef __AUXILIARY_H__
#define __AUXILIARY_H__
#include "sys.h"
/**************************************************
 *报警信息
 *染色用的信息
 *封片用的信息
 **************************************************/

#define LONGTHC 40UL	 // 长度转换参数
#define SYSCODE "010800" // 机器编号固定位

#define MOTORSTSPD 50UL // 机械手复位速度

#define MOTOCZ 0x00	 // 叉子电机0
#define MOTOYP 0x01	 // 压片电机1
#define MOTOXP 0x02	 // 吸片电机2
#define MOTOTP 0x03	 // 推片电机3
#define MOTOCar 0x04 // 小车电机4
#define MOTOJG 0x05	 // 进缸电机5
#define MOTOSJ 0x06	 // 升降电机6
#define MOTOCG 0x07	 // 出缸电机7
#define MOTOZSB 0x08 // 柱塞泵电机8
#define MOTMTDJ 0x09 // 电机9
#define MOT10 0x0A	 // 电机10
#define MOT11 0x0B	 // 电机11
#define MOTX 0x0C	 // 染色X电机12
#define MOTY 0x0D	 // 染色Y电机13
#define MOTZ 0x0E	 // 染色Z电机14
#define ZHAOZI 0x0F	 // 罩子

#define GangALL 19UL // 共19缸
#define ProgALL 20UL // 共20套程序
#define StepALL 48UL // 共48步
#define ReagNum 98UL // 最多98个试剂名

#define RunALL 14UL // 最多运行14架
/*************************************************
染色部分结构体
//存储设置：电机属性 用户信息 缸属性 存放铁电
//程序信息 存放FLASH
**************************************************/
typedef struct
{
	uint16_t X;
	uint16_t Y;
	uint16_t Z;
} Gang_Str; // 缸位坐标

typedef struct
{
	uint8_t Name[20]; // 试剂名称	            20
	uint16_t NowUseP; // 当前使用片数           2
	uint16_t AllUseP; // 最大使用片数           2
	uint8_t Date[3];  // 更换时间 年月日        3
} GANG_Str;			  // 缸位信息                        27

typedef union
{
	GANG_Str GangData[19]; // 缸属性 共19个缸
	uint8_t U8Data[550];   // 共用体  19*27=513=550
} GANG_Uni;				   // 缸位信息

typedef struct
{
	uint8_t Zhan;  // 占用
	uint8_t InUse; // 内部占用
} Zhan_Str;		   // 缸位信息
typedef struct
{
	uint8_t StepID;	  // 程序ID                         1
	uint8_t Gang;	  // 试剂名称(所在缸位)                1
	uint8_t Name[20]; // 当前步骤试剂名称            20
	uint8_t Mode;	  // 优先级别 0 普通 1 优先 2 精确     1
	uint16_t Time;	  // 步骤时间                         2
	uint8_t Jiao;	  // 搅拌次数                          1
	uint8_t SHuai;	  // 甩片次数                         1
	uint8_t LiYe;	  // 沥液速度                          1
} STEP_Str;			  // 步骤信息                               28

typedef struct
{
	uint8_t IDVlaue;	   // 程序编号                       1
	uint8_t Name[20];	   // 程序名称	                     20
	uint8_t StepCount;	   // 步骤数目                     1
	uint16_t TimeAll;	   // 总时间                        2
	STEP_Str StepList[50]; // 步骤列表 共50步 50 * 28 = 1400 字节
} PROG_Str;				   // 程序信息 1500个字节

typedef union
{
	PROG_Str ProgData;	  // 程序信息
	uint8_t U8Data[1500]; // 共用体
} PROG_Uni;				  // 程序信息

typedef struct
{
	uint8_t Name[20]; // 单纯储存试剂名
} Reag_Name;

typedef union
{
	Reag_Name ReagName[100]; // 100个试剂名
	uint8_t U8Data[2000];	 // 共用体 100*20=2000
} Reag_NameUni;

typedef struct
{
	uint8_t RunName;  // 运行的哪个进程
	uint16_t Count;	  // 计数变量
	uint8_t ZhiHuan;  // 是否置换 0 否
	uint8_t ShuaiYe;  // 是否甩液 0 否
	uint8_t LiYe;	  // 是否沥液 0 否  1 2 3 4 个档位
	uint8_t JiaoBan;  // 是否搅拌 0 否
	uint8_t ZhuaAble; // 是否抓取 0 否
	uint8_t HandNow;  // 当前机械手所在的缸位
	uint8_t HandNext; // 当前机械手去的缸位
	uint8_t JingQue;  // 是否精确
	uint8_t HandOld;  // 上一次的位置 也就是当前机械手的位置
	s32 StepXTemp;	  // 步数临时变量
	s32 StepYTemp;	  // 步数临时变量
	s32 StepZTemp;	  // 步数临时变量
} Hand_Str;

typedef struct
{
	uint8_t serial;			  // 当前运行的序号
	uint8_t progNum;		  // 运行的程序号 0 为空 1 - 20
	uint8_t allStep;		  // 总步数
	uint8_t nowStep;		  // 当前步数
	uint8_t nowGang;		  // 当前所在的缸位
	uint8_t chexiao;		  // 是否需要撤销
	uint8_t paused;			  // 是否暂停 0-运行 1-暂停
	uint16_t nowDelay;		  // 当前缸位倒计时
	uint16_t timeAdd;		  // 运行时间计时
	uint16_t timeAll;		  // 总时间剩余
	uint16_t ChaoShi;		  // 超时时间
	uint8_t UseGang[GangALL]; // 此程序走了多少缸

	STEP_Str lastStep;	 // 上一步的步骤信息
	STEP_Str runStep[5]; // 当前步骤信息 最多连续5步
} ProgRun_Str;			 // 运行信息结构体
/********************************
 *历史记录储存在W25Q128 Flash中
 *从第5块开始即第80页开始写 每页是4096字节
 *每天只有8个字节
 *只用第5块 即16页*4096=65536/8=8192(天、条)数据
 *即第五块可存数据22年
 *********************************/
typedef struct
{
	uint16_t ID_Num; // 历史记录序号   2个字节
	uint16_t WRKNUM; // 封片的数量     2个字节
	uint8_t WRKJNUM; // 染色架数       1个字节
	uint8_t YEAR;	 // 年             1个字节
	uint8_t MONTH;	 // 月             1个字节
	uint8_t DATE;	 // 日             1个字节
} History_Str;		 // 总计           8个字节

typedef union
{
	History_Str HisData; // 历史记录
	uint8_t U8Data[8];	 // 共用体 8
} History_StrUni;
/***********************************************
 *封片机部分
 ************************************************/
typedef struct
{
	uint8_t CTRLA; // 按键信息 运行页
	uint8_t CTRLB; // 按键信息 电机操作
	uint8_t CTRLG; // 按键信息 冷风控制
	uint8_t CTRLH; // 按键信息 卡片故障
	uint8_t SWQYA; // 是否允许显示气压
	uint8_t INMOD; // 输入信号调试模式
	uint8_t SWNUM; // 显示数目
	uint8_t DATAC; // 数据处理变量
	uint8_t TMIER; // 开机读时间
	uint8_t NOWPG; // 指控当前页面
} Page_Str;

typedef struct
{
	u8 PQDLY; // 喷胶延时

	u16 PQDLQ; // 喷胶延时前

	s16 YPDLY;	// 压片延时
	s16 TPDLY;	// 喷胶延时    正常状态
	s16 TPDLY1; // 喷胶延时  长时间不封片的情况
	s16 XPDLY;	// 吸片延时
} Dly_Str;		// 延时

typedef struct
{
	u8 CZBAD;		// 叉子接收架子失败
	u8 CZRST;		// 叉子起来3次失败
	u8 FPDUO;		// 费片过多
	u8 NOPIANJS;	// 吸不到片子计数
	u8 ERRO[8];		// 电机堵转
	u8 SETCODE;		// 设置编码失败
	u8 SETPOSITION; // 设置位置失败
	u8 GETCODE;		// 获取编码失败
	u8 GETPOSITION; // 获取位置失败
	u8 SETSPEED;	// 设置速度失败
	u8 SETDIV;		// 设置编码细分失败
	u8 GETRST;		// 获取复位错误
	u8 SETCHECK;	// 报警设置编码错误
} ErrorFlag;

typedef struct
{
	u8 TPEnaFlag;  // 允许推片开始检测
	u8 YPEnaFlag;  // 允许压片开始
	u8 XPEnaFlag;  // 允许吸片开始
	u8 SJEnaFlag;  // 允许升降开始
	u8 CZEnaFlag;  // 允许叉子开始
	u8 CJZEnaFlag; // 允许叉架子
} Enable_Str;

typedef struct
{
	u8 TPEndFlag;
	u8 YPEndFlag;
	u8 XPEndFlag;
	u8 SJEndFlag;
	u8 CZEndFlag;
} EndFlag; // 电机工作完成标志

typedef struct
{
	uint8_t FLG_RUN_MOD;	// 工作流程模式
	uint8_t FLG_PAU_SED;	// 暂停标志
	uint8_t FLG_WRK_MOD;	// 工作模式
	uint8_t FLG_WRK_ALL;	// 总流程
	uint8_t FLG_WRK_XYP;	// 吸片压片
	uint8_t FLG_WRK_CCD;	// 检测叉架
	uint8_t FLG_WRK_TPS;	// 推片回收
	uint8_t FLG_XYP_WOK;	// 盖片子完成
	uint8_t FLG_Cha_WOK;	// 叉子动作状态   1代表水平位置  2代表垂直位置   只有水平位置时才可放架子
	uint8_t FLG_KaPian_WOK; // 卡片处理
	uint8_t FLG_WRK_DJZ;	// 点胶针点胶

	uint8_t FLG_WRK_FLG; // 指示变量
	uint8_t FLG_NUM_NOW; // 当前是第几片
	uint8_t FLG_PLA_SET; // 允许设置胶瓶气压
	//	uint8_t FLG_PLA_ZHN;//点胶针是否在位
} WRK_Str;

typedef struct
{
	u8 FLG_RST_FALL; // 封片总复位
	u8 FLG_RST_RALL; // 染色总复位
	u8 FLG_RST_flag; // 染色总复位标志位
	//	u8 FLG_RST_ZPD;//转盘复位
	u8 FLG_RST_TPD;	 // 推片复位
	u8 FLG_RST_XPD;	 // 吸片复位
	u8 FLG_RST_YPD;	 // 压片复位
	u8 FLG_RST_CZD;	 // 叉子复位
	u8 FLG_RST_SSD;	 // 升降复位
	u8 FLG_RST_CARD; // 小车复位
	u8 FLG_RST_X;	 // x轴复位
	u8 FLG_RST_Y;	 // y轴复位
	u8 FLG_RST_Z;	 // z轴复位
	u8 FLG_RST_DJZD; // 点胶针电机复位

	u8 FLG_RST_JG; // 进缸复位
	u8 FLG_RST_CG; // 出缸复位
} RST_Str;		   // 电机复位完成标志

typedef struct
{
	u16 XTOLD;		// 初始系统压力  标准大气压值
	u16 PQOLD;		// 初始胶瓶压力
	u16 XTNOW;		// 当前系统压力
	u16 PQNOW;		// 当前胶瓶压力
	uint16_t T2EMP; // 临时变量
	u16 TEMP;		// 临时变量
	u16 MODE;		// 4种模式选择

	u8 PFGSTAT; // 喷胶起始位置
	u8 FPGLTH;	// 喷胶长度
	u8 PFGPRES; // 喷胶压力，现在修改成柱塞泵，就是喷胶速度

	u8 SYSPRES; // 系统气压
	u8 PLAPRES; // 矫正系数

	s16 CZRST;		// 叉子复位
	s16 CZSPD;		// 叉子速度 （工作速度）
	s16 CZEND;		// 叉子水平
	s16 CZSPEEDL;	// 叉子最快速度
	s16 CZSPEEDH;	// 叉子最慢速度
	u8 CZCODIV;		// 叉子编码细分
	s16 H_CZHA_DIS; // 叉子在小车位置稍微抬起的距离

	s16 SJRST;	  // 升降复位 （补偿速度）
	s16 SJSPD;	  // 升降速度 （工作速度）
	s16 SJWRK;	  // 升降工作位
	s16 SJONE;	  // 升降单片
	s16 SJGAN;	  // 下降补偿
	s16 SJEND;	  // 升降送架
	s16 SJSPEEDL; // 升降最快速度
	s16 SJSPEEDH; // 升降最慢速度

	s16 TPRST;		// 推片复位速度
	s16 TPSPD;		// 推片检测速度
	s16 TPSP2;		// 推片工作速度 （工作速度）
	s16 TPSP3;		// 推片喷胶速度
	s16 TPCHK;		// 推片检测位置
	s16 TPPRE;		// 推片喷胶位置
	s16 TPEND;		// 推片终点位置
	s16 TPDLY;		// 喷胶前延时
	s16 TPDLY1;		// 喷胶延时  长时间不封片的情况
	s16 TPAfterDLY; // 喷胶后延时
	s16 TPSPEEDL;	// 推片最快速度
	s16 TPSPEEDH;	// 推片最慢速度
	s16 TPTimeUP;	// 推片电机检查长时间 没推片的时间上限
	s16 TPSTARTDLY; // 开机喷胶后延时

	s16 YPRST;	  // 压片复位
	s16 YPSPD;	  // 压片工作速度 （工作速度）
	s16 YPYPSPD;  // 压片压片速度
	s16 YPWRK;	  // 压片工作位
	s16 YPALL;	  // 压片吸片最大位
	s16 YPEND;	  // 压片距离
	s16 YPDLY;	  // 压片延时
	s16 YPSPEEDL; // 压片最快速度
	s16 YPSPEEDH; // 压片最慢速度

	s16 XPRST;	  // 吸片复位速度
	s16 XPSPD;	  // 吸片速度 （工作速度）
	s16 XPWRK;	  // 工作位
	s16 XPXPD;	  // 吸片位
	s16 XPFPD;	  // 费片位
	s16 XPDLY;	  // 吸片延时
	s16 XPSPEEDL; // 吸片最快速度
	s16 XPSPEEDH; // 吸片最慢速度

	uint16_t CCQHRS; // 储存前后复位速度
	uint16_t CCQHWS; // 储存前后工作速度
	uint16_t CCQHRD; // 储存前后复位距离
	uint16_t CCQHD1; // 储存前后储存1位置
	uint16_t CCQHD2; // 储存前后储存2位置
	uint16_t CCQHD3; // 储存前后储存3位置
	uint16_t CCQHD4; // 储存前后储存3位置

	uint16_t MTAngle;		   // 脉塔电机角度
	uint16_t DJRST;			   // 点胶针复位速度
	uint16_t DJSPD;			   // 点胶针工作速度
	int16_t DJJZW;			   // 点胶针浸针位置
	int16_t DJFJW;			   // 点胶针废胶位置
	uint16_t DJDJW;			   // 点胶针点胶位置
	uint16_t DJFJYT;		   // 点胶针废胶喷时长
	uint16_t DJFJHYT;		   // 点胶针废胶喷后时长
	uint16_t DJTQW;			   // 点胶针点胶抬起位置
	uint16_t powerOnGlueDelay; // 开机喷胶延时
	u8 MTSendTim;			   // 电机计时

	uint16_t X_ACC;		  // X电机加速度值
	uint16_t X_EMPTY_SPD; // X电机空架速度
	uint16_t X_OCC_SPD;	  // 电机带架速度
	uint16_t X_ZHA_SPD;	  // X电机抓取速度
	uint16_t X_ZHA_DIS;	  // X电机抓取距离
	uint16_t X_JZ_Locat;  // 打架子X轴定位坐标
	uint16_t X_ZQ_GAIN;	  // X轴电机抓取补偿

	uint16_t Y_ACC;		  // Y电机复位值
	uint16_t Y_EMPTY_SPD; // Y电机空架速度
	uint16_t Y_OCC_SPD;	  // Y电机带架速度
	uint16_t Y_JZ_Locat;  // 打架子Y轴定位坐标
	uint16_t Y_GO_DIS;	  // 到位置Y轴打架子前进距离

	uint16_t Z_ACC;		 // Z电机加速度
	uint16_t Z_RUN_SPD;	 // Z电机空架速度
	uint16_t Z_SLW_SPD;	 // Z电机带架速度
	uint16_t Z_JB_SPD;	 // Z电机搅拌速度
	uint16_t Z_LYWAIT;	 // z电机沥液位置
	uint16_t Z_SPPO;	 // Z甩片位置
	uint16_t Z_JBPO;	 // z电机搅拌位置
	uint16_t Z_JZ_Locat; // 打架子Z轴定位坐标

	s16 CARRST; // 小车复位速度
	s16 CARSPD; // 小车工作速度
	s16 CAREND; // 小车位置
	s16 CARCHECK;	// 小车检测玻片位置

	u16 XALL; // X轴最大距离
	u16 YALL; // Y轴最大距离
	u16 ZALL; // Z轴最大距离

	s16 XSPEEDL; // X最快速度
	s16 XSPEEDH; // X最慢速度
	u8 XCODIV;	 // X编码细分

	s16 YSPEEDL; // Y最快速度
	s16 YSPEEDH; // Y最慢速度
	u8 YCODIV;	 // Y编码细分

	s16 ZSPEEDL;	// Z最快速度
	s16 ZSPEEDH;	// Z最慢速度
	u8 ZCODIV;		// Z编码细分
	u8 ReagNameNum; // 储存试剂名的个数

	s16 CARSPEEDL; // 小车最快速度
	s16 CARSPEEDH; // 小车最慢速度

	u8 KaogangNowT;	 // 烤缸当前温度
	u8 Reag1NowT;	 // 试剂1当前温度
	u8 Reag2NowT;	 // 试剂2当前温度
	u8 KaogangT;	 // 烤缸温度
	u8 Reag1T;		 // 试剂1温度
	u8 Reag2T;		 // 试剂2温度
	u8 KaogangF;	 // 烤缸风速
	u8 Kaogang_Heat; // 烤缸加热
	u8 Reag1_Heat;	 // 试剂1加热
	u8 Reag1_PumpFill;	 // 试剂抽水标志
	u8 OPEN_PRO;	 // 罩子保护

	s16 JGRST; // 进缸复位速度
	s16 JGSPD; // 进缸速度 （工作速度）
	s16 JGEND; // 进缸-出位置
	//	s16 CZSPEEDL; //叉子最快速度
	//	s16 CZSPEEDH; //叉子最慢速度
	//	u8  CZCODIV;//叉子编码细分
	//	s16 H_CZHA_DIS; //叉子在小车位置稍微抬起的距离

	s16 CGRST; // 出缸复位速度
	s16 CGSPD; // 出缸速度 （工作速度）
	s16 CGEND; // 出缸-出位置
	//	s16 CZSPEEDL; //叉子最快速度
	//	s16 CZSPEEDH; //叉子最慢速度
	//	u8  CZCODIV;//叉子编码细分
	//	s16 H_CZHA_DIS; //叉子在小车位置稍微抬起的距离
} DATA_Str;

typedef struct
{
	u8 FIRSTFLAG;		 // 是否恢复出厂标志位 判断启用出厂程序
	u8 PRONUM;			 // 判断第几套程序
	u8 Auto_Ranse;		 // 自动染色标志位
	u8 REAWARN;			 // 判断试剂是否提醒
	u8 REANUM;			 // 多少片提醒
	u8 SAVEWATER;		 // 是否智能节水
	u8 PRETIME;			 // 提前开阀时间
	u8 CHECKWATER;		 // 是否开启水流检测
	u8 WARNCLASS;		 // 选择提示信息类别 是警告还是染色完成
	u8 RanseMODE;		 // 染色模式  0标准染色 1ARS智能染色
	u8 DayCnt;			 // 提醒模式 天数 次数
	u8 VOLUME;			 // 音量大小
	u8 WARNINTER;		 // 报警间隔
	u8 WARNTIME;		 // 报警次数
	u8 PianEnflag;		 // 片子检测标志
	u8 ARS_GangNum[10];	 // 缸位号
	u16 ARS_GAfterp[10]; // 多少天后
	u16 ARS_GEvery[10];	 // 每隔多少片。多少天
	u8 ARS_GTimAdd[10];	 // 加多长时间
} Flag_Str;

/****************************************************/
// 24C256   可存储256KB数据
/****************************************************/
// 数据存储地址
//  1字节
#define Add_FIRSTFLAG 0x16 // 恢复出厂设置标志位 是否恢复出厂

// 1字节
#define Add_MODE 0x00 // 喷胶模式选择

// 1字节
#define Add_MAPFGSTAT 0x01 // 喷胶起始位置模式1
// 1字节
#define Add_MAFPGLTH 0x02 // 喷胶长度模式1
// 1字节
#define Add_MAPFGPRES 0x03 // 喷胶压力模式1

// 1字节
#define Add_MBPFGSTAT 0x04 // 喷胶起始位置模式2
// 1字节
#define Add_MBFPGLTH 0x05 // 喷胶长度模式2
// 1字节
#define Add_MBPFGPRES 0x06 // 喷胶压力模式2

// 1字节
#define Add_MCPFGSTAT 0x07 // 喷胶起始位置模式3
// 1字节
#define Add_MCFPGLTH 0x08 // 喷胶长度模式3
// 1字节
#define Add_MCPFGPRES 0x09 // 喷胶压力模式3

// 1字节
#define Add_MDPFGSTAT 0x0A // 喷胶起始位置模式4
// 1字节
#define Add_MDFPGLTH 0x0B // 喷胶长度模式4
// 1字节
#define Add_MDPFGPRES 0x0C // 喷胶压力模式4

// 1字节
#define Add_PLAPRES 0x0D // 气压矫正系数
// 1字节
#define Add_SYSPRES 0x0E // 设定系统气压

// 1字节
#define Add_WARNINTER 0x0F // 报警间隔
// 1字节
#define Add_WARNTIME 0x10 // 报警次数

// 2字节
#define Add_CZRST 0x12 // 叉子复位
// 2字节
#define Add_CZSPD 0x14 // 叉子速度
// #define Add_CZMID 		0x16	//叉子中间
//  2字节
#define Add_CZEND 0x18 // 叉子水平

// 2字节
#define Add_SJRST 0x20 // 升降复位
// 2字节
#define Add_SJSPD 0x22 // 升降速度
// 2字节
#define Add_SJWRK 0x24 // 升降工作位
// 2字节
#define Add_SJONE 0x26 // 升降单片长度
// 2字节
#define Add_SJGAN 0x28 // 单片下降补偿
// 2字节
#define Add_SJEND 0x2A // 升降送架

// 2字节
#define Add_TPRST 0x2C // 推片复位速度
// 2字节
#define Add_TPSPD 0x2E // 推片检测速度
// 2字节
#define Add_TPSP2 0x30 // 推片工作速度

// 2字节
#define Add_TPSP3 0x32 // 推片喷胶速度
// 2字节
#define Add_TPCHK 0x34 // 推片检测位置
// 2字节
#define Add_TPPRE 0x36 // 推片喷胶位置
// 2字节
#define Add_TPEND 0x38 // 推片终点位置
// 2字节
#define Add_TPDLY 0x3A // 喷胶延时

// 2字节
#define Add_YPRST 0x44 // 压片复位
// 2字节
#define Add_YPSPD 0x46 // 压片工作速度
// 2字节
#define Add_YPYPSPD 0x48 // 压片压片速度
// 2字节
#define Add_YPWRK 0x4A // 压片工作位
// 2字节
#define Add_YPALL 0x4C // 压片吸片最大位
// 2字节
#define Add_YPEND 0x4E // 压片距离
// 2字节
#define Add_YPDLY 0x50 // 压片延时

// 2字节
#define Add_XPRST 0x52 // 吸片复位速度
// 2字节
#define Add_XPSPD 0x54 // 吸片速度
// 2字节
#define Add_XPWRK 0x56 // 工作位
// 2字节
#define Add_XPXPD 0x58 // 吸片位
// 2字节
#define Add_XPFPD 0x5A // 废片位
// 2字节
#define Add_XPDLY 0x5C // 吸片延时

// 存储地址从0x60开始到0x108 存缸位坐标 x y z各两字节
// 共28个缸位，总计168个字节

// 从0x110 XYZ电机参数的存储地址 共22字节
// 染色机参数存储IIC
// 0x162开始
//  2字节
#define Add_X_ACC 0x162	// X电机加速度值
// 2字节
#define Add_X_EMPTY_SPD 0x164 // X电机空架速度
// 2字节
#define Add_X_OCC_SPD 0x168 // 电机带架速度
// 2字节
#define Add_X_ZHA_SPD 0x16A // X电机抓取速度
// 2字节
#define Add_X_ZHA_DIS 0x16C // X电机抓取距离

// 2字节
#define Add_Y_ACC 0x16E // Y电机加速度
// 2字节
#define Add_Y_EMPTY_SPD 0x170 // Y电机空架速度
// 2字节
#define Add_Y_OCC_SPD 0x172 // Y电机带架速度

// 0x110开始
//  2字节
#define Add_Z_ACC 0x110 // Z电机加速度	16
// 2字节
#define Add_Z_RUN_SPD 0x112 // Z电机空架速度	18
// 2字节
#define Add_Z_SLW_SPD 0x114 // Z电机带架速度	20
// 2字节
#define Add_Z_LYWAIT 0x116 // z电机沥液位置	22
// 2字节
#define Add_Z_SPPO 0x118 // Z电机甩片位置	24
// 2字节
#define Add_Z_JBPO 0x11A // z电机搅拌位置 26

// 1字节（未使用）
#define Add_YEAR 0x11C // 年
// 1字节（未使用）
#define Add_MONTH 0x11E // 月
// 1字节（未使用）
#define Add_DATE 0x120 // 日
// 1字节（未使用）
#define Add_ZBPNUM 0x121 // 玻片架的数目
// 1字节（未使用）
#define Add_WRKNUM 0x122 // 封片的数目
// 2字节
#define Add_XTOLD 0x123 // 系统气压初始值

// 1字节（未使用）
#define Add_LIGHT 0x19E // 灯光亮度（0x123~0x124被Add_XTOLD两字节占用）
// 1字节（未使用）
#define Add_ZHAOZ 0x125 // 罩子控制
// 1字节（未使用）
#define Add_COLDF 0x126 // 冷风控制
// 1字节（未使用）
#define Add_NUMBC 0x127 // 序列号
// 1字节（未使用）
#define Add_NUMBD 0x128 // 序列号

// 1字节
#define Add_ProNum 0x129 // 第几套程序
// 1字节
#define Add_REAWARN 0x12A // 是否开启试剂提醒
// 1字节
#define Add_REANUM 0x12B // 多少片提醒
// 1字节
#define Add_PRETIME 0x12C // 提前开阀时间
// 1字节
#define Add_CHECKWATER 0x12D // 是否开启水流检测
// 1字节
#define Add_WARNCLASS 0x12E // 选择提示信息类别 是警告还是染色完成  00全关 10报警开染色提示关 01 报警关染色提示开 11全开
// 1字节
#define Add_VOLUME 0x130 // 音量大小存储位置

// 1字节（未使用）
#define Add_XCODIV 0x131 // X电机编码细分
// 1字节（未使用）
#define Add_YCODIV 0x132 // Y电机编码细分
// 1字节（未使用）
#define Add_ZCODIV 0x133 // Z电机编码细分
// 1字节（未使用）
#define Add_CZCODIV 0x134 // 叉子电机编码细分

// 2字节
#define Add_H_CZHA_DIS 0x135 // 叉子抬起的距离
// 2字节（未使用）
#define Add_X_JZ_Locat 0x137 // 打架子X轴位置
// 2字节（未使用）
#define Add_Y_JZ_Locat 0x139 // 打架子Y轴位置
// 2字节（未使用）
#define Add_Z_JZ_Locat 0x13B // 打架子Z轴位置
// 2字节
#define Add_ReagNameNum 0x13D // 储存试剂名有多少个

// 2字节
#define Add_HisNum 0x140 // 历史储存个数地址

// 2字节
#define Add_Y_GO_DIS 0x142 // Y轴在打架子位置前进的距离

// 1字节
#define Add_KaogangT 0x144 // 烤缸温度
// 1字节
#define Add_Kaogang_Heat 0x145 // 烤缸加热标志
// 1字节
#define Add_Reag1_Heat 0x146 // 试剂1加热标志
// 1字节
#define Add_Reag2_Heat 0x147 // 试剂2加热标志

// 1字节
#define Add_Auto_Ranse 0x149 // 自动染色标志位

// 1字节
#define Add_Produc 0x150 // 生产地
// 2字节
#define Add_Data_P 0x151 // 生产日期
// 2字节
#define Add_Produc_N 0x153 // 生产数量

// 1字节（未使用）
#define Add_Temp_Error 0x155 // 温度补偿值地址
// 1字节
#define Add_Power_Down 0x156 // 断电储存地址

// 2字节
#define Add_TPDLY1 0x158 // 喷胶延时
// 2字节
#define Add_TPTimeUP 0x15A // 长时间不封片时间限定

// 1字节
#define Add_CARRST 0x15C // 小车复位速度
// 2字节
#define Add_CARSPD 0x15E // 小车工作速度
// 2字节
#define Add_CAREND 0x160 // 小车工作位置
// 2字节
#define Add_CARCHECK 0x281 // 小车玻片检测位置

// 再从0x172 开始
//  2字节
#define Add_WL_num 0x17A // 物联网版本有多少台
// 1字节
#define Add_FANONOFF 0x17C // 排风扇是否需要关闭
// 1字节
#define Add_PJBC1 0x17D // 喷胶补偿1
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC2 0x17E // 喷胶补偿2
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC3 0x17F // 喷胶补偿3
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC4 0x180 // 喷胶补偿4
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC5 0x181 // 喷胶补偿5
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC6 0x182 // 喷胶补偿6
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC7 0x183 // 喷胶补偿7
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC8 0x184 // 喷胶补偿8
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC9 0x185 // 喷胶补偿9
// 1字节（通过 Add_PJBC1 + i 访问）
#define Add_PJBC10 0x186 // 喷胶补偿10
// 1字节
#define Add_CZLY 0x187 // 叉子沥液等待功能

// 从0x188开始存储（染色架储存功能相关参数）
//  2字节
#define Add_CCQHRS 0x188 // 储存前后复位速度
// 2字节
#define Add_CCQHWS 0x18A // 储存前后工作速度
// 2字节
#define Add_CCQHRD 0x18C // 储存前后复位距离
// 2字节
#define Add_CCQHD1 0x18E // 储存前后储存1位置
// 2字节
#define Add_CCQHD2 0x190 // 储存前后储存2位置
// 2字节
#define Add_CCQHD3 0x192 // 储存前后储存3位置
// 2字节
#define Add_CCQHD4 0x194 // 储存前后储存4位置

// 新增两个喷胶模式   E
//  1字节
#define Add_MEPFGSTAT 0x196 // 喷胶起始位置模式5
// 1字节
#define Add_MEFPGLTH 0x197 // 喷胶长度模式5
// 1字节
#define Add_MEPFGPRES 0x198 // 喷胶压力模式5

//////////////////// F
// 1字节
#define Add_MFPFGSTAT 0x199 // 喷胶起始位置模式6
// 1字节
#define Add_MFFPGLTH 0x19A // 喷胶长度模式6
// 1字节
#define Add_MFPFGPRES 0x19B // 喷胶压力模式6

// 智能染色是否开始
//  1字节
#define Add_RanseMODE 0x19C // 染色模式   00 标准染色  01 ARS智能染色

// ARS计数模式
//  1字节
#define Add_DayCnt 0x19D // ARS计数模式  天数  次数

// 从0x200开始存60个字节给ARS自动加时间用0x23C

// 1字节
#define Add_Reag1T 0x23D // 试剂1温度
// 1字节
#define Add_Reag2T 0x23E // 试剂2温度
// 2字节
#define Add_Z_JB_SPD 0x241 // z电机搅拌速度
// 2字节
#define Add_X_ZQ_GAIN 0x243 // x电机抓取补偿
// 1字节
#define Add_BP_FAN_En 0x245 // 玻片风扇吹风控制
// 1字节
#define Add_NetRealTim 0x246 // 运行实时上传
// 1字节
#define Add_OPEN_PRO 0x247 // 开罩子保护
// 2字节
#define Add_TPAfterDLY 0x249 // 喷胶后延时
// 2字节
#define Add_OPEN_TPDLY 0x24B // 开机喷胶延时

// 2字节
#define Add_DJRST 0x259 // 点胶针复位速度
// 2字节
#define Add_DJSPD 0x25B // 点胶针工作速度
// 2字节
#define Add_DJJZW 0x25D // 点胶针浸针位置
// 2字节
#define Add_DJFJW 0x25F // 点胶针废胶位置
// 2字节
#define Add_DJDJW 0x261 // 点胶针点胶位置
// 2字节
#define Add_DJFJYT 0x263 // 点胶针废胶喷时长
// 2字节
#define Add_powerOnGlueDelay 0x265 // 开机点胶时长
// 2字节
#define Add_DJFJHYT 0x267 // 点胶针废胶喷后时长
// 2字节
#define Add_DJTQW 0x269 // 点胶针点胶抬起位

// 2字节
#define Add_JGRST 0x270 // 进缸复位速度
// 2字节
#define Add_JGSPD 0x272 // 进缸工作速度
// 2字节
#define Add_JGEND 0x274 // 进缸-出位置

// 2字节
#define Add_CGRST 0x276 // 出缸复位速度
// 2字节
#define Add_CGSPD 0x278 // 出缸工作速度
// 2字节
#define Add_CGEND 0x27A // 出缸-出位置

// 1字节
#define Add_SPRAYSPEED 0x27C // 出胶速度
// 1字节
#define Add_FILLSPEED 0x27D // 抽胶速度
// 1字节
#define ADDR_PP_LIQUID_TYPE 0x27E // 柱塞泵内液体类型
// 1字节
#define ADDR_PP_CLEAN_VOLUME 0x27F // 清洗容量
// 1字节
#define ADDR_PP_RECOVERY_SPEED 0x280 // 回收速度
// 1字节
#define ADDR_PP_CLEAN_SPEED 0x281 // 清洗速度
// 2字节
#define ADDR_PP_POWER_ON_SPRAY_VOLUME 0x282 // 开机喷胶体积uL

#endif
