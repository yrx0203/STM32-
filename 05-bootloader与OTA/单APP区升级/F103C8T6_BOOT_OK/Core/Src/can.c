// /* USER CODE BEGIN Header */
// /**
//   ******************************************************************************
//   * @file    can.c
//   * @brief   This file provides code for the configuration
//   *          of the CAN instances.
//   ******************************************************************************
//   * @attention
//   *
//   * Copyright (c) 2026 STMicroelectronics.
//   * All rights reserved.
//   *
//   * This software is licensed under terms that can be found in the LICENSE file
//   * in the root directory of this software component.
//   * If no LICENSE file comes with this software, it is provided AS-IS.
//   *
//   ******************************************************************************
//   */
// /* USER CODE END Header */
// /* Includes ------------------------------------------------------------------*/
// #include "can.h"

// /* USER CODE BEGIN 0 */

// /* USER CODE END 0 */

// CAN_HandleTypeDef hcan;

// /* CAN init function */
// void MX_CAN_Init(void)
// {

//   /* USER CODE BEGIN CAN_Init 0 */

//   /* USER CODE END CAN_Init 0 */

//   /* USER CODE BEGIN CAN_Init 1 */

//   /* USER CODE END CAN_Init 1 */
//   hcan.Instance = CAN1;
//   hcan.Init.Prescaler = 18;
//   hcan.Init.Mode = CAN_MODE_NORMAL;
//   hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
//   hcan.Init.TimeSeg1 = CAN_BS1_2TQ;
//   hcan.Init.TimeSeg2 = CAN_BS2_5TQ;
//   hcan.Init.TimeTriggeredMode = DISABLE;
//   hcan.Init.AutoBusOff = DISABLE;
//   hcan.Init.AutoWakeUp = DISABLE;
//   hcan.Init.AutoRetransmission = DISABLE;
//   hcan.Init.ReceiveFifoLocked = DISABLE;
//   hcan.Init.TransmitFifoPriority = DISABLE;
//   if (HAL_CAN_Init(&hcan) != HAL_OK)
//   {
//     Error_Handler();
//   }
//   /* USER CODE BEGIN CAN_Init 2 */

//   /* USER CODE END CAN_Init 2 */

// }

// void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
// {

//   GPIO_InitTypeDef GPIO_InitStruct = {0};
//   if(canHandle->Instance==CAN1)
//   {
//   /* USER CODE BEGIN CAN1_MspInit 0 */

//   /* USER CODE END CAN1_MspInit 0 */
//     /* CAN1 clock enable */
//     __HAL_RCC_CAN1_CLK_ENABLE();

//     __HAL_RCC_GPIOB_CLK_ENABLE();
//     /**CAN GPIO Configuration
//     PB8     ------> CAN_RX
//     PB9     ------> CAN_TX
//     */
//     GPIO_InitStruct.Pin = GPIO_PIN_8;
//     GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
//     GPIO_InitStruct.Pull = GPIO_NOPULL;
//     HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

//     GPIO_InitStruct.Pin = GPIO_PIN_9;
//     GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
//     GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//     HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

//     __HAL_AFIO_REMAP_CAN1_2();

//     /* CAN1 interrupt Init */
//     HAL_NVIC_SetPriority(USB_LP_CAN1_RX0_IRQn, 0, 0);
//     HAL_NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);
//     HAL_NVIC_SetPriority(CAN1_RX1_IRQn, 0, 0);
//     HAL_NVIC_EnableIRQ(CAN1_RX1_IRQn);
//   /* USER CODE BEGIN CAN1_MspInit 1 */

//   /* USER CODE END CAN1_MspInit 1 */
//   }
// }

// void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
// {

//   if(canHandle->Instance==CAN1)
//   {
//   /* USER CODE BEGIN CAN1_MspDeInit 0 */

//   /* USER CODE END CAN1_MspDeInit 0 */
//     /* Peripheral clock disable */
//     __HAL_RCC_CAN1_CLK_DISABLE();

//     /**CAN GPIO Configuration
//     PB8     ------> CAN_RX
//     PB9     ------> CAN_TX
//     */
//     HAL_GPIO_DeInit(GPIOB, GPIO_PIN_8|GPIO_PIN_9);

//     /* CAN1 interrupt Deinit */
//     HAL_NVIC_DisableIRQ(USB_LP_CAN1_RX0_IRQn);
//     HAL_NVIC_DisableIRQ(CAN1_RX1_IRQn);
//   /* USER CODE BEGIN CAN1_MspDeInit 1 */

//   /* USER CODE END CAN1_MspDeInit 1 */
//   }
// }

// /* USER CODE BEGIN 1 */

// /* USER CODE END 1 */
/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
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
#include "can.h"
#include "RTT_Debug.h"
#include "usart.h"
#include "IAP.h"




/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

CAN_HandleTypeDef hcan;

