#ifndef _DIGITALINPUT_H_
#define _DIGITALINPUT_H_

#include "stm32h7xx.h"

//IN6---PI0 进缸按键
#define KEY_JinGang_Port	GPIOI
#define KEY_JinGang_Pin		GPIO_PIN_0
//IN7---PG5 出缸按键
#define KEY_CuGang_Port		GPIOG
#define KEY_CuGang_Pin		GPIO_PIN_5

//IN8---PG4 进缸检测架子
#define KEY_JGJiaZi_Port	GPIOG
#define KEY_JGJiaZi_Pin		GPIO_PIN_4


#ifdef __cplusplus
extern "C" {
#endif

	/*按键 ID枚举*/
	typedef enum
	{
		DI_KEY_JinGang,
		DI_KEY_CuGang,
		DI_KEY_JGJiaZi,
		DI_COUNT           // 总数
	} DI_ID;

	/*DI极性枚举*/
	typedef enum
	{
		DI_POLARITY_LOW,   // 低电平表示按下
		DI_POLARITY_HIGH,  // 高电平表示按下
	} DI_POLARITY;

	/*DI状态枚举*/
	typedef enum
	{
		DI_STATE_Release,		// 松开
		DI_STATE_Press,		// 按下
		DI_STATE_NONE			// 无事件
	} DI_STATE;

	/*di初始化*/
	void DI_Init(void);
	/*获取按键电平状态*/
	DI_STATE Key_GetState(DI_ID id);


#ifdef __cplusplus
}
#endif

#endif

