#include "bsp.h"




uint8_t  inputCmd[30];
uint8_t  wifiInputBuf[1];
//uint8_t test_counter;
//uint8_t test_counter_usat1;

uint8_t rx_wifi_data[7];

//uint8_t wifi_rx_temp_data[25];


static uint8_t transferSize;
uint8_t outputBuf[MAX_BUFFER_SIZE];

volatile uint8_t transOngoingFlag;
volatile uint8_t usart2_transOngoingFlag;



void send_usart1_data(const uint8_t *pdata,uint8_t length)
{
   UART1_DMA_Disp_Send(pdata, length);
}


/********************************************************************************
	**
	*Function Name:sendData_Real_TimeHum(uint8_t hum,uint8_t temp)
	*Function :
	*Input Ref: humidity value and gpro_t.dht11_temperature value
	*Return Ref:NO
	*
*******************************************************************************/
void sendData_Real_TimeHum(uint8_t hum,uint8_t temp)
{

	//crc=0x55;
	outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
	outputBuf[1]=FRAME_NUM; //main board device No: 0x10
	outputBuf[2]=0x1A; //command : gpro_t.dht11_temperature of value 
	outputBuf[3]=0x0F; // 0x0F : is data ,don't command data.
	outputBuf[4]= 0x02; //data of length: 0x01 - 2 byte.
	outputBuf[5] =hum;
    outputBuf[6] =temp;

    outputBuf[7] = 0xFE;
    outputBuf[8] = bcc_check(outputBuf,8);
	
	//for(i=3;i<6;i++) crc ^= outputBuf[i];
	//outputBuf[i]=crc;
	transferSize=9;
	//usart1_dma_send(outputBuf,transferSize);
	send_usart1_data(outputBuf,transferSize);
//	if(transferSize)
//	{
//		while(transOngoingFlag); //UART interrupt transmit flag ,disable one more send data.
//		transOngoingFlag=1;
//		HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//	}



}
/********************************************************************************
    **
    *Function Name:void SendWifiData_To_PanelTime(uint8_t hours,uint8_t minutes,uint8_t seconds)
    *Function :
    *Input Ref: hours,minutes,seconds of beijing time 
    *Return Ref:NO
    *
*******************************************************************************/
void SendWifiData_To_PanelTime(uint8_t hours,uint8_t minutes,uint8_t seconds)
{
    outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
	outputBuf[1]=0x10; //mainboard device No: 
	outputBuf[2]=0x1C; //command : is data of hours and minutes and seconds.
	outputBuf[3]=0x0F; // 0x0F : is data ,don't command data.
	outputBuf[4]= 0x03; //data of length: 0x01 - 3 byte.
	outputBuf[5]= hours; //	
	outputBuf[6]= minutes; //	
	outputBuf[7]= seconds; //	

    outputBuf[8] = 0xFE;
    outputBuf[9] = bcc_check(outputBuf,9);

	transferSize=10;
	
	send_usart1_data(outputBuf,transferSize);
//	if(transferSize)
//	{
//	while(transOngoingFlag); //UART interrupt transmit flag ,disable one more send data.
//	transOngoingFlag=1;
//	HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//	}
}

/*********************************************************
 * 
 * Function Name:void SendData_Temp_Data(uint8_t tdata)
 * Function:send gpro_t.dht11_temperature value 
 * 
*********************************************************/
void SendData_Set_Command(uint8_t cmd,uint8_t data)
{
    outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
	outputBuf[1]= 0x10; //main board device Number:is 0x10
	outputBuf[2]=cmd; // command type = 0x06 ->buzzer sound open or not
	outputBuf[3]= data; // command order -> 01 - buzzer sound done, 00- don't buzzer sound 
	outputBuf[4]=0x00; // data is length: 00 ->don't data 
	outputBuf[5]=0xFE; // frame of end code -> 0xFE.
    outputBuf[6] = bcc_check(outputBuf,6);


		transferSize=7;

		send_usart1_data(outputBuf,transferSize);
//		if(transferSize)
//		{
//			while(transOngoingFlag);
//			transOngoingFlag=1;
//			HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//		}
	
}
/********************************************************************************
    **
    *Function Name:void SendWifiData_To_PanelWindSpeed(uint8_t dat1)
    *Function :
    *Input Ref: dat1- fan of grade value 
    *Return Ref:NO
    *
*******************************************************************************/
void SendWifiData_To_PanelWindSpeed(uint8_t dat1)
{
   
	    outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
        outputBuf[1]=0x10; //device No: 01
        outputBuf[2]=0x1E; //command type: fan speed of value 
        outputBuf[3]=0x0F; // 0x0F : is data ,don't command data.
        outputBuf[4]= 0x01; //data of length: 0x01 - 2 byte.
        outputBuf[5] =dat1;
    
    
        outputBuf[6] = 0xFE;
        outputBuf[7] = bcc_check(outputBuf,7);
        
        transferSize=8;
		send_usart1_data(outputBuf,transferSize);
//        if(transferSize)
//        {
//            while(transOngoingFlag); //UART interrupt transmit flag ,disable one more send data.
//            transOngoingFlag=1;
//            HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//        }

}

