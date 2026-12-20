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
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RESET() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET)
#define SET() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
char line[32];
volatile uint8_t line_ready = 0;
uint8_t idx = 0;
volatile uint8_t OK = 0;
uint8_t rx;
uint8_t cmd[6] = {0x9F,0x06,0x05,0x20,0x02,0x03};


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int fputc(int ch,FILE *f) {
	HAL_UART_Transmit(&huart1,(uint8_t *)&ch,1,10);
	return ch;
}

void wait_busy(){
	uint16_t i = 0;
	uint8_t st;
	uint8_t count = 0;
	for (;i < 500;i++) {
		RESET();
		HAL_SPI_Transmit(&hspi1,&cmd[2],1,100);
		HAL_SPI_Receive(&hspi1,&st,1,100);
		SET();
		if ((st & 0x01) == 0) {
			return;
		}
		HAL_Delay(1);
	}
}

void clean(uint32_t address){
	uint8_t buf[4];
	buf[0] = 0x20;
	buf[1] = (address>>16)&0xFF;
	buf[2] = (address>>8)&0xFF;
	buf[3] = address&0xFF;
	
	RESET();
	HAL_SPI_Transmit(&hspi1,&cmd[1],1,100);
	SET();
	RESET();
	HAL_SPI_Transmit(&hspi1,buf,4,100);
	SET();
	wait_busy();
}
void write_into(uint32_t address,uint8_t *data,uint16_t len){
		uint8_t buf[4];
	buf[0] = 0x02;
	buf[1] = (address>>16)&0xFF;
	buf[2] = (address>>8)&0xFF;
	buf[3] = address&0xFF;
	RESET();
	HAL_SPI_Transmit(&hspi1,&cmd[1],1,100);
	SET();
	RESET();
	HAL_SPI_Transmit(&hspi1,buf,4,100);
	HAL_SPI_Transmit(&hspi1,data,len,100);
	SET();
	wait_busy();
}
void read(uint32_t address,uint8_t *buf,uint16_t len){
	uint8_t addr[3] = {(address>>16)&0xFF,(address>>8)&0xFF,address&0xFF};
	RESET();
	HAL_SPI_Transmit(&hspi1,&cmd[5],1,100);
	HAL_SPI_Transmit(&hspi1,addr,3,100);
	HAL_SPI_Receive(&hspi1,buf,len,100);
	SET();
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
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	HAL_Delay(10);
	uint8_t name[3];
	RESET();
	HAL_SPI_Transmit(&hspi1,&cmd[0],1,100);
	HAL_SPI_Receive(&hspi1,name,3,100);
	SET();
	if (name[0] == 0xEF && name[1] == 0x40 && name[2] == 0x17) {
		printf("ready\r\n");
	}
	else {
		printf("failed\r\n");
	}
	printf("hello\r\n");
	HAL_UART_Receive_IT(&huart1,&rx,1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		if (line_ready == 1) {
	line_ready = 0;
	if (strcmp(line,"read")== 0) {
		uint8_t buf[4];
		read(0,buf,4);
		uint32_t back = (uint32_t )buf[0]|((uint32_t )buf[1]<<8)|((uint32_t )buf[2]<<16)|((uint32_t )buf[3]<<24);
		printf("O-o %lu\r\n",(unsigned long)back);

	}
	else {
		uint32_t n = (uint32_t)atoi(line);
		uint8_t data[4];
		data[0] = n&0xFF;
		data[1] = (n>>8)&0xFF;
		data[2] = (n>>16)&0xFF;
		data[3] = (n>>24)&0xFF;
		clean(0);
		write_into(0,data,4);
		printf("o-O %lu\r\n",(unsigned long)n);
	}
}
HAL_Delay(10);
  /* USER CODE END 3 */
	}
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef*huart){
	if (huart->Instance == USART1) {
		if (rx == '\n') {
		line[idx] = '\0';
			line_ready = 1;
			idx = 0;
		}
		else if (rx != '\r' && idx < 31) {
			line[idx] = rx;
			idx++;
		}
		HAL_UART_Receive_IT(&huart1,&rx,1);
	}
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
