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
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
#define COLUMN0_Pin GPIO_PIN_2
#define COLUMN0_GPIO_Port GPIOE
#define COLUMN1_Pin GPIO_PIN_3
#define COLUMN1_GPIO_Port GPIOE
#define COLUMN2_Pin GPIO_PIN_4
#define COLUMN2_GPIO_Port GPIOE
#define COLUMN3_Pin GPIO_PIN_5
#define COLUMN3_GPIO_Port GPIOE
#define COLUMN4_Pin GPIO_PIN_6
#define COLUMN4_GPIO_Port GPIOE
#define PUMP3_MANUAL_Pin GPIO_PIN_13
#define PUMP3_MANUAL_GPIO_Port GPIOC
#define PUMP3_STOP_Pin GPIO_PIN_14
#define PUMP3_STOP_GPIO_Port GPIOC
#define PUMP3_AUTO_Pin GPIO_PIN_15
#define PUMP3_AUTO_GPIO_Port GPIOC
#define SW_LOCK_ON_Pin GPIO_PIN_0
#define SW_LOCK_ON_GPIO_Port GPIOC
#define SW_LOCK_OFF_Pin GPIO_PIN_1
#define SW_LOCK_OFF_GPIO_Port GPIOC
#define PUMP5_PS_Pin GPIO_PIN_2
#define PUMP5_PS_GPIO_Port GPIOC
#define PUMP5_CHECK_Pin GPIO_PIN_3
#define PUMP5_CHECK_GPIO_Port GPIOC
#define PUMP6_PS_Pin GPIO_PIN_0
#define PUMP6_PS_GPIO_Port GPIOA
#define PUMP6_CHECK_Pin GPIO_PIN_1
#define PUMP6_CHECK_GPIO_Port GPIOA
#define BUZZER_Pin GPIO_PIN_2
#define BUZZER_GPIO_Port GPIOA
#define PUMP6_AUTO_Pin GPIO_PIN_3
#define PUMP6_AUTO_GPIO_Port GPIOA
#define PUMP6_STOP_Pin GPIO_PIN_4
#define PUMP6_STOP_GPIO_Port GPIOA
#define PUMP6_MANUAL_Pin GPIO_PIN_5
#define PUMP6_MANUAL_GPIO_Port GPIOA
#define PUMP5_AUTO_Pin GPIO_PIN_6
#define PUMP5_AUTO_GPIO_Port GPIOA
#define PUMP5_STOP_Pin GPIO_PIN_7
#define PUMP5_STOP_GPIO_Port GPIOA
#define PUMP5_MANUAL_Pin GPIO_PIN_4
#define PUMP5_MANUAL_GPIO_Port GPIOC
#define PUMP4_AUTO_Pin GPIO_PIN_5
#define PUMP4_AUTO_GPIO_Port GPIOC
#define PUMP4_STOP_Pin GPIO_PIN_0
#define PUMP4_STOP_GPIO_Port GPIOB
#define PUMP4_MANUAL_Pin GPIO_PIN_1
#define PUMP4_MANUAL_GPIO_Port GPIOB
#define ROW3_Pin GPIO_PIN_2
#define ROW3_GPIO_Port GPIOB
#define ROW2_Pin GPIO_PIN_7
#define ROW2_GPIO_Port GPIOE
#define F_CS_Pin GPIO_PIN_12
#define F_CS_GPIO_Port GPIOE
#define UART3_DE_Pin GPIO_PIN_14
#define UART3_DE_GPIO_Port GPIOB
#define UART3_RE_Pin GPIO_PIN_15
#define UART3_RE_GPIO_Port GPIOB
#define RUN_LED_Pin GPIO_PIN_13
#define RUN_LED_GPIO_Port GPIOD
#define ERR_LED_Pin GPIO_PIN_14
#define ERR_LED_GPIO_Port GPIOD
#define PUMP4_PS_Pin GPIO_PIN_15
#define PUMP4_PS_GPIO_Port GPIOD
#define PUMP4_CHECK_Pin GPIO_PIN_6
#define PUMP4_CHECK_GPIO_Port GPIOC
#define PUMP1_MANUAL_Pin GPIO_PIN_7
#define PUMP1_MANUAL_GPIO_Port GPIOC
#define PUMP1_STOP_Pin GPIO_PIN_8
#define PUMP1_STOP_GPIO_Port GPIOC
#define PUMP1_AUTO_Pin GPIO_PIN_9
#define PUMP1_AUTO_GPIO_Port GPIOC
#define PUMP1_PS_Pin GPIO_PIN_8
#define PUMP1_PS_GPIO_Port GPIOA
#define PUMP1_CHECK_Pin GPIO_PIN_9
#define PUMP1_CHECK_GPIO_Port GPIOA
#define PUMP2_MANUAL_Pin GPIO_PIN_10
#define PUMP2_MANUAL_GPIO_Port GPIOA
#define PUMP2_PS_Pin GPIO_PIN_15
#define PUMP2_PS_GPIO_Port GPIOA
#define PUMP2_CHECK_Pin GPIO_PIN_10
#define PUMP2_CHECK_GPIO_Port GPIOC
#define PUMP6_DIP6_Pin GPIO_PIN_11
#define PUMP6_DIP6_GPIO_Port GPIOC
#define PUMP5_DIP5_Pin GPIO_PIN_12
#define PUMP5_DIP5_GPIO_Port GPIOC
#define PUMP4_DIP4_Pin GPIO_PIN_0
#define PUMP4_DIP4_GPIO_Port GPIOD
#define PUMP3_DIP3_Pin GPIO_PIN_1
#define PUMP3_DIP3_GPIO_Port GPIOD
#define PUMP2_DIP2_Pin GPIO_PIN_2
#define PUMP2_DIP2_GPIO_Port GPIOD
#define PUMP1_DIP1_Pin GPIO_PIN_3
#define PUMP1_DIP1_GPIO_Port GPIOD
#define PUMP3_PS_Pin GPIO_PIN_4
#define PUMP3_PS_GPIO_Port GPIOD
#define PUMP3_CHECK_Pin GPIO_PIN_5
#define PUMP3_CHECK_GPIO_Port GPIOD
#define ADDR_DIP3_Pin GPIO_PIN_6
#define ADDR_DIP3_GPIO_Port GPIOD
#define ADDR_DIP2_Pin GPIO_PIN_7
#define ADDR_DIP2_GPIO_Port GPIOD
#define ADDR_DIP1_Pin GPIO_PIN_4
#define ADDR_DIP1_GPIO_Port GPIOB
#define ADDR_DIP0_Pin GPIO_PIN_5
#define ADDR_DIP0_GPIO_Port GPIOB
#define BALJUN_LED_Pin GPIO_PIN_6
#define BALJUN_LED_GPIO_Port GPIOB
#define HANJUN_LED_Pin GPIO_PIN_7
#define HANJUN_LED_GPIO_Port GPIOB
#define ROW0_Pin GPIO_PIN_8
#define ROW0_GPIO_Port GPIOB
#define PUMP2_STOP_Pin GPIO_PIN_9
#define PUMP2_STOP_GPIO_Port GPIOB
#define ROW1_Pin GPIO_PIN_0
#define ROW1_GPIO_Port GPIOE
#define PUMP2_AUTO_Pin GPIO_PIN_1
#define PUMP2_AUTO_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
