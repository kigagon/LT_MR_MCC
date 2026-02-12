/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Compile_Data.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
IWDG_HandleTypeDef hiwdg;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim15;
TIM_HandleTypeDef htim16;

UART_HandleTypeDef huart3;

PCD_HandleTypeDef hpcd_USB_FS;

/* USER CODE BEGIN PV */

/*
key input	0	->	PUMP1_SW_MAN
key input	1	->	PUMP1_SW_STOP
key input	2	->	PUMP1_SW_AUTO
key input	3	->	PUMP2_SW_MAN
key input	4	->	PUMP2_SW_STOP
key input	5	->	PUMP2_SW_AUTO
key input	6	->	PUMP3_SW_MAN
key input	7	->	PUMP3_SW_STOP
key input	8	->	PUMP3_SW_AUTO
key input	9	->	PUMP4_SW_MAN
key input	10	->	PUMP4_SW_STOP
key input	11	->	PUMP4_SW_AUTO
key input	12	->	PUMP5_SW_MAN
key input	13	->	PUMP5_SW_STOP
key input	14	->	PUMP5_SW_AUTO
key input	15	->	PUMP6_SW_MAN
key input	16	->	PUMP6_SW_STOP
key input	17	->	PUMP1_SW_AUTO
key input	18	->	SW_LOCK
key input	19	->	FORCED_TERMINATION
*/

uint8_t Key_input_Save[20][Save_Num];
uint8_t Key_input_Save_tmp[20][Save_Num];
uint8_t Key_input_Sum[20];
uint8_t Pre_Key_input[20];
uint8_t Key_input[20];
uint8_t Key_State = 0;
uint8_t Pre_Key_State = 0;
uint8_t LED_State[35];
uint8_t LED_Pre_State[35];
uint8_t LED_State_tmp[35];
uint8_t UI_PUMP1_SW_MAN[6],UI_PUMP1_SW_STOP[6],UI_PUMP1_SW_AUTO[6];
uint8_t Single_Key_Count = 3;
uint8_t Key_Changed_Wate = 3;
uint8_t LED_On_State = 0;

uint8_t Mode_PUMP_SW_MAN[6],Mode_PUMP_SW_STOP[6],Mode_PUMP_SW_AUTO[6];
uint8_t Mode_PUMP_PS[6],Mode_PUMP_CHECK[6];
uint8_t Mode_LOCK, Mode_HANJUN, Mode_BALJUN;

uint8_t SUB_UART_TX_buf[SUB_UART_buf_len] ;
uint8_t SUB_UART_RX_buf[SUB_UART_buf_len];
uint8_t SUB_UART_Tx_buf_tmp[SUB_UART_buf_len];
uint8_t SUB_UART_RX_buf_tmp[SUB_UART_buf_len];
uint8_t SUB_UART_State ;					// Define reception start state
int SUB_UART_buf_count;					// Save the length of received data after starting reception
int SUB_UART_buf_count_tmp;				// Variable to store the length of the received data before initializing it when reception is completed
uint8_t SUB_UART_Receive_complete;		// Variable indicating that reception has been completed
int SUB_UART_buf_count_Save;

uint8_t MCC_Address_tmp[4] ;
uint8_t MCC_Address;
uint8_t Pump_Dip[6];

uint8_t SW_Version = 0;

uint8_t Any_Key_Pressed = 0;

uint8_t Key_Changed = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USB_PCD_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_IWDG_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_SPI1_Init(void);
static void MX_TIM15_Init(void);
static void MX_TIM16_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

///////////////Start timer interrupt operation function///////////////////

void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance == TIM1)
  {
    HAL_GPIO_TogglePin(RUN_LED_GPIO_Port, RUN_LED_Pin);
    Read_Pump_Dip();
    HAL_IWDG_Refresh(&hiwdg);

  }
  else if(htim->Instance == TIM2)
  {
	 Read_Key(Single_Key_Count);
	 Read_Pump_Dip();
  }
  else if(htim->Instance == TIM3)
  {

  }
  else if(htim->Instance == TIM15)
  {
	  HAL_TIM_OC_Stop_IT(&htim15,TIM_CHANNEL_1);
	  HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);
  }
  else if(htim->Instance == TIM16)
  {
	if(LED_On_State >= 4){
		LED_On_State = 0;
	}
	else if((LED_On_State >= 2)&(LED_On_State < 4)){
		All_LED_ON();
		LED_On_State ++;
	}
	else if((LED_On_State >= 0)&(LED_On_State < 2)){
		All_LED_OFF();
		LED_On_State++;
	}
  }


}



////////////////Timer interrupt operation function ends ///////////////////

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_PCD_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_IWDG_Init();
  MX_USART3_UART_Init();
  MX_SPI1_Init();
  MX_TIM15_Init();
  MX_TIM16_Init();
  /* USER CODE BEGIN 2 */

  // Timer1: 1 second cycle
  // Timer2: 0.1 second cycle
  // Timer3: 1 second cycle

  HAL_TIM_OC_Start_IT(&htim1,TIM_CHANNEL_1);
  HAL_TIM_OC_Start_IT(&htim2,TIM_CHANNEL_1);
  HAL_TIM_OC_Start_IT(&htim3,TIM_CHANNEL_1);
  HAL_TIM_OC_Start_IT(&htim16,TIM_CHANNEL_1);

  MCC_Address_tmp[3] =  ~(HAL_GPIO_ReadPin(ADDR_DIP0_GPIO_Port, ADDR_DIP0_Pin)) & 0x01;
  MCC_Address_tmp[2] =  ~(HAL_GPIO_ReadPin(ADDR_DIP1_GPIO_Port, ADDR_DIP1_Pin)) & 0x01;
  MCC_Address_tmp[1] =  ~(HAL_GPIO_ReadPin(ADDR_DIP2_GPIO_Port, ADDR_DIP2_Pin)) & 0x01;
  MCC_Address_tmp[0] =  ~(HAL_GPIO_ReadPin(ADDR_DIP3_GPIO_Port, ADDR_DIP3_Pin)) & 0x01;

  MCC_Address = (MCC_Address_tmp[2] << 2)|(MCC_Address_tmp[1] << 1)|(MCC_Address_tmp[0] << 0);
  MCC_Address = 1;

  Compile_Date();
  Buzzer_ON();
  LED_Test();
  Err_LED(LED_Off);


  /* huart3 RX Interrupt  Enable */
  /* Process Unlocked */
  __HAL_UNLOCK(&huart3);
  /* Enable the UART Parity Error Interrupt */
  __HAL_UART_ENABLE_IT(&huart3, UART_IT_PE);
  /* Enable the UART Error Interrupt: (Frame error, noise error, overrun error) */
  __HAL_UART_ENABLE_IT(&huart3, UART_IT_ERR);
  /* Enable the UART Data Register not empty Interrupt */
  __HAL_UART_ENABLE_IT(&huart3, UART_IT_RXNE);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	/* Enable the UART Error Interrupt: (Frame error, noise error, overrun error) */
	__HAL_UART_ENABLE_IT(&huart3, UART_IT_ERR);
	/* Enable the UART Data Register not empty Interrupt */
	__HAL_UART_ENABLE_IT(&huart3, UART_IT_RXNE);


	SUB_Check(1);

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSI
                              |RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.HSICalibrationValue = 64;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief IWDG Initialization Function
  * @param None
  * @retval None
  */
static void MX_IWDG_Init(void)
{

  /* USER CODE BEGIN IWDG_Init 0 */

  /* USER CODE END IWDG_Init 0 */

  /* USER CODE BEGIN IWDG_Init 1 */

  /* USER CODE END IWDG_Init 1 */
  hiwdg.Instance = IWDG;
  hiwdg.Init.Prescaler = IWDG_PRESCALER_32;
  hiwdg.Init.Window = 4095;
  hiwdg.Init.Reload = 4095;
  if (HAL_IWDG_Init(&hiwdg) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN IWDG_Init 2 */

  /* USER CODE END IWDG_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_4BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 7999;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 9999;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 7999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 199;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 7999;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM15 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM15_Init(void)
{

  /* USER CODE BEGIN TIM15_Init 0 */

  /* USER CODE END TIM15_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM15_Init 1 */

  /* USER CODE END TIM15_Init 1 */
  htim15.Instance = TIM15;
  htim15.Init.Prescaler = 7999;
  htim15.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim15.Init.Period = 1999;
  htim15.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim15.Init.RepetitionCounter = 0;
  htim15.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim15) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim15, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim15) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim15, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&htim15, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim15, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM15_Init 2 */

  /* USER CODE END TIM15_Init 2 */

}

/**
  * @brief TIM16 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM16_Init(void)
{

  /* USER CODE BEGIN TIM16_Init 0 */

  /* USER CODE END TIM16_Init 0 */

  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM16_Init 1 */

  /* USER CODE END TIM16_Init 1 */
  htim16.Instance = TIM16;
  htim16.Init.Prescaler = 7999;
  htim16.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim16.Init.Period = 1999;
  htim16.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim16.Init.RepetitionCounter = 0;
  htim16.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim16) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim16) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&htim16, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim16, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM16_Init 2 */

  /* USER CODE END TIM16_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief USB Initialization Function
  * @param None
  * @retval None
  */
