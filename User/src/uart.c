/*
  ******************************************************************************
  * Copyright (c) 2024 Yspring.
  * All rights reserved..
  * @file    uart.C
  * @author  Yspring Firmware Team  
  * @brief   uart Source Code.
  ******************************************************************************      
*/

#include "uart.h"   
#include "ys32t031.h"
#include "bsp.h"


#if 0
// UART1 初始化配置
void UART1_Configuration(void)
{
  LL_UART_InitTypeDef UART_InitStructure= {0};

  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_UART1);

  LL_UART_DeInit(UART1);
  LL_UART_StructInit(&UART_InitStructure);
  UART_InitStructure.BaudRate = 9600;
  UART_InitStructure.DataWidth = LL_UART_DATAWIDTH_8B;
  UART_InitStructure.StopBits = LL_UART_STOPBITS_1;
  UART_InitStructure.Parity = LL_UART_PARITY_NONE;
  UART_InitStructure.TransferDirection = LL_UART_DIRECTION_TX_RX;
  LL_UART_Init(UART1, &UART_InitStructure);

   LL_UART_EnableDMAReq_TX(UART1);
  
   LL_UART_EnableIT_RXNE(UART1); ////使能UART1的接收中断
   LL_UART_EnableIT_TC(UART1);
   
    LL_UART_Enable(UART1);
}


#if 0
/*********************************************************************************
* Function    : UART Configuration
* Description : Configuration UART
* Parameter   ：Baudrate
* Retval      : NONE
**********************************************************************************/
void UART_Configuration(uint32_t Baudrate)
{
    LL_UART_InitTypeDef UART_InitStructure= {0};
    LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
    LL_RCC_ClocksTypeDef RCC_CLOCKS = {0};
    
    LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOA);
    LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_UART1); 
    
    LL_UART_DeInit(UART1);    
    /******************************************************************
                  CONFIG PA9 AS UART TX PIN
    *******************************************************************/
    GPIO_InitStruct.Pin 				= LL_GPIO_PIN_9;
    GPIO_InitStruct.Mode 				= LL_GPIO_MODE_ALTERNATE;
    GPIO_InitStruct.Speed 			    = LL_GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.OutputType 	        = LL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.Pull 				= LL_GPIO_PULL_UP;
    GPIO_InitStruct.Alternate 	        = LL_GPIO_AF_1;
    LL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    /******************************************************************
                  CONFIG PA10 AS UART RX PIN
    *******************************************************************/
    GPIO_InitStruct.Pin 				= LL_GPIO_PIN_10;
    GPIO_InitStruct.Mode 				= LL_GPIO_MODE_ALTERNATE;
    GPIO_InitStruct.Speed 			    = LL_GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.OutputType 	        = LL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.Pull 				= LL_GPIO_PULL_UP;
    GPIO_InitStruct.Alternate 	        = LL_GPIO_AF_1;
    LL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /***************************************************************************
    UART Parameter Initialization:  BaudRate     DataWidth   StopBit  ParityBit
                                    115200         8         1        0(NO)
    ***************************************************************************/
    UART_InitStructure.BaudRate = Baudrate;                       
    UART_InitStructure.DataWidth = LL_UART_DATAWIDTH_8B;        
    UART_InitStructure.StopBits = LL_UART_STOPBITS_1;             
    UART_InitStructure.Parity = LL_UART_PARITY_NONE ;               
    UART_InitStructure.TransferDirection = LL_UART_DIRECTION_TX_RX;    
    LL_UART_Init(UART1, &UART_InitStructure);                          

    LL_UART_Enable(UART1); 
    
    LL_RCC_GetSystemClocksFreq(&RCC_CLOCKS);
 
    HCLK = (RCC_CLOCKS.HCLK_Frequency)/Freq_M;
    PCLK = (RCC_CLOCKS.PCLK_Frequency)/Freq_M;
    
    printf("MCU is running, HCLK=%dMHz, PCLK=%dMHz\n",HCLK,PCLK);
    
    LL_UART_EnableDMAReq_RX(UART1);
    LL_UART_EnableDMAReq_TX(UART1);

    
    NVIC_SetPriority(UART1_IRQn, 3);
    NVIC_EnableIRQ(UART1_IRQn); //配置NVIC支持UART1
	
	LL_UART_DisableIT_RXNE(UART1); //使能UART1的接收中断
	LL_UART_EnableIT_IDLE(UART1); //使能UART1的空闲中断
    LL_UART_ClearFlag_IDLE(UART1);

    

}

