/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "st7735s.h"
#include "stm32l4xx_hal.h"
#include "ds18b20.h"
#include "GUI.h" 
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define PIR_WAIT_TIME_MS 2000

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc3;

SPI_HandleTypeDef hspi2;
DMA_HandleTypeDef hdma_spi2_tx;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
st7735s lcd;

uint8_t login[4] = {1, 2, 3, 4};
volatile uint16_t value = 0; 
volatile uint8_t login_value1 = 0;
volatile uint8_t login_value2 = 0;
volatile uint8_t login_value3 = 0;
volatile uint8_t login_value4 = 0;
volatile int drawingZones = 0;
volatile dim_values dim = {0, 0};
volatile active_zone_t active_zone = ZONE_LIVING_ROOM;
volatile scene_t current_scene = SCENE_LOGIN;
bool is_auto_mode = false;
bool is_manual_mode = false;
bool is_zone_changed = false;
bool is_led1_btn_pressed = false;
bool is_led2_btn_pressed = false;
bool led1_state = false;
bool led2_state = false;
bool pir_state = false;
bool pir_active = false;
bool pir_prev_state = false;


typedef enum {
  LOGIN_ACTIVE_1,
  LOGIN_ACTIVE_2,
  LOGIN_ACTIVE_3,
  LOGIN_ACTIVE_4
} login_active_t;

