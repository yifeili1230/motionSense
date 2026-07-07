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
#include "cmsis_os.h"
#include "command_parser.h"
#include "uart_console.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* Imports the declarations provided by "mpu6050.h". */
#include "mpu6050.h"
/* Imports the declarations provided by "motion_detect.h". */
#include "motion_detect.h"
/* Imports the declarations provided by "system_config.h". */
#include "system_config.h"
/* Imports the declarations provided by "ring_buffer.h". */
#include "ring_buffer.h"
/* Imports the declarations provided by <stdio.h>. */
#include <stdio.h>
/* Imports the declarations provided by <string.h>. */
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

I2C_HandleTypeDef hi2c1;
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_tx;

/* Definitions for Heartbeat */
osThreadId_t HeartbeatHandle;
const osThreadAttr_t Heartbeat_attributes = {
  .name = "Heartbeat",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for Sensor */
osThreadId_t SensorHandle;
const osThreadAttr_t Sensor_attributes = {
  .name = "Sensor",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for Processing */
osThreadId_t ProcessingHandle;
const osThreadAttr_t Processing_attributes = {
  .name = "Processing",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Logging */
osThreadId_t LoggingHandle;
const osThreadAttr_t Logging_attributes = {
  .name = "Logging",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* USER CODE BEGIN PV */
/* Declares imuQueueHandle to store the queue that transfers IMU samples from SensorTask to ProcessingTask. */
osMessageQueueId_t imuQueueHandle;
/* Declares resultQueueHandle to store the queue reserved for processed motion results. */
osMessageQueueId_t resultQueueHandle;
/* Declares uartMutex to store the mutex that serializes UART transmissions across tasks. */
osMutexId_t uartMutex;

/* Declares uartRxBuffer to store the ring buffer that transfers received bytes from interrupt to task context. */
RingBuffer_t uartRxBuffer;
/* Declares uartRxByte to store the single-byte destination used by interrupt-driven UART reception. */
uint8_t uartRxByte;

/* Declares uartTxDoneSemaphore to store the binary semaphore that tracks DMA transmit availability and completion. */
osSemaphoreId_t uartTxDoneSemaphore;

/* Declares motionEventFlags to store the event group that reports state changes and impacts to LoggingTask. */
osEventFlagsId_t motionEventFlags;
/* Defines MOTION_STATE_CHANGED_FLAG as event bit zero, which reports a motion-state transition. */
#define MOTION_STATE_CHANGED_FLAG (1UL << 0)
/* Defines MOTION_IMPACT_FLAG as event bit one, which reports an impact sample. */
#define MOTION_IMPACT_FLAG        (1UL << 1)
/* Declares latestMotionResult to store the most recent motion result used when formatting event logs. */
MotionResult_t latestMotionResult;
/* Declares previousMotionState to store the previous state used to suppress duplicate state-change events. */
MotionState_t previousMotionState = MOTION_IDLE;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
void HeartbeatTask(void *argument);
void SensorTask(void *argument);
void ProcessingTask(void *argument);
void LoggingTask(void *argument);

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
  MX_DMA_Init();
  MX_USART2_UART_Init();
  Console_Init(&huart2);
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
    SystemConfig_Init();  /* Calls SystemConfig_Init to perform this step of the operation. */
    RingBuffer_Init(&uartRxBuffer);  /* Calls RingBuffer_Init to perform this step of the operation. */
    (void)HAL_UART_Receive_IT(&huart2, &uartRxByte, 1U);  /* Calls HAL_UART_Receive_IT and explicitly documents that its return value is intentionally ignored. */

    char msg[128];  /* Declares msg to store the bounded buffer used to assemble an outgoing console message. */

    if (MPU6050_Init(&hi2c1) == HAL_OK)  /* Checks MPU6050_Init(&hi2c1) == HAL_OK before executing the guarded operation. */
    {
        (void)snprintf(msg, sizeof(msg), "MPU6050 init OK\r\n");  /* Calls snprintf and explicitly documents that its return value is intentionally ignored. */
    }
    else
    {
        (void)snprintf(msg, sizeof(msg), "MPU6050 init FAILED\r\n");  /* Calls snprintf and explicitly documents that its return value is intentionally ignored. */
    }

    (void)HAL_UART_Transmit(  /* Calls HAL_UART_Transmit and explicitly documents that its return value is intentionally ignored. */
        &huart2,  /* Passes &huart2 as the corresponding argument to the surrounding function call. */
        (uint8_t *)msg,  /* Passes the converted value (uint8_t *)msg to the surrounding function call. */
        (uint16_t)strlen(msg),  /* Passes the converted value (uint16_t)strlen(msg) to the surrounding function call. */
        HAL_MAX_DELAY  /* Passes HAL_MAX_DELAY as the corresponding argument to the surrounding function call. */
    );  /* Completes the multiline function call and applies its returned result as shown. */
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
    uartMutex = osMutexNew(NULL);  /* Updates uartMutex with osMutexNew(NULL) so later code observes the new value. */
    Console_SetMutex(uartMutex);  /* Calls Console_SetMutex to perform this step of the operation. */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
    uartTxDoneSemaphore = osSemaphoreNew(1U, 1U, NULL);  /* Updates uartTxDoneSemaphore with osSemaphoreNew(1U, 1U, NULL) so later code observes the new value. */
    Console_SetTxDoneSemaphore(uartTxDoneSemaphore);  /* Calls Console_SetTxDoneSemaphore to perform this step of the operation. */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
    imuQueueHandle = osMessageQueueNew(  /* Updates imuQueueHandle with osMessageQueueNew( so later code observes the new value. */
        8U,  /* Passes 8U as the corresponding configuration or size argument. */
        sizeof(MPU6050_Data_t),  /* Invokes sizeof to perform this step of the operation. */
        NULL  /* Passes NULL as the corresponding argument to the surrounding function call. */
    );  /* Completes the multiline function call and applies its returned result as shown. */
    resultQueueHandle = osMessageQueueNew(  /* Updates resultQueueHandle with osMessageQueueNew( so later code observes the new value. */
        4U,  /* Passes 4U as the corresponding configuration or size argument. */
        sizeof(MotionResult_t),  /* Invokes sizeof to perform this step of the operation. */
        NULL  /* Passes NULL as the corresponding argument to the surrounding function call. */
    );  /* Completes the multiline function call and applies its returned result as shown. */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Heartbeat */
  HeartbeatHandle = osThreadNew(HeartbeatTask, NULL, &Heartbeat_attributes);

  /* creation of Sensor */
  SensorHandle = osThreadNew(SensorTask, NULL, &Sensor_attributes);

  /* creation of Processing */
  ProcessingHandle = osThreadNew(ProcessingTask, NULL, &Processing_attributes);

  /* creation of Logging */
  LoggingHandle = osThreadNew(LoggingTask, NULL, &Logging_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
    motionEventFlags = osEventFlagsNew(NULL);  /* Updates motionEventFlags with osEventFlagsNew(NULL) so later code observes the new value. */
  /* USER CODE END RTOS_EVENTS */

  /* Initialize leds */
  BSP_LED_Init(LED2);

  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI);

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
        MPU6050_Data_t imu;  /* Declares imu to store one complete six-axis sensor sample. */

        if (MPU6050_ReadAll(&hi2c1, &imu) == HAL_OK)  /* Checks MPU6050_ReadAll(&hi2c1, &imu) == HAL_OK before executing the guarded operation. */
        {
            MotionResult_t motion = MotionDetect_Update(&imu);  /* Declares motion to store data required by the surrounding operation. */
            (void)snprintf(  /* Calls snprintf and explicitly documents that its return value is intentionally ignored. */
                msg,  /* Passes msg as the corresponding argument to the surrounding function call. */
                sizeof(msg),  /* Invokes sizeof to perform this step of the operation. */
                "STATE: %s | ACC: %.2f g | FILT: %.2f g | GYRO: %.2f dps\r\n",  /* Defines the text and conversion fields used to format the output message. */
                MotionDetect_StateToString(motion.state),  /* Invokes MotionDetect_StateToString to perform this step of the operation. */
                (double)motion.accel_mag_g,  /* Passes the converted value (double)motion.accel_mag_g to the surrounding function call. */
                (double)motion.filtered_accel_mag_g,  /* Passes the converted value (double)motion.filtered_accel_mag_g to the surrounding function call. */
                (double)motion.gyro_mag_dps  /* Passes the converted value (double)motion.gyro_mag_dps to the surrounding function call. */
            );  /* Completes the multiline function call and applies its returned result as shown. */
        }
        else
        {
            (void)snprintf(msg, sizeof(msg), "MPU6050 read failed\r\n");  /* Calls snprintf and explicitly documents that its return value is intentionally ignored. */
        }

        (void)HAL_UART_Transmit(  /* Calls HAL_UART_Transmit and explicitly documents that its return value is intentionally ignored. */
            &huart2,  /* Passes &huart2 as the corresponding argument to the surrounding function call. */
            (uint8_t *)msg,  /* Passes the converted value (uint8_t *)msg to the surrounding function call. */
            (uint16_t)strlen(msg),  /* Passes the converted value (uint16_t)strlen(msg) to the surrounding function call. */
            HAL_MAX_DELAY  /* Passes HAL_MAX_DELAY as the corresponding argument to the surrounding function call. */
        );  /* Completes the multiline function call and applies its returned result as shown. */

        HAL_GPIO_TogglePin(LED2_GPIO_PORT, LED2_PIN);  /* Calls HAL_GPIO_TogglePin to perform this step of the operation. */
        HAL_Delay(500U);  /* Calls HAL_Delay to perform this step of the operation. */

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
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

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
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream6_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);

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
/* Begins the HAL_UART_RxCpltCallback function, whose parameters and return type are shown in its signature. */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if ((huart != NULL) && (huart->Instance == USART2))  /* Checks (huart != NULL) && (huart->Instance == USART2) before executing the guarded operation. */
    {
        (void)RingBuffer_Push(&uartRxBuffer, uartRxByte);  /* Calls RingBuffer_Push and explicitly documents that its return value is intentionally ignored. */
        (void)HAL_UART_Receive_IT(&huart2, &uartRxByte, 1U);  /* Calls HAL_UART_Receive_IT and explicitly documents that its return value is intentionally ignored. */
    }
}

/* Begins the HAL_UART_TxCpltCallback function, whose parameters and return type are shown in its signature. */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if ((huart != NULL) && (huart->Instance == USART2))  /* Checks (huart != NULL) && (huart->Instance == USART2) before executing the guarded operation. */
    {
        (void)osSemaphoreRelease(uartTxDoneSemaphore);  /* Calls osSemaphoreRelease and explicitly documents that its return value is intentionally ignored. */
    }
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_HeartbeatTask */
/**
  * @brief  Function implementing the Heartbeat thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_HeartbeatTask */
void HeartbeatTask(void *argument)
{
  /* USER CODE BEGIN 5 */
    (void)argument;  /* Marks argument as intentionally unused in this task implementation. */

    /* Runs the task loop continuously; blocking RTOS calls provide its scheduling points. */
    for (;;)
    {
        HAL_GPIO_TogglePin(LED2_GPIO_PORT, LED2_PIN);  /* Calls HAL_GPIO_TogglePin to perform this step of the operation. */
        (void)osDelay(1000U);  /* Calls osDelay and explicitly documents that its return value is intentionally ignored. */
    }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_SensorTask */
/**
* @brief Function implementing the Sensor thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_SensorTask */
void SensorTask(void *argument)
{
  /* USER CODE BEGIN SensorTask */
    (void)argument;  /* Marks argument as intentionally unused in this task implementation. */
    MPU6050_Data_t imu;  /* Declares imu to store one complete six-axis sensor sample. */

    /* Runs the task loop continuously; blocking RTOS calls provide its scheduling points. */
    for (;;)
    {
        if (MPU6050_ReadAll(&hi2c1, &imu) == HAL_OK)  /* Checks MPU6050_ReadAll(&hi2c1, &imu) == HAL_OK before executing the guarded operation. */
        {
            (void)osMessageQueuePut(
                imuQueueHandle,  /* Passes imuQueueHandle as the corresponding argument to the surrounding function call. */
                &imu,  /* Passes &imu as the corresponding argument to the surrounding function call. */
                0U,  /* Passes 0U as the corresponding configuration or size argument. */
                0U  /* Passes 0U as the corresponding configuration or size argument. */
            );  /* Completes the multiline function call and applies its returned result as shown. */
        }

        (void)osDelay(g_system_config.sample_period_ms);  /* Calls osDelay and explicitly documents that its return value is intentionally ignored. */
    }
  /* USER CODE END SensorTask */
}

/* USER CODE BEGIN Header_ProcessingTask */
/**
* @brief Function implementing the Processing thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ProcessingTask */
void ProcessingTask(void *argument)
{
  /* USER CODE BEGIN ProcessingTask */
    (void)argument;  /* Marks argument as intentionally unused in this task implementation. */
    MPU6050_Data_t imu;  /* Declares imu to store one complete six-axis sensor sample. */
    MotionResult_t result;  /* Declares result to store the motion analysis result produced for the current sample. */

    MotionDetect_Init();  /* Calls MotionDetect_Init to perform this step of the operation. */

    /* Runs the task loop continuously; blocking RTOS calls provide its scheduling points. */
    for (;;)
    {
        if (osMessageQueueGet(  /* Checks the required condition before executing the guarded operation. */
                imuQueueHandle,  /* Passes imuQueueHandle as the corresponding argument to the surrounding function call. */
                &imu,  /* Passes &imu as the corresponding argument to the surrounding function call. */
                NULL,  /* Passes NULL as the corresponding argument to the surrounding function call. */
                osWaitForever  /* Passes osWaitForever as the corresponding argument to the surrounding function call. */
            ) == osOK)  /* Updates ) with  so later code observes the new value. */
        {
            result = MotionDetect_Update(&imu);  /* Updates result with MotionDetect_Update(&imu) so later code observes the new value. */
            latestMotionResult = result;  /* Updates latestMotionResult with result so later code observes the new value. */

            if (result.state != previousMotionState)  /* Checks result.state != previousMotionState before executing the guarded operation. */
            {
                previousMotionState = result.state;  /* Updates previousMotionState with result.state so later code observes the new value. */
                (void)osEventFlagsSet(
                    motionEventFlags,  /* Passes motionEventFlags as the corresponding argument to the surrounding function call. */
                    MOTION_STATE_CHANGED_FLAG  /* Passes MOTION_STATE_CHANGED_FLAG as the corresponding argument to the surrounding function call. */
                );  /* Completes the multiline function call and applies its returned result as shown. */
            }

            if (result.impact_detected)  /* Checks result.impact_detected before executing the guarded operation. */
            {
                (void)osEventFlagsSet(
                    motionEventFlags,  /* Passes motionEventFlags as the corresponding argument to the surrounding function call. */
                    MOTION_IMPACT_FLAG  /* Passes MOTION_IMPACT_FLAG as the corresponding argument to the surrounding function call. */
                );  /* Completes the multiline function call and applies its returned result as shown. */
            }

            (void)osMessageQueuePut(
                resultQueueHandle,  /* Passes resultQueueHandle as the corresponding argument to the surrounding function call. */
                &result,  /* Passes &result as the corresponding argument to the surrounding function call. */
                0U,  /* Passes 0U as the corresponding configuration or size argument. */
                0U  /* Passes 0U as the corresponding configuration or size argument. */
            );  /* Completes the multiline function call and applies its returned result as shown. */
        }
    }
  /* USER CODE END ProcessingTask */
}

/* USER CODE BEGIN Header_LoggingTask */
/**
* @brief Function implementing the Logging thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LoggingTask */
void LoggingTask(void *argument)
{
  /* USER CODE BEGIN LoggingTask */
    (void)argument;  /* Marks argument as intentionally unused in this task implementation. */
    uint8_t ch;  /* Declares ch to store the next byte removed from the UART receive buffer. */
    char line[64];  /* Declares line to store the buffer used to accumulate one complete console command. */
    uint8_t idx = 0U;  /* Declares idx to store the next writable position in the command buffer. */
    char msg[128];  /* Declares msg to store the bounded buffer used to assemble an outgoing console message. */

    /* Runs the task loop continuously; blocking RTOS calls provide its scheduling points. */
    for (;;)
    {
        /* Repeats the enclosed operation while RingBuffer_Pop(&uartRxBuffer, &ch). */
        while (RingBuffer_Pop(&uartRxBuffer, &ch))
        {
            if ((ch == '\r') || (ch == '\n'))  /* Checks (ch == '\r') || (ch == '\n') before executing the guarded operation. */
            {
                if (idx > 0U)  /* Checks idx > 0U before executing the guarded operation. */
                {
                    line[idx] = '\0';  /* Updates line[idx] with '\0' so later code observes the new value. */
                    CommandParser_ProcessLine(line);  /* Calls CommandParser_ProcessLine to perform this step of the operation. */
                    idx = 0U;  /* Updates idx with 0U so later code observes the new value. */
                }
            }
            else if (idx < (sizeof(line) - 1U))  /* Checks the next condition, idx < (sizeof(line) - 1U), when earlier branches did not match. */
            {
                line[idx] = (char)ch;  /* Updates line[idx] with (char)ch so later code observes the new value. */
                idx++;  /* Advances idx to the next position. */
            }
            else
            {
                idx = 0U;  /* Updates idx with 0U so later code observes the new value. */
                Console_SendBlocking("Command too long.\r\n");  /* Calls Console_SendBlocking to perform this step of the operation. */
            }
        }

        /* Declares flags to store data required by the surrounding operation. */
        uint32_t flags = osEventFlagsWait(
            motionEventFlags,  /* Passes motionEventFlags as the corresponding argument to the surrounding function call. */
            MOTION_STATE_CHANGED_FLAG | MOTION_IMPACT_FLAG,  /* Waits for either a state transition or an impact event. */
            osFlagsWaitAny,  /* Passes osFlagsWaitAny as the corresponding argument to the surrounding function call. */
            0U  /* Passes 0U as the corresponding configuration or size argument. */
        );  /* Completes the multiline function call and applies its returned result as shown. */

        if ((flags & osFlagsError) == 0U)  /* Checks (flags & osFlagsError) == 0U before executing the guarded operation. */
        {
            if ((flags & MOTION_IMPACT_FLAG) != 0U)  /* Checks (flags & MOTION_IMPACT_FLAG) != 0U before executing the guarded operation. */
            {
                (void)snprintf(
                    msg,  /* Passes msg as the corresponding argument to the surrounding function call. */
                    sizeof(msg),  /* Invokes sizeof to perform this step of the operation. */
                    "[IMPACT] STATE: %s | ACC: %.2f g | GYRO: %.2f dps\r\n",  /* Defines the text and conversion fields used to format the output message. */
                    MotionDetect_StateToString(latestMotionResult.state),  /* Invokes MotionDetect_StateToString to perform this step of the operation. */
                    (double)latestMotionResult.accel_mag_g,  /* Passes the converted value (double)latestMotionResult.accel_mag_g to the surrounding function call. */
                    (double)latestMotionResult.gyro_mag_dps  /* Passes the converted value (double)latestMotionResult.gyro_mag_dps to the surrounding function call. */
                );  /* Completes the multiline function call and applies its returned result as shown. */

                Console_SendDMA(msg);  /* Calls Console_SendDMA to perform this step of the operation. */
            }
            else if ((flags & MOTION_STATE_CHANGED_FLAG) != 0U)  /* Checks the next condition, (flags & MOTION_STATE_CHANGED_FLAG) != 0U, when earlier branches did not match. */
            {
                (void)snprintf(
                    msg,  /* Passes msg as the corresponding argument to the surrounding function call. */
                    sizeof(msg),  /* Invokes sizeof to perform this step of the operation. */
                    "[STATE] %s | ACC: %.2f g | FILT: %.2f g | GYRO: %.2f dps\r\n",  /* Defines the text and conversion fields used to format the output message. */
                    MotionDetect_StateToString(latestMotionResult.state),  /* Invokes MotionDetect_StateToString to perform this step of the operation. */
                    (double)latestMotionResult.accel_mag_g,  /* Passes the converted value (double)latestMotionResult.accel_mag_g to the surrounding function call. */
                    (double)latestMotionResult.filtered_accel_mag_g,  /* Passes the converted value (double)latestMotionResult.filtered_accel_mag_g to the surrounding function call. */
                    (double)latestMotionResult.gyro_mag_dps  /* Passes the converted value (double)latestMotionResult.gyro_mag_dps to the surrounding function call. */
                );  /* Completes the multiline function call and applies its returned result as shown. */

                Console_SendDMA(msg);  /* Calls Console_SendDMA to perform this step of the operation. */
            }
        }

        (void)osDelay(10U);  /* Calls osDelay and explicitly documents that its return value is intentionally ignored. */
    }
  /* USER CODE END LoggingTask */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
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
