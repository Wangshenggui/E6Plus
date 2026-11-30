#ifndef __INTERFACE_H__
#define __INTERFACE_H__

// 通用接口函数 移植接口

#ifdef __cplusplus
extern "C"
{
#endif

	/* 基本类型定义 */
	typedef unsigned char u8;
	typedef unsigned short u16;
	typedef unsigned int u32;
	typedef signed char s8;
	typedef signed short s16;
	typedef signed int s32;

#include "delay.h"
#include "usart.h"
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_tim.h"
#include "stm32h7xx_hal_uart.h"
#include "stm32h7xx_hal_fdcan.h"
#include "stm32h7xx_hal_spi.h"
#include "stm32h7xx_hal_adc.h"
#include "stm32h7xx_hal_dac.h"
#include "Auxiliary.h"

#define QUEUE_MAX_SIZE 50	// 链表最大缓存
#define RXDATA_MAX_SIZE 150 // 一帧数据最大缓存
#define CMD232_TAIL 0xFEFF	// 232通信帧尾

#define RS_485_RX3_ENABLE() HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_RESET) // 485_3允许接收  PD10
#define RS_485_TX3_ENABLE() HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_SET)	  // 485_3允许发送  PD10

#define RS_485_RX6_ENABLE() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET) // 485_6允许接收  PC8
#define RS_485_TX6_ENABLE() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET)	 // 485_6允许发送  PC8

	typedef struct
	{
		u8 Cmd;					  // 命令代码
		u16 Add;				  // 设备地址
		u8 Lth;					  // 数据长度
		u8 Data[RXDATA_MAX_SIZE]; // 数据
	} Cmd_Str;

	typedef struct
	{
		u16 Add;	// 设备地址
		u8 Cmd;		// 命令代码
		u16 Mide;	// 主索引
		u8 Zide;	// 子索引
		u8 Data[4]; // 数据
	} YKCmd_Str;	// 研控电机控制数据结构体

	extern UART_HandleTypeDef g_uart1_handle; /* UART句柄 */
	extern UART_HandleTypeDef g_uart2_handle; /* UART句柄 */
	extern UART_HandleTypeDef g_uart3_handle; /* UART句柄 */
	extern UART_HandleTypeDef g_uart4_handle; /* UART句柄 */
	extern UART_HandleTypeDef g_uart6_handle; /* UART句柄 */
	extern UART_HandleTypeDef g_uart7_handle; /* UART句柄 */
	extern UART_HandleTypeDef g_uart8_handle; /* UART句柄 */
	extern Cmd_Str MyCmd;					  //
	extern Cmd_Str My485Cmd;				  // 485通信命令处理
	class Uart
	{
	private:
		uint8_t Que_head;								// 队列头
		uint8_t Que_tail;								// 队列尾
		uint8_t Cmd_pos;								// 下标变量
		uint8_t Cmd_lth;								// 帧长度
		uint8_t Cmd_Fram;								// 发现帧头
		uint8_t Que_data[QUEUE_MAX_SIZE];				// 队列数据缓存区
		uint8_t Busy;									// 忙碌标志
		uint16_t Cmd_state;								// 队列帧尾检测状态
		int CRC_temp;									// 温度CRC校验
		void Queue_pop(uint8_t *_data);					// 从队列中取一个数据
		uint8_t Queue_size(void);						// 获取队列中有效数据个数
		uint8_t Queue_chack485(void);					// 485通信获取对应数据
		int CRC16(uint8_t *data, uint8_t cmd, int num); // CRC16校验
	public:
		uint8_t Ch;										  // 记录是哪个串口
		uint8_t RXData[RXDATA_MAX_SIZE];				  // 缓存接收数据
		uint8_t TXData[RXDATA_MAX_SIZE];				  // 缓存发送数据
		Cmd_Str Data_Ctrl;								  // 接收到的数据帧
		uint8_t Process(void);							  // 数据处理
		u8 Receive485Cmd(void);							  // 接收485通信信息
		void Queue_push(uint8_t _data);					  // 入栈 放在串口中断里
		uint8_t Queue_chack(void);						  // 获取一帧数据 循环检测
		void Begin(uint8_t ch, uint32_t baud);			  // 初始化
		void Write(uint8_t *data, uint16_t lth);		  // 发送定长数组
		void AskMotAll(u8 cmd);							  // 所有电机暂停或启动
		void Light(u8 Clock);							  // 亮灯
		void SetTemp(uint16_t Addr, int16_t Data);		  // 设置温控器温度
		void FindSetData(uint16_t Addr, uint16_t Longth); // 查询温控器相关寄存器的值
		void FindTemp(uint16_t Addr, uint16_t Longth);	  // 查询温控器实时温度
	};

	// RX8010SJ 部分
#define RX8010_READ 0x65
#define RX8010_WRITE 0x64
#define BCD_TO_DEC(x) ((x >> 4) * 10 + (x & 0x0F))
#define DEC_TO_BCD(x) (((x / 10) << 4) + (x % 10))
// register address , for RX-8010SJ
#define RX8010_ADDR_SECOND (0x10)
#define RX8010_ADDR_MINUTE (0x11)
#define RX8010_ADDR_HOUR (0x12)
#define RX8010_ADDR_WEEK (0x13)
#define RX8010_ADDR_DATE (0x14)
#define RX8010_ADDR_MONTH (0x15)
#define RX8010_ADDR_YEAR (0x16)
#define RX8010_ADDR_RSV17 (0x17)
#define RX8010_ADDR_ALM_MINUTE (0x18)
#define RX8010_ADDR_ALM_HOUR (0x19)
#define RX8010_ADDR_ALM_WEEK (0x1A)
#define RX8010_ADDR_ALM_DATE (0x1A)
#define RX8010_ADDR_TMR_CNT0 (0x1B)
#define RX8010_ADDR_TMR_CNT1 (0x1C)
#define RX8010_ADDR_EXT_REG (0x1D)
#define RX8010_ADDR_FLAG_REG (0x1E)
#define RX8010_ADDR_CTRL_REG (0x1F)

////IO方向设置
#define SDA_IN()                         \
	{                                    \
		GPIOI->MODER &= ~(3 << (7 * 2)); \
		GPIOI->MODER |= 0 << 7 * 2;      \
	} // PE3输入模式
#define SDA_OUT()                        \
	{                                    \
		GPIOI->MODER &= ~(3 << (7 * 2)); \
		GPIOI->MODER |= 1 << 7 * 2;      \
	} // PE3输出模式
// RTC_SDA--PI7   RTC_SCL--PI6
#define I2C_SDA_HIGH() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_7, GPIO_PIN_SET)
#define I2C_SCL_HIGH() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_6, GPIO_PIN_SET)
#define I2C_SDA_READ() HAL_GPIO_ReadPin(GPIOI, GPIO_PIN_7)
#define I2C_SDA_LOW() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_7, GPIO_PIN_RESET)
#define I2C_SCL_LOW() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_6, GPIO_PIN_RESET)

	struct CLK_Time
	{
		uint8_t second; // 秒
		uint8_t minute; // 分钟
		uint8_t hour;	// 小时
		uint8_t week;	// 星期
		uint8_t day;	// 天
		uint8_t month;	// 月
		uint8_t year;	// 年
	};

	struct TIME
	{
		uint8_t year;
		uint8_t month;
		uint8_t day;
		uint8_t hour;
		uint8_t minute;
		uint8_t second;
		uint8_t week;
		uint8_t dayofweek;
	};

	extern uint8_t TimeData[6]; // 时间数组

	class Softi2c
	{
	private:
		void I2C_Delay(void);
		void Write_Delay(void);
		void I2C_Start(void);
		void I2C_Stop(void);
		void I2C_SendByte(uint8_t Byte);
		uint8_t I2C_ReadByte(unsigned char ack);
		uint8_t I2C_WaitAck(void);
		void I2C_Ack(void);
		void I2C_NAck(void);
		void RX8010_Write_Bytes(unsigned int sub_addr, unsigned char *s, unsigned char no);
		void RX8010_Read_Bytes(unsigned int sub_addr, unsigned char *s, unsigned char no);
		void RX8010_Write_Time(struct CLK_Time *SetRtc);
		void RX8010_Read_Time(struct CLK_Time *GetRtc);

	public:
		void Begin();
		void RTC_Set_Time(struct CLK_Time *rtc_wtime);
		void RTC_Get_Time(struct TIME *rtctime);
	};

	// EEPROM 部分
#define I2C_WR 0 /* 写控制bit */
#define I2C_RD 1 /* 读控制bit */

#define AT24C01 127
#define AT24C02 255
#define AT24C04 511
#define AT24C08 1023
#define AT24C16 2047
#define AT24C32 4095
#define AT24C64 8191
#define AT24C128 16383
#define AT24C256 32767

#define EETYPE AT24C256 // 区分不同的型号

/* AT24C01/02		每页有8个字节
 * AT24C04/08A/16A	每页有16个字节
 * AT24C32/64		每页有32个字节
 * AT24C128/256		每页有64个字节
 */
#define EEPROM_DEV_ADDR 0xA0 /* 24xx的设备地址 */

#if (EETYPE < AT24C04)
#define EEPROM_PAGE_SIZE 8 /* 24xx的页面大小 */
#elif (EETYPE < AT24C32)
#define EEPROM_PAGE_SIZE 16 /* 24xx的页面大小 */
#elif (EETYPE < AT24C128)
#define EEPROM_PAGE_SIZE 32 /* 24xx的页面大小 */
#else
#define EEPROM_PAGE_SIZE 64 /* 24xx的页面大小 */
#endif

	// EEPROM   SCL--PI4  SDA--PI5
#define EEI2C_SDA_HIGH() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_5, GPIO_PIN_SET)
#define EEI2C_SCL_HIGH() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_4, GPIO_PIN_SET)
#define EEI2C_SDA_READ() HAL_GPIO_ReadPin(GPIOI, GPIO_PIN_5)
#define EEI2C_SDA_LOW() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_5, GPIO_PIN_RESET)
#define EEI2C_SCL_LOW() HAL_GPIO_WritePin(GPIOI, GPIO_PIN_4, GPIO_PIN_RESET)

	class EESofti2c
	{
	private:
		void I2C_Delay(void);
		void Write_Delay(void);
		void I2C_Start(void);
		void I2C_Stop(void);
		void I2C_SendByte(uint8_t Byte);
		uint8_t I2C_ReadByte(void);
		uint8_t I2C_WaitAck(void);
		void I2C_Ack(void);
		void I2C_NAck(void);
		uint8_t I2C_CheckDevice(uint8_t _Address);

	public:
		void Begin();
		uint8_t Check(void);
		uint8_t Read(uint8_t *ReadBuf, uint16_t Address, uint16_t Size);
		uint8_t Write(uint8_t *WriteBuf, uint16_t Address, uint16_t Size);
		uint8_t WriteData(uint16_t Address, int16_t Data);
		int16_t ReadData(uint16_t Address);
		uint8_t WriteOne(uint16_t Address, uint8_t Data);
		uint8_t ReadOne(uint16_t Address);
		uint8_t ReadOneByte(u16 addr); // 读一个字节数据 256
		uint16_t ReadTwoByte(u16 addr);
		void ReadLenByte(u16 addr, u8 *pBUF, u16 LEN);
		void WriteOneByte(u16 addr, u8 dt);
		void WriteTwoByte(u16 addr, u16 dt);
		void WriteLenByte(u16 addr, u8 *pBUF, u16 LEN);
	};

	/**********************
	 *LED 蜂鸣器
	 *
	 ***********************/
// #define NULL    0
#define LED(x)                                                                                                           \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOG, GPIO_PIN_12, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOG, GPIO_PIN_12, GPIO_PIN_RESET); \
	} while (0) // PG12
