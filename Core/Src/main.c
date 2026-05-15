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
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "stdio.h"
#include "string.h"

//#include "cmsis_os.h"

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
TIM_HandleTypeDef htim1;

UART_HandleTypeDef huart2;

/* QUEUES */
QueueHandle_t EventQueue;
QueueHandle_t UartQueue;

/* MUTEX */
SemaphoreHandle_t UartMutex;

/* EVENT TYPES */
typedef enum
{
    EVENT_BUTTON,
    EVENT_IR,
    EVENT_ULTRASONIC

}EventType_t;

/* EVENT STRUCTURE */
typedef struct
{
    EventType_t type;

}SystemEvent_t;

/* Definitions for defaultTask */
/*osThreadId_t defaultTaskHandle;

*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM1_Init(void);
void led_task(void *argument);
void uart_task(void *argument);
void ultrasonic_task(void *argument);
void delay_us(uint16_t us);

float Read_Distance(void);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */



  /* CREATE TASKS */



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
  MX_TIM1_Init();
  HAL_TIM_Base_Start(&htim1);

    /* CREATE QUEUES */

    EventQueue = xQueueCreate(20,
                              sizeof(SystemEvent_t));

    UartQueue = xQueueCreate(10,
                             sizeof(char[50]));

    /* CREATE MUTEX */

    UartMutex = xSemaphoreCreateMutex();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  //osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
 // defaultTaskHandle = osThreadNew(led_task, NULL, &defaultTask_attributes);

  /* creation of myTask02 */
  //myTask02Handle = osThreadNew(uart_task, NULL, &myTask02_attributes);

  /* creation of myTask03 */
 // myTask03Handle = osThreadNew(ultrasonic_task, NULL, &myTask03_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  //osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  /* CREATE TASKS */

     xTaskCreate(led_task,"LED_TASK",256,NULL,2,NULL);

     xTaskCreate(uart_task,"UART_TASK",256,NULL,1,NULL);

     xTaskCreate(ultrasonic_task,"ULTRA_TASK",256,NULL,2,NULL);

     /* START SCHEDULER */

     vTaskStartScheduler();

  while (1)
  {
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

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 83;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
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
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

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
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, led_Pin|trig_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : switch_Pin */
  GPIO_InitStruct.Pin = switch_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(switch_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : led_Pin trig_Pin */
  GPIO_InitStruct.Pin = led_Pin|trig_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : echo_Pin */
  GPIO_InitStruct.Pin = echo_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(echo_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PA10 */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}



void led_task(void *params)
{
    SystemEvent_t event;

    char msg[50];

    while(1)
    {
        if(xQueueReceive(EventQueue,
                         &event,
                         portMAX_DELAY) == pdTRUE)
        {
            HAL_GPIO_TogglePin(GPIOA,
                               GPIO_PIN_5);

            switch(event.type)
            {
                case EVENT_BUTTON:

                    sprintf(msg,
                            "BUTTON EVENT\r\n");

                    break;

                case EVENT_IR:

                    sprintf(msg,
                            "IR OBJECT DETECTED\r\n");

                    break;

                case EVENT_ULTRASONIC:

                    sprintf(msg,
                            "ULTRASONIC OBJECT DETECTED\r\n");

                    break;

                default:

                    sprintf(msg,
                            "UNKNOWN EVENT\r\n");

                    break;
            }

            xQueueSend(UartQueue,
                       msg,
                       0);
        }
    }
}

/* ========================================================= */
/* UART TASK */
/* ========================================================= */

void uart_task(void *params)
{
    char msg[50];

    while(1)
    {
        if(xQueueReceive(UartQueue,
                         msg,
                         portMAX_DELAY) == pdTRUE)
        {
            if(xSemaphoreTake(UartMutex,
                              portMAX_DELAY) == pdTRUE)
            {
                HAL_UART_Transmit(&huart2,
                                  (uint8_t*)msg,
                                  strlen(msg),
                                  HAL_MAX_DELAY);

                xSemaphoreGive(UartMutex);
            }
        }
    }
}

/* ========================================================= */
/* ULTRASONIC TASK */
/* ========================================================= */

void ultrasonic_task(void *params)
{
    SystemEvent_t event;

    float distance;

    uint8_t object_detected = 0;

    while(1)
    {
        distance = Read_Distance();

        if(distance > 0 && distance < 10)
        {
            if(object_detected == 0)
            {
                event.type = EVENT_ULTRASONIC;

                xQueueSend(EventQueue,
                           &event,
                           0);

                object_detected = 1;
            }
        }
        else
        {
            object_detected = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

/* ========================================================= */
/* MICROSECOND DELAY */
/* ========================================================= */

void delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&htim1,
                          0);

    while(__HAL_TIM_GET_COUNTER(&htim1) < us);
}

/* ========================================================= */
/* READ DISTANCE */
/* ========================================================= */

float Read_Distance(void)
{
    uint32_t time = 0;

    uint32_t timeout;

    float distance = 0;

    /* TRIG LOW */

    HAL_GPIO_WritePin(GPIOA,
                      trig_Pin,
                      GPIO_PIN_RESET);

    delay_us(2);

    /* TRIG HIGH */

    HAL_GPIO_WritePin(GPIOA,
                      trig_Pin,
                      GPIO_PIN_SET);

    delay_us(10);

    HAL_GPIO_WritePin(GPIOA,
                      trig_Pin,
                      GPIO_PIN_RESET);

    /* WAIT FOR ECHO HIGH */

    timeout = 30000;

    while(!(HAL_GPIO_ReadPin(GPIOA,
                             echo_Pin)))
    {
        if(timeout-- == 0)
        {
            return -1;
        }
    }

    __HAL_TIM_SET_COUNTER(&htim1,
                          0);

    /* WAIT FOR ECHO LOW */

    timeout = 30000;

    while(HAL_GPIO_ReadPin(GPIOA,
                           GPIO_PIN_9))
    {
        if(timeout-- == 0)
        {
            return -1;
        }
    }

    time = __HAL_TIM_GET_COUNTER(&htim1);

    distance = (time * 0.0343f) / 2.0f;

    return distance;
}

/* ========================================================= */
/* GPIO INTERRUPT CALLBACK */
/* ========================================================= */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    static uint32_t last_interrupt = 0;

    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    SystemEvent_t event;

    /* SOFTWARE DEBOUNCE */

    if(HAL_GetTick() - last_interrupt < 200)
    {
        return;
    }

    last_interrupt = HAL_GetTick();

    /* BUTTON EVENT */

    if(GPIO_Pin == GPIO_PIN_13)
    {
        event.type = EVENT_BUTTON;

        xQueueSendFromISR(EventQueue,
                          &event,
                          &xHigherPriorityTaskWoken);
    }

    /* IR EVENT */

    if(GPIO_Pin == GPIO_PIN_10)
    {
        event.type = EVENT_IR;

        xQueueSendFromISR(EventQueue,
                          &event,
                          &xHigherPriorityTaskWoken);
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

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
