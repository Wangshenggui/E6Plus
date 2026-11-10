#ifndef __USART_H
#define __USART_H

#include "sys.h" 
#include "stdio.h"	

extern UART_HandleTypeDef g_uart1_handle;
extern UART_HandleTypeDef g_uart2_handle;
extern UART_HandleTypeDef g_uart3_handle;
extern UART_HandleTypeDef g_uart4_handle;
extern UART_HandleTypeDef g_uart6_handle;
extern UART_HandleTypeDef g_uart7_handle;
extern UART_HandleTypeDef g_uart8_handle;
extern uint8_t g_rx1_buffer[200];
extern uint8_t g_rx2_buffer[200];
extern uint8_t g_rx3_buffer[1];
extern uint8_t g_rx4_buffer[1];
extern uint8_t g_rx6_buffer[1];
extern uint8_t g_rx7_buffer[1];
extern uint8_t g_rx8_buffer[1];

void Usart1_Init(u32 baud);     //串口1初始化  USB转TTL通讯CH340
void Usart2_Init(u32 bound);    //串口2初始化  大彩屏串口232通讯
void Usart3_Init(u32 bound);    //串口3初始化  485-1通讯
void Uart4_Init(u32 bound);     //串口4初始化  232从板通讯
void Usart6_Init(u32 bound);    //串口6初始化  485-2通讯
void Uart7_Init(u32 bound);     //串口7初始化  NS1网络模块通讯
void Uart8_Init(u32 bound);     //串口8初始化  M2香蕉派串口通讯


#endif