#define BEEP(x)                                                                                                          \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_RESET); \
	} while (0) // PG13
	typedef struct
	{
		uint8_t chWidth;
		uint8_t chPeriod;
		uint8_t chBlinkCnt;
		uint8_t chCounter;
	} indic_set_t;

	class Indicator
	{
	private:
		indic_set_t *indic_p; // 初始化指针
		indic_set_t indic_t;  // 初始化指针
		uint8_t pin_ctrl;	  // 选择高电平量还是低电平量 0 低电平量 1 高电平量
	public:
		void Begin(uint8_t ch);
		uint8_t Indic_task();
		void Blink(uint8_t __WIDTH, uint8_t __PERIOD);
		void Blink(uint8_t __WIDTH, uint8_t __PERIOD, uint8_t __TIMES);
	};

	/**********************
	 *定时器
	 *
	 ***********************/
	class Timr
	{
	private:
	public:
		void BeginUs(uint16_t us);
		void BeginMs(uint16_t ms);
	};
	/**********************
	 *ADC配置
	 *
	 ***********************/
	class Adc
	{
	private:
	public:
		void Begin(void);
		uint16_t Get();
		uint16_t Get(uint8_t tms);
		uint16_t Filter(uint16_t *pt);
	};
	/**********************
	 *DAC配置
	 *
	 ***********************/
	class Dac
	{
	private:
	public:
		void Begin(void);
		void Set1(uint16_t vol);
		void Set2(uint16_t vol);
	};

	extern "C"
	{
		void IN_GPIO_Init(void);
		void EXTIX_Init(void);
		void OUT_GPIO_Init(void);
	}

	/********************28路基本输出******************************/