static void MX_USB_PCD_Init(void)
{

  /* USER CODE BEGIN USB_Init 0 */

  /* USER CODE END USB_Init 0 */

  /* USER CODE BEGIN USB_Init 1 */

  /* USER CODE END USB_Init 1 */
  hpcd_USB_FS.Instance = USB;
  hpcd_USB_FS.Init.dev_endpoints = 8;
  hpcd_USB_FS.Init.speed = PCD_SPEED_FULL;
  hpcd_USB_FS.Init.phy_itface = PCD_PHY_EMBEDDED;
  hpcd_USB_FS.Init.Sof_enable = DISABLE;
  hpcd_USB_FS.Init.low_power_enable = DISABLE;
  hpcd_USB_FS.Init.lpm_enable = DISABLE;
  hpcd_USB_FS.Init.battery_charging_enable = DISABLE;
  if (HAL_PCD_Init(&hpcd_USB_FS) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USB_Init 2 */

  /* USER CODE END USB_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, COLUMN0_Pin|COLUMN1_Pin|COLUMN2_Pin|COLUMN3_Pin
                          |COLUMN4_Pin|F_CS_Pin|PUMP2_AUTO_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, PUMP3_MANUAL_Pin|PUMP3_STOP_Pin|PUMP3_AUTO_Pin|SW_LOCK_ON_Pin
                          |SW_LOCK_OFF_Pin|PUMP5_PS_Pin|PUMP5_CHECK_Pin|PUMP5_MANUAL_Pin
                          |PUMP4_AUTO_Pin|PUMP4_CHECK_Pin|PUMP1_MANUAL_Pin|PUMP1_STOP_Pin
                          |PUMP1_AUTO_Pin|PUMP2_CHECK_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, PUMP6_PS_Pin|PUMP6_CHECK_Pin|BUZZER_Pin|PUMP6_AUTO_Pin
                          |PUMP6_STOP_Pin|PUMP6_MANUAL_Pin|PUMP5_AUTO_Pin|PUMP5_STOP_Pin
                          |PUMP1_PS_Pin|PUMP1_CHECK_Pin|PUMP2_MANUAL_Pin|PUMP2_PS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, PUMP4_STOP_Pin|PUMP4_MANUAL_Pin|UART3_DE_Pin|UART3_RE_Pin
                          |BALJUN_LED_Pin|HANJUN_LED_Pin|PUMP2_STOP_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, RUN_LED_Pin|ERR_LED_Pin|PUMP4_PS_Pin|PUMP3_PS_Pin
                          |PUMP3_CHECK_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : COLUMN0_Pin COLUMN1_Pin COLUMN2_Pin COLUMN3_Pin
                           COLUMN4_Pin F_CS_Pin PUMP2_AUTO_Pin */
  GPIO_InitStruct.Pin = COLUMN0_Pin|COLUMN1_Pin|COLUMN2_Pin|COLUMN3_Pin
                          |COLUMN4_Pin|F_CS_Pin|PUMP2_AUTO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP3_MANUAL_Pin PUMP3_STOP_Pin PUMP3_AUTO_Pin SW_LOCK_ON_Pin
                           SW_LOCK_OFF_Pin PUMP5_PS_Pin PUMP5_CHECK_Pin PUMP5_MANUAL_Pin
                           PUMP4_AUTO_Pin PUMP4_CHECK_Pin PUMP1_MANUAL_Pin PUMP1_STOP_Pin
                           PUMP1_AUTO_Pin PUMP2_CHECK_Pin */
  GPIO_InitStruct.Pin = PUMP3_MANUAL_Pin|PUMP3_STOP_Pin|PUMP3_AUTO_Pin|SW_LOCK_ON_Pin
                          |SW_LOCK_OFF_Pin|PUMP5_PS_Pin|PUMP5_CHECK_Pin|PUMP5_MANUAL_Pin
                          |PUMP4_AUTO_Pin|PUMP4_CHECK_Pin|PUMP1_MANUAL_Pin|PUMP1_STOP_Pin
                          |PUMP1_AUTO_Pin|PUMP2_CHECK_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP6_PS_Pin PUMP6_CHECK_Pin BUZZER_Pin PUMP6_AUTO_Pin
                           PUMP6_STOP_Pin PUMP6_MANUAL_Pin PUMP5_AUTO_Pin PUMP5_STOP_Pin
                           PUMP1_PS_Pin PUMP1_CHECK_Pin PUMP2_MANUAL_Pin PUMP2_PS_Pin */
  GPIO_InitStruct.Pin = PUMP6_PS_Pin|PUMP6_CHECK_Pin|BUZZER_Pin|PUMP6_AUTO_Pin
                          |PUMP6_STOP_Pin|PUMP6_MANUAL_Pin|PUMP5_AUTO_Pin|PUMP5_STOP_Pin
                          |PUMP1_PS_Pin|PUMP1_CHECK_Pin|PUMP2_MANUAL_Pin|PUMP2_PS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP4_STOP_Pin PUMP4_MANUAL_Pin UART3_DE_Pin UART3_RE_Pin
                           BALJUN_LED_Pin HANJUN_LED_Pin PUMP2_STOP_Pin */
  GPIO_InitStruct.Pin = PUMP4_STOP_Pin|PUMP4_MANUAL_Pin|UART3_DE_Pin|UART3_RE_Pin
                          |BALJUN_LED_Pin|HANJUN_LED_Pin|PUMP2_STOP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : ROW3_Pin ROW0_Pin */
  GPIO_InitStruct.Pin = ROW3_Pin|ROW0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : ROW2_Pin ROW1_Pin */
  GPIO_InitStruct.Pin = ROW2_Pin|ROW1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : RUN_LED_Pin ERR_LED_Pin PUMP4_PS_Pin PUMP3_PS_Pin
                           PUMP3_CHECK_Pin */
  GPIO_InitStruct.Pin = RUN_LED_Pin|ERR_LED_Pin|PUMP4_PS_Pin|PUMP3_PS_Pin
                          |PUMP3_CHECK_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP6_DIP6_Pin PUMP5_DIP5_Pin */
  GPIO_InitStruct.Pin = PUMP6_DIP6_Pin|PUMP5_DIP5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP4_DIP4_Pin PUMP3_DIP3_Pin PUMP2_DIP2_Pin ADDR_DIP3_Pin
                           ADDR_DIP2_Pin */
  GPIO_InitStruct.Pin = PUMP4_DIP4_Pin|PUMP3_DIP3_Pin|PUMP2_DIP2_Pin|ADDR_DIP3_Pin
                          |ADDR_DIP2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pin : PUMP1_DIP1_Pin */
  GPIO_InitStruct.Pin = PUMP1_DIP1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PUMP1_DIP1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : ADDR_DIP1_Pin ADDR_DIP0_Pin */
  GPIO_InitStruct.Pin = ADDR_DIP1_Pin|ADDR_DIP0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


void Buzzer_ON(void){
	HAL_TIM_OC_Start_IT(&htim15,TIM_CHANNEL_1);
	HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);
}

void Run_LED(uint16_t Staus){
	if(Staus == LED_On){
	    HAL_GPIO_WritePin(RUN_LED_GPIO_Port, RUN_LED_Pin, GPIO_PIN_RESET);
	  }
	  else if(Staus == LED_Off){
	    HAL_GPIO_WritePin(RUN_LED_GPIO_Port, RUN_LED_Pin, GPIO_PIN_SET);
	  }
}

void Err_LED(uint16_t Staus){
	if(Staus == LED_On){
	    HAL_GPIO_WritePin(ERR_LED_GPIO_Port, ERR_LED_Pin, GPIO_PIN_RESET);
	  }
	  else if(Staus == LED_Off){
	    HAL_GPIO_WritePin(ERR_LED_GPIO_Port, ERR_LED_Pin, GPIO_PIN_SET);
	  }
}


void PUMP1_AUTO_LED_ON(void){
	HAL_GPIO_WritePin(PUMP1_AUTO_GPIO_Port, PUMP1_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP1_AUTO_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP1_AUTO_GPIO_Port, PUMP1_AUTO_Pin, GPIO_PIN_RESET);
}

void PUMP1_STOP_LED_ON(void){
	HAL_GPIO_WritePin(PUMP1_STOP_GPIO_Port, PUMP1_STOP_Pin, GPIO_PIN_SET);
}
void PUMP1_STOP_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP1_STOP_GPIO_Port, PUMP1_STOP_Pin, GPIO_PIN_RESET);
}

void PUMP1_MANUAL_LED_ON(void){
	HAL_GPIO_WritePin(PUMP1_MANUAL_GPIO_Port, PUMP1_MANUAL_Pin, GPIO_PIN_SET);
}
void PUMP1_MANUAL_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP1_MANUAL_GPIO_Port, PUMP1_MANUAL_Pin, GPIO_PIN_RESET);
}

