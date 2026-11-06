#include "DI_control.h"
#include "Interface.h"

#include "features.h"
#include "InOutVat.h"

extern MOTO MOT[15];                  //15个电机
extern DATA_Str MyData;          //电机配置结构体 喷胶等


/*定义key状态机结构体*/
static DI_FSM_Structure *DI_KEY_JinGang_Fsm;
static DI_FSM_Structure *DI_KEY_CuGang_Fsm;
static DI_FSM_Structure *DI_KEY_JGJiaZi_Fsm;

/*按键单击回调函数*/
void DI_Click_Callback(DI_ID id);
/*按键双击回调函数*/
void DI_DoubleClick_Callback(DI_ID id);
/*按键长按回调函数*/
void DI_LongPress_Callback(DI_ID id);
/*按键长按重复回调函数*/
void DI_LongPressRepeat_Callback(DI_ID id);

/*注册按键状态机*/
void app_di_fsm_init()
{
	// 配置状态机结构体
	DI_FSM_Config cfg;
	cfg.id                     = DI_KEY_JinGang;
	cfg.get_state              = Key_GetState;
	cfg.long_press_time        = 0;				// 长按触发时间，0为不触发
	cfg.long_repeat_time       = 0;				// 长按后连续触发时间，0为不触发
	cfg.double_click_time      = 200;				// 双击触发窗口，0为不触发
	cfg.click_callback         = DI_Click_Callback;
	cfg.double_click_callback  = DI_DoubleClick_Callback;
	cfg.long_press_callback    = DI_LongPress_Callback;
	cfg.long_repeat_callback   = DI_LongPressRepeat_Callback;
	// 初始化KEY状态机
	DI_KEY_JinGang_Fsm = DI_FSM_Init(&cfg);
	
	cfg.id                     = DI_KEY_CuGang;
	cfg.get_state              = Key_GetState;
	cfg.long_press_time        = 0;				// 长按触发时间，0为不触发
	cfg.long_repeat_time       = 0;				// 长按后连续触发时间，0为不触发
	cfg.double_click_time      = 200;				// 双击触发窗口，0为不触发
	// 初始化KEY状态机
	DI_KEY_CuGang_Fsm = DI_FSM_Init(&cfg);

	cfg.id                     = DI_KEY_JGJiaZi;
	cfg.get_state              = Key_GetState;
	cfg.long_press_time        = 0;				// 长按触发时间，0为不触发
	cfg.long_repeat_time       = 0;				// 长按后连续触发时间，0为不触发
	cfg.double_click_time      = 200;				// 双击触发窗口，0为不触发
	// 初始化KEY状态机
	DI_KEY_JGJiaZi_Fsm = DI_FSM_Init(&cfg);
}

/*key状态机调用*/
void app_di_fsm_run(uint32_t tick)
{
	DI_FSM_Run(DI_KEY_JinGang_Fsm, tick);
	DI_FSM_Run(DI_KEY_CuGang_Fsm,  tick);
	DI_FSM_Run(DI_KEY_JGJiaZi_Fsm,  tick);
}

/*按键单击回调函数*/
void DI_Click_Callback(DI_ID id)
{
	switch(id)
	{
		case(DI_KEY_JinGang):
		{
			invat_fsm.state = IOV_STATE_START;
		}
		break;
		
		case(DI_KEY_CuGang):
		{
			CUGANG_DENG(0);
			MOT[MOTOCG].Ctrl_Set(-MyData.CGEND,MyData.CGRST,3);
		}
		break;
		
		default:
		{
			
		}
		break;
	}
}

/*按键双击回调函数*/
void DI_DoubleClick_Callback(DI_ID id)
{
	switch(id)
	{
		case(DI_KEY_JinGang):
		{
			JINGANG_DENG(1);
			MOT[MOTOJG].Ctrl_Set(MyData.JGEND,MyData.JGSPD,3);
		}
		break;
		
		case(DI_KEY_CuGang):
		{
			CUGANG_DENG(1);
			MOT[MOTOCG].Ctrl_Set(MyData.CGEND,MyData.CGSPD,3);
		}
		break;

		case(DI_KEY_JGJiaZi):
		{
			JINGANG_DENG(0);
			MOT[MOTOCG].Ctrl_Set(-MyData.CGEND,MyData.CGRST,3);
		}
		break;
		
		default:
		{
			
		}
		break;
	}
}

/*按键长按回调函数*/
void DI_LongPress_Callback(DI_ID id)
{
	switch(id)
	{
		case(DI_KEY_JinGang):
		{
			
		}
		break;
		
		default:
		{
			
		}
		break;
	}
}

/*按键长按重复回调函数*/
void DI_LongPressRepeat_Callback(DI_ID id)
{
	switch(id)
	{
		case(DI_KEY_JinGang):
		{
			
		}
		break;
		
		default:
		{
			
		}
		break;
	}
}