#endif 

void UART1_Int_Call(void)
{

  volatile uint8_t data ;

   if(LL_UART_IsActiveFlag_RXNE(UART1)&& LL_UART_IsEnabledIT_RXNE(UART1))
  {
    /* USER CODE BEGIN Code_UART1_Int_Call_UART_FLAG_RXNE */
     // UART_ReceiveData(UART1);
     data = LL_UART_ReceiveData8(UART1);
	 usart1_isr_callback_handler(data);
    
    /* USER CODE END Code_UART1_Int_Call_UART_FLAG_RXNE */
  }

  if(LL_UART_IsActiveFlag_ORE(UART1)){

     volatile uint32_t dummy_read = UART1->RDR;

      ((void)dummy_read);

  }

  if (LL_UART_IsActiveFlag_TC(UART1) && LL_UART_IsEnabledIT_TC(UART1))
  {
    /* USER CODE BEGIN Code_UART1_Int_Call_UART_FLAG_TC */
    
    /* USER CODE END Code_UART1_Int_Call_UART_FLAG_TC */
    LL_UART_ClearFlag_TC(UART1);
  }

  UART1->ICR = 0xFF;
}









#if 0
/**
  * @brief  UART2 DMA 发送函数（非阻塞）
  */
void UART2_DMA_Wifi_Send(const uint8_t *pData, uint16_t Size)
{

  /* 1. 安全边界检查：指针为空或长度为0时直接退出，拒绝非法非法操作 */
  if (pData == NULL || Size == 0) return ;
  
  while(LL_DMA_IsEnabledChannel(DMA, LL_DMA_CHANNEL_2));
  LL_DMA_ClearFlag_TC2(DMA);

  LL_DMA_SetMemoryAddress(DMA, LL_DMA_CHANNEL_2, (uint32_t)pData);
  LL_DMA_SetDataLength(DMA, LL_DMA_CHANNEL_2, Size);

  LL_DMA_EnableChannel(DMA, LL_DMA_CHANNEL_2);
}


#endif 

#endif 

/****************************************************************************
	**
	*Function Name:void UART1_Int_Call(void)
	*Function :  be used to ISR to display board  communication
	*Input Ref:NO
	*Return Ref:NO
	*
******************************************************************************/
void UART1_Int_Call(void)
{
  uint8_t res;

  if(LL_UART_IsActiveFlag_RXNE(UART1)&& LL_UART_IsEnabledIT_RXNE(UART1))
  {
    /* USER CODE BEGIN Code_UART1_Int_Call_UART_FLAG_RXNE */
    // UART_ReceiveData(UART1);
	res = UART1->RDR;

	usart1_isr_callback_handler(res);
    
    /* USER CODE END Code_UART1_Int_Call_UART_FLAG_RXNE */
  }

  if (LL_UART_IsActiveFlag_TC(UART1) && LL_UART_IsEnabledIT_TC(UART1))
  {
    /* USER CODE BEGIN Code_UART1_Int_Call_UART_FLAG_TC */
    
    /* USER CODE END Code_UART1_Int_Call_UART_FLAG_TC */
    LL_UART_ClearFlag_TC(UART1);
  }

  UART1->ICR = 0xFF;
}

/* USER CODE END fputc */