#define JINGANG_DENG(x)                                                                                                \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_2, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_2, GPIO_PIN_RESET); \
	} while (0) // OUT1---PE2 进缸按键灯
#define CUGANG_DENG(x)                                                                                                 \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET); \
	} while (0) // OUT2---PE3 出缸按键灯
#define CAR_EN_CTRL(x)                                                                                                 \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_4, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_4, GPIO_PIN_RESET); \
	} while (0) // OUT3---PE4 小车使能
#define SHIJI_JINSHUI(x)                                                                                               \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET); \
	} while (0) // OUT4---PE5 试剂进水阀
#define SHUIXI_JINSHUI(x)                                                                                              \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_6, GPIO_PIN_RESET); \
	} while (0) // OUT5---PE6 水洗进水阀
#define FENGJI(x)                                                                                                      \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOI, GPIO_PIN_8, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOI, GPIO_PIN_8, GPIO_PIN_RESET); \
	} while (0) // OUT6---PI8 风机
#define CHOUSHUI_MOTO(x)                                                                                                 \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); \
	} while (0) // OUT7---PC13 抽水电机
#define ZHENKONG_MOTO(x)                                                                                                 \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_RESET); \
	} while (0) // OUT8---PC14 真空泵
#define XP_A(x)                                                                                                          \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET); \
	} while (0) // OUT9---PC15 吸盘阀A
