#include "DigitalInput.h"




/*key结构体*/
struct DI_Structure
{
	GPIO_TypeDef* GPIOx;        // KEY端口
	uint16_t GPIO_Pin;          // KEY引脚
	DI_POLARITY polarity;      // KEY极性按下时电平状态
};
/*定义按键ID注册表*/
const struct DI_Structure di_registry[DI_COUNT] =
{
	/*[KEY_JinGang]*/ {KEY_JinGang_Port, KEY_JinGang_Pin, DI_POLARITY_LOW},
	/*[KEY_CuGang]*/  {KEY_CuGang_Port,  KEY_CuGang_Pin,  DI_POLARITY_LOW},
	/*[KEY_JGJianZi]*/  {KEY_JGJiaZi_Port,  KEY_JGJiaZi_Pin,  DI_POLARITY_LOW},
};


/*key初始化*/
void DI_Init()
{
	// 时钟和IO模式配置\
	...

	for (uint8_t id = 0; id < DI_COUNT; id++)
	{

	}
}

/*获取按键电平状态*/
DI_STATE Key_GetState(DI_ID id)
{
	if (id >= DI_COUNT) return DI_STATE_NONE;

	DI_STATE state = DI_STATE_Release;
	// 低电平按下
	if (di_registry[id].polarity == DI_POLARITY_LOW)
	{
		state = (HAL_GPIO_ReadPin(di_registry[id].GPIOx, di_registry[id].GPIO_Pin) == GPIO_PIN_RESET)\
			? DI_STATE_Press : DI_STATE_Release;
	}
	else
	{
		state = (HAL_GPIO_ReadPin(di_registry[id].GPIOx, di_registry[id].GPIO_Pin) == GPIO_PIN_SET)\
			? DI_STATE_Press : DI_STATE_Release;
	}

	return state;
}