void PUMP1_CHECK_LED_ON(void){
	HAL_GPIO_WritePin(PUMP1_CHECK_GPIO_Port, PUMP1_CHECK_Pin, GPIO_PIN_RESET);
}
void PUMP1_CHECK_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP1_CHECK_GPIO_Port, PUMP1_CHECK_Pin, GPIO_PIN_SET);
}

void PUMP1_PS_LED_ON(void){
	HAL_GPIO_WritePin(PUMP1_PS_GPIO_Port, PUMP1_PS_Pin, GPIO_PIN_RESET);
}
void PUMP1_PS_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP1_PS_GPIO_Port, PUMP1_PS_Pin, GPIO_PIN_SET);
}

void PUMP2_AUTO_LED_ON(void){
	HAL_GPIO_WritePin(PUMP2_AUTO_GPIO_Port, PUMP2_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP2_AUTO_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP2_AUTO_GPIO_Port, PUMP2_AUTO_Pin, GPIO_PIN_RESET);
}

void PUMP2_STOP_LED_ON(void){
	HAL_GPIO_WritePin(PUMP2_STOP_GPIO_Port, PUMP2_STOP_Pin, GPIO_PIN_SET);
}
void PUMP2_STOP_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP2_STOP_GPIO_Port, PUMP2_STOP_Pin, GPIO_PIN_RESET);
}

void PUMP2_MANUAL_LED_ON(void){
	HAL_GPIO_WritePin(PUMP2_MANUAL_GPIO_Port, PUMP2_MANUAL_Pin, GPIO_PIN_SET);
}
void PUMP2_MANUAL_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP2_MANUAL_GPIO_Port, PUMP2_MANUAL_Pin, GPIO_PIN_RESET);
}

void PUMP2_CHECK_LED_ON(void){
	HAL_GPIO_WritePin(PUMP2_CHECK_GPIO_Port, PUMP2_CHECK_Pin, GPIO_PIN_RESET);
}
void PUMP2_CHECK_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP2_CHECK_GPIO_Port, PUMP2_CHECK_Pin, GPIO_PIN_SET);
}

void PUMP2_PS_LED_ON(void){
	HAL_GPIO_WritePin(PUMP2_PS_GPIO_Port, PUMP2_PS_Pin, GPIO_PIN_RESET);
}
void PUMP2_PS_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP2_PS_GPIO_Port, PUMP2_PS_Pin, GPIO_PIN_SET);
}

void PUMP3_AUTO_LED_ON(void){
	HAL_GPIO_WritePin(PUMP3_AUTO_GPIO_Port, PUMP3_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP3_AUTO_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP3_AUTO_GPIO_Port, PUMP3_AUTO_Pin, GPIO_PIN_RESET);
}

void PUMP3_STOP_LED_ON(void){
	HAL_GPIO_WritePin(PUMP3_STOP_GPIO_Port, PUMP3_STOP_Pin, GPIO_PIN_SET);
}
void PUMP3_STOP_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP3_STOP_GPIO_Port, PUMP3_STOP_Pin, GPIO_PIN_RESET);
}

void PUMP3_MANUAL_LED_ON(void){
	HAL_GPIO_WritePin(PUMP3_MANUAL_GPIO_Port, PUMP3_MANUAL_Pin, GPIO_PIN_SET);
}
void PUMP3_MANUAL_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP3_MANUAL_GPIO_Port, PUMP3_MANUAL_Pin, GPIO_PIN_RESET);
}

void PUMP3_CHECK_LED_ON(void){
	HAL_GPIO_WritePin(PUMP3_CHECK_GPIO_Port, PUMP3_CHECK_Pin, GPIO_PIN_RESET);
}
void PUMP3_CHECK_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP3_CHECK_GPIO_Port, PUMP3_CHECK_Pin, GPIO_PIN_SET);
}

void PUMP3_PS_LED_ON(void){
	HAL_GPIO_WritePin(PUMP3_PS_GPIO_Port, PUMP3_PS_Pin, GPIO_PIN_RESET);
}
void PUMP3_PS_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP3_PS_GPIO_Port, PUMP3_PS_Pin, GPIO_PIN_SET);
}

void PUMP4_AUTO_LED_ON(void){
	HAL_GPIO_WritePin(PUMP4_AUTO_GPIO_Port, PUMP4_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP4_AUTO_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP4_AUTO_GPIO_Port, PUMP4_AUTO_Pin, GPIO_PIN_RESET);
}

void PUMP4_STOP_LED_ON(void){
	HAL_GPIO_WritePin(PUMP4_STOP_GPIO_Port, PUMP4_STOP_Pin, GPIO_PIN_SET);
}
void PUMP4_STOP_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP4_STOP_GPIO_Port, PUMP4_STOP_Pin, GPIO_PIN_RESET);
}

void PUMP4_MANUAL_LED_ON(void){
	HAL_GPIO_WritePin(PUMP4_MANUAL_GPIO_Port, PUMP4_MANUAL_Pin, GPIO_PIN_SET);
}
void PUMP4_MANUAL_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP4_MANUAL_GPIO_Port, PUMP4_MANUAL_Pin, GPIO_PIN_RESET);
}

void PUMP4_CHECK_LED_ON(void){
	HAL_GPIO_WritePin(PUMP4_CHECK_GPIO_Port, PUMP4_CHECK_Pin, GPIO_PIN_RESET);
}
void PUMP4_CHECK_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP4_CHECK_GPIO_Port, PUMP4_CHECK_Pin, GPIO_PIN_SET);
}

void PUMP4_PS_LED_ON(void){
	HAL_GPIO_WritePin(PUMP4_PS_GPIO_Port, PUMP4_PS_Pin, GPIO_PIN_RESET);
}
void PUMP4_PS_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP4_PS_GPIO_Port, PUMP4_PS_Pin, GPIO_PIN_SET);
}

void PUMP5_AUTO_LED_ON(void){
	HAL_GPIO_WritePin(PUMP5_AUTO_GPIO_Port, PUMP5_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP5_AUTO_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP5_AUTO_GPIO_Port, PUMP5_AUTO_Pin, GPIO_PIN_RESET);
}

void PUMP5_STOP_LED_ON(void){
	HAL_GPIO_WritePin(PUMP5_STOP_GPIO_Port, PUMP5_STOP_Pin, GPIO_PIN_SET);
}
void PUMP5_STOP_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP5_STOP_GPIO_Port, PUMP5_STOP_Pin, GPIO_PIN_RESET);
}

void PUMP5_MANUAL_LED_ON(void){
	HAL_GPIO_WritePin(PUMP5_MANUAL_GPIO_Port, PUMP5_MANUAL_Pin, GPIO_PIN_SET);
}
void PUMP5_MANUAL_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP5_MANUAL_GPIO_Port, PUMP5_MANUAL_Pin, GPIO_PIN_RESET);
}

void PUMP5_CHECK_LED_ON(void){
	HAL_GPIO_WritePin(PUMP5_CHECK_GPIO_Port, PUMP5_CHECK_Pin, GPIO_PIN_RESET);
}
void PUMP5_CHECK_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP5_CHECK_GPIO_Port, PUMP5_CHECK_Pin, GPIO_PIN_SET);
}

void PUMP5_PS_LED_ON(void){
	HAL_GPIO_WritePin(PUMP5_PS_GPIO_Port, PUMP5_PS_Pin, GPIO_PIN_RESET);
}
void PUMP5_PS_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP5_PS_GPIO_Port, PUMP5_PS_Pin, GPIO_PIN_SET);
}

void PUMP6_AUTO_LED_ON(void){
	HAL_GPIO_WritePin(PUMP6_AUTO_GPIO_Port, PUMP6_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP6_AUTO_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP6_AUTO_GPIO_Port, PUMP6_AUTO_Pin, GPIO_PIN_RESET);
}

void PUMP6_STOP_LED_ON(void){
	HAL_GPIO_WritePin(PUMP6_STOP_GPIO_Port, PUMP6_STOP_Pin, GPIO_PIN_SET);
}
void PUMP6_STOP_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP6_STOP_GPIO_Port, PUMP6_STOP_Pin, GPIO_PIN_RESET);
}

void PUMP6_MANUAL_LED_ON(void){
	HAL_GPIO_WritePin(PUMP6_MANUAL_GPIO_Port, PUMP6_MANUAL_Pin, GPIO_PIN_SET);
}
void PUMP6_MANUAL_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP6_MANUAL_GPIO_Port, PUMP6_MANUAL_Pin, GPIO_PIN_RESET);
}

void PUMP6_CHECK_LED_ON(void){
	HAL_GPIO_WritePin(PUMP6_CHECK_GPIO_Port, PUMP6_CHECK_Pin, GPIO_PIN_RESET);
}
void PUMP6_CHECK_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP6_CHECK_GPIO_Port, PUMP6_CHECK_Pin, GPIO_PIN_SET);
}

void PUMP6_PS_LED_ON(void){
	HAL_GPIO_WritePin(PUMP6_PS_GPIO_Port, PUMP6_PS_Pin, GPIO_PIN_RESET);
}
void PUMP6_PS_LED_OFF(void){
	HAL_GPIO_WritePin(PUMP6_PS_GPIO_Port, PUMP6_PS_Pin, GPIO_PIN_SET);
}