#define XP_B(x)                                                                                                        \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOI, GPIO_PIN_9, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOI, GPIO_PIN_9, GPIO_PIN_RESET); \
	} while (0) // OUT10--PI9  吸盘阀B
#define MAITA_POW(x)                                                                                                     \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOI, GPIO_PIN_10, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOI, GPIO_PIN_10, GPIO_PIN_RESET); \
	} while (0) // OUT11--PI10 脉塔供电
#define DIANJIAO_A(x)                                                                                                    \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOI, GPIO_PIN_11, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOI, GPIO_PIN_11, GPIO_PIN_RESET); \
	} while (0) // OUT12--PI11 点胶阀A
#define DIANJIAO_B(x)                                                                                                  \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_0, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_0, GPIO_PIN_RESET); \
	} while (0) // OUT13--PF0 点胶阀B
#define OUT14(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_1, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_1, GPIO_PIN_RESET); \
	} while (0) // OUT14--PF1
#define OUT15(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_2, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_2, GPIO_PIN_RESET); \
	} while (0) // OUT15--PF2
#define OUT16(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_3, GPIO_PIN_RESET); \
	} while (0) // OUT16--PF3
#define OUT17(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_4, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_4, GPIO_PIN_RESET); \
	} while (0) // OUT17--PF4
#define OUT18(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_5, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_5, GPIO_PIN_RESET); \
	} while (0) // OUT18--PF5
#define OUT19(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_RESET); \
	} while (0) // OUT19--PF6
