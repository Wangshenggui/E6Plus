#include "usart.h"	
#include "delay.h"

//////////////////////////////////////////////////////////////////
//加入以下代码,支持printf函数,而不需要选择use MicroLIB	
#if 1
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
	int handle; 
}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
	x = x; 
} 
//重定义fputc函数 
int fputc(int ch, FILE *f)
{ 	
	while((USART1->ISR&0X40)==0);/* 等待上一个字符发送完成 */
	USART1->TDR = (u8) ch;         /* 将要发送的字符 ch 写入到DR寄存器 */
	return ch;
}
#endif

//串口1初始化  大彩屏串口232通讯（原USB转TTL通讯CH340）
//USART1_RX---PA10   USART1_TX---PA9
UART_HandleTypeDef g_uart1_handle;          /* UART句柄 */
uint8_t g_rx1_buffer[200];          /* HAL库使用的串口接收缓冲，屏幕使用空闲中断需要200字节 */
void Usart1_Init(u32 bound)
{
   	GPIO_InitTypeDef gpio_init_struct;
	
		__HAL_RCC_USART1_CLK_ENABLE();                              /* USART1 时钟使能 */
		__HAL_RCC_GPIOA_CLK_ENABLE();                               /* PA时钟使能 */
	
		gpio_init_struct.Pin = GPIO_PIN_9;                          /* TX引脚 */
		gpio_init_struct.Mode = GPIO_MODE_AF_PP;                    /* 复用推挽输出 */
		gpio_init_struct.Pull = GPIO_PULLUP;                        /* 上拉 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
		gpio_init_struct.Alternate = GPIO_AF7_USART1;              /* 复用为USART1 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct);                   /* 初始化发送引脚 */

		gpio_init_struct.Pin = GPIO_PIN_10;                         /* RX引脚 */
		gpio_init_struct.Alternate = GPIO_AF7_USART1;              /* 复用为USART1 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct);                   /* 初始化接收引脚 */
	
		HAL_NVIC_EnableIRQ(USART1_IRQn);                          /* 使能USART1中断通道 */
		HAL_NVIC_SetPriority(USART1_IRQn, 3, 3);                  /* 抢占优先级3，子优先级3 */
	
	  g_uart1_handle.Instance = USART1;                       /* USART1 */
    g_uart1_handle.Init.BaudRate = bound;                  /* 波特率 */
    g_uart1_handle.Init.WordLength = UART_WORDLENGTH_8B;   /* 字长为8位数据格式 */
    g_uart1_handle.Init.StopBits = UART_STOPBITS_1;        /* 一个停止位 */
    g_uart1_handle.Init.Parity = UART_PARITY_NONE;         /* 无奇偶校验位 */
    g_uart1_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;   /* 无硬件流控 */
    g_uart1_handle.Init.Mode = UART_MODE_TX_RX;            /* 收发模式 */
    HAL_UART_Init(&g_uart1_handle);                        /* HAL_UART_Init()会使能UART1 */
    
		__HAL_UART_ENABLE_IT(&g_uart1_handle, UART_IT_IDLE);		// 开启串口空闲中断，必须调用
    /* 该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲接收最大数据量 */
    HAL_UART_Receive_IT(&g_uart1_handle, (uint8_t *)g_rx1_buffer, 80);
}

 
//初始化IO 串口2
//串口2初始化  大彩屏串口232通讯
//USART2_RX---PA3   USART2_TX---PA2
//bound:波特率
UART_HandleTypeDef g_uart2_handle;          /* UART句柄 */
uint8_t g_rx2_buffer[200];          /* HAL库使用的串口接收缓冲 */
void Usart2_Init(u32 bound)
{
	  GPIO_InitTypeDef gpio_init_struct;
	  DMA_HandleTypeDef hdma_usart2_rx;
	
		__HAL_RCC_USART2_CLK_ENABLE();                              /* USART2 时钟使能 */
		__HAL_RCC_GPIOA_CLK_ENABLE();                               /* PA时钟使能 */
	
		gpio_init_struct.Pin = GPIO_PIN_2;                          /* TX引脚 */
		gpio_init_struct.Mode = GPIO_MODE_AF_PP;                    /* 复用推挽输出 */
		gpio_init_struct.Pull = GPIO_PULLUP;                        /* 上拉 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
		gpio_init_struct.Alternate = GPIO_AF7_USART2;              /* 复用为USART1 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct);                   /* 初始化发送引脚 */

		gpio_init_struct.Pin = GPIO_PIN_3;                         /* RX引脚 */
		gpio_init_struct.Alternate = GPIO_AF7_USART2;              /* 复用为USART1 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct);                   /* 初始化接收引脚 */

	  g_uart2_handle.Instance = USART2;                       /* USART2 */
    g_uart2_handle.Init.BaudRate = bound;                  /* 波特率 */
    g_uart2_handle.Init.WordLength = UART_WORDLENGTH_8B;   /* 字长为8位数据格式 */
    g_uart2_handle.Init.StopBits = UART_STOPBITS_1;        /* 一个停止位 */
    g_uart2_handle.Init.Parity = UART_PARITY_NONE;         /* 无奇偶校验位 */
    g_uart2_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;   /* 无硬件流控 */
    g_uart2_handle.Init.Mode = UART_MODE_TX_RX;            /* 收发模式 */
    HAL_UART_Init(&g_uart2_handle);                        /* HAL_UART_Init()会使能UART2 */
		
		__HAL_UART_ENABLE_IT(&g_uart2_handle, UART_IT_IDLE);		// 开启串口空闲中断，必须调用
    HAL_NVIC_SetPriority(USART2_IRQn, 1, 0);                  /* 抢占优先级3，子优先级0 */
		HAL_NVIC_EnableIRQ(USART2_IRQn);                          /* 使能USART2中断通道 */
    /* 该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲接收最大数据量 */
    HAL_UART_Receive_IT(&g_uart2_handle, (uint8_t *)g_rx2_buffer, 200);
}