/********************************************************************************
    **
    *Function Name:void SendWifiData_To_Cmd(uint8_t cmd,uint8_t data)
    *Function : commad order , data -command type
    *Input Ref: commad order , data -command type
    *Return Ref:NO
    *
*******************************************************************************/
void SendWifiData_To_Cmd(uint8_t cmd,uint8_t data)
{
        outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
        outputBuf[1]=0x10; //main board device No: 0x10
        outputBuf[2]=cmd; //command type: fan speed of value 
        outputBuf[3]=data; // 0x0F : is data ,don't command order.
        outputBuf[4]= 0x0; // don't data ,onlay is command order,recieve data is 1byte .
       
        outputBuf[5] = 0xFE; //frame is end of byte.
        outputBuf[6] = bcc_check(outputBuf,6);
        
        transferSize=7;
		send_usart1_data(outputBuf,transferSize);
//        if(transferSize)
//        {
//            while(transOngoingFlag); //UART interrupt transmit flag ,disable one more send data.
//            transOngoingFlag=1;
//            HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//        }
	
}
//
void SendWifiData_olderCmd(uint8_t cmd,uint8_t data)
{
        outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
        outputBuf[1]=0x10; //main board device No: 0x10
        outputBuf[2]=cmd; //command type: fan speed of value 
        outputBuf[3]=data; // 0x0F : is data ,don't command order.
       // outputBuf[4]= 0x0; // don't data ,onlay is command order,recieve data is 1byte .
       
        outputBuf[4] = 0xFE; //frame is end of byte.
        outputBuf[5] = bcc_check(outputBuf,5);
        
        transferSize=6;
		send_usart1_data(outputBuf,transferSize);
//        if(transferSize)
//        {
//            while(transOngoingFlag); //UART interrupt transmit flag ,disable one more send data.
//            transOngoingFlag=1;
//            HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//        }
	
}


/********************************************************************************
    **
    *Function Name:void SendWifiData_To_Cmd(uint8_t cmd,uint8_t data)
    *Function : commad order , data -command type
    *Input Ref: commad order , data -command type
    *Return Ref:NO
    *
*******************************************************************************/
void SendWifiData_To_Data(uint8_t cmd,uint8_t data)
{
        outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
        outputBuf[1]=0x10; //main board device No: 0x10
        outputBuf[2]=cmd; //command type: fan speed of value 
        outputBuf[3]=0x0F; // 0x0F : is data ,don't command order.
        outputBuf[4]= 0x01; // don't data ,onlay is command order,recieve data is 1byte .
        outputBuf[5]= data; // don't data 
        
        outputBuf[6] = 0xFE;
        outputBuf[7] = bcc_check(outputBuf,7);
        
        transferSize=8;
		send_usart1_data(outputBuf,transferSize);
//        if(transferSize)
//        {
//            while(transOngoingFlag); //UART interrupt transmit flag ,disable one more send data.
//            transOngoingFlag=1;
//            HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//        }
	
}

/********************************************************************************
    **
    *Function Name
    *Function : commad order , data -command type
    *Input Ref: commad order , data -command type
    *Return Ref:NO
    *
*******************************************************************************/
void SendWifiData_Answer_Cmd(uint8_t cmd ,uint8_t data)
{
        outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
        outputBuf[1]=0x10; //main board device No: 0x10
        outputBuf[2]=0xFF; // answer cmd :
        outputBuf[3]= cmd; // 0x0F : is data ,don't command order.
        outputBuf[4]= data; // don't data ,onlay is command order,recieve data is 1byte .
       
        outputBuf[5] = 0xFE; //frame is end of byte.
        outputBuf[6] = bcc_check(outputBuf,6);
        
        transferSize=7;
		send_usart1_data(outputBuf,transferSize);
//        if(transferSize)
//        {
//            while(transOngoingFlag); //UART interrupt transmit flag ,disable one more send data.
//            transOngoingFlag=1;
//            HAL_UART_Transmit_IT(&huart1,outputBuf,transferSize);
//        }
	
}

/********************************************************************************
    **
    *Function Name
    *Function : commad order , data -command type
    *Input Ref: commad order , data -command type
    *Return Ref:NO
    *
*******************************************************************************/
void send_cmd_disp_heartbeat(void)
{
        outputBuf[0]=FRAME_MAIN_HEADER; //main board of ID :0X5A
        outputBuf[1]=0x10; //main board device No: 0x10
        outputBuf[2]=0xFC; // answer cmd :
        outputBuf[3]= 0x01; // 0x0F : is data ,don't command order.
        outputBuf[4]= 0x00; // don't data ,onlay is command order,recieve data is 1byte .
       
        outputBuf[5] = 0xFE; //frame is end of byte.
        outputBuf[6] = 0x49;//bcc_check(outputBuf,6);
        
        transferSize=7;
		send_usart1_data(outputBuf,transferSize);

}




