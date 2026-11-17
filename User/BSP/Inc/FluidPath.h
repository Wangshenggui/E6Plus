#ifndef _FLUIDPATH_H_
#define _FLUIDPATH_H_

#include "stm32h7xx.h"

//OUT12--PI11	点胶阀A
#define PPUMP_VALVE_A_PORT      GPIOI
#define PPUMP_VALVE_A_PIN		GPIO_PIN_11
//OUT13--PF0	点胶阀B
#define PPUMP_VALVE_B_PORT		GPIOF
#define PPUMP_VALVE_B_PIN		GPIO_PIN_0


#ifdef __cplusplus
extern "C" {
#endif

	/*VALVE ID枚举*/
	typedef enum
	{
		PPUMP_VALVE_A,
		PPUMP_VALVE_B,
		PPUMP_VALVE_COUNT           // 总数COUNT
	} VALVE_ID;

	/*VALVE极性枚举*/
	typedef enum
	{
		VALVE_POLARITY_LOW,   // 低电平表示打开
		VALVE_POLARITY_HIGH,  // 高电平表示打开
	} VALVE_POLARITY;

	/*VALVE状态枚举*/
	typedef enum
	{
		VALVE_STATE_ON,
		VALVE_STATE_OFF,
	} VALVE_STATE;

	// 阀门来源枚举
	typedef enum
	{
		PPumpSourceXYLENE,   	// 选液体源 二甲苯
		PPumpSourceRESIN,       // 选液体源 树胶
	} PPumpSource;
	
	// 去向枚举
	typedef enum
	{
		PPumpDestOutlet,   	// 出口
		PPumpDestPump,       // 泵
	} PPumpDestination;

	/*valve初始化*/
	void Valve_Init(void);
	// 设置阀开关
	void Valve_SetState(VALVE_ID id, VALVE_STATE state);
	// 阀门去向控制
	void Valve_CtrlPath(PPumpSource src, PPumpDestination dest);

#ifdef __cplusplus
}
#endif

#endif

