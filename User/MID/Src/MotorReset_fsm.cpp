#include "MotorReset_fsm.h"
#include "Auxiliary.h"
#include "FengpianMsg.h"
#include "features.h"

/*声明结构体变量*/
struct MotorRestFSM_Structure
{
	MotRes_FSM_State state;		 // 电机状态
	MotRes_FSM_State last_state; // 电机状态
	uint32_t ret_tick;			 // 状态机计时
	uint32_t timeout_tick;		 // 复位超时
	MotRes_FSM_Event event;		 // 触发事件
	uint8_t motor_index;		 // 电机索引
	uint16_t speed;				 // 复位速度
	uint16_t step;				 // 最大复位步数
	uint16_t back_step;			 // 回退步数
};

/*分配静态内存池*/
static MotorRestFSM_Structure fsm_pool[MOTORREST_FSM_MAX_NUM];
static uint8_t fsm_used = 0; // 第一块内存开始分配

/*计算时间差*/
static inline uint32_t get_tick_diff(uint32_t current, uint32_t previous)
{
	return current - previous;
}

/*电机复位完成回调函数*/
__attribute__((weak)) void MotorRest_OnDone(uint8_t mot_index)
{
	UNUSED(mot_index);
}

/*电机复位失败回调函数*/
__attribute__((weak)) void MotorRest_OnFault(uint8_t mot_index)
{
	UNUSED(mot_index);
}

// 设置复位状态
void SetMotorRestState(MotorRestFSM_Structure *fsm, MotRes_FSM_State state)
{
	fsm->state = state;
}

/*状态机初始化*/
MotorRestFSM_Structure *Motor_RestFSM_Init(
	uint8_t mot_index,
	uint16_t step,
	uint16_t back_step,
	uint16_t ret_speed,
	uint32_t timeout)
{
	MotorRestFSM_Structure *fsm = &fsm_pool[fsm_used++];

	fsm->last_state = MOTRES_STATE_IDLE;
	fsm->state = MOTRES_STATE_IDLE;
	fsm->ret_tick = 0;
	fsm->timeout_tick = timeout;
	fsm->event = MOTRES_EVENT_NONE;
	fsm->motor_index = mot_index;
	fsm->speed = ret_speed;
	fsm->step = step;
	fsm->back_step = back_step;

	return fsm;
}

/*电机复位状态机*/
void Motor_Rest_FSM(MotorRestFSM_Structure *fsm, uint32_t tick)
{
	switch (fsm->state)
	{
	case (MOTRES_STATE_IDLE): // 空闲，等待复位命令
	{
		// 触发开始复位事件
		if (fsm->event == MOTRES_EVENT_START)
		{
			fsm->last_state = fsm->state;
			fsm->state = MOTRES_STATE_RESET_START;
		}
	}
	break;
	case (MOTRES_STATE_RESET_START): // 开始复位
	{
		// 在零点
		if (!MOT[fsm->motor_index].Rst_Read())
		{
			fsm->ret_tick = tick;
			// 回退少许步数
			MOT[fsm->motor_index].Ctrl_Set(fsm->back_step, fsm->speed, 3);
			fsm->last_state = fsm->state;
			fsm->state = MOTRES_STATE_BACK_RUNNING;
		}
		else
		{
			fsm->ret_tick = tick;
			// 启动电机开始复位运行
			MOT[fsm->motor_index].Ctrl_Set(-fsm->step, fsm->speed, 3);
			fsm->last_state = fsm->state;
			fsm->state = MOTRES_STATE_RESET_RUNNING;
		}
	}
	break;
	case (MOTRES_STATE_RESET_RUNNING): // 复位中
	{
		// 判断超时
		if (get_tick_diff(tick, fsm->ret_tick) >= fsm->timeout_tick)
		{
			// 超时
			MOT[fsm->motor_index].Set_States(STOP);
			fsm->state = MOTRES_STATE_RESET_FAULT;
		}
		// 限位开关触发
		if (!MOT[fsm->motor_index].Rst_Read())
		{
			fsm->ret_tick = tick;
			// 从回退跳转
			if (fsm->last_state == MOTRES_STATE_BACK_RUNNING)
			{
				// 直接完成
				fsm->state = MOTRES_STATE_RESET_DONE;
				MOT[fsm->motor_index].Set_States(STOP);
			}
			// 从开始复位跳转
			else if (fsm->last_state == MOTRES_STATE_RESET_START)
			{
				// 先回退
				MOT[fsm->motor_index].Ctrl_Set(fsm->back_step, fsm->speed, 3);
				fsm->state = MOTRES_STATE_BACK_RUNNING;
			}
		}

		// 走完规定步数，还没到触发点
		if (!MOT[fsm->motor_index].Get_States()) // 停了
		{
			// 重启一下复位
			MOT[fsm->motor_index].Ctrl_Set(-fsm->step, fsm->speed, 3);
		}
	}
	break;
	case (MOTRES_STATE_BACK_RUNNING): // 回退
	{
		// 回退完成
		if (!MOT[fsm->motor_index].Get_States())
		{
			// 启动电机开始复位运行
			MOT[fsm->motor_index].Ctrl_Set(-fsm->step, fsm->speed, 3);
			fsm->last_state = fsm->state;
			fsm->state = MOTRES_STATE_RESET_RUNNING;
		}
	}
	break;
	case (MOTRES_STATE_RESET_DONE): // 复位完成
	{
		MotorRest_OnDone(fsm->motor_index);
		fsm->state = MOTRES_STATE_IDLE;
	}
	break;
	case (MOTRES_STATE_RESET_FAULT): // 复位超时
	{
		MotorRest_OnFault(fsm->motor_index);
	}
	break;

	default:
	{
	}
	break;
	}
}
