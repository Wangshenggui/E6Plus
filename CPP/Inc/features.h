#ifndef __FEATURES_H__
#define __FEATURES_H__
#include "Interface.h"

#define CONTROL_CMD 0X30   // 控制电机命令
#define POSITION_SET 0x31  // 设置位置命令
#define POSITION_CMD 0X32  // 查询位置命令
#define CODE_CMD 0x33	   // 获取编码命令
#define CODE_SET 0x34	   // 设置编码命令
#define STATE_CMD 0X35	   // 获取运行状态命令
#define RST_CMD 0x36	   // 获取限位开关命令
#define END_CMD 0x37	   // 获取终点限位开关命令
#define CODEDIV_SET 0x38   // 设置编码细分命令
#define SPEED_SET 0x39	   // 设置最快最慢速度
#define ALL_SUSPEND 0x3A   // 全部暂停命令
#define ALL_START 0x3B	   // 全部启动命令
#define CHECK_SET 0x3C	   // 设置电机是否检测限位
#define SETOUT_CMD 0X3E	   // 设置输出口命令
#define RESET_SET 0x3F	   // 设置电机复位
#define RSTSTATE_CMD 0X40  // 获取复位状态命令
#define EqTemp_SET 0x41	   // 设置温度控制器温度
#define ReagData_READ 0x42 // 读取设置温度控制器寄存器的值

/************研控电机ESS42***********************/
// #define LocaM       0x01            //位置模式
// #define SpeedM      0x03            //速度模式
// #define Back0M      0x06            //回零模式
// #define Moto0       0x00            //步骤0 电机释能
// #define Moto6       0x06            //步骤1 电机释放
// #define Moto7       0x07            //步骤2 电机使能
// #define Moto0F      0x0F            //步骤3 电机使能
// #define Moto1F		0x1F            //步骤4 电机使能(0f-1f电机开始运动)
// #define Moto4F		0x4F            //步骤4 电机使能(4f-5f电机开始相对位置运动)
// #define Moto5F		0x5F            //步骤4 电机使能(4f-5f电机开始相对位置运动)
// #define StaCod      0x01            //状态码
/*******************研控电机CANOPN相关索引**************************/
// #define D_state     0x2002          //驱动器状态码              40
// #define IN_state    0x2003          //输入信号状态              40
// #define Directions  0x2005          //电机默认转动方向          2B         (00默认方向 01反向)  研控电机是电机转动方向   立三电机是一些输出功能这块有出入
// #define DZMSat      0x2030          //端子功能设置              2B  01
// #define MotState    0x6041          //电机状态字查询            40
// #define CodeVl      0x6064          //电机编码器的实时值        40
// #define RunMode     0x6060          //运动模式控制寄存器        2F
// #define RunModeB    0x6061          //运动模式控制寄存器查询    40
// #define MotoEN      0x6040          //电机释能 使能             2B
// #define RunMaxS     0x6081          //运行最大速度              23  00
// #define RunPUL      0x607A          //运行位置                  23  00
// #define BackS0      0x6099          //回原点的速度              23  01
/************立三电机ESS42***********************/
#define LocaM 0x01	 // 位置模式
#define SpeedM 0x03	 // 速度模式
#define Back0M 0x06	 // 回零模式
#define Moto0 0x00	 // 步骤0 电机释能
#define Moto6 0x06	 // 步骤1 电机释放
#define Moto7 0x07	 // 步骤2 电机使能
#define Moto0F 0x0F	 // 步骤3 电机使能
#define Moto1F 0x1F	 // 步骤4 电机使能(0f-1f电机开始运动)
#define Moto4F 0x4F	 // 步骤4 电机使能(4f-5f电机开始相对位置运动)
#define Moto5F 0x5F	 // 步骤4 电机使能(4f-5f电机开始相对位置运动)
#define StaCod 0x01	 // 状态码
#define MZero23 0x23 // 模式35  保存零点
/*******************立三电机CANOPN相关索引**************************/
// #define D_state     0x2002        //驱动器状态码              40
#define SaveData 0x1010	  // 保存参数                  23
#define IN_state 0x2155	  // 输入信号状态              40
#define Directions 0x2051 // 电机默认转动方向          2B
#define DZMSat 0x2152	  // 端子功能设置              2B  01
#define MotState 0x6041	  // 电机状态字查询            40
#define CodeVl 0x6064	  // 电机编码器的实时值        40
#define RunMode 0x6060	  // 运动模式控制寄存器        2F
#define RunModeB 0x6061	  // 运动模式控制寄存器查询    40
#define MotoCTL 0x6040	  // 电机控制字                2B
#define RunMaxS 0x6081	  // 运行T型最大速度           23  00
#define RunAcc 0x6083	  // 运行T型加速度
#define RunDec 0x6084	  // 运行T型减速度
#define RunQStop 0x6085	  // 急停减速度
#define RunPUL 0x607A	  // 运行位置                  23  00
#define OffsetZO 0x607C	  // 零点偏移位置              23  00
#define BackS0 0x6099	  // 回原点的速度              23  01
#define BackSU 0x609A	  // 回原点的加速度            23  00
#define Back0Mod 0x6098	  // 回原点模式35是保存零点    2F
enum motoeu
{
	MOOK = 0, // 成功
	MERR,	  // 失败

