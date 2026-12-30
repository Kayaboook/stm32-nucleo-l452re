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
#include "string.h"
#include "stdio.h"
#include "math.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define UART_BUFFER_SIZE 100
#define DAC_RANGE 4095
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */


/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

DAC_HandleTypeDef hdac1;

TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
char WRITE_UART_BUFFER[UART_BUFFER_SIZE] ;
char READ_UART_BUFFER[UART_BUFFER_SIZE];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_DAC1_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */
void WRITE_UART(UART_HandleTypeDef *huart);
void READ_UART(UART_HandleTypeDef *huart);
void  menu(void);
void alloff(void);
void toggle_(void);
void blink_green(void);
void blink_all(void);
void check_led(void);
void WRITE_DAC(DAC_HandleTypeDef*dac, float value);
unsigned int READ_ADC(ADC_HandleTypeDef *adc);
void variar_led(void);
void temperatura(void);
void gerar(void);
void leitura(void);
void fade_PWM(void);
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
  MX_USART2_UART_Init();
  MX_DAC1_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  //float j, k;
  HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  menu();

  while (1)
  {

	  /*sprintf(WRITE_UART_BUFFER, "%.1d\r\n",255*/
	  /*sprintf(WRITE_UART_BUFFER, "%.1c\r\n",49*/
	  /*sprintf(WRITE_UART_BUFFER, "%s\r\n","Olá");
	  HAL_UART_Transmit(&huart2, (unsigned char *) WRITE_UART_BUFFER,
	  strlen(WRITE_UART_BUFFER), HAL_MAX_DELAY);
	  HAL_Delay(1000);*/

	  /*sprintf(WRITE_UART_BUFFER, "%.2f\r\n", 1.0);
	 	WRITE_UART(&huart2);
	 	HAL_Delay(1000);*/
	   //WRITE_UART(&huart2);*/


	  //imprimir ou seja escreve e o microcontrolador lê e envia de novo
	  //READ_UART(&huart2);
	  //sprintf(WRITE_UART_BUFFER, "%s\r\n", READ_UART_BUFFER);
	  //WRITE_UART(&huart2);
	  //HAL_Delay(1000);
	  READ_UART(&huart2);
	  //HAL_Delay(1000);

	   if(READ_UART_BUFFER[0]=='0'){ //desligar todos
		   alloff();
	   }
	   else if(READ_UART_BUFFER[0]=='1'){ //trocar o estado do led red
		   toggle_();
	   }
	   else if(READ_UART_BUFFER[0]=='2'){ //piscar led verde
		   blink_green();
	   }
	   else if(READ_UART_BUFFER[0]=='3'){ //piscar todos os leds
		   blink_all();
	   }
	   else if(READ_UART_BUFFER[0]=='4'){//verificar o estado do led red
		   check_led();
	   }
	   else if(READ_UART_BUFFER[0]=='g'){
		   	 gerar();
	   }
	   else if(READ_UART_BUFFER[0]=='5'){
		   variar_led();
	   }
	   else if(READ_UART_BUFFER[0]=='6'){
	   		   temperatura();
	   	   }
	   else if(READ_UART_BUFFER[0]=='7'){
	   	   		   leitura();
	   	   	   }
	   else if(READ_UART_BUFFER[0]=='8'){
		   fade_PWM();
	   	   	   	   }
	   else{
		   sprintf(WRITE_UART_BUFFER, "%s\r\n", "Introduza a opção correta: ");
		   WRITE_UART(&huart2);
	   }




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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = 64;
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

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_2CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief DAC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC1_Init(void)
{

  /* USER CODE BEGIN DAC1_Init 0 */

  /* USER CODE END DAC1_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC1_Init 1 */

  /* USER CODE END DAC1_Init 1 */

  /** DAC Initialization
  */
  hdac1.Instance = DAC1;
  if (HAL_DAC_Init(&hdac1) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  sConfig.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_DISABLE;
  sConfig.DAC_UserTrimming = DAC_TRIMMING_FACTORY;
  if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC1_Init 2 */

  /* USER CODE END DAC1_Init 2 */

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

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 80;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 25;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 12.5;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */
  sConfigOC.Pulse = 12.5;
  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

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
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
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
  HAL_GPIO_WritePin(GPIOA, SMPS_V1_Pin|SMPS_SW_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7|GPIO_PIN_8, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PC3 */
  GPIO_InitStruct.Pin = GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL; // ou GPIO_PULLUP / GPIO_NOPULL conforme o teu circuito
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    /* USER CODE END MX_GPIO_Init_2 */

  /*Configure GPIO pins : SMPS_V1_Pin SMPS_SW_Pin */
  GPIO_InitStruct.Pin = SMPS_V1_Pin|SMPS_SW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : SMPS_PG_Pin */
  GPIO_InitStruct.Pin = SMPS_PG_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(SMPS_PG_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PC9 */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PA9 */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB7 PB8 */
  GPIO_InitStruct.Pin = GPIO_PIN_7|GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void WRITE_DAC(DAC_HandleTypeDef*dac, float value){
	float DACData;
	DACData=value*(float)DAC_RANGE;
	HAL_DAC_SetValue(dac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, DACData);

}

void WRITE_UART(UART_HandleTypeDef *huart){
	HAL_UART_Transmit(huart, (unsigned char*)WRITE_UART_BUFFER, strlen(WRITE_UART_BUFFER), HAL_MAX_DELAY);
}

void READ_UART(UART_HandleTypeDef *huart){
	int i=0;//contar carateres
	unsigned char c;//armazena temporariamente o caracter lido
	while(1){
		HAL_UART_Receive(huart, &c, 1, HAL_MAX_DELAY);
		if(c!='\n' && c!='\r' && i<=UART_BUFFER_SIZE-2){
			READ_UART_BUFFER[i]=c;
			i++;
		}
		else
			break;
		READ_UART_BUFFER[i]='\0';

	}
}

void  menu(void){
	int count;
	sprintf(WRITE_UART_BUFFER, "%s\r\n", "Program Starting in...");
	WRITE_UART(&huart2);
	for(count=3; count>0;count--){
		sprintf(WRITE_UART_BUFFER, "%d\r\n",count);
		WRITE_UART(&huart2);
		HAL_Delay(1000);

	}


	sprintf(WRITE_UART_BUFFER, "%s\r\n", "____________________________________________________________");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "Please insert command to execute one of the following:");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'0'-Turn OFF all LEDs");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'1'-Toggle red LED");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'2'-Blink the green LED 4 times (0.5 seconds OFF");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'3'-Blink all LEDs 30 times in 2 seconds");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'4'-Check red LED state (0->OFF/1->ON)");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n","'g'-Gerar onda Sinusoidal e ondas de Serra");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'5'-Pisque o Led extra");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'6'-Mostrar Temperatura");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'7'-Leitura da Tensao");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "'8'-Fade in|out-PWM ");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%s\r\n", "____________________________________________________________");
	WRITE_UART(&huart2);
	sprintf(WRITE_UART_BUFFER, "%s\r\n", "Insert Command: ");
		WRITE_UART(&huart2);
	HAL_Delay(1000);

	return ;

}