// UART1 初始化配置
void UART1_Configuration(void)
{
  LL_UART_InitTypeDef UART_InitStructure= {0};

  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_UART1);

  LL_UART_DeInit(UART1);
  LL_UART_StructInit(&UART_InitStructure);
  UART_InitStructure.BaudRate = 9600;
  UART_InitStructure.DataWidth = LL_UART_DATAWIDTH_8B;
  UART_InitStructure.StopBits = LL_UART_STOPBITS_1;
  UART_InitStructure.Parity = LL_UART_PARITY_NONE;
  UART_InitStructure.TransferDirection = LL_UART_DIRECTION_TX_RX;
  LL_UART_Init(UART1, &UART_InitStructure);

  //2026-12-26
  LL_UART_EnableDMAReq_TX(UART1);

  LL_UART_EnableIT_RXNE(UART1);
  LL_UART_EnableIT_TC(UART1);

  LL_UART_Enable(UART1);
}
/****************************************************************************
	**
	*Function Name:void UART2_Int_Call(void)
	*Function :  be used to ISR to wifi board  communication
	*Input Ref:NO
	*Return Ref:NO
	*
******************************************************************************/
void UART2_Int_Call(void)
{
  uint8_t res;


  if(LL_UART_IsActiveFlag_RXNE(UART2)&& LL_UART_IsEnabledIT_RXNE(UART2))
  {
    /* USER CODE BEGIN Code_UART2_Int_Call_UART_FLAG_RXNE */
    // UART_ReceiveData(UART2);
      res = UART2->RDR;
      usart2_rx_callback_invoke(res);
    /* USER CODE END Code_UART2_Int_Call_UART_FLAG_RXNE */
  }

  if (LL_UART_IsActiveFlag_TC(UART2) && LL_UART_IsEnabledIT_TC(UART2))
  {
    /* USER CODE BEGIN Code_UART2_Int_Call_UART_FLAG_TC */
    
    /* USER CODE END Code_UART2_Int_Call_UART_FLAG_TC */
    LL_UART_ClearFlag_TC(UART2);
  }

  UART2->ICR = 0xFF;
}

// UART2 初始化配置
void UART2_Configuration(void)
{
  LL_UART_InitTypeDef UART_InitStructure= {0};

  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_UART2);

  LL_UART_DeInit(UART2);
  LL_UART_StructInit(&UART_InitStructure);
  UART_InitStructure.BaudRate = 115200;
  UART_InitStructure.DataWidth = LL_UART_DATAWIDTH_8B;
  UART_InitStructure.StopBits = LL_UART_STOPBITS_1;
  UART_InitStructure.Parity = LL_UART_PARITY_NONE;
  UART_InitStructure.TransferDirection = LL_UART_DIRECTION_TX_RX;
  LL_UART_Init(UART2, &UART_InitStructure);

  //2026-12-26
  LL_UART_EnableDMAReq_TX(UART2);

  LL_UART_EnableIT_RXNE(UART2);
  LL_UART_EnableIT_TC(UART2);

  LL_UART_Enable(UART2);
}