	CW,	 // 正转 正向
	CCW, // 反转 反向

	STOP,  // 停止
	ACCEL, // 加速
	DECEL, // 减速
	RUN,   // 正常运行

	START, // 启用
};
/*********************************************************************************************
 *DIR1---PH11    PUL1---PH10    DIR2---PH9    PUL2---PH8    DIR3---PH7    PUL3---PH6
 *DIR4---PB11    PUL4---PB10    DIR5---PE15   PUL5---PE10   DIR6---PE9    PUL6---PG1
 *DIR7---PG0     PUL7---PF15    DIR8---PF14   PUL8---PF13   DIR9---PF12   PUL9---PF11
 *DIR10--PB2     PUL10--PB1     DIR11--PB0    PUL11--PC5    DIR12--PC4    PUL12--PA7
 **********************************************************************************************/
#define DIR1(x)                                                                                                          \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET); \
	} while (0) // DIR1---PB14
#define PUL1 HAL_GPIO_TogglePin(GPIOH, GPIO_PIN_12); // PUL1---PH12

#define DIR2(x)                                                                                                          \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOH, GPIO_PIN_11, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOH, GPIO_PIN_11, GPIO_PIN_RESET); \
	} while (0) // DIR2---PH11
#define PUL2 HAL_GPIO_TogglePin(GPIOH, GPIO_PIN_10); // PUL2---PH10

#define DIR3(x)                                                                                                        \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOH, GPIO_PIN_9, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOH, GPIO_PIN_9, GPIO_PIN_RESET); \
	} while (0) // DIR3---PH9
#define PUL3 HAL_GPIO_TogglePin(GPIOH, GPIO_PIN_8); // PUL3---PH8

#define DIR4(x)                                                                                                        \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOH, GPIO_PIN_7, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOH, GPIO_PIN_7, GPIO_PIN_RESET); \
	} while (0) // DIR4---PH7
#define PUL4 HAL_GPIO_TogglePin(GPIOH, GPIO_PIN_6); // PUL4---PH6

#define DIR5(x)                                                                                                          \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET); \
	} while (0) // DIR5---PB11
#define PUL5 HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_10); // PUL5---PB10

#define DIR6(x)                                                                                                          \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, GPIO_PIN_RESET); \
	} while (0) // DIR6---PE15
#define PUL6 HAL_GPIO_TogglePin(GPIOE, GPIO_PIN_10); // PUL6---PE10

#define DIR7(x)                                                                                                        \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_9, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_9, GPIO_PIN_RESET); \
	} while (0) // DIR7---PE9
#define PUL7 HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_1); // PUL7---PG1

#define DIR8(x)                                                                                                        \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOG, GPIO_PIN_0, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOG, GPIO_PIN_0, GPIO_PIN_RESET); \
	} while (0) // DIR8---PG0
#define PUL8 HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_15); // PUL8---PF15

#define DIR9(x)                                                                                                          \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_14, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_14, GPIO_PIN_RESET); \
	} while (0) // DIR9---PF14
#define PUL9 HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_13); // PUL9---PF13

#define DIR10(x)                                                                                                         \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_12, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_12, GPIO_PIN_RESET); \
	} while (0) // DIR10--PF12
#define PUL10 HAL_GPIO_TogglePin(GPIOF, GPIO_PIN_11); // PUL10--PF11

#define DIR11(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET); \
	} while (0) // DIR11--PB2
#define PUL11 HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1); // PUL11--PB1

#define DIR12(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET); \
	} while (0) // DIR12--PB0
#define PUL12 HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_5); // PUL12--PC5