void alloff(void){ //desligar os leds
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 0);//Red
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, 0);//Green
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, 0);//yelow

}

void toggle_(void){  //inverter o estado led vermelho
	HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_9);

}
void blink_green(void){ //piscar o led verde 4 vezes
	int green=0;
	for(green=0; green<4; green++){
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, 1);
		HAL_Delay(500);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, 0);
		HAL_Delay(500);
	}
}
void blink_all(void){ //piscar todos os leds em apenas 2s*30
	int all=0;
	for(all=0; all<30; all++){
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 1);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, 1);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, 1);
		HAL_Delay(2000/60);

		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, 0);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, 0);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, 0);
		HAL_Delay(2000/60);
		}
}
void check_led(void){ //verificar o estado do red led
	int led;
	led=HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_9);
	sprintf(WRITE_UART_BUFFER, "%s\r\n", "red led state: ");
	WRITE_UART(&huart2);
	sprintf(WRITE_UART_BUFFER, "%d\r\n", led);
	WRITE_UART(&huart2);

}
void variar_led(void){
	while(1){
		float variar;
	    for(variar=0.6; variar<=1; variar=variar+0.005){
			WRITE_DAC(&hdac1, variar);
			HAL_Delay(20);
		}
	    for(variar=1; variar>=0.7; variar=variar-0.005){
			WRITE_DAC(&hdac1, variar);
			HAL_Delay(20);
	    }

	}
}

unsigned int READ_ADC(ADC_HandleTypeDef *adc){
	unsigned int adcResult_raw = 0;
	HAL_ADC_Start(adc);
	HAL_ADC_PollForConversion(adc, HAL_MAX_DELAY);
	adcResult_raw = HAL_ADC_GetValue(adc);
	HAL_ADC_Stop(adc);
	return adcResult_raw;
}
void temperatura(void){
	float adcResult_mV;
	float temp;

	adcResult_mV = (float)READ_ADC(&hadc1) * 3300.0 / 4095.0;
		temp = (adcResult_mV / 10.) - 273.15;
	sprintf(WRITE_UART_BUFFER, "%s", "Temperatura: ");
	WRITE_UART(&huart2);

	sprintf(WRITE_UART_BUFFER, "%.2f ",temp);
	WRITE_UART(&huart2);
	sprintf(WRITE_UART_BUFFER, "%cC", (char)0xB0);/// ajuda da inteligencia artificial
	WRITE_UART(&huart2);;

}
void gerar(void)
{
	float j;
	float k;
	while (1)
	{
		if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13) == 1)
		{
			for (j = 0; j < 1.0; j = j + 0.1)
			{
				WRITE_DAC(&hdac1, j);
				HAL_Delay(1);
			}
		}
		else
		{
			for (j = 0; j < 1.0; j = j + 0.01)
			{
				k = 0.5 + 0.5 * sin(j * 3.14 * 2);
				WRITE_DAC(&hdac1, k);
				HAL_Delay(1);
			}
		}
	}
}
void leitura(void){
	while(1){
		    float tensao;
		    float tensao1;
		    tensao = READ_ADC(&hadc1)*3.3/4095;
			sprintf(WRITE_UART_BUFFER, "%.2f\r\n",tensao);
			WRITE_UART(&huart2);
            tensao1=tensao/3.3;
			WRITE_DAC(&hdac1, tensao1);
			HAL_Delay(10);
	}
}
void fade_PWM(void)
{
	TIM_OC_InitTypeDef sConfigOC = {0};
	float PWM_PulseWidth = 0.0f;
	int signal = 1;

	while (1)
	{
		HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2); // para a função PWM
		sConfigOC.OCMode = TIM_OCMODE_PWM1;
		sConfigOC.Pulse = (uint32_t)PWM_PulseWidth; // altera valor da largura do pulso
		sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
		sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
		HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2);
		HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2); // inicia PWM
		HAL_Delay(10);

		PWM_PulseWidth = PWM_PulseWidth + signal * (htim2.Init.Period / 100.0f);
		if (PWM_PulseWidth >= (float)htim2.Init.Period)
		{
			PWM_PulseWidth = (float)htim2.Init.Period;
			signal = -1;
		}
		else if (PWM_PulseWidth <= 0.0f)
		{
			PWM_PulseWidth = 0.0f;
			signal = 1;
		}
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
