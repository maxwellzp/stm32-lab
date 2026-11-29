/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdio.h>
#include <string.h>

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

ADC_HandleTypeDef hadc1;

TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

uint32_t adc_data = 0; // 0-4095
uint32_t pwm_value = 0; // 0-999
uint32_t duty_cycle = 0;

char uart_buffer[64];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM3_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

  /* USER CODE END 2 */

  /* Initialize leds */
  BSP_LED_Init(LED2);

  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI);

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	  // Start ADC conversion
	      HAL_ADC_Start(&hadc1);

	      // Wait for ADC conversion
	      if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK)
	      {
	          // Read ADC value
	          adc_data = HAL_ADC_GetValue(&hadc1);

	          // Convert ADC value to PWM value
	          pwm_value = (adc_data * 999U) / 4095U;

	          // Update PWM duty cycle
	          __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pwm_value);

	          // Calculate duty cycle in tenths of percent
	          duty_cycle = pwm_value;

	          // Prepare UART message
	          snprintf(uart_buffer, sizeof(uart_buffer),
	                   "ADC: %lu | PWM: %lu | Duty: %lu.%lu%%\r\n",
	                   adc_data,
	                   pwm_value,
	                   duty_cycle / 10U,
	                   duty_cycle % 10U);

	          // Send data over UART
	          HAL_UART_Transmit(&huart2,
	                            (uint8_t *)uart_buffer,
	                            strlen(uart_buffer),
	                            HAL_MAX_DELAY);
	      }

	      // Stop ADC
	      HAL_ADC_Stop(&hadc1);

	      HAL_Delay(100);
  }