#define CHACK 1	  // 需要检测尾部信号
#define NOCHACK 0 // 不需要检测尾部信号
/*************************************************************
**自己用的简单的步进电机速度控制函数
**可以选择指数型（梯形）或者S型 		指数型起步快 S型运动平稳
**采用定时器中断方式 可以在一个定时器内控制多个电机 （需要插补，暂时未设计）
**定时器中断周期通常在10us-15us之间 	设定慢速（启动速度）为300 快速为 2
*************************************************************/
class MOTO
{
private:
	u8 Dir;				  // 电机方向
	uint8_t run_state;	  // 工作状态
	uint8_t addr;		  // 电机地址
	uint8_t dir;		  // 旋转方向
	uint8_t decel;		  // 减速比
	uint8_t codediv;	  // 编码细分
	uint8_t mode;		  // 工作模式
	uint8_t highgg;		  // 限位信号的方向
	uint8_t onectrl;	  // 执行一个完整周期
	uint16_t mindelay;	  // 最小中断个数
	uint16_t maxdelay;	  // 最大中断个数
	uint32_t numjs;		  // 计数变量
	uint32_t minspeed;	  // 设定的最小延时次数
	uint32_t step_delay;  // 当前的中断个数
	uint32_t new_delay;	  // 下一步的中断个数
	uint32_t step_count;  // 计数变量
	uint32_t step_midA;	  // 计数中间变量
	uint32_t step_midB;	  // 计数中间变量
	uint32_t step_rest;	  // 计数余数变量
	uint32_t mid_step;	  // 中间步数
	uint32_t accel_count; // 加减速阶段计数值	加速时自加 减速时自减直到0
	uint32_t decel_start; // 开始减速的点 也就是必须减速的点
	uint32_t allstep;	  // 总步数
	uint32_t allstepOld;  // 总步数缓存

public:
	uint32_t now_position; // 当前绝对位置 只有正值 反转自减
	int32_t Code;		   // 电机的编码数
	s16 Position;		   // 电机位置
	u8 State;			   // 运行状态 00停止 01加速 02 减速 03匀速运行
	u8 PlaceFD;			   // 是否到位
	u8 ZeroFD;			   // 回原点是否完成
	u8 RunFD;			   // 电机运行是否完成
	u8 WarnFD;			   // 电机报警位
	u8 MEnFD;			   // 电机使能位
	u8 Rst;				   // 限位开关检测
	u8 End;				   // 升降终端检测
	u8 RunModBac;		   // 电机运行模式反馈
	u16 Sta6041M;		   // 研控电机的状态字6041
	// 研控电机的6041状态字解析
	//		u8 PZ15Suc;              //电机到达目标指令--6041h.bit15   是否到位
	//		u8 PZ14Suc;              //电机到达目标指令--6041h.bit14   电机是否运行
	//		u8 PZ13Suc;              //电机配置成功指令--6041h.bit13
	//		u8 PZ12Suc;              //电机配置成功指令--6041h.bit12
	//		u8 PZ10Suc;              //电机到达目标指令--6041h.bit10
	//		u8 PZ3Suc;               //电机配置成功指令--6041h.bit3
	// 立三电机的6041状态字解析
	u8 PZ15Suc; // 电机原点回零完成       --6041h.bit15   0是未完成  1已完成原点回零
	u8 PZ14Suc; // 电机NA预留             --6041h.bit14   电机  NA 预留
	u8 PZ13Suc; // 电机与各驱动模式相关   --6041h.bit13
	u8 PZ12Suc; // 电机与各驱动模式相关   --6041h.bit12
	u8 PZ11Suc; // 电机软件内部位置超限   --6041h.bit11   0位置指令或反馈未达到软件内部位置限制   1位置指令或反馈达到软件内部位置限制
	u8 PZ10Suc; // 电机目标到达           --6041h.bit10   0是目标未到达   1是目标到达
	u8 PZ9Suc;	// 电机远程控制           --6041h.bit9    0非CANopen模式  1CANopen远程控制模式
	u8 PZ8Suc;	// 电机厂家自定义         --6041h.bit8    预留未定义
	u8 PZ7Suc;	// 电机警告               --6041h.bit7    1有效  0无效
	u8 PZ6Suc;	// 电机驱动准备好         --6041h.bit6    1有效  0无效
	u8 PZ5Suc;	// 电机快速停机           --6041h.bit5    0有效  1无效
	u8 PZ4Suc;	// 电机接通主回路电       --6041h.bit4    1有效  0无效
	u8 PZ3Suc;	// 电机故障               --6041h.bit3    1有效  0无效
	u8 PZ2Suc;	// 电机驱动运行           --6041h.bit2    1有效  0无效
	u8 PZ1Suc;	// 电机等待打开驱动使能   --6041h.bit1    1有效  0无效
	u8 PZ0Suc;	// 电机驱动无故障         --6041h.bit0    1有效  0无效
	// 以下为发送命令
	u8 SetMotSucFlag;	   // 配置电机通信是否成功
	u8 SetCodeSucFlag;	   // 配置电机编码器是否成功
	u8 SetPSucFlag;		   // 配置位置是否成功
	u8 SetSpSucFlag;	   // 配置速度反馈标志
	u8 SetCodeDivSucFlag;  // 配置编码细分标志
	u8 SetChSucFlag;	   // 查询检测反馈
	u8 SetMotRstSucFlag;   // 配置电机复位成功
	u8 SetMotSpeedSucFlag; // 配置电机速度成功
	u8 SetMotRPulSucFlag;  // 配置电机运动脉冲是否成功
	u8 SetMotModeSucFlag;  // 配置电机运动模式成功
	u8 SetMotDirSucFlag;   // 配置电机运动方向成功
	u8 SetMotEnSucFlag;	   // 配置电机运动失能使能成功
	u8 SetMotDzSucFlag;	   // 配置电机端子功能是否成功
	u8 AskMotStaSucFlag;   // 查询电机运动状态是否成功的标志位

