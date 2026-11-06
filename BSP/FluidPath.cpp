#include "FluidPath.h"


/*阀门结构体*/
struct VALVE_Structure
{
	GPIO_TypeDef* GPIOx;        // VALVE端口
	uint16_t GPIO_Pin;          // VALVE引脚
	VALVE_POLARITY polarity;      // VALVE打开需要的电平极性
};

/*定义VALVE ID注册表*/
const struct VALVE_Structure valve_registry[PPUMP_VALVE_COUNT] =
{
	/*[PPUMP_VALVE_A]*/ {PPUMP_VALVE_A_PORT, PPUMP_VALVE_A_PIN, VALVE_POLARITY_LOW},
	/*[PPUMP_VALVE_B]*/ {PPUMP_VALVE_B_PORT, PPUMP_VALVE_B_PIN, VALVE_POLARITY_LOW},
};

static void Valve_SetState(VALVE_ID id, VALVE_STATE state);

/*valve初始化*/
void Valve_Init()
{
	// 时钟和IO模式配置\
	...

	for (uint8_t id = 0; id < PPUMP_VALVE_COUNT; id++)
	{
		Valve_SetState((VALVE_ID)id, VALVE_STATE_OFF); 
	}
}

// 设置阀开关
static void Valve_SetState(VALVE_ID id, VALVE_STATE state)
{
	GPIO_PinState pinState;
	if (state == VALVE_STATE_ON)
	{
		pinState = (valve_registry[id].polarity == VALVE_POLARITY_LOW) ? GPIO_PIN_RESET : GPIO_PIN_SET;
	}
	else
	{
		pinState = (valve_registry[id].polarity == VALVE_POLARITY_LOW) ? GPIO_PIN_SET : GPIO_PIN_RESET;
	}
	HAL_GPIO_WritePin(
		valve_registry[id].GPIOx, 
		valve_registry[id].GPIO_Pin, 
		pinState);
}

// 阀门去向控制
void Valve_CtrlPath(PPumpSource src, PPumpDestination dest)
{
	// 选择源A
	if(src == PPumpSourceXYLENE)
	{
		Valve_SetState(PPUMP_VALVE_A, VALVE_STATE_ON);
	}
	else
	{
		Valve_SetState(PPUMP_VALVE_A, VALVE_STATE_OFF);
	}

	// 泵连接出口，可排液
	if(dest == PPumpDestOutlet)
	{
		Valve_SetState(PPUMP_VALVE_B, VALVE_STATE_ON);
	}
	else	// 泵连接来源，可充入泵
	{
		Valve_SetState(PPUMP_VALVE_B, VALVE_STATE_OFF);
	}
}

