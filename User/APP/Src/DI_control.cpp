#include "DI_control.h"
#include "Interface.h"

#include "features.h"
#include "InOutVat.h"
#include "RanseMsg.h"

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
	cfg.double_click_time      = 0;				// 双击触发窗口，0为不触发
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
	cfg.double_click_time      = 0;				// 双击触发窗口，0为不触发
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
		// 进缸按钮
		case(DI_KEY_JinGang):
		{
			// 启动进缸状态机
			SetInVat_State(IOV_STATE_START);
		}
		break;
		
		// 出缸按钮
		case(DI_KEY_CuGang):
		{
			// 启动出缸状态机
			SetOutVat_State(IOV_STATE_START);
			// 还没取走架子
			if (!JIAZI1_IN)
			{
				MyDacai.SetScreen(21);  // 切换到取架提示
				// 出缸在内
				if(!CHUGANG_IN)
				{
					// 弹出出缸
					SetOutVat_State(IOV_STATE_START);
				}
				break;
			}
			else
			{
				if(!CHUGANG_IN)
				{
					MyDacai.SetScreen(2);  // 切换到监控界面
				}
				MyZhan[17].Zhan = 0;                    //占用清空
				MyZhan[17].InUse = 0;
				MyDacai.AnimationPlayFrame(2, 1 + 17, 0);   //背景清空
				MyDacai.SetTextValue(2, 57 + 17, (uint8_t*)"  ");   //文字清空	
			}

			// 还没取走架子
			if (!JIAZI2_IN)
			{
				MyDacai.SetScreen(21);  // 切换到取架提示
				// 出缸在内
				if(!CHUGANG_IN)
				{
					// 弹出出缸
					SetOutVat_State(IOV_STATE_START);
				}
				break;
			}
			else
			{
				if(!CHUGANG_IN)
				{
					MyDacai.SetScreen(2);  // 切换到监控界面
				}
				MyZhan[18].Zhan = 0;                    //占用清空
				MyZhan[18].InUse = 0;
				MyDacai.AnimationPlayFrame(2, 1 + 18, 0);   //背景清空
				MyDacai.SetTextValue(2, 57 + 18, (uint8_t*)"  ");   //文字清空	
			}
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
		// 进缸架子检测
		case(DI_KEY_JGJiaZi):
		{
			// 不是检测时候
			if (GetInVat_Rack() == false)
			{
				return;
			}
			// 进缸有架子
			SetInHas_Flag(true);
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
		default:
		{
			
		}
		break;
	}
}