	u8 AskPSucFlag;		 // 查询位置反馈
	u8 AskCodeSucFlag;	 // 查询编码器反馈
	u8 AskRstSucFlag;	 // 查询复位
	u8 AskStaSucFlag;	 // 查询电机状态反馈
	u8 AskEndSucFlag;	 // 查询END
	u8 AskRstStaSucFlag; // 查询电机复位状态成功
	u8 SetOutSucFlag;	 // 设置输出口成功
	u8 Rx_SucFlag;		 // 判断是否接收到从板反馈回来的信息没

	u8 SetMotFlag;	// 电机配置时 标志
	u8 SetCodeFlag; //
	u8 SetPFlag;
	u8 SetSpFlag;
	u8 SetCodeDivFlag;
	u8 AskPFlag;
	u8 AskCodeFlag;
	u8 AskRstFlag;
	u8 AskStatasFlag;
	u8 AskEndFlag;
	u8 SetCheckFlag;
	u8 SetMotRstFlag;		   // 电机配置时 标志
	u8 SetMotSpeedFlag;		   // 设置电机运行速度
	u8 SetMotRPulFlag;		   // 设置电机运行脉冲数
	u8 SetMotModeFlag;		   // 设置电机运动模式
	u8 SetMotDirFlag;		   // 设置电机运动方向
	u8 SetMotEnFlag;		   // 设置电机运动使能失能
	u8 SetMotDzFlag;		   // 设置电机端子功能
	u8 AskMotStaFlag;		   // 询问电机的状态
	u8 AskRstStatasFlag;	   // 查询电机复位状态
	u8 SetOutFlag;			   // 设置输出口
	u16 Count_COM, Count_COM1; // 通信超时计时

	u8 SetMTMotFlag;	 // 设置脉塔电机标志
	u8 SetMTMotSucFlag;	 // 脉塔电机设置成功标志位
	u8 AskMTStateFlag;	 // 脉塔状态查询标志
	u8 AskMTStateSuFlag; // 脉塔状态查询成功标志
	u8 MTRx_SucFlag;	 // 脉塔接收成功标志
	u8 AskMTAngleFlag;	 // 脉塔角度查询标志
	u8 AskMTAngleSuFlag; // 脉塔角度查询成功标志
	u16 MTStateFlag;	 // 脉塔状态标志

	uint16_t old_positon; // 运动前位置
	uint16_t old_code;	  // 运动前编码数
	uint8_t ChackRstFlag; // 检测复位模式
	uint8_t ChackEndFlag; // 检测终点模式
	uint8_t ChackFlag;	  // 检测模式
	uint8_t Error_state;  // 电机错误状态，暂时只对带编码器的XYZ组装做判断
	uint8_t Chack_En;