/************************************************
函数名称 ： UART_TX_DMA_CH2
功    能 ： 串口1DMA 通道2发送配置
参    数 ： NULL
返 回 值 ： 无
*************************************************/
void UART1_TX_RX_DMA_Init(void)
{

    LL_DMA_InitTypeDef DMA_InitStructure;
        
    LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_SYSCFG);                           //´ò¿ªSYSÊ±ÖÓ
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA);                              //´ò¿ªDMAÊ±ÖÓ

    LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_2);
  //  LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_3);

    while( ((DMA_CHANNEL2 -> CCR) & 0x1) != 0x00);
  //  while( ((DMA_CHANNEL1 -> CCR) & 0x1) != 0x00);


    DMA_InitStructure.PeriphOrM2MSrcAddress  = (uint32_t)&UART1->TDR;                  //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÄ¿µÄÍâÉèµØÖ·
    DMA_InitStructure.MemoryOrM2MDstAddress  = (uint32_t)&outputBuf[0];                   //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÔ´ÄÚ´æµØÖ·
    DMA_InitStructure.Direction              = LL_DMA_DIRECTION_MEMORY_TO_PERIPH;      //Ö¸¶¨DMA°áÒÆ·½Ïò:ÄÚ´æ->ÍâÉè
    DMA_InitStructure.Mode                   = LL_DMA_MODE_NORMAL;                     //ÆÕÍ¨Ä£Ê½
    DMA_InitStructure.PeriphOrM2MSrcIncMode  = LL_DMA_PERIPH_NOINCREMENT;              //Ä¿µÄÍâÉèµØÖ·²»×ÔÔö
    DMA_InitStructure.MemoryOrM2MDstIncMode  = LL_DMA_MEMORY_INCREMENT;                //Ô´ÄÚ´æµØÖ·×ÔÔö
    DMA_InitStructure.PeriphOrM2MSrcDataSize = LL_DMA_PDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.MemoryOrM2MDstDataSize = LL_DMA_MDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.NbData                 = sizeof(BUFFER);                         //Ö¸¶¨DMA»º³åÇø´óÐ¡
    DMA_InitStructure.Priority               = LL_DMA_PRIORITY_HIGH;                   //Ö¸¶¨¸ßÓÅÏÈ¼¶
    LL_DMA_Init(DMA, LL_DMA_CHANNEL_2, &DMA_InitStructure);                            //ÅäÖÃDMAÍ¨µÀ2
 #if 0      
    DMA_InitStructure.PeriphOrM2MSrcAddress  = (uint32_t)&UART1->RDR;                  //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÔ´ÍâÉèµØÖ·
    DMA_InitStructure.MemoryOrM2MDstAddress  = (uint32_t)&BUFFER[0];                   //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÄ¿±êÄÚ´æµØÖ·
    DMA_InitStructure.Direction              = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;      //Ö¸¶¨DMA°áÒÆ·½Ïò:ÍâÉè->ÄÚ´æ
    DMA_InitStructure.Mode                   = LL_DMA_MODE_NORMAL;                     //ÆÕÍ¨Ä£Ê½
    DMA_InitStructure.PeriphOrM2MSrcIncMode  = LL_DMA_PERIPH_NOINCREMENT;              //Ô´ÍâÉèµØÖ·²»×ÔÔö
    DMA_InitStructure.MemoryOrM2MDstIncMode  = LL_DMA_MEMORY_INCREMENT;                //Ä¿±êÄÚ´æµØÖ·×ÔÔö
    DMA_InitStructure.PeriphOrM2MSrcDataSize = LL_DMA_PDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.MemoryOrM2MDstDataSize = LL_DMA_MDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.NbData                 = sizeof(BUFFER);                         //Ö¸¶¨DMA»º³åÇø´óÐ¡
    DMA_InitStructure.Priority               = LL_DMA_PRIORITY_HIGH;                   //Ö¸¶¨¸ßÓÅÏÈ¼¶
    LL_DMA_Init(DMA, LL_DMA_CHANNEL_1, &DMA_InitStructure);                            //ÅäÖÃDMAÍ¨µÀ3
  #endif 
    LL_SYSCFG_SetDMARemap_CH2(LL_SYSCFG_DMA_MAP_UART1_TX);                          //Ó³ÉäDMAÍ¨µÀ2×÷Îª´®¿Ú1µÄ·¢ËÍ¹¦ÄÜ
   // LL_SYSCFG_SetDMARemap_CH1(LL_SYSCFG_DMA_MAP_UART1_RX);                          //Ó³ÉäDMAÍ¨µÀ3×÷Îª´®¿Ú1µÄ½ÓÊÕ¹¦ÄÜ
    
    //LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_2);
	 LL_DMA_EnableChannel(DMA,LL_DMA_CHANNEL_2);
  //  LL_DMA_EnableChannel(DMA,LL_DMA_CHANNEL_1);

}


