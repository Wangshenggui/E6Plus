#ifndef _MOTORRESET_H
#define _MOTORRESET_H

#include "stm32h7xx.h"
#include "MotorReset_fsm.h"

#ifdef __cplusplus
extern "C" {
#endif
#include "features.h"

	/* 电机复位初始化 */
	void MotorRest_Init(void);
	/* 运行电机复位状态机 */
	void Motor_Rest_FSM_Run(uint32_t tick);



#ifdef __cplusplus
}
#endif

#endif