//  ADC: 1 | PWM: 0 | Duty: 0.0%
//  ADC: 1 | PWM: 0 | Duty: 0.0%
//  ADC: 1 | PWM: 0 | Duty: 0.0%
//  ADC: 0 | PWM: 0 | Duty: 0.0%
//  ADC: 0 | PWM: 0 | Duty: 0.0%
//  ADC: 0 | PWM: 0 | Duty: 0.0%
//  ADC: 30 | PWM: 7 | Duty: 0.7%
//  ADC: 96 | PWM: 23 | Duty: 2.3%
//  ADC: 142 | PWM: 34 | Duty: 3.4%
//  ADC: 200 | PWM: 48 | Duty: 4.8%
//  ADC: 269 | PWM: 65 | Duty: 6.5%
//  ADC: 332 | PWM: 80 | Duty: 8.0%
//  ADC: 400 | PWM: 97 | Duty: 9.7%
//  ADC: 466 | PWM: 113 | Duty: 11.3%
//  ADC: 513 | PWM: 125 | Duty: 12.5%
//  ADC: 592 | PWM: 144 | Duty: 14.4%
//  ADC: 605 | PWM: 147 | Duty: 14.7%
//  ADC: 609 | PWM: 148 | Duty: 14.8%
//  ADC: 607 | PWM: 148 | Duty: 14.8%
//  ADC: 605 | PWM: 147 | Duty: 14.7%
//  ADC: 608 | PWM: 148 | Duty: 14.8%
//  ADC: 607 | PWM: 148 | Duty: 14.8%
//  ADC: 621 | PWM: 151 | Duty: 15.1%
//  ADC: 653 | PWM: 159 | Duty: 15.9%
//  ADC: 698 | PWM: 170 | Duty: 17.0%
//  ADC: 746 | PWM: 181 | Duty: 18.1%
//  ADC: 777 | PWM: 189 | Duty: 18.9%
//  ADC: 826 | PWM: 201 | Duty: 20.1%
//  ADC: 862 | PWM: 210 | Duty: 21.0%
//  ADC: 912 | PWM: 222 | Duty: 22.2%
//  ADC: 949 | PWM: 231 | Duty: 23.1%
//  ADC: 988 | PWM: 241 | Duty: 24.1%
//  ADC: 1021 | PWM: 249 | Duty: 24.9%
//  ADC: 986 | PWM: 240 | Duty: 24.0%
//  ADC: 989 | PWM: 241 | Duty: 24.1%
//  ADC: 994 | PWM: 242 | Duty: 24.2%
//  ADC: 987 | PWM: 240 | Duty: 24.0%
//  ADC: 1025 | PWM: 250 | Duty: 25.0%
//  ADC: 1020 | PWM: 248 | Duty: 24.8%
//  ADC: 1082 | PWM: 263 | Duty: 26.3%
//  ADC: 1160 | PWM: 282 | Duty: 28.2%
//  ADC: 1223 | PWM: 298 | Duty: 29.8%
//  ADC: 1284 | PWM: 313 | Duty: 31.3%
//  ADC: 1358 | PWM: 331 | Duty: 33.1%
//  ADC: 1410 | PWM: 343 | Duty: 34.3%
//  ADC: 1445 | PWM: 352 | Duty: 35.2%
//  ADC: 1464 | PWM: 357 | Duty: 35.7%
//  ADC: 1495 | PWM: 364 | Duty: 36.4%
//  ADC: 1466 | PWM: 357 | Duty: 35.7%
//  ADC: 1470 | PWM: 358 | Duty: 35.8%
//  ADC: 1481 | PWM: 361 | Duty: 36.1%
//  ADC: 1472 | PWM: 359 | Duty: 35.9%
//  ADC: 1480 | PWM: 361 | Duty: 36.1%
//  ADC: 1519 | PWM: 370 | Duty: 37.0%
//  ADC: 1571 | PWM: 383 | Duty: 38.3%
//  ADC: 1634 | PWM: 398 | Duty: 39.8%
//  ADC: 1707 | PWM: 416 | Duty: 41.6%
//  ADC: 1758 | PWM: 428 | Duty: 42.8%
//  ADC: 1815 | PWM: 442 | Duty: 44.2%
//  ADC: 1880 | PWM: 458 | Duty: 45.8%
//  ADC: 1925 | PWM: 469 | Duty: 46.9%
//  ADC: 1913 | PWM: 466 | Duty: 46.6%
//  ADC: 1924 | PWM: 469 | Duty: 46.9%
//  ADC: 1920 | PWM: 468 | Duty: 46.8%
//  ADC: 1924 | PWM: 469 | Duty: 46.9%
//  ADC: 1942 | PWM: 473 | Duty: 47.3%
//  ADC: 1975 | PWM: 481 | Duty: 48.1%
//  ADC: 2026 | PWM: 494 | Duty: 49.4%
//  ADC: 2084 | PWM: 508 | Duty: 50.8%
//  ADC: 2144 | PWM: 523 | Duty: 52.3%
//  ADC: 2199 | PWM: 536 | Duty: 53.6%
//  ADC: 2288 | PWM: 558 | Duty: 55.8%
//  ADC: 2352 | PWM: 573 | Duty: 57.3%
//  ADC: 2397 | PWM: 584 | Duty: 58.4%
//  ADC: 2393 | PWM: 583 | Duty: 58.3%
//  ADC: 2409 | PWM: 587 | Duty: 58.7%
//  ADC: 2407 | PWM: 587 | Duty: 58.7%
//  ADC: 2410 | PWM: 587 | Duty: 58.7%
//  ADC: 2439 | PWM: 595 | Duty: 59.5%
//  ADC: 2508 | PWM: 611 | Duty: 61.1%
//  ADC: 2589 | PWM: 631 | Duty: 63.1%
//  ADC: 2678 | PWM: 653 | Duty: 65.3%
//  ADC: 2774 | PWM: 676 | Duty: 67.6%
//  ADC: 2862 | PWM: 698 | Duty: 69.8%
//  ADC: 2964 | PWM: 723 | Duty: 72.3%
//  ADC: 3033 | PWM: 739 | Duty: 73.9%
//  ADC: 3067 | PWM: 748 | Duty: 74.8%
//  ADC: 3060 | PWM: 746 | Duty: 74.6%
//  ADC: 3068 | PWM: 748 | Duty: 74.8%
//  ADC: 3066 | PWM: 747 | Duty: 74.7%
//  ADC: 3081 | PWM: 751 | Duty: 75.1%
//  ADC: 3153 | PWM: 769 | Duty: 76.9%
//  ADC: 3262 | PWM: 795 | Duty: 79.5%
//  ADC: 3365 | PWM: 820 | Duty: 82.0%
//  ADC: 3469 | PWM: 846 | Duty: 84.6%
//  ADC: 3566 | PWM: 869 | Duty: 86.9%
//  ADC: 3657 | PWM: 892 | Duty: 89.2%
//  ADC: 3684 | PWM: 898 | Duty: 89.8%
//  ADC: 3683 | PWM: 898 | Duty: 89.8%
//  ADC: 3689 | PWM: 899 | Duty: 89.9%
//  ADC: 3670 | PWM: 895 | Duty: 89.5%
//  ADC: 3696 | PWM: 901 | Duty: 90.1%
//  ADC: 3753 | PWM: 915 | Duty: 91.5%
//  ADC: 3857 | PWM: 940 | Duty: 94.0%
//  ADC: 3956 | PWM: 965 | Duty: 96.5%
//  ADC: 4048 | PWM: 987 | Duty: 98.7%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4094 | PWM: 998 | Duty: 99.8%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4086 | PWM: 996 | Duty: 99.6%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4094 | PWM: 998 | Duty: 99.8%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4090 | PWM: 997 | Duty: 99.7%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4087 | PWM: 997 | Duty: 99.7%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4092 | PWM: 998 | Duty: 99.8%
//  ADC: 4094 | PWM: 998 | Duty: 99.8%
//  ADC: 4093 | PWM: 998 | Duty: 99.8%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4093 | PWM: 998 | Duty: 99.8%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4095 | PWM: 999 | Duty: 99.9%
//  ADC: 4094 | PWM: 998 | Duty: 99.8%
//  ADC: 4094 | PWM: 998 | Duty: 99.8%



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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_144CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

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

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 83;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
