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
#include "aihandle.h"
#include "aitflitehandle.h"
#include "freerrtos_inc.h"
#include "analod_driver.h"
#include "ring_buffer.h"
#include "protocol_base.h"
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
#if USE_TFLITE
ai_tflite_handle* _ai;
#else
ai_handle* _ai;
#endif
osMessageQueueId_t  dataQueueHandle;
RingBuffer MainBuffer(BUFFER_SIZE);
Deserializer* MainDataDeserializer;
const uint32_t HEADER = 0x234E5253;
extern DAC_HandleTypeDef hdac;
/* USER CODE END Variables */
/* Definitions for MainTask */
osThreadId_t MainTaskHandle;
const osThreadAttr_t MainTask_attributes = {
  .name = "MainTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ParserTask */
osThreadId_t ParserTaskHandle;
const osThreadAttr_t ParserTask_attributes = {
  .name = "ParserTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for AiTask */
osThreadId_t AiTaskHandle;
const osThreadAttr_t AiTask_attributes = {
  .name = "AiTask",
  .stack_size = 4096 * 4,
  .priority = (osPriority_t) osPriorityNormal1,
};
/* Definitions for DataMutex */
osMutexId_t DataMutexHandle;
const osMutexAttr_t DataMutex_attributes = {
  .name = "DataMutex"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */
#ifdef __cplusplus
extern "C" {
#endif

void StartMainTask(void *argument);
void StartParserTask(void *argument);
void StartAiTask(void *argument);

extern void MX_USB_DEVICE_Init(void);

#ifdef __cplusplus
}
#endif

void OnPacketReady(const uint8_t* data, size_t len)
{
  MesurementData_t mesData;
  memcpy(&mesData, data, len);
  osStatus_t status = osMessageQueuePut(dataQueueHandle, &mesData, 0, 0);
  if (status != osOK) {

  }
}

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of DataMutex */
  DataMutexHandle = osMutexNew(&DataMutex_attributes);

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

  osMessageQueueAttr_t dataQueue_attributes = {
      .name = "dataQueue"
  };
  dataQueueHandle = osMessageQueueNew(8, sizeof(MesurementData_t), &dataQueue_attributes);
  if (dataQueueHandle == NULL) {
    // Handle error: Queue creation failed

  }
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of MainTask */
  MainTaskHandle = osThreadNew(StartMainTask, NULL, &MainTask_attributes);

  /* creation of ParserTask */
  ParserTaskHandle = osThreadNew(StartParserTask, NULL, &ParserTask_attributes);

  /* creation of AiTask */
  AiTaskHandle = osThreadNew(StartAiTask, NULL, &AiTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartMainTask */
/**
  * @brief  Function implementing the MainTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartMainTask */
void StartMainTask(void *argument)
{
  /* init code for USB_DEVICE */
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN StartMainTask */

  HAL_GPIO_WritePin(LED0_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
  MesurementData_t mesData;
  /* Infinite loop */
  for(;;)
  {
#if 0
    mesData.Led740_1 = 3542;
    mesData.Led740_2 = 3435;
    mesData.Led740_3 = 399;
    mesData.Led740_4 = 299;

    mesData.Led850_1 = 1371;
    mesData.Led850_2 = 1229;
    mesData.Led850_3 = 1371;
    mesData.Led850_4 = 1229;

    osStatus_t status = osMessageQueuePut(dataQueueHandle, &mesData, 0, 0);
    if (status != osOK) {

    }
#endif
    osDelay(10);
  }
  /* USER CODE END StartMainTask */
}

/* USER CODE BEGIN Header_StartParserTask */
/**
* @brief Function implementing the ParserTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartParserTask */
void StartParserTask(void *argument)
{
  /* USER CODE BEGIN StartParserTask */
  MainDataDeserializer = new Deserializer(MainBuffer, HEADER, OnPacketReady);
  /* Infinite loop */
  for(;;)
  {

    Buffer_t buf = MainDataDeserializer->process();
    if(buf.len > 0)
    {
		MesurementData_t mesData;
		memcpy(&mesData, buf.data, buf.len);
		osStatus_t status = osMessageQueuePut(dataQueueHandle, &mesData, 0, 0);
		if (status != osOK) {

		}
    }
    osDelay(5);
  }
  /* USER CODE END StartParserTask */
}

/* USER CODE BEGIN Header_StartAiTask */
/**
* @brief Function implementing the AiTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartAiTask */
void StartAiTask(void *argument)
{
  /* USER CODE BEGIN StartAiTask */
  MesurementData_t mesData;
  HAL_DAC_Start(&hdac, DAC_CHANNEL_1);
  HAL_DAC_Start(&hdac, DAC_CHANNEL_2);
  HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 0);
  HAL_DAC_SetValue(&hdac, DAC_CHANNEL_2, DAC_ALIGN_12B_R, 0);
#if USE_TFLITE
  _ai = new ai_tflite_handle();
#else
  _ai = new ai_handle();
#endif
  if (!_ai->NN_Init()) {
      printf("FATAL: Neural network initialization failed!\n");
      while (1);
  }
  /* Infinite loop */
  for(;;)
  {
    HAL_GPIO_WritePin(LED0_GPIO_Port, LED0_Pin, GPIO_PIN_RESET);
    osStatus_t status = osMessageQueueGet(dataQueueHandle, &mesData, NULL, osWaitForever);
    if (status == osOK) {
      uint16_t rawData[] = {
          mesData.Led740_1,
          mesData.Led740_2,
          mesData.Led740_3,
          mesData.Led740_4,
          mesData.Led850_1,
          mesData.Led850_2,
          mesData.Led850_3,
          mesData.Led850_4
      };
      uint16_t val = (uint16_t)(_ai->NN_Predict(&rawData[0]) * 4095.0f);
      HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, val);
      HAL_GPIO_WritePin(LED0_GPIO_Port, LED0_Pin, GPIO_PIN_SET);
    }
    osDelay(1);
  }
  /* USER CODE END StartAiTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