//初始化IO 串口3 
//串口3初始化  485-1通讯
//USART3_RX---PD9   USART3_TX---PD8
//bound:波特率
UART_HandleTypeDef g_uart3_handle;          /* UART句柄 */
uint8_t g_rx3_buffer[1];                    /* HAL库使用的串口接收缓冲 */
void Usart3_Init(u32 bound)
{
		GPIO_InitTypeDef gpio_init_struct;
	
		__HAL_RCC_USART3_CLK_ENABLE();                              /* USART3 时钟使能 */
		__HAL_RCC_GPIOD_CLK_ENABLE();                               /* PD时钟使能 */
	
		gpio_init_struct.Pin = GPIO_PIN_8;                          /* TX引脚 */
		gpio_init_struct.Mode = GPIO_MODE_AF_PP;                    /* 复用推挽输出 */
		gpio_init_struct.Pull = GPIO_PULLUP;                        /* 上拉 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
		gpio_init_struct.Alternate = GPIO_AF7_USART3;              /* 复用为USART3 */
		HAL_GPIO_Init(GPIOD, &gpio_init_struct);                   /* 初始化发送引脚 */

		gpio_init_struct.Pin = GPIO_PIN_9;                         /* RX引脚 */
		gpio_init_struct.Alternate = GPIO_AF7_USART3;              /* 复用为USART1 */
		HAL_GPIO_Init(GPIOD, &gpio_init_struct);                   /* 初始化接收引脚 */
	
		HAL_NVIC_EnableIRQ(USART3_IRQn);                          /* 使能USART1中断通道 */
		HAL_NVIC_SetPriority(USART3_IRQn, 3, 1);                  /* 抢占优先级3，子优先级0 */
	
	  g_uart3_handle.Instance = USART3;                       /* USART3 */
    g_uart3_handle.Init.BaudRate = bound;                  /* 波特率 */
    g_uart3_handle.Init.WordLength = UART_WORDLENGTH_8B;   /* 字长为8位数据格式 */
    g_uart3_handle.Init.StopBits = UART_STOPBITS_1;        /* 一个停止位 */
    g_uart3_handle.Init.Parity = UART_PARITY_NONE;         /* 无奇偶校验位 */
    g_uart3_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;   /* 无硬件流控 */
    g_uart3_handle.Init.Mode = UART_MODE_TX_RX;            /* 收发模式 */
    HAL_UART_Init(&g_uart3_handle);                        /* HAL_UART_Init()会使能UART3 */
    
    /* 该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲接收最大数据量 */
    HAL_UART_Receive_IT(&g_uart3_handle, (uint8_t *)g_rx3_buffer, 1);
}