/************************************************
函数名称 ： UART2_TX_DMA_CH2
功    能 ： 串口1DMA 通道4发送配置
参    数 ： NULL
返 回 值 ： 无
*************************************************/
void UART2_TX_RX_DMA_Init(void)
{

    LL_DMA_InitTypeDef DMA_InitStructure;
        
    LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_SYSCFG);                           //´ò¿ªSYSÊ±ÖÓ
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA);                              //´ò¿ªDMAÊ±ÖÓ

    LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_4);
  //  LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_3);

    while( ((DMA_CHANNEL4 -> CCR) & 0x1) != 0x00);
  //  while( ((DMA_CHANNEL1 -> CCR) & 0x1) != 0x00);


    DMA_InitStructure.PeriphOrM2MSrcAddress  = (uint32_t)&UART2->TDR;                  //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÄ¿µÄÍâÉèµØÖ·
    DMA_InitStructure.MemoryOrM2MDstAddress  = (uint32_t)&outputBuf[0];                   //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÔ´ÄÚ´æµØÖ·
    DMA_InitStructure.Direction              = LL_DMA_DIRECTION_MEMORY_TO_PERIPH;      //Ö¸¶¨DMA°áÒÆ·½Ïò:ÄÚ´æ->ÍâÉè
    DMA_InitStructure.Mode                   = LL_DMA_MODE_NORMAL;                     //ÆÕÍ¨Ä£Ê½
    DMA_InitStructure.PeriphOrM2MSrcIncMode  = LL_DMA_PERIPH_NOINCREMENT;              //Ä¿µÄÍâÉèµØÖ·²»×ÔÔö
    DMA_InitStructure.MemoryOrM2MDstIncMode  = LL_DMA_MEMORY_INCREMENT;                //Ô´ÄÚ´æµØÖ·×ÔÔö
    DMA_InitStructure.PeriphOrM2MSrcDataSize = LL_DMA_PDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.MemoryOrM2MDstDataSize = LL_DMA_MDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.NbData                 = sizeof(BUFFER);                         //Ö¸¶¨DMA»º³åÇø´óÐ¡
    DMA_InitStructure.Priority               = LL_DMA_PRIORITY_HIGH;                   //Ö¸¶¨¸ßÓÅÏÈ¼¶
    LL_DMA_Init(DMA, LL_DMA_CHANNEL_4, &DMA_InitStructure);                            //ÅäÖÃDMAÍ¨µÀ2
 #if 0      
    DMA_InitStructure.PeriphOrM2MSrcAddress  = (uint32_t)&UART1->RDR;                  //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÔ´ÍâÉèµØÖ·
    DMA_InitStructure.MemoryOrM2MDstAddress  = (uint32_t)&BUFFER[0];                   //Ö¸¶¨DMA°áÒÆ¶ÔÓ¦µÄÄ¿±êÄÚ´æµØÖ·
    DMA_InitStructure.Direction              = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;      //Ö¸¶¨DMA°áÒÆ·½Ïò:ÍâÉè->ÄÚ´æ
    DMA_InitStructure.Mode                   = LL_DMA_MODE_NORMAL;                     //ÆÕÍ¨Ä£Ê½
    DMA_InitStructure.PeriphOrM2MSrcIncMode  = LL_DMA_PERIPH_NOINCREMENT;              //Ô´ÍâÉèµØÖ·²»×ÔÔö
    DMA_InitStructure.MemoryOrM2MDstIncMode  = LL_DMA_MEMORY_INCREMENT;                //Ä¿±êÄÚ´æµØÖ·×ÔÔö
    DMA_InitStructure.PeriphOrM2MSrcDataSize = LL_DMA_PDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.MemoryOrM2MDstDataSize = LL_DMA_MDATAALIGN_BYTE;                 //Ö¸¶¨°áÒÆµÄÊý¾Ý¿éÎª1×Ö½Ú
    DMA_InitStructure.NbData                 = sizeof(BUFFER);                         //Ö¸¶¨DMA»º³åÇø´óÐ¡
    DMA_InitStructure.Priority               = LL_DMA_PRIORITY_HIGH;                   //Ö¸¶¨¸ßÓÅÏÈ¼¶
    LL_DMA_Init(DMA, LL_DMA_CHANNEL_1, &DMA_InitStructure);                            //ÅäÖÃDMAÍ¨µÀ3
  #endif 
    LL_SYSCFG_SetDMARemap_CH2(LL_SYSCFG_DMA_MAP_UART2_TX);                          //Ó³ÉäDMAÍ¨µÀ2×÷Îª´®¿Ú1µÄ·¢ËÍ¹¦ÄÜ
   // LL_SYSCFG_SetDMARemap_CH1(LL_SYSCFG_DMA_MAP_UART1_RX);                          //Ó³ÉäDMAÍ¨µÀ3×÷Îª´®¿Ú1µÄ½ÓÊÕ¹¦ÄÜ
    
    //LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_2);
	 LL_DMA_EnableChannel(DMA,LL_DMA_CHANNEL_4);
  //  LL_DMA_EnableChannel(DMA,LL_DMA_CHANNEL_1);

}
/**
  * @brief  UART1 DMA 发送函数（非阻塞）
  * @param  pData: 待发送的数据缓冲区指针
  * @param  Size:  发送数据长度
  */