volatile login_active_t login_active = LOGIN_ACTIVE_1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI2_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM1_Init(void);
static void MX_ADC3_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi == &hspi2) {
        st7735s_isdone(&lcd);
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    
    static uint32_t last_interrupt_time = 0;
    uint32_t interrupt_time = HAL_GetTick();
    if (interrupt_time - last_interrupt_time < 200) return;
    last_interrupt_time = interrupt_time;

    if(GPIO_Pin == GPIO_PIN_10) { 
        uint16_t current_encoder_val = __HAL_TIM_GET_COUNTER(&htim1);
        drawingZones = 0; 
        
        if (active_zone == ZONE_LIVING_ROOM) {
            dim.dim1 = current_encoder_val;
            active_zone = ZONE_BEDROOM;
            __HAL_TIM_SET_COUNTER(&htim1, dim.dim2); 
        } else {
            dim.dim2 = current_encoder_val;
            active_zone = ZONE_LIVING_ROOM;
            __HAL_TIM_SET_COUNTER(&htim1, dim.dim1); 
        }
    } 
    else if(GPIO_Pin == GPIO_PIN_11) { 
        if (current_scene == SCENE_LOGIN) {
            if (++login_active > LOGIN_ACTIVE_4) {
                login_active = LOGIN_ACTIVE_1;
            } 
        }else if(current_scene == SCENE_MANUAL) {
            current_scene = SCENE_AUTO;
            is_manual_mode = false;
            is_zone_changed = true;
            //Draw_Dashboard_Static();
        }else if(current_scene == SCENE_AUTO) {
            current_scene = SCENE_MANUAL;
            is_auto_mode = false;
            is_zone_changed = true;
            //Draw_Dashboard_Static();
        }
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
  MX_DMA_Init();
  MX_SPI2_Init();
  MX_USART2_UART_Init();
  MX_TIM3_Init();
  MX_TIM1_Init();
  MX_ADC3_Init();
  /* USER CODE BEGIN 2 */
  st7735s_gpio_pins gpio_pins = {
      .ST7735S_CS_GPIO_Port = LCD_CS_GPIO_Port,
      .ST7735S_CS_Pin = LCD_CS_Pin,
      .ST7735S_DC_GPIO_Port = LCD_DC_GPIO_Port,
      .ST7735S_DC_Pin = LCD_DC_Pin,
      .ST7735S_RST_GPIO_Port = LCD_RST_GPIO_Port,
      .ST7735S_RST_Pin = LCD_RST_Pin};

  st7735s_init(&lcd, &hspi2, &gpio_pins);
  st7735s_setRotation(&lcd, 3); 
  st7735s_fillScreen(&lcd, ST7735S_BLACK); 

  HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_ALL);
  
  ds18b20_t ds18b20;
  ds18b20_init(&ds18b20, TEMP_GPIO_Port, TEMP_Pin);
  
  uint16_t prev_value = 65535; 
  float current_temp = -999.0f;
  float prev_temp = -999.0f;
  uint32_t temp_timer = HAL_GetTick();
  uint8_t is_converting = 0;
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);

  current_scene = SCENE_LOGIN;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    if(current_scene == SCENE_LOGIN) {
        Draw_LoginScreen();
        while(login_value1 != login[0] || login_value2 != login[1] || 
              login_value3 != login[2] || login_value4 != login[3]) {
          uint16_t encoder_raw = __HAL_TIM_GET_COUNTER(&htim1) % 10;
          if (encoder_raw != prev_value) {
            switch(login_active) {
                case LOGIN_ACTIVE_1: login_value1 = encoder_raw; break;
                case LOGIN_ACTIVE_2: login_value2 = encoder_raw; break;
                case LOGIN_ACTIVE_3: login_value3 = encoder_raw; break;
                case LOGIN_ACTIVE_4: login_value4 = encoder_raw; break;
            }
            Draw_LoginScreen_nums(login_value1, login_value2, login_value3, login_value4);
            prev_value = encoder_raw;
          }
        }
        HAL_Delay(500);
        Draw_Login_Passed();
        current_scene = SCENE_MANUAL;
        Draw_Dashboard_Static();
        drawingZones = 0;
        __HAL_TIM_SET_COUNTER(&htim1, 0);
        prev_value = 65535;
    }

    // Scene Transition Logic
    if(current_scene == SCENE_AUTO && !is_auto_mode) {
        Draw_Dashboard_Static();
        is_auto_mode = true;
    }
    if(current_scene == SCENE_MANUAL && !is_manual_mode) {
        Draw_Dashboard_Static();
        is_manual_mode = true;
    }

    // Toggle Logic for LED 1
    if(HAL_GPIO_ReadPin(LED1_BTN_GPIO_Port, LED1_BTN_Pin) == GPIO_PIN_SET) {
        static uint32_t last_led1_press = 0;
        if(HAL_GetTick() - last_led1_press > 400) {
            led1_state = !led1_state;
            last_led1_press = HAL_GetTick();
        }
    }

    // Toggle Logic for LED 2
    if(HAL_GPIO_ReadPin(LED2_BTN_GPIO_Port, LED2_BTN_Pin) == GPIO_PIN_SET) {
        static uint32_t last_led2_press = 0;
        if(HAL_GetTick() - last_led2_press > 400) {
            led2_state = !led2_state;
            last_led2_press = HAL_GetTick();
        }
    }

    // Toggle Logic for PIR

    pir_active = HAL_GPIO_ReadPin(PIR_GPIO_Port, PIR_Pin) == GPIO_PIN_SET;  
    
    if(pir_active) {
        pir_state = true;
        pir_prev_state = true;
    }else {
      if(pir_prev_state) {
        static uint32_t pir_timer = 0;
        pir_prev_state = false;
        if(HAL_GetTick() - pir_timer > PIR_WAIT_TIME_MS) { 
            pir_state = false;
            pir_timer = HAL_GetTick();
        }
      }
    }
    
    // Auto Mode ADC Reading and PWM Control
    if (current_scene == SCENE_AUTO) {
        HAL_ADC_Start(&hadc3);
        if (HAL_ADC_PollForConversion(&hadc3, 10) == HAL_OK) {
            uint32_t adc_val = HAL_ADC_GetValue(&hadc3);
            uint32_t pwm_duty = (adc_val * 100) / 4095; // Scale to 0-100
            if(led1_state || pir_state) dim.dim1 = pwm_duty; else dim.dim1 = 0;
            if(led2_state) dim.dim2 = pwm_duty; else dim.dim2 = 0;
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, dim.dim2);
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, dim.dim1);
        }
    }

    // Manual Mode PWM Control
    if(current_scene == SCENE_MANUAL) {
        // Apply PWM based on Toggles and Encoder
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, led1_state ? dim.dim1 : 0);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, led2_state ? dim.dim2 : 0);
    }

    // Encoder Logic for Manual Mode
    if(current_scene == SCENE_MANUAL) {
        value = __HAL_TIM_GET_COUNTER(&htim1);
        if (prev_value < 10 && value > 90) { value = 0; __HAL_TIM_SET_COUNTER(&htim1, 0); }
        else if (prev_value > 90 && value < 10) { value = 100; __HAL_TIM_SET_COUNTER(&htim1, 100); }
        else if (value > 100) { value = 100; __HAL_TIM_SET_COUNTER(&htim1, 100); }
    }
    
    if (active_zone == ZONE_LIVING_ROOM) dim.dim1 = value;
    else dim.dim2 = value;

    // Temperature Reading Logic 
    if (!is_converting && (HAL_GetTick() - temp_timer > 1000)) {
        ds18b20_start_conversion(&ds18b20);
        temp_timer = HAL_GetTick(); is_converting = 1;          
    }
    if (is_converting && (HAL_GetTick() - temp_timer > 750)) {
        prev_temp = current_temp;
        current_temp = ds18b20_read_temp(&ds18b20); 
        is_converting = 0;
    }

    // Dynamic Dashboard Updates
    if ((value != prev_value) || (current_temp != prev_temp) || (drawingZones == 0)) {
      Update_Dashboard_Dynamic(&dim, current_temp, prev_temp);
      prev_value = value;
      prev_temp = current_temp; 
    }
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
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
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
  * @brief ADC3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC3_Init(void)
{

  /* USER CODE BEGIN ADC3_Init 0 */

  /* USER CODE END ADC3_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC3_Init 1 */

  /* USER CODE END ADC3_Init 1 */

  /** Common config
  */
  hadc3.Instance = ADC3;
  hadc3.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc3.Init.Resolution = ADC_RESOLUTION_12B;
  hadc3.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc3.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc3.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc3.Init.LowPowerAutoWait = DISABLE;
  hadc3.Init.ContinuousConvMode = DISABLE;
  hadc3.Init.NbrOfConversion = 1;
  hadc3.Init.DiscontinuousConvMode = DISABLE;
  hadc3.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc3.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc3.Init.DMAContinuousRequests = DISABLE;
  hadc3.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc3.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc3) != HAL_OK)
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
  if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC3_Init 2 */

  /* USER CODE END ADC3_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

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

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 100;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI1;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 0;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 0;
  if (HAL_TIM_Encoder_Init(&htim1, &sConfig) != HAL_OK)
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
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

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
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 100;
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
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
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
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);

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
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, TEMP_Pin|LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LCD_RST_Pin|LCD_DC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : TEMP_Pin */
  GPIO_InitStruct.Pin = TEMP_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(TEMP_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LCD_RST_Pin LCD_DC_Pin LCD_CS_Pin */
  GPIO_InitStruct.Pin = LCD_RST_Pin|LCD_DC_Pin|LCD_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : ENC_BTN_Pin LCD_BTN_Pin */
  GPIO_InitStruct.Pin = ENC_BTN_Pin|LCD_BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : LED1_BTN_Pin */
  GPIO_InitStruct.Pin = LED1_BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(LED1_BTN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LED2_BTN_Pin */
  GPIO_InitStruct.Pin = LED2_BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(LED2_BTN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PIR_Pin */
  GPIO_InitStruct.Pin = PIR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PIR_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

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