#define OUT20(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_7, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_7, GPIO_PIN_RESET); \
	} while (0) // OUT20--PF7
#define OUT21(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_8, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_8, GPIO_PIN_RESET); \
	} while (0) // OUT21--PF8
#define OUT22(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_9, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_9, GPIO_PIN_RESET); \
	} while (0) // OUT22--PF9
#define OUT23(x)                                                                                                         \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOF, GPIO_PIN_10, GPIO_PIN_RESET); \
	} while (0) // OUT23--PF10
#define OUT24(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET); \
	} while (0) // OUT24--PC0
#define OUT25(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET); \
	} while (0) // OUT25--PC1
#define OUT26(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_RESET); \
	} while (0) // OUT26--PC2
#define OUT27(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_RESET); \
	} while (0) // OUT27--PC3
#define OUT28(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOH, GPIO_PIN_2, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOH, GPIO_PIN_2, GPIO_PIN_RESET); \
	} while (0) // OUT28--PH2
/****************************220V输出控制***********************************/
#define OUT2201(x)                                                                                                       \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET); \
	} while (0) // 220V1---PB15
#define OUT2202(x)                                                                                                       \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_RESET); \
	} while (0) // 220V2---PD11  485温控器
#define OUT2203(x)                                                                                                       \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_RESET); \
	} while (0) // 220V3---PD12
#define OUT2204(x)                                                                                                       \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_RESET); \
	} while (0) // 220V4---PD13
/****************************两路比例阀输出控制***********************************/
#define BILI(x)                                                                                                        \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); \
	} while (0) // BILI----PA7
#define BILI1(x)                                                                                                       \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_RESET); \
	} while (0) // BILI1----PC4
/**********************两路齿轮泵24V补液正反转控制*************************************/
//*M24C10---PB9   M24C11---PB8     M24C20---PG15   M24C21---PG14
// 正转---M10(1)M11(0)  反转---M10(0)M11(1)  刹车---M10(1)M11(1)
#define BengLeftM10(x)                                                                                                 \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET); \
	} while (0) // M24C10---PB9  左泵M10
#define BengLeftM11(x)                                                                                                 \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET); \
	} while (0) // M24C11---PB8  左泵M11
#define BengRightM20(x)                                                                                                  \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOG, GPIO_PIN_15, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOG, GPIO_PIN_15, GPIO_PIN_RESET); \
	} while (0) // M24C20---PG15  右泵M20
#define BengRightM21(x)                                                                                                  \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_RESET); \
	} while (0) // M24C21---PG14  右泵M21
/***********************************输入引脚**************************************************/
#define SJ_FUZI_IN !HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_4)	   // IN1---PD4 试剂浮子
#define SX_FUZI_IN !HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_3)	   // IN2---PD3 水箱浮子
#define SHUILIU_IN HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2)	   // IN3---PD2 水流检测
#define JINGANG_IN HAL_GPIO_ReadPin(GPIOI, GPIO_PIN_2)	   // IN4---PI2 进缸到位
#define CHUGANG_IN HAL_GPIO_ReadPin(GPIOI, GPIO_PIN_1)	   // IN5---PI1 出缸到位
#define JINGANG_KEY HAL_GPIO_ReadPin(GPIOI, GPIO_PIN_0)	   // IN6---PI0 进缸按键
#define CHUGANG_KEY HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_5)	   // IN7---PG5 出缸按键
#define JIAGANG_IN HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_4)	   // IN8---PG4 进缸检测架子
#define JIAZI1_IN HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_3)	   // IN9---PG3 出缸架子1(内)
#define JIAZI2_IN HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_2)	   // IN10--PG2 出缸架子2(外)
#define JIAZI_IN HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15)	   // IN11--PD15 架子在位信号
#define CAR_MOT_RET HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14)   // IN12--PD14 小车复位(叉子)
#define CAR_MOT_END HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_7)	   // IN13--PD7 小车终点
#define CHAZI_MOT_RET HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_6)  // IN14--PD6 叉子复位
#define SJ_MOT_RET HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_5)	   // IN15--PD5 升降复位
#define TP_MOT_RET HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_11)	   // IN16--PC11 推片复位
#define BDP_RET HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_10)	   // IN17--PC10 被动片复位
#define BDP_END HAL_GPIO_ReadPin(GPIOI, GPIO_PIN_3)		   // IN18--PI3 被动片终点
#define XP_MOT_RET HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_8)	   // IN19--PG8 吸片复位
#define YP_MOT_RET HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_7)	   // IN20--PG7 压片复位
#define BOLI_IN HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_6)		   // IN21--PG6 玻片检测
#define ZSB_MOT_RET HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_11)   // IN22--PG11 柱塞泵复位
#define PIANZI_CNT_IN HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_10) // IN23--PG10 片子计数
#define IN24 HAL_GPIO_ReadPin(GPIOG, GPIO_PIN_9)		   // IN24--PG9
#define IN25 HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_1)		   // IN25--PD1
#define IN26 HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_0)		   // IN26--PD0
#define IN27 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_12)		   // IN27--PC12
#define IN28 HAL_GPIO_ReadPin(GPIOH, GPIO_PIN_15)		   // IN28--PH15
#define IN29 HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8)		   // IN29--PA8
#define IN30 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_9)		   // IN30--PC9

