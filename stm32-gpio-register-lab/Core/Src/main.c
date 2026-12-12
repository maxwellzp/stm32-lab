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

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;

    GPIO_PinState raw_state;
    GPIO_PinState stable_state;
    GPIO_PinState previous_state;

    uint32_t last_change_time;

} Button_t;


Button_t button1 =
{
    .port = GPIOA,
    .pin = GPIO_PIN_10,
    .raw_state = GPIO_PIN_SET,
    .stable_state = GPIO_PIN_SET,
	.previous_state = GPIO_PIN_SET,
    .last_change_time = 0
};

Button_t button2 =
{
    .port = GPIOB,
    .pin = GPIO_PIN_3,
    .raw_state = GPIO_PIN_SET,
    .stable_state = GPIO_PIN_SET,
    .previous_state = GPIO_PIN_SET,
    .last_change_time = 0
};

Button_t button3 =
{
    .port = GPIOB,
    .pin = GPIO_PIN_5,
    .raw_state = GPIO_PIN_SET,
    .stable_state = GPIO_PIN_SET,
    .previous_state = GPIO_PIN_SET,
    .last_change_time = 0
};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void Button_Update(Button_t *button)
{
    GPIO_PinState current_state;

    // Read physical GPIO state
    current_state = HAL_GPIO_ReadPin(button->port, button->pin);

    // Detect raw state change
    if (current_state != button->raw_state)
    {
        button->raw_state = current_state;
        button->last_change_time = HAL_GetTick();
    }

    // Check if state remained unchanged for 20 ms
    if ((HAL_GetTick() - button->last_change_time) >= 20U)
    {
        button->stable_state = button->raw_state;
    }
}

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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  // Enable GPIOA, GPIOB and GPIOC clocks
  RCC->AHB1ENR |= (1U << 0) | (1U << 1) | (1U << 2);


  /* Configure LED pins as output */

  // PB4 - Red LED
  GPIOB->MODER &= ~(3U << 8);
  GPIOB->MODER |=  (1U << 8);

  // PB10 - Yellow LED
  GPIOB->MODER &= ~(3U << 20);
  GPIOB->MODER |=  (1U << 20);

  // PC7 - Green LED
  GPIOC->MODER &= ~(3U << 14);
  GPIOC->MODER |=  (1U << 14);


  /* Configure button pins as input */

  // PA10 - Button 1
  GPIOA->MODER &= ~(3U << 20);

  // PB3 - Button 2
  GPIOB->MODER &= ~(3U << 6);

  // PB5 - Button 3
  GPIOB->MODER &= ~(3U << 10);




  /* Configure LED outputs: Push-Pull */

  // PB4 - Red LED
  GPIOB->OTYPER &= ~(1U << 4);

  // PB10 - Yellow LED
  GPIOB->OTYPER &= ~(1U << 10);

  // PC7 - Green LED
  GPIOC->OTYPER &= ~(1U << 7);


  /* Configure LED outputs: Low speed */

  GPIOB->OSPEEDR &= ~(3U << 8);  // PB4
  GPIOB->OSPEEDR &= ~(3U << 20); // PB10
  GPIOC->OSPEEDR &= ~(3U << 14); // PC7


  /* Configure buttons: Pull-Up */

  // PA10 - Button 1
  GPIOA->PUPDR &= ~(3U << 20);
  GPIOA->PUPDR |=  (1U << 20);

  // PB3 - Button 2
  GPIOB->PUPDR &= ~(3U << 6);
  GPIOB->PUPDR |=  (1U << 6);

  // PB5 - Button 3
  GPIOB->PUPDR &= ~(3U << 10);
  GPIOB->PUPDR |=  (1U << 10);



  /* USER CODE END 2 */

  /* Initialize leds */
  BSP_LED_Init(LED2);

  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI);

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1) {
		// Update button states
		Button_Update(&button1);
		Button_Update(&button2);
		Button_Update(&button3);

		// Button 1: PA10 -> Red LED: PB4
		if ((button1.previous_state == GPIO_PIN_SET)
				&& (button1.stable_state == GPIO_PIN_RESET)) {
			GPIOB->ODR ^= (1U << 4);
		}

		button1.previous_state = button1.stable_state;

		// Button 2: PB3 -> Yellow LED: PB10
		if ((button2.previous_state == GPIO_PIN_SET)
				&& (button2.stable_state == GPIO_PIN_RESET)) {
			GPIOB->ODR ^= (1U << 10);
		}

		button2.previous_state = button2.stable_state;

		// Button 3: PB5 -> Green LED: PC7
		if ((button3.previous_state == GPIO_PIN_SET)
				&& (button3.stable_state == GPIO_PIN_RESET)) {
			GPIOC->ODR ^= (1U << 7);
		}

		button3.previous_state = button3.stable_state;

		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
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
