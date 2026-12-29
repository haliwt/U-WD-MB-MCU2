#ifndef __BSP_USART_WIFI_H
#define __BSP_USART_WIFI_H
#include "main.h"


// 定义时间结构体
typedef struct {
    
    
    uint8_t month;
	uint8_t hour;
	uint16_t year;
    uint16_t day;
    uint16_t minute;
    uint16_t second;
} DateTime_t;

extern DateTime_t time_t;



typedef struct PROCESS_T{

   uint8_t  rx_data_array[256];//150
   uint8_t  rx_inputBuf[1];
 
   uint8_t  rx_check_wifi[100];
   uint8_t  once_rx_data_done;
   uint8_t  rx_data_state;
  // uint16_t rx_counter;
   uint16_t rx_recoder_counter;
   uint8_t  received_data_from_tencent_cloud ;
 //  uint8_t  rx_data_success;
   uint8_t  wifi_rx_signal_f;
   
 }process_t;



extern process_t wifi_t;



void usart2_rx_callback_invoke(uint8_t data);

void Subscribe_Rx_Interrupt_Handler(void);

void Wifi_Rx_InputInfo_Handler(void);

void send_usart2_data(const uint8_t* pdata,uint8_t lenght);

void wifi_parse_tencennt_hadler(void);

//void Parse_Json_Statement(void);
void automatic_network_reconnection(void);


void Parse_Tencent_Data(void) ;
void wifi_check_ifnot_link_net_handler(void);


int8_t parse_wifi_time(void);

#endif 


