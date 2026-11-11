#include "MotorReset.h"
#include "Auxiliary.h"
#include "FengpianMsg.h"
#include "features.h"

/* 普通电机初始化结构体指针 */
MotorRestFSM_Structure* TuiPianMot;      // 推片复位结构体
MotorRestFSM_Structure* XiPianMot;      // 吸片复位结构体
MotorRestFSM_Structure* YaPianMot;       // 压片复位结构体
MotorRestFSM_Structure* ShengJiangMot;       // 升降复位结构体
MotorRestFSM_Structure* ChaZiMot;       // 叉子复位结构体
MotorRestFSM_Structure* CarMot;       // 小车复位结构体
MotorRestFSM_Structure* JinGangMot;       // 进缸复位结构体
MotorRestFSM_Structure* CuGangMot;       // 出缸复位结构体

extern MOTO MOT[15];                  //15个电机
extern DATA_Str MyData;          //电机配置结构体 喷胶等
extern RST_Str MyRst;            //电机复位完成标志
extern FengWork MyFengWok;      //封片机操作
extern uint8_t  Fengpian_State;              //封片状态


/* 电机复位初始化 */
void MotorRest_Init(void)
{
	// 压片电机复位初始化
	MOT[MOTOYP].SetEndCheck(0);//设置不检测限位 压片电机
	YaPianMot = Motor_RestFSM_Init(MOTOYP, MyData.YPEND, 200, MyData.YPRST, 10000);
	// 吸片电机复位初始化
	XiPianMot = Motor_RestFSM_Init(MOTOXP, MyData.XPXPD, 200, MyData.XPRST, 10000);
	// 推片电机复位初始化
	TuiPianMot = Motor_RestFSM_Init(MOTOTP, MyData.TPEND, 400, MyData.TPRST, 10000);
	// 升降电机复位初始化
	ShengJiangMot = Motor_RestFSM_Init(MOTOSJ, MyData.SJEND, 400, MyData.SJRST, 10000);
	// 叉子电机复位初始化
	ChaZiMot = Motor_RestFSM_Init(MOTOCZ, MyData.CZEND, 400, MyData.CZRST, 10000);
	// 小车电机复位初始化
	CarMot = Motor_RestFSM_Init(MOTOCar, MyData.CAREND, 400, MyData.CARRST, 10000);
	
	// 进缸电机复位初始化
	JinGangMot = Motor_RestFSM_Init(MOTOJG, MyData.JGEND, 400, MyData.JGRST, 10000);
	// 出缸电机复位初始化
	CuGangMot = Motor_RestFSM_Init(MOTOCG, MyData.CGEND, 2000, MyData.CGRST, 10000);

	
	BILI(1);                //比例阀供电开启
	// //PENJAO(1);              //喷胶电磁阀关闭
	MyFengWok.PenjiaoFlag = 0;            //喷胶标志位
	Kaogang(0);             //烤缸关
	ZHENKONG_MOTO(1);             //吸盘气泵
	XP_B(1);              //吸盘B关
	XP_A(1);              //吸盘A关
	MyDly.PQDLY = 0;
	MOT[MOTOYP].SetEndCheck(0);//设置不检测限位 压片电机
	MyRst.FLG_RST_CARD = 1;  //小车电机复位 
	MyRst.FLG_RST_TPD = 1;   //推片电机复位
	MyRst.FLG_RST_XPD = 1;   //吸片电机复位
	MyRst.FLG_RST_YPD = 1;   //压片电机复位
	MyRst.FLG_RST_CZD = 1;   //叉子电机复位
	MyRst.FLG_RST_SSD = 1;   //升降电机复位
	MyRst.FLG_RST_DJZD = 1;  //点胶针电机复位
	MyRst.FLG_RST_JG = 1;
	MyRst.FLG_RST_FALL = 2;  //下一步

	// 从升降电机复位开始
	// 触发升降电机复位
	SetMotorRestState(ShengJiangMot, MOTRES_STATE_RESET_START);
	MyDacai.SetTextValue(0, 3, (uint8_t*)"升降电机复位...");
}