void UART1_DMA_Disp_Send(const uint8_t *pData, uint16_t Size)
{

   uint32_t timeout = 100000;

  /* 1. 安全边界检查：指针为空或长度为0时直接退出，拒绝非法非法操作 */
  if (pData == NULL || Size == 0) return ;
  /* 1. 等待上一次 DMA 发送完成（如果通道还开启着，说明还没发完） */
 // while(LL_DMA_IsActiveFlag_TC2(DMA)!= SET);  //wait transmit finish     
  while(LL_DMA_IsEnabledChannel(DMA, LL_DMA_CHANNEL_2) && LL_DMA_GetDataLength(DMA,LL_DMA_CHANNEL_2) > 0)
  {

        if (--timeout == 0)
		 {
			 break; /* 超时保护，防止极端异常下卡死触发看门狗复位 */
		 }

  }
  

  LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_2);
  /* 2. 清除通道 2 的传输完成标志位 */
  LL_DMA_ClearFlag_TC2(DMA);

  /* 3. 动态重新配置内存地址和数据长度 */
  LL_DMA_SetMemoryAddress(DMA, LL_DMA_CHANNEL_2, (uint32_t)pData);
  LL_DMA_SetDataLength(DMA, LL_DMA_CHANNEL_2, Size);


   /* 4. 确保 UART TX DMA 请求已使能，再启动 DMA */
   //LL_UART_EnableDMAReq_TX(UART1);

  /* 4. 使能 DMA 通道，立刻启动硬件级发送 */
  LL_DMA_EnableChannel(DMA, LL_DMA_CHANNEL_2);
}


/**
  * @brief  UART2 DMA 发送函数（非阻塞）
  * @param  pData: 待发送的数据缓冲区指针
  * @param  Size:  发送数据长度
  */
void UART2_DMA_Disp_Send(const uint8_t *pData, uint16_t Size)
{

     uint32_t timeout = 100000;

  /* 1. 安全边界检查：指针为空或长度为0时直接退出，拒绝非法非法操作 */
  if (pData == NULL || Size == 0) return ;
  
  /* 1. 等待上一次 DMA 发送完成（如果通道还开启着，说明还没发完） */
 // while(LL_DMA_IsActiveFlag_TC2(DMA)!= SET);  //wait transmit finish     
  while(LL_DMA_IsEnabledChannel(DMA, LL_DMA_CHANNEL_4) && LL_DMA_GetDataLength(DMA,LL_DMA_CHANNEL_4) > 0);
//  {


//         if (--timeout == 0)
//		 {
//			 break; /* 超时保护，防止极端异常下卡死触发看门狗复位 */
//		 }


//  }


  LL_DMA_DisableChannel(DMA,LL_DMA_CHANNEL_4);
  /* 2. 清除通道 4 的传输完成标志位 */
  LL_DMA_ClearFlag_TC4(DMA);

  /* 3. 动态重新配置内存地址和数据长度 */
  LL_DMA_SetMemoryAddress(DMA, LL_DMA_CHANNEL_4, (uint32_t)pData);
  LL_DMA_SetDataLength(DMA, LL_DMA_CHANNEL_4, Size);

  /* 4. 使能 DMA 通道，立刻启动硬件级发送 */
  LL_DMA_EnableChannel(DMA, LL_DMA_CHANNEL_4);
}



/*********************************************************************************
* Function    : Fputc
* Description : Remapping Printf
* Parameter   £ºCharacter
* Retval      : Character
**********************************************************************************/
int fputc(int ch, FILE *f)
{
    LL_UART_TransmitData8(UART1, ch);
    while(LL_UART_IsActiveFlag_TC(UART1) == RESET);    
    return ch;
}



// 自己写一个安全的、绝对不依赖 C 库的字符发送函数
void My_UART_SendChar(uint8_t ch) 
{
    // 只有时钟开启且寄存器有效时，这样写才安全
    // 如果怕卡死，这里甚至不需要等
    UART1->TDR = ch; 
}