#define SAVE HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_9) // SAVE---PC9    保存按键

#define TIMES 5			  // 采样次数设定
#define READ_KEYPORT SAVE // 保存按键

	class Key
	{
	private:
		uint8_t Curr;
		uint8_t Last;
		uint8_t Prev;
		uint8_t TimeS;
		uint8_t TrgDown;
		uint8_t TrgUp;

	public:
		void KeyRead(void);
		uint8_t GetKey(void);
	};

	/**********************************
	 *Can通信配置
	 *CAN1_TX---PA12    CAN1_RX---PA11
	 *CAN2_TX---PB13    CAN2_RX---PB12
	 ***********************************/
#define QUEUE_MAX_CANSIZE 200 // 链表最大缓存
#define CMDCAN_TAIL 0xFEFF	  // CAN通信帧尾
	class Can
	{
	private:
		uint8_t TransmitMailbox;
		uint8_t Que_head;					 // 队列头
		uint8_t Que_tail;					 // 队列尾
		uint8_t Cmd_pos;					 // 下标变量
		uint8_t Que_data[QUEUE_MAX_CANSIZE]; // 队列数据缓存区
		uint16_t Cmd_state;					 // 队列帧尾检测状态
		void Queue_pop(uint8_t *_data);		 // 从队列中取一个数据
		uint8_t Queue_size(void);			 // 获取队列中有效数据个数
	public:
		uint8_t Ch;						// 记录是哪个串口
		uint8_t Addr;					// 地址
		uint8_t Cmd;					// 命令
		uint8_t RXData[12];				// 缓存接收数据
		Cmd_Str Data_Ctrl;				// CAN2接收到的数据帧
		YKCmd_Str Can1Data;				// CAN1接收的数据帧
		void Queue_push(uint8_t _data); // 入栈
		uint8_t Queue_chack(void);		// 获取一帧数据 循环检测
		uint8_t Process(void);			// 数据处理
		u8 Process1(void);				// 严控电机数据处理
		void Begin(u8 ch);
		void Send(uint32_t MID, uint8_t *msg);
	};

	/****************************************
	**SPI flash配置
	**
	****************************************/
	// W25X系列/Q系列芯片列表
	// W25Q80  ID  0XEF13
	// W25Q16  ID  0XEF14
	// W25Q32  ID  0XEF15
	// W25Q64  ID  0XEF16
	// W25Q128 ID  0XEF17
#define W25Q80 0XEF13
#define W25Q16 0XEF14
#define W25Q32 0XEF15
#define W25Q64 0XEF16
#define W25Q128 0XEF17

#define W25QXX_CS(x)                                                                                                     \
	do                                                                                                                   \
	{                                                                                                                    \
		x ? HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOE, GPIO_PIN_11, GPIO_PIN_RESET); \
	} while (0) // W25QXX_CS----PE11