	void Begin(uint8_t Addr);									// 电机初始化
	uint8_t Speed(uint16_t Min, uint16_t Max);					// 设置电机速度最快最慢值
	void Dir_Out(uint8_t Dir);									// 配置电机运动方向
	void Pul_Toggle(void);										// 脉冲翻转
	uint8_t Get_Dir(void);										// 获取电机目前运动方向
	uint8_t Rst_Read(void);										// 获取电机限位开关
	uint8_t End_Read(void);										// 获取电机到达终点限位情况
	void Ctrl_Set(int32_t step, uint16_t speed, uint8_t decel); // 设置电机步数 速度 减速比 并开始运动
	void mSpeed_Ctrl(void);										// 速度算法
	uint8_t Get_States(void);									// 获取电机运行状态 判断是否停止
	uint16_t Get_Position(void);								// 获取电机位置
	void Set_Position(uint32_t pos);							// 设置电机位置
	int32_t Get_LeftSteps(void);								// 获取电机剩余步数
	void Moto_Pause(uint16_t setstep);							// 电机暂停
	void Ctrl_Callback(void);									// 电机运动调用函数
	void Set_States(uint8_t state);								// 设置电机运动状态
	uint16_t Get_Code(void);									// 获取电机编码数
	void Set_Code(uint16_t code);								// 设置电机编码数
	uint8_t Get_State(void);									// 获取电机具体运行状态
	void SetCodeDiv(u16 CodeDiv);								// 设置电机编码细分
	uint8_t ErrCode(void);

	void ControlMot(u8 dir, u16 step, u16 speed, u8 decel); // 给从板电机发送控制命令
	void ControlMotRst(u16 step, u16 speed, u8 decel);
	void SetCmd(u8 cmd);
	void SetCmd(u8 cmd, u8 data);
	void SetCmd(u8 cmd, u16 data);
	void SetEndCheckCmd(u8 cmd, u8 data);		   // 设置限位检测
	void SetMotSpeed(u16 Reg, u8 inde, u32 speed); // 设置电机运动速度
	void SetMotMod(u16 Reg, u8 inde, u8 mod);	   // 设置电机运动模式
	void SetMotRPul(u16 Reg, u8 inde, u32 pul);	   // 设置电机运动脉冲
	void SetMotDir(u16 Reg, u8 inde, u16 Dir);	   // 设置电机运动方向
	void SetMotEN(u16 Reg, u8 inde, u16 En);	   // 设置电机运动使能失能
	void SetMotDZ(u16 Reg, u8 inde, u16 DZ);	   // 设置电机端子功能
	void ASKMotState(u16 Reg, u8 inde, u16 Sta);   // 查询电机运动状态码
	void SetMot(s32 step, u16 speed, u8 decel);
	void SetMotRst(s32 step, u16 speed, u8 decel);
	void ASkState40(u16 Reg, u8 index, u16 Sta);	// 40服务器查询命令
	void SetRegiste2F(u16 Reg, u8 index, u8 Data);	// 命令字0x2F  子索引  一个字节
	void SetRegiste2B(u16 Reg, u8 index, u16 Data); // 命令字0x2B  子索引  两个字节
	void SetRegiste27(u16 Reg, u8 index, u32 Data); // 命令字0x27  子索引  三个字节
	void SetRegiste23(u16 Reg, u8 index, u32 Data); // 23 子索引为00 01 数据4个字节
	void MotoPulV(int32_t Data);					// 23 设置电机的脉冲数
	void AskRstStatas(void);
	void SetRst(void);			// 开机时电机默认没有检测到限位开关
	void SetCode(u8 num);		// 设置code
	void SetPositon(u8 num);	// 设置位置
	void AskPosition(void);		// 查询位置
	void AskCode(void);			// 查询编码
	void AskRst(void);			// 查询复位状态
	void AskStatas(void);		// 查询电机状态
	void SetRstCheck(u8 check); // 设置是否检测复位限位信号
	void SetEndCheck(u8 check); // 设置是否检测终点限位信号
	void SetOut(u8 out);		// 设置输出口

	void SetMTDATA(uint8_t cmd);								   // 脉塔电机控制函数
	void SetMTSP(u16 addr, u8 cmd, u8 Dir, u16 Spe, int32_t Site); // 脉塔电机运动控制
	void MTSetMot(u8 cmd, u8 dir, u16 speed, int32_t Angle);	   // 脉塔电机控制
	void AskMTAngle(void);										   // 读取角度
	void AskMTState(void);
};

extern Indicator My_LED, My_BEEP; // LED 蜂鸣器响
extern Can MyRcan1, MyFcan2;	  // CAN1 CAN2
extern ErrorFlag MyError;		  // 错误系统错误标志
extern u8 SuspendFlag;			  // 需要电机暂停
#endif