/* 运行电机复位状态机 */
void Motor_Rest_FSM_Run(uint32_t tick)
{
	Motor_Rest_FSM(YaPianMot, tick);
	Motor_Rest_FSM(XiPianMot, tick);
	Motor_Rest_FSM(TuiPianMot, tick);
	Motor_Rest_FSM(ShengJiangMot, tick);
	Motor_Rest_FSM(ChaZiMot, tick);
	Motor_Rest_FSM(CarMot, tick);
	Motor_Rest_FSM(JinGangMot, tick);
	Motor_Rest_FSM(CuGangMot, tick);
	
	// 判断所有电机都复位完成
	if (MyRst.FLG_RST_TPD == 0x80 
		&& MyRst.FLG_RST_XPD == 0x80 
		&& MyRst.FLG_RST_YPD == 0x80 
		&& MyRst.FLG_RST_CZD == 0x80 
		&& MyRst.FLG_RST_SSD == 0x80 
		&& MyRst.FLG_RST_CARD == 0x80 
		&& MyRst.FLG_RST_DJZD == 0x80 
		&& MyRst.FLG_RST_JG == 0x80 
		// && MyRst.FLG_RST_CG == 0x80 
	)
	{
		MyRst.FLG_RST_FALL = 0x80;
	}
}
//typedef struct {
//	u8 FLG_RST_FALL;//封片总复位
//	u8 FLG_RST_TPD;//推片复位
//	u8 FLG_RST_XPD;//吸片复位
//	u8 FLG_RST_YPD;//压片复位
//	u8 FLG_RST_CZD;//叉子复位
//	u8 FLG_RST_SSD;//升降复位
//	u8 FLG_RST_CARD; //小车复位
//	u8 FLG_RST_X;//x轴复位
//	u8 FLG_RST_Y;//y轴复位
//	u8 FLG_RST_Z;//z轴复位	
//	u8 FLG_RST_DJZD;  //点胶针电机复位
//	
//	u8 FLG_RST_JG; //进缸复位
//	u8 FLG_RST_CG; //出缸复位
//}RST_Str;//电机复位完成标志
/*电机复位完成回调函数*/
void MotorRest_OnDone(uint8_t mot_index)
{
	switch (mot_index)
	{
	case(MOTOYP):	// 压片电机复位完成
	{
		MOT[MOTOYP].Set_Position(0);
		MyRst.FLG_RST_YPD = 0x80;
		// 触发吸片复位
		SetMotorRestState(XiPianMot, MOTRES_STATE_RESET_START);
		MyDacai.SetTextValue(0, 3, (uint8_t*)"吸片电机复位...");
	}
	break;
	case(MOTOXP):	// 吸片电机复位完成
	{
		MOT[MOTOXP].Set_Position(0);
		MyRst.FLG_RST_XPD = 0x80;
		// 触发小车复位
		SetMotorRestState(CarMot, MOTRES_STATE_RESET_START);
		MyDacai.SetTextValue(0, 3, (uint8_t*)"小车电机复位...");
	}
	break;
	case(MOTOTP):	// 推片电机复位完成
	{
		MOT[MOTOTP].Set_Position(0);
		MyRst.FLG_RST_TPD = 0x80;
		// 触发压片复位
		SetMotorRestState(YaPianMot, MOTRES_STATE_RESET_START);
		MyDacai.SetTextValue(0, 3, (uint8_t*)"压片电机复位...");

	}
	break;
	case(MOTOSJ):	// 升降电机复位完成
	{
		MOT[MOTOSJ].Set_Position(0);
		MyRst.FLG_RST_SSD = 0x80;
		// 触发叉子复位
		SetMotorRestState(ChaZiMot, MOTRES_STATE_RESET_START);
		MyDacai.SetTextValue(0, 3, (uint8_t*)"叉子电机复位...");

	}
	break;
	case(MOTOCZ):	// 叉子电机复位完成
	{
		MOT[MOTOCZ].Set_Position(0);
		MOT[MOTOCZ].Ctrl_Set(MyData.CZEND - MOT[MOTOCZ].Get_Position(), MyData.CZSPD, 3);//到水平位置
		MyRst.FLG_RST_CZD = 0x80;
		// 触发推片
		SetMotorRestState(TuiPianMot, MOTRES_STATE_RESET_START);
		MyDacai.SetTextValue(0, 3, (uint8_t*)"推片电机复位...");
	}
	break;
	case(MOTOCar):	// 小车电机复位完成
	{
		MOT[MOTOCar].SetEndCheck(1);     //使能小车终点检测
		// 走到终点位置
		MOT[MOTOCar].Ctrl_Set(MyData.CAREND, MyData.CARRST, 3);
		
		// // 触发进缸
		// SetMotorRestState(JinGangMot, MOTRES_STATE_RESET_START);
		// MyDacai.SetTextValue(0, 3, (uint8_t*)"进缸电机复位...");


		MOT[MOTOJG].Set_Position(0);
		MyRst.FLG_RST_JG = 0x80;

		MOT[MOTOCG].Set_Position(0);
		MyRst.FLG_RST_CG = 0x80;
		
		Fengpian_State = 1;             //小车到位
		MyWork.FLG_Cha_WOK = 1;          //达到水平位置
		CarZhan = 0;
		MyZhan[0].Zhan = 0;            //叉子位置被占用
		MyZhan[0].InUse = 0;            //叉子位置自占用
		MyDacai.SetTextValue(2, 98, (uint8_t*)"  ");
		MyRst.FLG_RST_CARD = 0x80;      //运行完成
	}
	break;
	case(MOTOJG):	// 进电机复位完成
	{
		MOT[MOTOJG].Set_Position(0);
		MyRst.FLG_RST_JG = 0x80;

		MOT[MOTOCG].Set_Position(0);
		MyRst.FLG_RST_CG = 0x80;
		
		Fengpian_State = 1;             //小车到位
		MyWork.FLG_Cha_WOK = 1;          //达到水平位置
		CarZhan = 0;
		MyZhan[0].Zhan = 0;            //叉子位置被占用
		MyZhan[0].InUse = 0;            //叉子位置自占用
		MyDacai.SetTextValue(2, 98, (uint8_t*)"  ");
		MyRst.FLG_RST_CARD = 0x80;      //运行完成
		
		// // 触发出缸
		// SetMotorRestState(CuGangMot, MOTRES_STATE_RESET_START);
		// MyDacai.SetTextValue(0, 3, (uint8_t*)"出缸电机复位...");
	}
	break;
	case(MOTOCG):	// 出电机复位完成
	{
		MOT[MOTOCG].Set_Position(0);
		MyRst.FLG_RST_CG = 0x80;
		
		Fengpian_State = 1;             //小车到位
		MyWork.FLG_Cha_WOK = 1;          //达到水平位置
		CarZhan = 0;
		MyZhan[0].Zhan = 0;            //叉子位置被占用
		MyZhan[0].InUse = 0;            //叉子位置自占用
		MyDacai.SetTextValue(2, 98, (uint8_t*)"  ");
		MyRst.FLG_RST_CARD = 0x80;      //运行完成
	}
	break;
	}
}