void HANJUN_LED_ON(void){
	HAL_GPIO_WritePin(HANJUN_LED_GPIO_Port, HANJUN_LED_Pin, GPIO_PIN_RESET);
}
void HANJUN_LED_OFF(void){
	HAL_GPIO_WritePin(HANJUN_LED_GPIO_Port, HANJUN_LED_Pin, GPIO_PIN_SET);
}

void BALJUN_LED_ON(void){
	HAL_GPIO_WritePin(BALJUN_LED_GPIO_Port, BALJUN_LED_Pin, GPIO_PIN_RESET);
}
void BALJUN_LED_OFF(void){
	HAL_GPIO_WritePin(BALJUN_LED_GPIO_Port, BALJUN_LED_Pin, GPIO_PIN_SET);
}

void SW_LOCK_ON_LED_ON(void){
	HAL_GPIO_WritePin(SW_LOCK_OFF_GPIO_Port, SW_LOCK_OFF_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(SW_LOCK_ON_GPIO_Port, SW_LOCK_ON_Pin, GPIO_PIN_RESET);
}
void SW_LOCK_ON_LED_OFF(void){
	HAL_GPIO_WritePin(SW_LOCK_OFF_GPIO_Port, SW_LOCK_OFF_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(SW_LOCK_ON_GPIO_Port, SW_LOCK_ON_Pin, GPIO_PIN_SET);
}

void SW_LOCK_OFF_LED_ON(void){
	HAL_GPIO_WritePin(SW_LOCK_OFF_GPIO_Port, SW_LOCK_OFF_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(SW_LOCK_ON_GPIO_Port, SW_LOCK_ON_Pin, GPIO_PIN_SET);
}
void SW_LOCK_OFF_LED_OFF(void){
	HAL_GPIO_WritePin(SW_LOCK_OFF_GPIO_Port, SW_LOCK_OFF_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(SW_LOCK_ON_GPIO_Port, SW_LOCK_ON_Pin, GPIO_PIN_SET);
}

void LED_Test(void){

	PUMP1_AUTO_LED_OFF();
	PUMP1_STOP_LED_OFF();
	PUMP1_MANUAL_LED_OFF();
	PUMP1_CHECK_LED_OFF();
	PUMP1_PS_LED_OFF();

	PUMP2_AUTO_LED_OFF();
	PUMP2_STOP_LED_OFF();
	PUMP2_MANUAL_LED_OFF();
	PUMP2_CHECK_LED_OFF();
	PUMP2_PS_LED_OFF();

	PUMP3_AUTO_LED_OFF();
	PUMP3_STOP_LED_OFF();
	PUMP3_MANUAL_LED_OFF();
	PUMP3_CHECK_LED_OFF();
	PUMP3_PS_LED_OFF();

	PUMP4_AUTO_LED_OFF();
	PUMP4_STOP_LED_OFF();
	PUMP4_MANUAL_LED_OFF();
	PUMP4_CHECK_LED_OFF();
	PUMP4_PS_LED_OFF();

	PUMP5_AUTO_LED_OFF();
	PUMP5_STOP_LED_OFF();
	PUMP5_MANUAL_LED_OFF();
	PUMP5_CHECK_LED_OFF();
	PUMP5_PS_LED_OFF();

	PUMP6_AUTO_LED_OFF();
	PUMP6_STOP_LED_OFF();
	PUMP6_MANUAL_LED_OFF();
	PUMP6_CHECK_LED_OFF();
	PUMP6_PS_LED_OFF();

	HANJUN_LED_OFF();
	BALJUN_LED_OFF();

	SW_LOCK_ON_LED_OFF();
	SW_LOCK_OFF_LED_OFF();

	HAL_Delay(100);

	PUMP1_AUTO_LED_ON();
	PUMP1_STOP_LED_ON();
	PUMP1_MANUAL_LED_ON();
	PUMP1_CHECK_LED_ON();
	PUMP1_PS_LED_ON();

	PUMP2_AUTO_LED_ON();
	PUMP2_STOP_LED_ON();
	PUMP2_MANUAL_LED_ON();
	PUMP2_CHECK_LED_ON();
	PUMP2_PS_LED_ON();

	PUMP3_AUTO_LED_ON();
	PUMP3_STOP_LED_ON();
	PUMP3_MANUAL_LED_ON();
	PUMP3_CHECK_LED_ON();
	PUMP3_PS_LED_ON();

	PUMP4_AUTO_LED_ON();
	PUMP4_STOP_LED_ON();
	PUMP4_MANUAL_LED_ON();
	PUMP4_CHECK_LED_ON();
	PUMP4_PS_LED_ON();

	PUMP5_AUTO_LED_ON();
	PUMP5_STOP_LED_ON();
	PUMP5_MANUAL_LED_ON();
	PUMP5_CHECK_LED_ON();
	PUMP5_PS_LED_ON();

	PUMP6_AUTO_LED_ON();
	PUMP6_STOP_LED_ON();
	PUMP6_MANUAL_LED_ON();
	PUMP6_CHECK_LED_ON();
	PUMP6_PS_LED_ON();

	HANJUN_LED_ON();
	BALJUN_LED_ON();

	SW_LOCK_ON_LED_ON();

	HAL_Delay(200);

	SW_LOCK_OFF_LED_ON();

	HAL_Delay(200);


	PUMP1_AUTO_LED_OFF();
	PUMP1_STOP_LED_OFF();
	PUMP1_MANUAL_LED_OFF();
	PUMP1_CHECK_LED_OFF();
	PUMP1_PS_LED_OFF();

	PUMP2_AUTO_LED_OFF();
	PUMP2_STOP_LED_OFF();
	PUMP2_MANUAL_LED_OFF();
	PUMP2_CHECK_LED_OFF();
	PUMP2_PS_LED_OFF();

	PUMP3_AUTO_LED_OFF();
	PUMP3_STOP_LED_OFF();
	PUMP3_MANUAL_LED_OFF();
	PUMP3_CHECK_LED_OFF();
	PUMP3_PS_LED_OFF();

	PUMP4_AUTO_LED_OFF();
	PUMP4_STOP_LED_OFF();
	PUMP4_MANUAL_LED_OFF();
	PUMP4_CHECK_LED_OFF();
	PUMP4_PS_LED_OFF();

	PUMP5_AUTO_LED_OFF();
	PUMP5_STOP_LED_OFF();
	PUMP5_MANUAL_LED_OFF();
	PUMP5_CHECK_LED_OFF();
	PUMP5_PS_LED_OFF();

	PUMP6_AUTO_LED_OFF();
	PUMP6_STOP_LED_OFF();
	PUMP6_MANUAL_LED_OFF();
	PUMP6_CHECK_LED_OFF();
	PUMP6_PS_LED_OFF();

	HANJUN_LED_OFF();
	BALJUN_LED_OFF();

	SW_LOCK_ON_LED_OFF();
	SW_LOCK_OFF_LED_OFF();

	for(int i=0 ; i<6;i++){
		Mode_PUMP_SW_AUTO[i]=0;
		Mode_PUMP_SW_STOP[i]=1;
		Mode_PUMP_SW_MAN[i]=0;
		Mode_PUMP_CHECK[i]=0;
		Mode_PUMP_PS[i]=0;
	}

	Mode_HANJUN = 0;
	Mode_BALJUN = 0;
	Mode_LOCK = 1;

	ModeToLED();

}


void Check_Sw_Single(uint8_t Number){

	uint8_t Read_SW_Key_Tmp[4];

	if( HAL_GPIO_ReadPin(ROW0_GPIO_Port, ROW0_Pin) == GPIO_PIN_SET){
		Read_SW_Key_Tmp[0] = 1;
	}
	else{
		Read_SW_Key_Tmp[0] = 0;
	}
	if( HAL_GPIO_ReadPin(ROW1_GPIO_Port, ROW1_Pin) == GPIO_PIN_SET){
		Read_SW_Key_Tmp[1] = 1;
	}
	else{
		Read_SW_Key_Tmp[1] = 0;
	}
	if( HAL_GPIO_ReadPin(ROW2_GPIO_Port, ROW2_Pin) == GPIO_PIN_SET){
		Read_SW_Key_Tmp[2] = 1;
	}
	else{
		Read_SW_Key_Tmp[2] = 0;
	}
	if( HAL_GPIO_ReadPin(ROW3_GPIO_Port, ROW3_Pin) == GPIO_PIN_SET){
		Read_SW_Key_Tmp[3] = 1;
	}
	else{
		Read_SW_Key_Tmp[3] = 0;
	}

	/*
	for(int j=0;j<4; j++){
		if(Read_SW_Key_Tmp[j] ==1){
			Key_input_Save[j*5 + Number][Save_Num - 1] = 1;
		}
		else{
			Key_input_Save[j*5 + Number][Save_Num - 1] = 0;
		}
	}
	*/

	for(int j=0;j<4; j++){
		if(Read_SW_Key_Tmp[j] ==1){
			Key_input_Save_tmp[j*5 + Number][Save_Num - 1] = 1;
		}
		else{
			Key_input_Save_tmp[j*5 + Number][Save_Num - 1] = 0;
		}
	}



	if(Number > 3){
		Set_SW_Columm(0);
	}
	else{
		Set_SW_Columm(Number + 1);
	}


}

void Set_SW_Columm(uint8_t Number){

	if(Number ==0){
		HAL_GPIO_WritePin(COLUMN0_GPIO_Port, COLUMN0_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(COLUMN1_GPIO_Port, COLUMN1_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN2_GPIO_Port, COLUMN2_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN3_GPIO_Port, COLUMN3_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN4_GPIO_Port, COLUMN4_Pin, GPIO_PIN_RESET);
	}
	else if(Number == 1){
		HAL_GPIO_WritePin(COLUMN0_GPIO_Port, COLUMN0_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN1_GPIO_Port, COLUMN1_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(COLUMN2_GPIO_Port, COLUMN2_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN3_GPIO_Port, COLUMN3_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN4_GPIO_Port, COLUMN4_Pin, GPIO_PIN_RESET);
	}
	else if(Number == 2){
		HAL_GPIO_WritePin(COLUMN0_GPIO_Port, COLUMN0_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN1_GPIO_Port, COLUMN1_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN2_GPIO_Port, COLUMN2_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(COLUMN3_GPIO_Port, COLUMN3_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN4_GPIO_Port, COLUMN4_Pin, GPIO_PIN_RESET);
	}
	else if(Number == 3){
		HAL_GPIO_WritePin(COLUMN0_GPIO_Port, COLUMN0_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN1_GPIO_Port, COLUMN1_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN2_GPIO_Port, COLUMN2_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN3_GPIO_Port, COLUMN3_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(COLUMN4_GPIO_Port, COLUMN4_Pin, GPIO_PIN_RESET);
	}
	else if(Number == 4){
		HAL_GPIO_WritePin(COLUMN0_GPIO_Port, COLUMN0_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN1_GPIO_Port, COLUMN1_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN2_GPIO_Port, COLUMN2_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN3_GPIO_Port, COLUMN3_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COLUMN4_GPIO_Port, COLUMN4_Pin, GPIO_PIN_SET);
	}
}

void Read_Key(uint8_t Number){
		Check_Sw_Single(Number);
	  if(Single_Key_Count == 4){
		  Single_Key_Count = 0;

		  for(int i=0; i<20; i++){
			  Key_input_Save[i][Save_Num -1] =  Key_input_Save_tmp[i][Save_Num -1];
		  }

		  for(int i=0; i<6; i++){
			  Key_input_Save[0+(3*i)][Save_Num -1] =  Key_input_Save_tmp[2+(3*i)][Save_Num -1];
			  Key_input_Save[2+(3*i)][Save_Num -1] =  Key_input_Save_tmp[0+(3*i)][Save_Num -1];
		  }

		  for(int i=0; i< 20; i++){
			  for(int j=0; j<(Save_Num -1); j++){
				  Key_input_Save[i][j] = Key_input_Save[i][j+1];
			  }
		  }

		  for(int i=0; i<20 ; i++){
			  Pre_Key_input[i] = Key_input[i];
			  Key_input_Sum[i] = 0;
			  for(int j=0; j<Save_Num; j++){
				  Key_input_Sum[i] += Key_input_Save[i][j];
			  }

			  if(Key_input_Sum[i] > (Save_Num/2)){
				  Key_input[i] = 1;
			  }
			  else{
				  Key_input[i] = 0;
			  }
			  if((Pre_Key_input[i] == 0)&(Key_input[i] == 1)){
				  Key_Run_Check(i);
				  Key_Changed = Key_Changed_Wate;
			  }
		  }
	  }
	  else{
		  Single_Key_Count++;
	  }
}


void LedToMode(void){

	Mode_PUMP_SW_AUTO[0] = LED_State[0];//-> PUMP1_AUTO
	Mode_PUMP_SW_STOP[0] = LED_State[1];//-> PUMP1_STOP
	Mode_PUMP_SW_MAN[0] = LED_State[2];//-> PUMP1_MANUAL
	Mode_PUMP_CHECK[0] = LED_State[3];//-> PUMP1_CHECK
	Mode_PUMP_PS[0] = LED_State[4];//-> PUMP1_PS

	Mode_PUMP_SW_AUTO[1] = LED_State[5];//-> PUMP2_AUTO
	Mode_PUMP_SW_STOP[1] = LED_State[6];//-> PUMP2_STOP
	Mode_PUMP_SW_MAN[1] = LED_State[7];//-> PUMP2_MANUAL
	Mode_PUMP_CHECK[1] = LED_State[8];//-> PUMP2_CHECK
	Mode_PUMP_PS[1] = LED_State[9];//-> PUMP2_PS

	Mode_PUMP_SW_AUTO[2] = LED_State[10];//-> PUMP3_AUTO
	Mode_PUMP_SW_STOP[2] = LED_State[11];//-> PUMP3_STOP
	Mode_PUMP_SW_MAN[2] = LED_State[12];//-> PUMP3_MANUAL
	Mode_PUMP_CHECK[2] = LED_State[13];//-> PUMP3_CHECK
	Mode_PUMP_PS[2] = LED_State[14];//-> PUMP3_PS

	Mode_PUMP_SW_AUTO[3] = LED_State[15];//-> PUMP4_AUTO
	Mode_PUMP_SW_STOP[3] = LED_State[16];//-> PUMP4_STOP
	Mode_PUMP_SW_MAN[3] = LED_State[17];//-> PUMP4_MANUAL
	Mode_PUMP_CHECK[3] = LED_State[18];//-> PUMP4_CHECK
	Mode_PUMP_PS[3] = LED_State[19];//-> PUMP4_PS

	Mode_PUMP_SW_AUTO[4] = LED_State[20];//-> PUMP5_AUTO
	Mode_PUMP_SW_STOP[4] = LED_State[21];//-> PUMP5_STOP
	Mode_PUMP_SW_MAN[4] = LED_State[22];//-> PUMP5_MANUAL
	Mode_PUMP_CHECK[4] = LED_State[23];//-> PUMP5_CHECK
	Mode_PUMP_PS[4] = LED_State[24];//-> PUMP5_PS

	Mode_PUMP_SW_AUTO[5] = LED_State[25];//-> PUMP6_AUTO
	Mode_PUMP_SW_STOP[5] = LED_State[26];//-> PUMP6_STOP
	Mode_PUMP_SW_MAN[5] = LED_State[27];//-> PUMP6_MANUAL
	Mode_PUMP_CHECK[5] = LED_State[28];//-> PUMP6_CHECK
	Mode_PUMP_PS[5] = LED_State[29];//-> PUMP6_PS

	Mode_HANJUN = LED_State[30];//-> HANJUN
	Mode_BALJUN = LED_State[31];//-> BALJUN

	if((LED_State[32] == 1)&(LED_State[33] == 0)){
		Mode_LOCK = 1;
	}
	else if((LED_State[32] == 0)&(LED_State[33] == 1)){
		Mode_LOCK = 0;
	}
}

void ModeToLED(void){

	LED_State[0] = Mode_PUMP_SW_AUTO[0];//-> PUMP1_AUTO
	LED_State[1] = Mode_PUMP_SW_STOP[0];//-> PUMP1_STOP
	LED_State[2] = Mode_PUMP_SW_MAN[0];//-> PUMP1_MANUAL
	LED_State[3] = Mode_PUMP_CHECK[0];//-> PUMP1_CHECK
	LED_State[4] = Mode_PUMP_PS[0];//-> PUMP1_PS

	LED_State[5] = Mode_PUMP_SW_AUTO[1];//-> PUMP2_AUTO
	LED_State[6] = Mode_PUMP_SW_STOP[1];//-> PUMP2_STOP
	LED_State[7] = Mode_PUMP_SW_MAN[1];//-> PUMP2_MANUAL
	LED_State[8] = Mode_PUMP_CHECK[1];//-> PUMP2_CHECK
	LED_State[9] = Mode_PUMP_PS[1];//-> PUMP2_PS

	LED_State[10] = Mode_PUMP_SW_AUTO[2];//-> PUMP3_AUTO
	LED_State[11] = Mode_PUMP_SW_STOP[2];//-> PUMP3_STOP
	LED_State[12] = Mode_PUMP_SW_MAN[2];//-> PUMP3_MANUAL
	LED_State[13] = Mode_PUMP_CHECK[2];//-> PUMP3_CHECK
	LED_State[14] = Mode_PUMP_PS[2];//-> PUMP3_PS

	LED_State[15] = Mode_PUMP_SW_AUTO[3];//-> PUMP4_AUTO
	LED_State[16] = Mode_PUMP_SW_STOP[3];//-> PUMP4_STOP
	LED_State[17] = Mode_PUMP_SW_MAN[3];//-> PUMP4_MANUAL
	LED_State[18] = Mode_PUMP_CHECK[3];//-> PUMP4_CHECK
	LED_State[19] = Mode_PUMP_PS[3];//-> PUMP4_PS

	LED_State[20] = Mode_PUMP_SW_AUTO[4];//-> PUMP5_AUTO
	LED_State[21] = Mode_PUMP_SW_STOP[4];//-> PUMP5_STOP
	LED_State[22] = Mode_PUMP_SW_MAN[4];//-> PUMP5_MANUAL
	LED_State[23] = Mode_PUMP_CHECK[4];//-> PUMP5_CHECK
	LED_State[24] = Mode_PUMP_PS[4];//-> PUMP5_PS

	LED_State[25] = Mode_PUMP_SW_AUTO[5];//-> PUMP6_AUTO
	LED_State[26] = Mode_PUMP_SW_STOP[5];//-> PUMP6_STOP
	LED_State[27] = Mode_PUMP_SW_MAN[5];//-> PUMP6_MANUAL
	LED_State[28] = Mode_PUMP_CHECK[5];//-> PUMP6_CHECK
	LED_State[29] = Mode_PUMP_PS[5];//-> PUMP6_PS

	LED_State[30] = Mode_HANJUN;//-> HANJUN
	LED_State[31] = Mode_BALJUN;//-> BALJUN

	if(Mode_LOCK == 1){
		LED_State[32] = 1;
		LED_State[33] = 0;
	}
	else if(Mode_LOCK == 0){
		LED_State[32] = 0;
		LED_State[33] = 1;
	}
}

void All_LED_ON(void){

  if(LED_State[0]  == 1){
    PUMP1_AUTO_LED_ON();}
  else{
    PUMP1_AUTO_LED_OFF();}

   if(LED_State[1]  == 1){
    PUMP1_STOP_LED_ON();}
  else{
    PUMP1_STOP_LED_OFF();}

   if(LED_State[2]  == 1){
    PUMP1_MANUAL_LED_ON();}
  else{
    PUMP1_MANUAL_LED_OFF();}

   if(LED_State[3]  == 1){
    PUMP1_CHECK_LED_ON();}
  else{
    PUMP1_CHECK_LED_OFF();}

   if(LED_State[4]  == 1){
    PUMP1_PS_LED_ON();}
  else{
    PUMP1_PS_LED_OFF();}

  if(LED_State[5]  == 1){
    PUMP2_AUTO_LED_ON();}
  else{
    PUMP2_AUTO_LED_OFF();}

   if(LED_State[6]  == 1){
    PUMP2_STOP_LED_ON();}
  else{
    PUMP2_STOP_LED_OFF();}

   if(LED_State[7]  == 1){
    PUMP2_MANUAL_LED_ON();}
  else{
    PUMP2_MANUAL_LED_OFF();}

   if(LED_State[8]  == 1){
    PUMP2_CHECK_LED_ON();}
  else{
    PUMP2_CHECK_LED_OFF();}

   if(LED_State[9]  == 1){
    PUMP2_PS_LED_ON();}
  else{
    PUMP2_PS_LED_OFF();}

  if(LED_State[10]  == 1){
    PUMP3_AUTO_LED_ON();}
  else{
    PUMP3_AUTO_LED_OFF();}

   if(LED_State[11]  == 1){
    PUMP3_STOP_LED_ON();}
  else{
    PUMP3_STOP_LED_OFF();}

   if(LED_State[12]  == 1){
    PUMP3_MANUAL_LED_ON();}
  else{
    PUMP3_MANUAL_LED_OFF();}

   if(LED_State[13]  == 1){
    PUMP3_CHECK_LED_ON();}
  else{
    PUMP3_CHECK_LED_OFF();}

   if(LED_State[14]  == 1){
    PUMP3_PS_LED_ON();}
  else{
    PUMP3_PS_LED_OFF();}

  if(LED_State[15]  == 1){
    PUMP4_AUTO_LED_ON();}
  else{
    PUMP4_AUTO_LED_OFF();}

   if(LED_State[16]  == 1){
    PUMP4_STOP_LED_ON();}
  else{
    PUMP4_STOP_LED_OFF();}

   if(LED_State[17]  == 1){
    PUMP4_MANUAL_LED_ON();}
  else{
    PUMP4_MANUAL_LED_OFF();}

   if(LED_State[18]  == 1){
    PUMP4_CHECK_LED_ON();}
  else{
    PUMP4_CHECK_LED_OFF();}

   if(LED_State[19]  == 1){
    PUMP4_PS_LED_ON();}
  else{
    PUMP4_PS_LED_OFF();}

  if(LED_State[20]  == 1){
    PUMP5_AUTO_LED_ON();}
  else{
    PUMP5_AUTO_LED_OFF();}

   if(LED_State[21]  == 1){
    PUMP5_STOP_LED_ON();}
  else{
    PUMP5_STOP_LED_OFF();}

   if(LED_State[22]  == 1){
    PUMP5_MANUAL_LED_ON();}
  else{
    PUMP5_MANUAL_LED_OFF();}

   if(LED_State[23]  == 1){
    PUMP5_CHECK_LED_ON();}
  else{
    PUMP5_CHECK_LED_OFF();}

   if(LED_State[24]  == 1){
    PUMP5_PS_LED_ON();}
  else{
    PUMP5_PS_LED_OFF();}

  if(LED_State[25]  == 1){
    PUMP6_AUTO_LED_ON();}
  else{
    PUMP6_AUTO_LED_OFF();}

   if(LED_State[26]  == 1){
    PUMP6_STOP_LED_ON();}
  else{
    PUMP6_STOP_LED_OFF();}

   if(LED_State[27]  == 1){
    PUMP6_MANUAL_LED_ON();}
  else{
    PUMP6_MANUAL_LED_OFF();}

   if(LED_State[28]  == 1){
    PUMP6_CHECK_LED_ON();}
  else{
    PUMP6_CHECK_LED_OFF();}

   if(LED_State[29]  == 1){
    PUMP6_PS_LED_ON();}
  else{
    PUMP6_PS_LED_OFF();}

  if(LED_State[30]  == 1){
    HANJUN_LED_ON();}
  else{
    HANJUN_LED_OFF();}

   if(LED_State[31]  == 1){
    BALJUN_LED_ON();}
  else{
    BALJUN_LED_OFF();}


   if(Mode_LOCK == 1){
	   SW_LOCK_OFF_LED_ON();
   }
   else if(Mode_LOCK == 0){
	   SW_LOCK_ON_LED_ON();
   }
}

void All_LED_OFF(void){

  //PUMP1_AUTO_LED_OFF();
  PUMP1_STOP_LED_OFF();
  PUMP1_MANUAL_LED_OFF();
  //PUMP1_CHECK_LED_OFF();
  //PUMP1_PS_LED_OFF();

  //PUMP2_AUTO_LED_OFF();
  PUMP2_STOP_LED_OFF();
  PUMP2_MANUAL_LED_OFF();
  //PUMP2_CHECK_LED_OFF();
  //PUMP2_PS_LED_OFF();

  //PUMP3_AUTO_LED_OFF();
  PUMP3_STOP_LED_OFF();
  PUMP3_MANUAL_LED_OFF();
  //PUMP3_CHECK_LED_OFF();
  //PUMP3_PS_LED_OFF();

  //PUMP4_AUTO_LED_OFF();
  PUMP4_STOP_LED_OFF();
  PUMP4_MANUAL_LED_OFF();
  //PUMP4_CHECK_LED_OFF();
  //PUMP4_PS_LED_OFF();

  //PUMP5_AUTO_LED_OFF();
  PUMP5_STOP_LED_OFF();
  PUMP5_MANUAL_LED_OFF();
  //PUMP5_CHECK_LED_OFF();
  //PUMP5_PS_LED_OFF();

  //PUMP6_AUTO_LED_OFF();
  PUMP6_STOP_LED_OFF();
  PUMP6_MANUAL_LED_OFF();
  //PUMP6_CHECK_LED_OFF();
  //PUMP6_PS_LED_OFF();

  //HANJUN_LED_OFF();
  //BALJUN_LED_OFF();

  //SW_LOCK_ON_LED_OFF();
  if(Mode_LOCK == 0){
	  SW_LOCK_OFF_LED_OFF();
  }
  else if(Mode_LOCK == 1){

  }
}

void Read_Pump_Dip(void){

  if(HAL_GPIO_ReadPin(PUMP1_DIP1_GPIO_Port , PUMP1_DIP1_Pin ) == GPIO_PIN_RESET){
    Pump_Dip[0] = 1;
  }
  else{
    Pump_Dip[0] = 0;
  }

  if(HAL_GPIO_ReadPin(PUMP2_DIP2_GPIO_Port , PUMP2_DIP2_Pin ) == GPIO_PIN_RESET){
    Pump_Dip[1] = 1;
  }
  else{
    Pump_Dip[1] = 0;
  }

  if(HAL_GPIO_ReadPin(PUMP3_DIP3_GPIO_Port , PUMP3_DIP3_Pin ) == GPIO_PIN_RESET){
    Pump_Dip[2] = 1;
  }
  else{
    Pump_Dip[2] = 0;
  }

  if(HAL_GPIO_ReadPin(PUMP4_DIP4_GPIO_Port , PUMP4_DIP4_Pin ) == GPIO_PIN_RESET){
    Pump_Dip[3] = 1;
  }
  else{
    Pump_Dip[3] = 0;
  }

  if(HAL_GPIO_ReadPin(PUMP5_DIP5_GPIO_Port , PUMP5_DIP5_Pin ) == GPIO_PIN_RESET){
    Pump_Dip[4] = 1;
  }
  else{
    Pump_Dip[4] = 0;
  }

  if(HAL_GPIO_ReadPin(PUMP6_DIP6_GPIO_Port , PUMP6_DIP6_Pin ) == GPIO_PIN_RESET){
       Pump_Dip[5] = 1;
  }
  else{
    Pump_Dip[5] = 0;
  }
}


void SW_Com(void){

  // CRC 체크
  uint8_t SUB_Uart_crc = 0;

  // 전송할 중계기 정보를 확인한다

  for(int i = 0; i <SUB_UART_buf_count_Save - 5 ; i++){
	  SUB_Uart_crc = SUB_Uart_crc ^ SUB_UART_RX_buf[i+2];
  }

  if(SUB_Uart_crc == SUB_UART_RX_buf[SUB_UART_buf_count_Save - 3]){
	  if(SUB_UART_RX_buf[2] == 0x53){		//Switch S ,83 , 0x53 , Sender
		  if(SUB_UART_RX_buf[4] == 0x4D){		//MCC S ,77 , 0x4D , Recipient
			  if(SUB_UART_RX_buf[5] == MCC_Address){
				if(SUB_UART_RX_buf[3] == 0x51){		//information request Q ,81 , 0x51 , Recipient
					SUB_Com_SW_Q();
					if(Key_Changed > 0){
						Key_Changed--;
					}
				}
				else if(SUB_UART_RX_buf[3] == 0x53){		// Set S ,83 , 0x53
					HAL_GPIO_TogglePin(ERR_LED_GPIO_Port, ERR_LED_Pin);
					if(Key_Changed == 0){
						SUB_Com_SW_S();
					}
					else{

					}

				}
				else if(SUB_UART_RX_buf[3] == 0x56){		// Version V , 0x56
					SUB_Com_SW_V();
				}

			  }
		  }
	  }
  }

}

void SUB_Com_SW_Q(void){

	uint8_t Uart_crc;

    SUB_UART_TX_buf[0] = 0x53;    //S
    SUB_UART_TX_buf[1] = 0x54;    //T
    SUB_UART_TX_buf[2] = 0x4D;    //M
    SUB_UART_TX_buf[3] = 0x52;    //R
    SUB_UART_TX_buf[4] = MCC_Address;    //address
    SUB_UART_TX_buf[5] = SW_Version;    //version 10 -> 1.0
    SUB_UART_TX_buf[6] = 0x00;    //LED정보 1 ~8
    SUB_UART_TX_buf[7] = 0x00;    //LED정보 9 ~16
    SUB_UART_TX_buf[8] = 0x00;    //LED정보 17 ~24
    SUB_UART_TX_buf[9] = 0x00;    //LED정보 25 ~32
    SUB_UART_TX_buf[10] = 0x00;   //LED정보 33 ~40
    SUB_UART_TX_buf[11] = 0x00;   //Dip sw정보 1 ~8
    SUB_UART_TX_buf[12] = 0x00;   //dummy1
    SUB_UART_TX_buf[13] = 0x00;   //dummy2
    SUB_UART_TX_buf[14] = 0x00;   //CRC
    SUB_UART_TX_buf[15] = 0x45;   //E
    SUB_UART_TX_buf[16] = 0x44;   //D

    SUB_UART_TX_buf[6] = ((LED_State[0] & 0x01) << 7)|((LED_State[1] & 0x01) << 6)|((LED_State[2] & 0x01) << 5)|((LED_State[3] & 0x01) << 4)|
                      ((LED_State[4] & 0x01) << 3)|((LED_State[5] & 0x01) << 2)|((LED_State[6] & 0x01) << 1)|((LED_State[7] & 0x01) << 0);
    SUB_UART_TX_buf[7] = ((LED_State[8] & 0x01) << 7)|((LED_State[9] & 0x01) << 6)|((LED_State[10] & 0x01) << 5)|((LED_State[11] & 0x01) << 4)|
                      ((LED_State[12] & 0x01) << 3)|((LED_State[13] & 0x01) << 2)|((LED_State[14] & 0x01) << 1)|((LED_State[15] & 0x01) << 0);
    SUB_UART_TX_buf[8] = ((LED_State[16] & 0x01) << 7)|((LED_State[17] & 0x01) << 6)|((LED_State[18] & 0x01) << 5)|((LED_State[19] & 0x01) << 4)|
                      ((LED_State[20] & 0x01) << 3)|((LED_State[21] & 0x01) << 2)|((LED_State[22] & 0x01) << 1)|((LED_State[23] & 0x01) << 0);
    SUB_UART_TX_buf[9] = ((LED_State[24] & 0x01) << 7)|((LED_State[25] & 0x01) << 6)|((LED_State[26] & 0x01) << 5)|((LED_State[27] & 0x01) << 4)|
                      ((LED_State[28] & 0x01) << 3)|((LED_State[29] & 0x01) << 2)|((LED_State[30] & 0x01) << 1)|((LED_State[31] & 0x01) << 0);
    SUB_UART_TX_buf[10] = ((LED_State[32] & 0x01) << 7)|((LED_State[33] & 0x01) << 6)|((LED_State[34] & 0x01) << 5);
    SUB_UART_TX_buf[11] = (((Pump_Dip[0]) & 0x01)<< 0)|(((Pump_Dip[1]) & 0x01)<< 1)|(((Pump_Dip[2]) & 0x01)<< 2)|
                      (((Pump_Dip[3]) & 0x01)<< 3)|(((Pump_Dip[4]) & 0x01)<< 4)|(((Pump_Dip[5]) & 0x01)<< 5);
    Uart_crc = 0;

    for(int i = 0; i <Sub_MCC_R_length - 5 ; i++){
      Uart_crc = Uart_crc ^ SUB_UART_TX_buf[i+2];
    }
    SUB_UART_TX_buf[Sub_MCC_R_length-3] = Uart_crc;

    HAL_GPIO_WritePin(UART3_DE_GPIO_Port , UART3_DE_Pin , GPIO_PIN_SET);
    HAL_GPIO_WritePin(UART3_RE_GPIO_Port , UART3_RE_Pin , GPIO_PIN_SET);

    HAL_Delay(1);

    if(HAL_UART_Transmit(&huart3, SUB_UART_TX_buf, Sub_MCC_R_length, 1000)!= HAL_OK)
        {
          Error_Handler();
        }

    HAL_Delay(1);

    HAL_GPIO_WritePin(UART3_DE_GPIO_Port , UART3_DE_Pin , GPIO_PIN_RESET);
    HAL_GPIO_WritePin(UART3_RE_GPIO_Port , UART3_RE_Pin , GPIO_PIN_RESET);

}

void SUB_Com_SW_S(void){

    LED_State[0] = (SUB_UART_RX_buf[6] >> 7) & 0x01 ;//-> PUMP1_AUTO
    LED_State[1] = (SUB_UART_RX_buf[6] >> 6) & 0x01 ;//-> PUMP1_STOP
    LED_State[2] = (SUB_UART_RX_buf[6] >> 5) & 0x01 ;//-> PUMP1_MANUAL
    LED_State[3] = (SUB_UART_RX_buf[6] >> 4) & 0x01 ;//-> PUMP1_CHECK
    LED_State[4] = (SUB_UART_RX_buf[6] >> 3) & 0x01 ;//-> PUMP1_PS

    LED_State[5] = (SUB_UART_RX_buf[6] >> 2) & 0x01 ;//-> PUMP2_AUTO
    LED_State[6] = (SUB_UART_RX_buf[6] >> 1) & 0x01 ;//-> PUMP2_STOP
    LED_State[7] = (SUB_UART_RX_buf[6] >> 0) & 0x01 ;//-> PUMP2_MANUAL
    LED_State[8] = (SUB_UART_RX_buf[7] >> 7) & 0x01 ;//-> PUMP2_CHECK
    LED_State[9] = (SUB_UART_RX_buf[7] >> 6) & 0x01 ;//-> PUMP2_PS

    LED_State[10] = (SUB_UART_RX_buf[7] >> 5) & 0x01 ;//-> PUMP3_AUTO
    LED_State[11] = (SUB_UART_RX_buf[7] >> 4) & 0x01 ;//-> PUMP3_STOP
    LED_State[12] = (SUB_UART_RX_buf[7] >> 3) & 0x01 ;//-> PUMP3_MANUAL
    LED_State[13] = (SUB_UART_RX_buf[7] >> 2) & 0x01 ;//-> PUMP3_CHECK
    LED_State[14] = (SUB_UART_RX_buf[7] >> 1) & 0x01 ;//-> PUMP3_PS

    LED_State[15] = (SUB_UART_RX_buf[7] >> 0) & 0x01 ;//-> PUMP4_AUTO
    LED_State[16] = (SUB_UART_RX_buf[8] >> 7) & 0x01 ;//-> PUMP4_STOP
    LED_State[17] = (SUB_UART_RX_buf[8] >> 6) & 0x01 ;//-> PUMP4_MANUAL
    LED_State[18] = (SUB_UART_RX_buf[8] >> 5) & 0x01 ;//-> PUMP4_CHECK
    LED_State[19] = (SUB_UART_RX_buf[8] >> 4) & 0x01 ;//-> PUMP4_PS

    LED_State[20] = (SUB_UART_RX_buf[8] >> 3) & 0x01 ;//-> PUMP5_AUTO
    LED_State[21] = (SUB_UART_RX_buf[8] >> 2) & 0x01 ;//-> PUMP5_STOP
    LED_State[22] = (SUB_UART_RX_buf[8] >> 1) & 0x01 ;//-> PUMP5_MANUAL
    LED_State[23] = (SUB_UART_RX_buf[8] >> 0) & 0x01 ;//-> PUMP5_CHECK
    LED_State[24] = (SUB_UART_RX_buf[9] >> 7) & 0x01 ;//-> PUMP5_PS

    LED_State[25] = (SUB_UART_RX_buf[9] >> 6) & 0x01 ;//-> PUMP6_AUTO
    LED_State[26] = (SUB_UART_RX_buf[9] >> 5) & 0x01 ;//-> PUMP6_STOP
    LED_State[27] = (SUB_UART_RX_buf[9] >> 4) & 0x01 ;//-> PUMP6_MANUAL
    LED_State[28] = (SUB_UART_RX_buf[9] >> 3) & 0x01 ;//-> PUMP6_CHECK
    LED_State[29] = (SUB_UART_RX_buf[9] >> 2) & 0x01 ;//-> PUMP6_PS

    LED_State[30] = (SUB_UART_RX_buf[9] >> 1) & 0x01 ;//-> HANJUN
    LED_State[31] = (SUB_UART_RX_buf[9] >> 0) & 0x01 ;//-> BALJUN
    LED_State[32] = (SUB_UART_RX_buf[10] >> 7) & 0x01 ;//-> SW_LOCK_ON
    LED_State[33] = (SUB_UART_RX_buf[10] >> 6) & 0x01 ;//-> SW_LOCK_OFF}


    LedToMode();

}



void Key_Run_Check(int Key_number){

	switch(Key_number){

		case 0:
			Mode_PUMP_SW_AUTO[0] = 1;
			Mode_PUMP_SW_STOP[0] = 0;
			Mode_PUMP_SW_MAN[0] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 1:
			Mode_PUMP_SW_AUTO[0] = 0;
			Mode_PUMP_SW_STOP[0] = 1;
			Mode_PUMP_SW_MAN[0] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 2:
			if(Mode_LOCK == 0){
				Mode_PUMP_SW_AUTO[0] = 0;
				Mode_PUMP_SW_STOP[0] = 0;
				Mode_PUMP_SW_MAN[0] = 1;
				Buzzer_ON();
				Mode_LOCK = 1;
			}
		break;

		case 3:
			Mode_PUMP_SW_AUTO[1] = 1;
			Mode_PUMP_SW_STOP[1] = 0;
			Mode_PUMP_SW_MAN[1] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 4:
			Mode_PUMP_SW_AUTO[1] = 0;
			Mode_PUMP_SW_STOP[1] = 1;
			Mode_PUMP_SW_MAN[1] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 5:
			if(Mode_LOCK == 0){
				Mode_PUMP_SW_AUTO[1] = 0;
				Mode_PUMP_SW_STOP[1] = 0;
				Mode_PUMP_SW_MAN[1] = 1;
				Buzzer_ON();
				Mode_LOCK = 1;
			}
		break;

		case 6:
			Mode_PUMP_SW_AUTO[2] = 1;
			Mode_PUMP_SW_STOP[2] = 0;
			Mode_PUMP_SW_MAN[2] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 7:
			Mode_PUMP_SW_AUTO[2] = 0;
			Mode_PUMP_SW_STOP[2] = 1;
			Mode_PUMP_SW_MAN[2] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 8:
			if(Mode_LOCK == 0){
				Mode_PUMP_SW_AUTO[2] = 0;
				Mode_PUMP_SW_STOP[2] = 0;
				Mode_PUMP_SW_MAN[2] = 1;
				Buzzer_ON();
				Mode_LOCK = 1;
			}
		break;

		case 9:
			Mode_PUMP_SW_AUTO[3] = 1;
			Mode_PUMP_SW_STOP[3] = 0;
			Mode_PUMP_SW_MAN[3] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 10:
			Mode_PUMP_SW_AUTO[3] = 0;
			Mode_PUMP_SW_STOP[3] = 1;
			Mode_PUMP_SW_MAN[3] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 11:
			if(Mode_LOCK == 0){
				Mode_PUMP_SW_AUTO[3] = 0;
				Mode_PUMP_SW_STOP[3] = 0;
				Mode_PUMP_SW_MAN[3] = 1;
				Buzzer_ON();
				Mode_LOCK = 1;
			}
		break;

		case 12:
			Mode_PUMP_SW_AUTO[4] = 1;
			Mode_PUMP_SW_STOP[4] = 0;
			Mode_PUMP_SW_MAN[4] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 13:
			Mode_PUMP_SW_AUTO[4] = 0;
			Mode_PUMP_SW_STOP[4] = 1;
			Mode_PUMP_SW_MAN[4] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 14:
			if(Mode_LOCK == 0){
				Mode_PUMP_SW_AUTO[4] = 0;
				Mode_PUMP_SW_STOP[4] = 0;
				Mode_PUMP_SW_MAN[4] = 1;
				Buzzer_ON();
				Mode_LOCK = 1;
			}
		break;

		case 15:
			Mode_PUMP_SW_AUTO[5] = 1;
			Mode_PUMP_SW_STOP[5] = 0;
			Mode_PUMP_SW_MAN[5] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 16:
			Mode_PUMP_SW_AUTO[5] = 0;
			Mode_PUMP_SW_STOP[5] = 1;
			Mode_PUMP_SW_MAN[5] = 0;
			Mode_LOCK = 1;
			Buzzer_ON();
		break;
		case 17:
			if(Mode_LOCK == 0){
				Mode_PUMP_SW_AUTO[5] = 0;
				Mode_PUMP_SW_STOP[5] = 0;
				Mode_PUMP_SW_MAN[5] = 1;
				Buzzer_ON();
				Mode_LOCK = 1;
			}
		break;

		case 18:
			if(Mode_LOCK == 1){
				Mode_LOCK = 0;
			}
			else if(Mode_LOCK == 0){
				Mode_LOCK = 1;
			}
			Buzzer_ON();
		break;

		default:

	}

	ModeToLED();
}

void SUB_Check(int Wtime){
	for(int i=0 ; i< Wtime; i++){
		if(SUB_UART_Receive_complete == 1){
		  SW_Com();
		  SUB_UART_Receive_complete = 0;
		  HAL_Delay(1);
	  }
	}
}

void SUB_Com_SW_V(void){

	uint8_t Uart_crc;

    SUB_UART_TX_buf[0] = 0x53;    //S
    SUB_UART_TX_buf[1] = 0x54;    //T
    SUB_UART_TX_buf[2] = 0x53;    //S
    SUB_UART_TX_buf[3] = 0x76;    //v
    SUB_UART_TX_buf[4] = 0x4D;    //M
    SUB_UART_TX_buf[5] = MCC_Address;    //address
    SUB_UART_TX_buf[6] = F_Version_Year;
    SUB_UART_TX_buf[7] = F_Version_Month;
    SUB_UART_TX_buf[8] = F_Version_Day;
    SUB_UART_TX_buf[9] = F_Version_Hour;
    SUB_UART_TX_buf[10] = F_Version_Min;
    SUB_UART_TX_buf[11] = F_Version_Sec;
    SUB_UART_TX_buf[12] = 0x00;   //CRC
    SUB_UART_TX_buf[13] = 0x45;   //E
    SUB_UART_TX_buf[14] = 0x44;   //D


    for(int i = 0; i <Sub_MCC_V_length - 5 ; i++){
      Uart_crc = Uart_crc ^ SUB_UART_TX_buf[i+2];
    }
    SUB_UART_TX_buf[Sub_MCC_V_length-3] = Uart_crc;

    HAL_GPIO_WritePin(UART3_DE_GPIO_Port , UART3_DE_Pin , GPIO_PIN_SET);
    HAL_GPIO_WritePin(UART3_RE_GPIO_Port , UART3_RE_Pin , GPIO_PIN_SET);

    HAL_Delay(1);

    if(HAL_UART_Transmit(&huart3, SUB_UART_TX_buf, Sub_MCC_V_length, 1000)!= HAL_OK)
        {
          Error_Handler();
        }

    HAL_Delay(1);

    HAL_GPIO_WritePin(UART3_DE_GPIO_Port , UART3_DE_Pin , GPIO_PIN_RESET);
    HAL_GPIO_WritePin(UART3_RE_GPIO_Port , UART3_RE_Pin , GPIO_PIN_RESET);

}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