//初始化IO 串口4
//串口4初始化  232从板通讯
//UART4_RX---PA0   UART4_TX---PA1
//bound:波特率
UART_HandleTypeDef g_uart4_handle;          /* UART句柄 */
uint8_t g_rx4_buffer[1];                    /* HAL库使用的串口接收缓冲 */
void Uart4_Init(u32 bound)
{
		GPIO_InitTypeDef gpio_init_struct;
	
		__HAL_RCC_UART4_CLK_ENABLE();                              /* UART4 时钟使能 */
		__HAL_RCC_GPIOA_CLK_ENABLE();                               /* PA时钟使能 */
	
		gpio_init_struct.Pin = GPIO_PIN_1;                          /* TX引脚 */
		gpio_init_struct.Mode = GPIO_MODE_AF_PP;                    /* 复用推挽输出 */
		gpio_init_struct.Pull = GPIO_PULLUP;                        /* 上拉 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
		gpio_init_struct.Alternate = GPIO_AF8_UART4;              /* 复用为UART4 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct);                   /* 初始化发送引脚 */

		gpio_init_struct.Pin = GPIO_PIN_0;                         /* RX引脚 */
		gpio_init_struct.Alternate = GPIO_AF8_UART4;              /* 复用为UART4 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct);                   /* 初始化接收引脚 */
	
		HAL_NVIC_EnableIRQ(UART4_IRQn);                          /* 使能USART1中断通道 */
		HAL_NVIC_SetPriority(UART4_IRQn, 3, 1);                  /* 抢占优先级3，子优先级0 */
	
	  g_uart4_handle.Instance = UART4;                       /* UART4 */
    g_uart4_handle.Init.BaudRate = bound;                  /* 波特率 */
    g_uart4_handle.Init.WordLength = UART_WORDLENGTH_8B;   /* 字长为8位数据格式 */
    g_uart4_handle.Init.StopBits = UART_STOPBITS_1;        /* 一个停止位 */
    g_uart4_handle.Init.Parity = UART_PARITY_NONE;         /* 无奇偶校验位 */
    g_uart4_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;   /* 无硬件流控 */
    g_uart4_handle.Init.Mode = UART_MODE_TX_RX;            /* 收发模式 */
    HAL_UART_Init(&g_uart4_handle);                        /* HAL_UART_Init()会使能UART4 */
    
    /* 该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲接收最大数据量 */
    HAL_UART_Receive_IT(&g_uart4_handle, (uint8_t *)g_rx4_buffer, 1);
}

//初始化IO 串口6 
//串口6初始化  485-2通讯
//USART4_RX---PC7   USART4_TX---PC6
//bound:波特率
UART_HandleTypeDef g_uart6_handle;          /* UART句柄 */
uint8_t g_rx6_buffer[1];                    /* HAL库使用的串口接收缓冲 */
void Usart6_Init(u32 bound)
{
		GPIO_InitTypeDef gpio_init_struct;
	
		__HAL_RCC_USART6_CLK_ENABLE();                              /* USART6 时钟使能 */
		__HAL_RCC_GPIOC_CLK_ENABLE();                               /* PC时钟使能 */
	
		gpio_init_struct.Pin = GPIO_PIN_6;                          /* TX引脚 */
		gpio_init_struct.Mode = GPIO_MODE_AF_PP;                    /* 复用推挽输出 */
		gpio_init_struct.Pull = GPIO_PULLUP;                        /* 上拉 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
		gpio_init_struct.Alternate = GPIO_AF7_USART6;              /* 复用为USART6 */
		HAL_GPIO_Init(GPIOC, &gpio_init_struct);                   /* 初始化发送引脚 */

		gpio_init_struct.Pin = GPIO_PIN_7;                         /* RX引脚 */
		gpio_init_struct.Alternate = GPIO_AF7_USART6;              /* 复用为USART6 */
		HAL_GPIO_Init(GPIOC, &gpio_init_struct);                   /* 初始化接收引脚 */
	
		HAL_NVIC_EnableIRQ(USART6_IRQn);                          /* 使能USART6中断通道 */
		HAL_NVIC_SetPriority(USART6_IRQn, 3, 2);                  /* 抢占优先级3，子优先级0 */
	
	  g_uart6_handle.Instance = USART6;                       /* USART6 */
    g_uart6_handle.Init.BaudRate = bound;                  /* 波特率 */
    g_uart6_handle.Init.WordLength = UART_WORDLENGTH_8B;   /* 字长为8位数据格式 */
    g_uart6_handle.Init.StopBits = UART_STOPBITS_1;        /* 一个停止位 */
    g_uart6_handle.Init.Parity = UART_PARITY_NONE;         /* 无奇偶校验位 */
    g_uart6_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;   /* 无硬件流控 */
    g_uart6_handle.Init.Mode = UART_MODE_TX_RX;            /* 收发模式 */
    HAL_UART_Init(&g_uart6_handle);                        /* HAL_UART_Init()会使能USART6 */
    
    /* 该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲接收最大数据量 */
    HAL_UART_Receive_IT(&g_uart6_handle, (uint8_t *)g_rx6_buffer, 1);	
}

