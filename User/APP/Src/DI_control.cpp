#include "DI_control.h"
#include "Interface.h"

#include "features.h"
#include "InOutVat.h"
#include "RanseMsg.h"

extern MOTO MOT[15];	// 15个电机
extern DATA_Str MyData; // 电机配置结构体 喷胶等

extern uint8_t OutVat_Lock;
extern uint8_t FengPian_Done;   // 封片完成标志位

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
	cfg.id = DI_KEY_JinGang;
	cfg.get_state = Key_GetState;
	cfg.long_press_time = 0;   // 长按触发时间，0为不触发
	cfg.long_repeat_time = 0;  // 长按后连续触发时间，0为不触发
	cfg.double_click_time = 0; // 双击触发窗口，0为不触发
	cfg.click_callback = DI_Click_Callback;
	cfg.double_click_callback = DI_DoubleClick_Callback;
	cfg.long_press_callback = DI_LongPress_Callback;
	cfg.long_repeat_callback = DI_LongPressRepeat_Callback;
	// 初始化KEY状态机
	DI_KEY_JinGang_Fsm = DI_FSM_Init(&cfg);

	cfg.id = DI_KEY_CuGang;
	cfg.get_state = Key_GetState;
	cfg.long_press_time = 0;   // 长按触发时间，0为不触发
	cfg.long_repeat_time = 0;  // 长按后连续触发时间，0为不触发
	cfg.double_click_time = 0; // 双击触发窗口，0为不触发
	// 初始化KEY状态机
	DI_KEY_CuGang_Fsm = DI_FSM_Init(&cfg);

	cfg.id = DI_KEY_JGJiaZi;
	cfg.get_state = Key_GetState;
	cfg.long_press_time = 0;	 // 长按触发时间，0为不触发
	cfg.long_repeat_time = 0;	 // 长按后连续触发时间，0为不触发
	cfg.double_click_time = 200; // 双击触发窗口，0为不触发
	// 初始化KEY状态机
	DI_KEY_JGJiaZi_Fsm = DI_FSM_Init(&cfg);
}

/*key状态机调用*/
void app_di_fsm_run(uint32_t tick)
{
	// 到位
	if(!CHUGANG_IN)
	{
		// 封片完成，恢复在1号缸位暂停的染色程序
		for (uint8_t i = 0; i < RunALL; i++)
		{
			if (MyProgRun[i].progNum > 0 && MyProgRun[i].paused && MyProgRun[i].nowGang == 0)
			{
				if(FengPian_Done == 1)
				{
					MyProgRun[i].paused = 0; // 恢复运行
					FengPian_Done = 0;
					break;
				}
			}
		}

	}
	DI_FSM_Run(DI_KEY_JinGang_Fsm, tick);
	DI_FSM_Run(DI_KEY_CuGang_Fsm, tick);
	DI_FSM_Run(DI_KEY_JGJiaZi_Fsm, tick);
}

/*按键单击回调函数*/
void DI_Click_Callback(DI_ID id)
{
	switch (id)
	{
	// 进缸按钮
	case (DI_KEY_JinGang):
	{
		// 启动进缸状态机
		SetInVat_State(IOV_STATE_START);
	}
	break;

	// 出缸按钮
	case (DI_KEY_CuGang):
	{
		RequestOutVat();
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
	switch (id)
	{
	// 进缸架子检测
	case (DI_KEY_JGJiaZi):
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
	switch (id)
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
	switch (id)
	{
	default:
	{
	}
	break;
	}
}