/* CAN init function */
void MX_CAN_Init(void)
{

  /* USER CODE BEGIN CAN_Init 0 */

  /* USER CODE END CAN_Init 0 */

  /* USER CODE BEGIN CAN_Init 1 */

  /* USER CODE END CAN_Init 1 */
  hcan.Instance = CAN1;
  hcan.Init.Prescaler = 18;
  hcan.Init.Mode = CAN_MODE_NORMAL;
  hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan.Init.TimeSeg1 = CAN_BS1_2TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_5TQ;
  hcan.Init.TimeTriggeredMode = DISABLE;
  hcan.Init.AutoBusOff = DISABLE;
  hcan.Init.AutoWakeUp = DISABLE;
  hcan.Init.AutoRetransmission = DISABLE;
  // hcan.Init.ReceiveFifoLocked = DISABLE;
  hcan.Init.ReceiveFifoLocked = ENABLE;

  hcan.Init.TransmitFifoPriority = DISABLE;

  if (HAL_CAN_Init(&hcan) != HAL_OK)
  {
    // Error_Handler();
    DBG_log("HAL_CAN_Init error\r\n");
  }
  CAN_FilterTypeDef sFilterConfig;

    sFilterConfig.FilterBank = 0;
  sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
  sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
  sFilterConfig.FilterIdHigh = 0x0000;
  sFilterConfig.FilterIdLow = 0x0000;
  sFilterConfig.FilterMaskIdHigh = 0x0000;
  sFilterConfig.FilterMaskIdLow = 0x0000;
  sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
  sFilterConfig.FilterActivation = CAN_FILTER_ENABLE;
  sFilterConfig.SlaveStartFilterBank = 14;


if(HAL_CAN_ConfigFilter(&hcan, &sFilterConfig) != HAL_OK)
{
  // Error_Handler();
  DBG_log("HAL_CAN_ConfigFilter error\r\n");
}
if(HAL_CAN_Start(&hcan) != HAL_OK)
{
  // Error_Handler();
  DBG_log("HAL_CAN_Start error\r\n");
}
if(HAL_CAN_ActivateNotification(&hcan,CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
{
  // Error_Handler();
  DBG_log("HAL_CAN_ActivateNotification error\r\n");
}   



  /* USER CODE BEGIN CAN_Init 2 */

  /* USER CODE END CAN_Init 2 */

}

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    __HAL_RCC_CAN1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**CAN GPIO Configuration
    PB8     ------> CAN_RX
    PB9     ------> CAN_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    __HAL_AFIO_REMAP_CAN1_2();

    /* CAN1 interrupt Init */
    HAL_NVIC_SetPriority(USB_LP_CAN1_RX0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);
    HAL_NVIC_SetPriority(CAN1_RX1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX1_IRQn);
  /* USER CODE BEGIN CAN1_MspInit 1 */

  /* USER CODE END CAN1_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN1_CLK_DISABLE();

    /**CAN GPIO Configuration
    PB8     ------> CAN_RX
    PB9     ------> CAN_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_8|GPIO_PIN_9);

    /* CAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USB_LP_CAN1_RX0_IRQn);
    HAL_NVIC_DisableIRQ(CAN1_RX1_IRQn);
  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */


/* USER CODE BEGIN 1 */
CAN_TxHeaderTypeDef 	TxHeader= {
  .RTR = CAN_RTR_DATA,
  .IDE = CAN_ID_STD,
  .StdId = 1,
  .TransmitGlobalTime = DISABLE,
  .DLC = 8,
};
/* USER CODE END 1 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

/* USER CODE BEGIN 1 */
uint8_t User_CAN_RxData[8]={0};
uint8_t SHUTTER_CAN_RX[8] = {0};
uint8_t can_rx_flag = 0;

CAN_RxHeaderTypeDef   RxHeader;
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)//can接收中断回调函数
{
//  uint8_t can_rx_string[30] = {0};
  memset(User_CAN_RxData,0,sizeof(User_CAN_RxData));
  if(hcan->Instance==CAN1)
  {
    HAL_CAN_GetRxMessage(hcan,CAN_FILTER_FIFO0,&RxHeader,User_CAN_RxData);

    if(RxHeader.StdId == 0x06)//接收ID为00 00 00 04的can包
    {
        can_rx_flag = 1;
        memset(SHUTTER_CAN_RX,0,8);
        memcpy((uint8_t *)SHUTTER_CAN_RX,(uint8_t *)User_CAN_RxData,8);
        // DBG_log("get_data\r\n");

        if(SHUTTER_CAN_RX[0] == IAP_FRAME_HEAD && SHUTTER_CAN_RX[7] == IAP_FRAME_TAIL)
        {
          //符合包头//包尾的数据帧，才进入CAN_IAP 流程
          IAP_COMMAND_handler(SHUTTER_CAN_RX, 8);

        }

    }

  }

}

void delay_us(uint32_t us)
{
    volatile uint32_t cnt = us * 18;  // 72M / 4cycle * 1μs ≈ 18
    while (cnt--)
    {
        __NOP();
    }
}

// void JN_Can_Send_by_id(uint8_t *pbuffer,uint16_t len,uint8_t id)
// {
//   uint8_t ret = 0;

//   uint32_t can_test_TxMailbox = 0;;
//       TxHeader.StdId = id;
//     TxHeader.ExtId = id;
//   	TxHeader.IDE=CAN_ID_STD;    //使用标准�??????
// 	TxHeader.RTR=CAN_RTR_DATA;  //数据�??????
//   TxHeader.DLC=8;   
//   ret = HAL_CAN_AddTxMessage(&hcan,&TxHeader,pbuffer,&can_test_TxMailbox);
//   {

//   // if(ret == HAL_OK)
//   //     DBG_log("CAN HAL_OK\r\n");
//   // else if(ret ==HAL_ERROR)
//   //   DBG_log("CAN HAL_ERROR\r\n");
//   // else if(ret ==HAL_BUSY)
//   //   DBG_log("CAN HAL_BUSY\r\n");
//   // else if(ret ==HAL_TIMEOUT)
//   //   DBG_log("CAN HAL_TIMEOUT\r\n");
//   }
//   // HAL_Delay(5);
//   // delay_us(30);
// }



/* USER CODE END 1 */