//初始化IO 串口7 
//串口7初始化  NS1网络模块通讯
//UART7_RX---PE7   UART7_TX---PE8
//bound:波特率
UART_HandleTypeDef g_uart7_handle;          /* UART句柄 */
uint8_t g_rx7_buffer[1];                    /* HAL库使用的串口接收缓冲 */
void Uart7_Init(u32 bound)
{
		GPIO_InitTypeDef gpio_init_struct;
	
		__HAL_RCC_UART7_CLK_ENABLE();                               /* UART7 时钟使能 */
		__HAL_RCC_GPIOE_CLK_ENABLE();                               /* PE时钟使能 */
	
		gpio_init_struct.Pin = GPIO_PIN_8;                          /* TX引脚 */
		gpio_init_struct.Mode = GPIO_MODE_AF_PP;                    /* 复用推挽输出 */
		gpio_init_struct.Pull = GPIO_PULLUP;                        /* 上拉 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
		gpio_init_struct.Alternate = GPIO_AF7_UART7;                /* 复用为UART7 */
		HAL_GPIO_Init(GPIOE, &gpio_init_struct);                   /* 初始化发送引脚 */

		gpio_init_struct.Pin = GPIO_PIN_7;                         /* RX引脚 */
		gpio_init_struct.Alternate = GPIO_AF7_UART7;              /* 复用为UART7 */
		HAL_GPIO_Init(GPIOE, &gpio_init_struct);                   /* 初始化接收引脚 */
	
		HAL_NVIC_EnableIRQ(UART7_IRQn);                          /* 使能USART6中断通道 */
		HAL_NVIC_SetPriority(UART7_IRQn, 4, 1);                  /* 抢占优先级3，子优先级0 */
	
	  g_uart7_handle.Instance = UART7;                       /* UART7 */
    g_uart7_handle.Init.BaudRate = bound;                  /* 波特率 */
    g_uart7_handle.Init.WordLength = UART_WORDLENGTH_8B;   /* 字长为8位数据格式 */
    g_uart7_handle.Init.StopBits = UART_STOPBITS_1;        /* 一个停止位 */
    g_uart7_handle.Init.Parity = UART_PARITY_NONE;         /* 无奇偶校验位 */
    g_uart7_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;   /* 无硬件流控 */
    g_uart7_handle.Init.Mode = UART_MODE_TX_RX;            /* 收发模式 */
    HAL_UART_Init(&g_uart7_handle);                        /* HAL_UART_Init()会使能UART7 */
    
    /* 该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲接收最大数据量 */
    HAL_UART_Receive_IT(&g_uart7_handle, (uint8_t *)g_rx7_buffer, 1);		
}

//初始化IO 串口8 
//串口8初始化  M2香蕉派串口通讯
//UART8_RX---PE0   UART8_TX---PE1
//bound:波特率
UART_HandleTypeDef g_uart8_handle;          /* UART句柄 */
uint8_t g_rx8_buffer[1];                    /* HAL库使用的串口接收缓冲 */
void Uart8_Init(u32 bound)
{
		GPIO_InitTypeDef gpio_init_struct;
	
		__HAL_RCC_UART8_CLK_ENABLE();                               /* UART8 时钟使能 */
		__HAL_RCC_GPIOE_CLK_ENABLE();                               /* PE时钟使能 */
	
		gpio_init_struct.Pin = GPIO_PIN_1;                          /* TX引脚 */
		gpio_init_struct.Mode = GPIO_MODE_AF_PP;                    /* 复用推挽输出 */
		gpio_init_struct.Pull = GPIO_PULLUP;                        /* 上拉 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
		gpio_init_struct.Alternate = GPIO_AF8_UART8;                /* 复用为UART8 */
		HAL_GPIO_Init(GPIOE, &gpio_init_struct);                   /* 初始化发送引脚 */

		gpio_init_struct.Pin = GPIO_PIN_0;                         /* RX引脚 */
		gpio_init_struct.Alternate = GPIO_AF8_UART8;              /* 复用为UART7 */
		HAL_GPIO_Init(GPIOE, &gpio_init_struct);                   /* 初始化接收引脚 */
	
		HAL_NVIC_EnableIRQ(UART8_IRQn);                          /* 使能UART8中断通道 */
		HAL_NVIC_SetPriority(UART8_IRQn, 5, 1);                  /* 抢占优先级3，子优先级0 */
	
	  g_uart8_handle.Instance = UART8;                       /* UART8 */
    g_uart8_handle.Init.BaudRate = bound;                  /* 波特率 */
    g_uart8_handle.Init.WordLength = UART_WORDLENGTH_8B;   /* 字长为8位数据格式 */
    g_uart8_handle.Init.StopBits = UART_STOPBITS_1;        /* 一个停止位 */
    g_uart8_handle.Init.Parity = UART_PARITY_NONE;         /* 无奇偶校验位 */
    g_uart8_handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;   /* 无硬件流控 */
    g_uart8_handle.Init.Mode = UART_MODE_TX_RX;            /* 收发模式 */
    HAL_UART_Init(&g_uart8_handle);                        /* HAL_UART_Init()会使能UART8*/
    
    /* 该函数会开启接收中断：标志位UART_IT_RXNE，并且设置接收缓冲以及接收缓冲接收最大数据量 */
    HAL_UART_Receive_IT(&g_uart8_handle, (uint8_t *)g_rx8_buffer, 1);		
}




 

 