//////////////////////////////////////////////////////////////////////////////////
// 指令表
#define W25X_WriteEnable 0x06
#define W25X_WriteDisable 0x04
#define W25X_ReadStatusReg 0x05
#define W25X_WriteStatusReg 0x01
#define W25X_ReadData 0x03
#define W25X_FastReadData 0x0B
#define W25X_FastReadDual 0x3B
#define W25X_PageProgram 0x02
#define W25X_BlockErase 0xD8
#define W25X_SectorErase 0x20
#define W25X_ChipErase 0xC7
#define W25X_PowerDown 0xB9
#define W25X_ReleasePowerDown 0xAB
#define W25X_DeviceID 0xAB
#define W25X_ManufactDeviceID 0x90
#define W25X_JedecDeviceID 0x9F

	class Spi
	{
	private:
		uint16_t W25QXX_TYPE;

	public:
		void Begin(void);
		u16 W25QXX_ReadID(void);		 // 读取FLASH ID
		u8 W25QXX_ReadSR(void);			 // 读取状态寄存器
		void W25QXX_Write_SR(u8 sr);	 // 写状态寄存器
		void W25QXX_Write_Enable(void);	 // 写使能
		void W25QXX_Write_Disable(void); // 写保护
		void W25QXX_Write_NoCheck(u8 *pBuffer, u32 WriteAddr, u16 NumByteToWrite);
		void W25QXX_Read(u8 *pBuffer, u32 ReadAddr, u16 NumByteToRead);	   // 读取flash
		void W25QXX_Write(u8 *pBuffer, u32 WriteAddr, u16 NumByteToWrite); // 写入flash
		void W25QXX_Erase_Chip(void);									   // 整片擦除
		void W25QXX_Erase_Sector(u32 Dst_Addr);							   // 扇区擦除
		void W25QXX_Wait_Busy(void);									   // 等待空闲
		void W25QXX_PowerDown(void);									   // 进入掉电模式
		void W25QXX_WAKEUP(void);										   // 唤醒
		void W25QXX_Write_Page(u8 *pBuffer, u32 WriteAddr, u16 NumByteToWrite);
		void SaveOneDay(uint16_t N, uint8_t Y, uint8_t M, uint8_t D, uint16_t P, uint16_t J);
		void ReadOneDay(uint16_t N, uint8_t *Y, uint8_t *M, uint8_t *D, uint16_t *P, uint16_t *J);
	};

	// 语音芯片部分
#define BUSY HAL_GPIO_ReadPin(GPIOH, GPIO_PIN_3) // 忙信号检测  PH3
#define SPEK(x)                                                                                                        \
	do                                                                                                                 \
	{                                                                                                                  \
		x ? HAL_GPIO_WritePin(GPIOH, GPIO_PIN_4, GPIO_PIN_SET) : HAL_GPIO_WritePin(GPIOH, GPIO_PIN_4, GPIO_PIN_RESET); \
	} while (0) // SPEK----PH4
// #define ERRADRR1 0x00      //第1段语音   1   滴滴响声
// #define ERRADRR2 0x01      //第2段语音   2   染色已完成请取出染色架子
// #define ERRADRR3 0x02      //第3段语音   3   叮叮响声
// #define ERRADRR4 0x03      //第4段语音   4   封片存储满请及时处理
// #define ERRADRR5 0x04      //第5段语音   5   已存储
// #define ERRADRR6 0x05      //第6段语音   6   封片存储满请及时处理（英文）
// #define ERRADRR7 0x06      //第7段语音   7   染色已完成请取出染色架子（英文）
// #define ERRADRR8 0x07      //第8段语音   8   已存储（英文）
#define ERRADRR1 0x01 // 第几段语音  1
#define ERRADRR2 0x02 // 第几段语音  2
#define ERRADRR3 0x04 // 第几段语音  3   封片存储满请取出染色架
	class MSG
	{
	public:
		void JQCWarn(uint8_t viose);
	};

	class Code
	{
	private:
		uint8_t CH;

	public:
		void Begin(uint8_t Ch);
		uint16_t Read(void);
		void Set(uint16_t Code);
	};

	extern int8_t SoundC; // 每次报警次数

#ifdef __cplusplus
}
#endif

#endif