/* 电机复位失败回调函数 */
void MotorRest_OnFault(uint8_t mot_index)
{
	switch (mot_index)
	{
	case(MOTOYP):	// 压片电机复位失败
	{
		MyRst.FLG_RST_YPD = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"压片电机复位失败！！！");
	}
	break;
	case(MOTOXP):	// 吸片电机复位失败
	{
		MyRst.FLG_RST_XPD = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"吸片电机复位失败！！！");
	}
	break;
	case(MOTOTP):	// 推片电机复位失败
	{
		MyRst.FLG_RST_TPD = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"推片电机复位失败！！！");
	}
	break;
	case(MOTOSJ):	// 升降电机复位失败
	{
		MyRst.FLG_RST_SSD = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"升降电机复位失败！！！");
	}
	break;
	case(MOTOCZ):	// 叉子电机复位失败
	{
		MyRst.FLG_RST_CZD = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"叉子电机复位失败！！！");
	}
	break;
	case(MOTOCar):	// 小车电机复位失败
	{
		MyRst.FLG_RST_CARD = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"小车电机复位失败！！！");
	}
	break;
	case(MOTOJG):	// 进缸电机复位失败
	{
		MyRst.FLG_RST_JG = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"进缸电机复位失败！！！");
	}
	break;
	case(MOTOCG):	// 出缸电机复位失败
	{
		MyRst.FLG_RST_CG = 0xFF;
		MyDacai.SetTextValue(0, 3, (uint8_t*)"出缸电机复位失败！！！");
	}
	break;
	}
}

