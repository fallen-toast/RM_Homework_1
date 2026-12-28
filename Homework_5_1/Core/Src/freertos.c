/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <adc.h>
#include <tim.h>
#include <usart.h>
#include <CRCs.h>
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
/* USER CODE BEGIN Variables */
typedef enum {
	mode_neutral,mode_manual,mode_up
} mode;
volatile mode g_mode = mode_neutral;
volatile uint16_t g_manual_angle = 90;
volatile uint16_t g_up_angle = 90;
extern volatile uint8_t flag;
/* USER CODE END Variables */
/* Definitions for uart */
osThreadId_t uartHandle;
const osThreadAttr_t uart_attributes = {
  .name = "uart",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for input */
osThreadId_t inputHandle;
const osThreadAttr_t input_attributes = {
  .name = "input",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for led */
osThreadId_t ledHandle;
const osThreadAttr_t led_attributes = {
  .name = "led",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for servo */
osThreadId_t servoHandle;
const osThreadAttr_t servo_attributes = {
  .name = "servo",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void Startuart(void *argument);
void Startinput(void *argument);
void Startled(void *argument);
void Startservo(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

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
  /* creation of uart */
  uartHandle = osThreadNew(Startuart, NULL, &uart_attributes);

  /* creation of input */
  inputHandle = osThreadNew(Startinput, NULL, &input_attributes);

  /* creation of led */
  ledHandle = osThreadNew(Startled, NULL, &led_attributes);

  /* creation of servo */
  servoHandle = osThreadNew(Startservo, NULL, &servo_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Startuart */
/**
  * @brief  Function implementing the uart thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Startuart */
void Startuart(void *argument)
{
  /* USER CODE BEGIN Startuart */
  /* Infinite loop */
	uint8_t buf[3];
	uint8_t idx = 0;
	uint8_t n;
  for(;;)
  {
		if (HAL_UART_Receive(&huart1,&n,1,1) == HAL_OK) {
			if (idx == 0) {
				if (n == 0xA5) {
					buf[0] = n;
					idx = 1;
				}
			}
			else if (idx == 1){
				if (n <= 180 ) {
					buf[1] = n;
					idx = 2;
				}
				else idx = 0;
			}
			else {
				buf[2] = n;
				idx = 0;
				if (CRC08_Verify(buf,3)) {
					g_up_angle = buf[1];
					printf("up=%u\r\n",(unsigned )g_up_angle);
				}
			}
		}
		else vTaskDelay(1);
  }
  /* USER CODE END Startuart */
}

/* USER CODE BEGIN Header_Startinput */
/**
* @brief Function implementing the input thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Startinput */
void Startinput(void *argument)
{
  /* USER CODE BEGIN Startinput */
  /* Infinite loop */
		TickType_t last = xTaskGetTickCount();
	uint32_t last_print = 0;
  for(;;)
  {
    HAL_ADC_Start(&hadc1);
		if (HAL_ADC_PollForConversion(&hadc1,5) == HAL_OK) {
			uint16_t raw = (uint16_t )HAL_ADC_GetValue(&hadc1);
			g_manual_angle = (uint16_t )((uint32_t )raw *180/4095);
		}
		HAL_ADC_Stop(&hadc1);
		if (flag == 1) {
			flag = 0;
			switch (g_mode) {
				case 0:g_mode = 1;
					printf("mode = %u\r\n",(unsigned)g_mode);
					break;
				case 1:g_mode = 2;
					printf("mode = %u\r\n",(unsigned)g_mode);
					break;
				case 2:g_mode = 0;
					printf("mode = %u\r\n",(unsigned)g_mode);
					break;
			}
		}
		if (g_mode == mode_manual) {
			if (xTaskGetTickCount() - last_print >=200) {
				last_print = xTaskGetTickCount();
				printf("ADC = %u\r\n",(unsigned)g_manual_angle);
				
			}
		}
		vTaskDelayUntil(&last,10);
  }
  /* USER CODE END Startinput */
}

/* USER CODE BEGIN Header_Startled */
/**
* @brief Function implementing the led thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Startled */
void Startled(void *argument)
{
  /* USER CODE BEGIN Startled */
  /* Infinite loop */
	TickType_t last = xTaskGetTickCount();
	
  for(;;)
  {
		TickType_t now = xTaskGetTickCount();
		if (g_mode == mode_manual) {
			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
			last = now;
		}
		else {
			uint32_t flick = (g_mode == mode_neutral)?500:100;
			if (now - last >= flick) {
			HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_13);	
			last = now;
			}
		}
		vTaskDelay(15);
  }
  /* USER CODE END Startled */
}

/* USER CODE BEGIN Header_Startservo */
/**
* @brief Function implementing the servo thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Startservo */
void Startservo(void *argument)
{
  /* USER CODE BEGIN Startservo */
  /* Infinite loop */
	TickType_t last = xTaskGetTickCount();
  for(;;)
  {
		uint16_t target;
		switch (g_mode) {
			case mode_manual:
				target = g_manual_angle;
				break;
			case mode_up:
				target = g_up_angle;
				break;
			default:target = 90;
		}
		if (target > 180) target = 180;
		uint16_t CCR = 500 + (uint32_t )target *2000/180;
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,CCR);
		vTaskDelayUntil(&last,20);
  }
  /* USER CODE END Startservo */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

