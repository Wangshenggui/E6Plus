/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.h
 * @brief          : Header for main.c file.
 *                   This file contains the common defines of the application.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_tim.h"
#include "stm32h7xx_hal_uart.h"
#include "stm32h7xx_hal_fdcan.h"

#define RXDATA_MAX_SIZE 150

/* 类型定义 */
#ifndef __cplusplus
  typedef unsigned char u8;
  typedef unsigned short u16;
  typedef unsigned int u32;
  typedef signed char s8;
  typedef signed short s16;
  typedef signed int s32;
#endif

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdbool.h"
  /* USER CODE END Includes */

  /* Exported types ------------------------------------------------------------*/
  /* USER CODE BEGIN ET */

  /* USER CODE END ET */

  /* Exported constants --------------------------------------------------------*/
  /* USER CODE BEGIN EC */

  /* USER CODE END EC */

  /* Exported macro ------------------------------------------------------------*/
  /* USER CODE BEGIN EM */

  /* USER CODE END EM */

  /* Exported functions prototypes ---------------------------------------------*/
  void Error_Handler(void);

  /* USER CODE BEGIN EFP */

  /* USER CODE END EFP */

  /* Private defines -----------------------------------------------------------*/

  /* USER CODE BEGIN Private defines */

  /* HAL句柄和缓冲区声明 - 纯C接口 */
  extern UART_HandleTypeDef USART1_Handler;
  extern u8 usart1_send_flag;
  extern uint8_t len2;
  extern DMA_HandleTypeDef HAL_DMA_USART1_RX_Handle;
  extern DMA_HandleTypeDef HAL_DMA_USART1_TX_Handle;
  extern u8 USART1_RX_BUF[200];
  extern TIM_HandleTypeDef g_tim5_handle;
  extern TIM_HandleTypeDef g_tim7_handle;
  extern FDCAN_HandleTypeDef g_fdcan1x_handle, g_fdcan2x_handle;
  extern FDCAN_RxHeaderTypeDef g_fdcan1x_rxheade, g_fdcan2x_rxheade;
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

  // 数片子计数
  extern volatile uint8_t PianZi_Count1;
  extern volatile uint8_t PianZi_Count2;
  // 片子位置数组，保存每个位置是否有片子，0表示没有片子，1表示有片子
  extern bool PianZi_Position[10];
  extern bool PianZi_Position1[10];
  extern bool PianZi_Position2[10];
  /* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

/* C++ 头文件包含 - 所有C++对象和变量声明都在这些头文件中 */
#ifdef __cplusplus
#include "Auxiliary.h"
#include "Interface.h"
#include "features.h"
#include "dacai.h"
#include "RanseMsg.h"
#include "FengpianMsg.h"
#include "DI_control.h"
#include "MotorReset.h"
#include "InOutVat.h"
#endif

#endif /* __MAIN_H */
