#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bsp.h"

#define TOKEN_ID      "123"


static char   message[180]    = {0};
static int    message_len	 = 0;



//char *tx_data={"AT+TCMQTTPUB=\"$thing/up/property/EHQB1P53IH/UYIJIA01-a0005\",0,\"{\"method\":\"report\"\,\"clientToken\":\"up01\"\,\"params\":\"{\"open\":1\,\"gpro_t.dht11_temperature\":26}}\"\r\n"};
//char *tx_data={"AT+TCMQTTPUB=\"$thing/up/property/EHQB1P53IH/UYIJIA01-a0005\",0,\"{\\\"method\\\":\\\"report\\\"\\\,\\\"clientToken\\\":\\\"up01\\\"\\,\\\"params\\\":{\\\"open\\\":1\\,\\\"gpro_t.dht11_temperature\\\":26}}\"\r\n"};

/* MAX size of client ID */


static void Mqtt_power_off_Value(void);

static void property_report_SetOpen(uint8_t open);
static void Mqtt_Value_update_data(void);



static void property_report_state(void);


static void property_report_ReadTempHum(uint8_t tempvalue,uint8_t humvalue);


static void property_report_SetTemp(uint8_t temp);
static void property_report_SetFan(uint8_t fan);
static void property_report_SetTime(uint8_t time);
static void property_report_SetState(uint8_t dat);
static void property_report_power_off_state(void);
static void property_report_fan_warning(uint8_t warning);






typedef struct {
    
    bool     open;
	bool     sonic;
	
	bool     ptc;
	bool     anion;

	uint8_t     state ; //
    
	uint8_t  find;
	uint8_t  set_temperature;

} serviceInfo;


static serviceInfo    sg_info;

uint8_t gmode;

// led attributes, corresponding to struct LedInfo
//static char *sg_property_name[] = {"opne", "sonic", "find", "nowtemperature","state","ptc","Anion","gpro_t.dht11_temperature","Humidity"};
/**********************************************************************
    *
    *Function Name:
    *Function: 
    *Input Ref:NO
    *Return Ref:NO
    *
**********************************************************************/
void Mqtt_Value_Init(void)
{
    gpro_t.fan_speed_level=100;
    gpro_t.set_up_temperature_value=40 ;
   	sg_info.open=1;
    sg_info.state=1;
    sg_info.ptc=1; 
    sg_info.anion=1;  //灭菌
	sg_info.sonic =1;  //驱虫
    sg_info.find=100;

	sg_info.set_temperature = 40;  //esp_t.set_temperature_value ;
	
}
static void Mqtt_Value_update_data(void)
{
    
    sg_info.open = 1;
	if(gpro_t.g_ai_flag==1)gmode =1;
	sg_info.state = gmode;
	sg_info.ptc  = gpro_t.g_dry_flag;//esp_t.gDry;
    //sg_info.ptc = g_dry_open_flag;
	sg_info.anion = gpro_t.g_plasma_flag;
	sg_info.sonic = gpro_t.g_mouse_flag;//esp_t.gUlransonic ;
    sg_info.find = gpro_t.fan_speed_level;//esp_t.set_wind_speed_value;
    //if(esp_t.set_temperature_value <20)esp_t.set_temperature_value = 20;
	//else if(esp_t.set_temperature_value > 40)esp_t.set_temperature_value = 40;
	sg_info.set_temperature = gpro_t.set_up_temperature_value;

}

static void Mqtt_power_off_Value(void)
{
   // fan_speed_level=10;
   	sg_info.open=0;
    sg_info.state=1;
    sg_info.ptc=0; 
    sg_info.anion=0;  //灭菌
	sg_info.sonic =0;  //驱虫
    sg_info.find=0;
	//if(esp_t.set_temperature_value <20)esp_t.set_temperature_value = 20;
	//else if(esp_t.set_temperature_value > 40 )esp_t.set_temperature_value = 40;
	sg_info.set_temperature = 20; //esp_t.set_temperature_value ;
	
}


/********************************************************************************
	*
	*Function Name:static void property_report_Temp_Humidity(void)
	*Function :send data to tencent cloud only read gpro_t.dht11_temperature and humidity of data
	*Input Ref: only read gpro_t.dht11_temperature value and humidiy value
	*           
	*Return Ref:
	*
********************************************************************************/
void property_topic_publish(void)
{
    //char topic[180] = {0};
   // int  size;
   static uint32_t uid;
	message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串

    uid =Get_Unique_ID_32bit();
    message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
    message_len= snprintf(message, sizeof(message), "AT+TCMQTTPUB=\"$thing/up/property/%s/UYIJIA01-%d\",0,", PRODUCT_ID,uid);
    //at_send_data((uint8_t *)topic, size);
    //delay_ms(300);
    //USART2_DMA_Send((uint8_t *)topic, size);
    send_usart2_data((const uint8_t *)message, message_len);
   // delay_ms(300);
}
/********************************************************************************
	*
	*Function Name:static void property_report_state(void)
	*Function : publis to tencent cloud data 
	*Input Ref: 
	*           
	*Return Ref:
	*
********************************************************************************/
static void property_report_state(void)
{
   // char       message[180]    = {0};
   // int        message_len     = 0;
   message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
    Mqtt_Value_Init();
   message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up01\\\"\\,\\\"params\\\":{\\\"open\\\":%d\\,\\\"Anion\\\":%d\\,\\\"ptc\\\":%d\\,\\\"sonic\\\":%d\\,\\\"state\\\":%d\\,\\\"find\\\":%d\\,\\\"gpro_t.dht11_temperature\\\":%d}}\"\r\n",
                             sg_info.open,sg_info.anion,sg_info.ptc,sg_info.sonic,sg_info.state,sg_info.find,sg_info.set_temperature);
                               
	send_usart2_data((const uint8_t *)message, message_len);
	 tx_thread_sleep(20);
   
}


void property_report_update_data(void)
{
	///char  message[180]    = {0};
	//int   message_len	   = 0;
	 message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	 Mqtt_Value_update_data();
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up02\\\"\\,\\\"params\\\":{\\\"open\\\":%d\\,\\\"Anion\\\":%d\\,\\\"ptc\\\":%d\\,\\\"sonic\\\":%d\\,\\\"state\\\":%d\\,\\\"find\\\":%d\\,\\\"gpro_t.dht11_temperature\\\":%d}}\"\r\n",
								 sg_info.open,sg_info.anion,sg_info.ptc,sg_info.sonic,sg_info.state,sg_info.find,sg_info.set_temperature);
								   
	 
	 send_usart2_data((uint8_t *)message, message_len);
	  tx_thread_sleep(20);


}

static void property_report_power_off_state(void)
{

	//char       message[180]    = {0};// message[256]
    //int        message_len     = 0;
   message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串

   Mqtt_power_off_Value();
   message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up01\\\"\\,\\\"params\\\":{\\\"open\\\":%d\\,\\\"Anion\\\":%d\\,\\\"ptc\\\":%d\\,\\\"sonic\\\":%d\\,\\\"state\\\":%d\\,\\\"find\\\":%d\\,\\\"gpro_t.dht11_temperature\\\":%d}}\"\r\n",
                             sg_info.open,sg_info.anion,sg_info.ptc,sg_info.sonic,sg_info.state,sg_info.find,sg_info.set_temperature);
                               
 
  //at_send_data((uint8_t *)message, message_len);
  
	//USART2_DMA_Send((uint8_t *)message, message_len);
	 send_usart2_data((uint8_t *)message, message_len);
	 tx_thread_sleep(20);


}


/********************************************************************************
	*
	*Function Name:static void property_report_Temp_Humidity(void)
	*Function :send data to tencent cloud only read gpro_t.dht11_temperature and humidity of data
	*Input Ref: only read gpro_t.dht11_temperature value and humidiy value
	*           
	*Return Ref:
	*
********************************************************************************/
static void property_report_ReadTempHum(uint8_t tempvalue,uint8_t humvalue)
{

	  message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	  message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up00\\\"\\,\\\"params\\\":{\\\"nowtemperature\\\":%d\\,\\\"Humidity\\\":%d}}\"\r\n"
								,tempvalue,humvalue);
								  
		//at_send_data((uint8_t *)message, message_len);
		//USART2_DMA_Send((uint8_t *)message, message_len);
		 send_usart2_data((uint8_t *)message, message_len);
		 tx_thread_sleep(20);

}

static void property_report_SetState(uint8_t dat)
{
     message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up04\\\"\\,\\\"params\\\":{\\\"state\\\":%d}}\"\r\n",dat);
								  
	//at_send_data((uint8_t *)message, message_len);

	//USART2_DMA_Send((uint8_t *)message, message_len);
	 send_usart2_data((uint8_t *)message, message_len);
	 tx_thread_sleep(20);

}
/********************************************************************************
	*
	*Function Name:static void property_report_SetTempFan(void)
	*Function : sensor of data to tencent cloud  gpro_t.dht11_temperature and humidity of data
	*Input Ref: write gpro_t.dht11_temperature value          
	*Return Ref:
	*
********************************************************************************/
static void property_report_SetTemp(uint8_t temp)
{
     message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up03\\\"\\,\\\"params\\\":{\\\"gpro_t.dht11_temperature\\\":%d}}\"\r\n",temp);
								  
	//at_send_data((uint8_t *)message, message_len);
	//USART2_DMA_Send((uint8_t *)message, message_len);
	 send_usart2_data((uint8_t *)message, message_len);
	 tx_thread_sleep(20);


}
static void property_report_SetOpen(uint8_t open)
{
     message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up04\\\"\\,\\\"params\\\":{\\\"open\\\":%d}}\"\r\n",open);
								  
	//at_send_data((uint8_t *)message, message_len);
	//delay_ms(200);
	///USART2_DMA_Send((uint8_t *)message, message_len);

    send_usart2_data((uint8_t *)message, message_len);
	
     tx_thread_sleep(20);

}
/********************************************************************************
	*
	*Function Name:static void property_report_SetSonic(uint8_t datsonic)
	*Function : "驱虫"
	*Input Ref: bool-> 1 ->on ,0 -> off
	*Return Ref:
	*
********************************************************************************/
static void property_report_SetSonic(uint8_t datsonic)
{
   message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	
	message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up02\\\"\\,\\\"params\\\":{\\\"sonic\\\":%d}}\"\r\n"
								,datsonic);
								  
	//at_send_data((uint8_t *)message, message_len);
	//USART2_DMA_Send((uint8_t *)message, message_len);
	send_usart2_data((uint8_t *)message, message_len);
	 tx_thread_sleep(20);

}
/********************************************************************************
	*
	*Function Name:static void property_report_SetAnion(uint8_t datsonic)
	*Function : "灭菌"
	*Input Ref: bool-> 1 ->on ,0 -> off
	*Return Ref:
	*
********************************************************************************/
static void property_report_SetAnion(uint8_t datanion)
{
     message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up03\\\"\\,\\\"params\\\":{\\\"Anion\\\":%d}}\"\r\n"
								,datanion);
								  
	//at_send_data((uint8_t *)message, message_len);
	//USART2_DMA_Send((uint8_t *)message, message_len);
	 send_usart2_data((uint8_t *)message, message_len);
	 tx_thread_sleep(20);

}
/********************************************************************************
	*
	*Function Name:static void property_report_SetPtc(uint8_t datsonic)
	*Function : "驱虫"
	*Input Ref: bool-> 1 ->on ,0 -> off
	*Return Ref:
	*
********************************************************************************/
static void property_report_SetPtc(uint8_t datptc)
{
     message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up04\\\"\\,\\\"params\\\":{\\\"ptc\\\":%d}}\"\r\n"
								,datptc);
								  
	//at_send_data((uint8_t *)message, message_len);
	//USART2_DMA_Send((uint8_t *)message, message_len);
	send_usart2_data((uint8_t *)message, message_len);
	 tx_thread_sleep(20);

}


/********************************************************************************
	*
	*Function Name:static void property_report_SetTempFan(void)
	*Function : sensor of data to tencent cloud  gpro_t.dht11_temperature and humidity of data
	*Input Ref: only read gpro_t.dht11_temperature value and humidiy value
	*           
	*Return Ref:
	*
********************************************************************************/
static void property_report_SetFan(uint8_t fan)
{

     message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up05\\\"\\,\\\"params\\\":{\\\"find\\\":%d}}\"\r\n",fan);

	 send_usart2_data((uint8_t *)message, message_len);
	 tx_thread_sleep(20);

}
/********************************************************************************
	*
	*Function Name:static void property_report_SetTempFan(void)
	*Function : sensor of data to tencent cloud  gpro_t.dht11_temperature and humidity of data
	*Input Ref: only read gpro_t.dht11_temperature value and humidiy value
	*           
	*Return Ref:
	*
********************************************************************************/
static void property_report_SetTime(uint8_t time)
{

   
	message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	   
	message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up05\\\"\\,\\\"params\\\":{\\\"find\\\":%d}}\"\r\n",
								   time);

	  send_usart2_data((uint8_t *)message, message_len);
	  tx_thread_sleep(20);
}


/*******************************************************************************
**
*Function Name:void Publish_Data_ToCloud(void)
*Function: dy
*Input Ref: 
*Return Ref:NO
*
********************************************************************************/
void Subscriber_Data_FromCloud_Handler(void)
{
  // uint8_t *device_massage;
        
         // uint8_t  device_massage[128] ={0} ;//(uint8_t *)malloc(128);
         
        static uint32_t uid;
  	    message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
        uid =Get_Unique_ID_32bit();
      
        message_len = sprintf((char *)message,"AT+TCMQTTSUB=\"$thing/down/property/%s/UYIJIA01-%d\",0\r\n", PRODUCT_ID,uid);

       
    
         send_usart2_data((const uint8_t *)message,message_len);
         tx_thread_sleep(20);
}
/*******************************************************************************
**
*Function Name:void Publish_Data_ToCloud(void)
*Function: dy
*Input Ref: 
*Return Ref:NO
*
********************************************************************************/
void Publish_Data_ToTencent_Initial_Data(void)
{
    
          MqttData_Publish_Init();
	         
}

/********************************************************************************
	*
	*Function Name:
	*Function :
	*Input Ref: 
	*Return Ref:
	*
********************************************************************************/
static void property_report_fan_warning(uint8_t warning)
{
    // char	message[128]    = {0};
	 //int	message_len	  = 0;
	message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up04\\\"\\,\\\"params\\\":{\\\"fan_warning\\\":%d}}\"\r\n",warning);
								  
	 send_usart2_data((const uint8_t *)message, message_len);
	tx_thread_sleep(20);


}

static void property_report_ptc_temp_wanrning(uint8_t warning)
{
    
	message[0] = '\0';
	
	
	 message_len = snprintf(message, sizeof(message),"\"{\\\"method\\\":\\\"report\\\"\\,\\\"clientToken\\\":\\\"up04\\\"\\,\\\"params\\\":{\\\"ptc_temp_wanrning\\\":%d}}\"\r\n",warning);
								  
	send_usart2_data((const uint8_t *)message, message_len);
	tx_thread_sleep(20);

}


/********************************************************************************
	*
	*Function Name:void IOT_MQTT_Publish(pClient, topic, &pubParams)
	*Function :send data to tencent cloud 
	*Input Ref: pClient ->client data array ,topic->tencent register topic name,
	*           &pubParams -> topic of reference
	*Return Ref:
	*
********************************************************************************/
void MqttData_Publish_Init(void)
{
	 property_topic_publish();

	 property_report_state();

}

void MqttData_Publish_Update_Data(void)
{
    property_topic_publish();
	property_report_update_data();

}

void MqttData_Publish_SetOpen(uint8_t dop)
{
   property_topic_publish();
   property_report_SetOpen(dop);
}

void MqttData_Publish_SetPtc(uint8_t dptc)
{
   property_topic_publish();
    property_report_SetPtc(dptc);

}

void MqttData_Publish_SetPlasma(uint8_t pla) //�?�?
{
   property_topic_publish();
   property_report_SetAnion(pla);

}

void MqttData_Publish_SetUltrasonic(uint8_t datsonic) //超声�?
{
   property_topic_publish();
   property_report_SetSonic(datsonic);

}

void MqttData_Publish_AitState(uint8_t sdat) //Ai model
{
   property_topic_publish();
   property_report_SetState(sdat);

}


void MqttData_Publish_PowerOff_Ref(void) //
{
   property_topic_publish();

   property_report_power_off_state();

}

/*******************************************************************************
**
*Function Name:static void Publish_Data_Ptc_Temp_Warning_Handler(uint8_t warning)
*Function: dy
*Input Ref: 
*Return Ref:NO
*
********************************************************************************/
void Publish_Data_Ptc_Temp_Warning(uint8_t warning)
{
    property_topic_publish();
	property_report_ptc_temp_wanrning(warning);
	
	
}


void Publish_Data_fan_Warning(uint8_t warning)
{
	  property_topic_publish();
	  property_report_fan_warning(warning);

}


/********************************************************************************
	*
	*Function Name:void MqttData_Publis_TempHumidity(void)
	*Function : publis data to tencent cloud 
	*Input Ref: pClient ->client data array ,topic->tencent register topic name,
	*           &pubParams -> topic of reference
	*Return Ref:
	*
********************************************************************************/
void MqttData_Publis_ReadTempHum(uint8_t tempvalue,uint8_t humvalue)
{

	property_topic_publish(); 
	property_report_ReadTempHum(tempvalue,humvalue);


}

void MqttData_Publis_SetFan(uint8_t fan)
{
	property_topic_publish(); 
    property_report_SetFan(fan);

}
void MqttData_Publis_SetTemp(uint8_t temp)
{
	property_topic_publish(); 
    property_report_SetTemp(temp);


}


void MqttData_Publis_SetTime(uint8_t time)
{
	property_topic_publish(); 
    property_report_SetTime(time);


}



/*****************************************************************************
    *
    *Function Name: void link_wifi_net_handler(void)
    *Function: 
    *Input Ref: NO
    *Return Ref:NO
    *
*****************************************************************************/	 
#if 1


void link_wifi_net_handler(void)
{
    static uint32_t uid;
    static uint32_t wait_timeout = 0; // 新增：用于非阻塞等待的时间戳
   
    uint32_t now = tx_time_get();
 
	message[0] = '\0'; // 只需将第一个字符设为结束符，逻辑上就成了空字符串

	// 如果当前正处于“等待响应”的时间段内，直接跳出，让 UI 任务跑别的 Slot
    if (tx_time_get() < wait_timeout) {
        return; 
    }

	
    switch(gpro_t.link_wifi_step){

			case 0:
			  gpro_t.wifi_connected_success_flag=0;

              send_usart2_data((const uint8_t *)"AT+RST\r\n", strlen("AT+RST\r\n"));
              // tx_thread_sleep(300);//10ms * 100 = 1000s 
               wait_timeout = tx_time_get() + 500;
  	
			  	gpro_t.link_wifi_step  = 1;
			  
			break;

            case 1:
              
                send_usart2_data((const uint8_t *)"AT+CWMODE=3\r\n", strlen("AT+CWMODE=3\r\n"));
                tx_thread_sleep(20);
                 wait_timeout = tx_time_get() + 700U; /* 最长等 5s（按 10ms/tick 估算） */
                uid =Get_Unique_ID_32bit();
			     gpro_t.link_wifi_step  = 2;

            break;

	
             case 2:
		
               
            		   message_len = sprintf((char *)message, "AT+TCPRDINFOSET=1,\"%s\",\"%s\",\"UYIJIA01-%d\"\r\n", PRODUCT_ID, DEVICE_SECRET,uid);
            		   send_usart2_data((const uint8_t *)message,message_len);
            	  	   tx_thread_sleep(20);
                      
                        //tx_thread_sleep(300);//10ms * 100 
                        wait_timeout = tx_time_get() + 700;//10ms * 300 =3s
      
						gpro_t.link_wifi_step  = 3;

             break;


            case 3:
          
             
                send_usart2_data((const uint8_t *)"AT+TCDEVREG\r\n", strlen("AT+TCDEVREG\r\n"));
              
			     tx_thread_sleep(20);//10ms * 100 

				 wait_timeout = tx_time_get() + 700;
				

				 gpro_t.link_wifi_step  = 4;
		
               
                
            
	

            break;


            case 4:
		
                    memset(wifi_t.rx_data_array, 0,
                     (size_t)gpro_t.wifi_rx_numbers * sizeof(wifi_t.rx_data_array[0]));
				   wait_timeout = tx_time_get() + 300;
                  gpro_t.wifi_linking_tencent_flag =1; 
                 

					gpro_t.link_wifi_step  = 5;
          
               
                 
            
            break;

            case 5:
            
	          message_len =  sprintf((char *)message, "AT+TCSAP=\"UYIJIA01-%d\"\r\n",uid);
              send_usart2_data((const uint8_t *)message,message_len);
	            tx_thread_sleep(20);//10ms * 100 
	            wait_timeout = tx_time_get() + 800;//1200
				gpro_t.link_wifi_step  = 20;
	
               

                    

            break;

			case 20 : //WT.EDIT 2026-07-03 add item

			 
			
				  // wait_timeout = tx_time_get() + 100;

			       gpro_t.link_wifi_step  = 6;

			  
            break;

            case 6: 
                

            if(gpro_t.wifi_connected_tencent_flag==1){

              gpro_t.wifi_connected_tencent_flag=0;

             send_usart2_data((const uint8_t *)"AT+TCMQTTCONN=1,5000,240,0,1\r\n", strlen("AT+TCMQTTCONN=1,5000,240,0,1\r\n"));
	
			  //tx_thread_sleep(300);//10ms * 100 
			  wait_timeout = tx_time_get() + 800;


			  gpro_t.link_wifi_step  = 7;
			  
				 
            }
            
              
            break;

            case 7:
	

            if(gpro_t.wifi_connected_success_flag==1){
			  
	            MqttData_Publish_SetOpen(0x01);
			   tx_thread_sleep(50);
			
             }
			
            
			 gpro_t.link_wifi_step= 8;
		break;

		case 8:

		      if(gpro_t.wifi_connected_success_flag==0){
			   
			   gpro_t.link_wifi_step = 11;
			   gpro_t.link_wifi_step = 0xfe;
			   
				 SendData_Set_Command(0x1F,0);//SendWifiData_To_Data(0x1F,0x00) ;	  //Link wifi net is fail .WT.EDTI .2024.08.31
				 tx_thread_sleep(2);


			   }
			   else{
               
			   	SendData_Set_Command(0x1F,0x01);//SendWifiData_To_Data(0x1F,0x01); //link wifi order 1 --link wifi net is success.
				tx_thread_sleep(2);

				//wait_timeout = tx_time_get() + 10;//tx_thread_sleep(10);
               	
			    gpro_t.link_wifi_step= 9;
			   
               
				
		        }
		       
                
             

            break;

            case 9:

           
            Subscriber_Data_FromCloud_Handler();//MqttData_Publish_SetOpen(0x01);
            tx_thread_sleep(20);
	        gpro_t.wifi_run_step=0; //WT.EDIT 2026-05-15
	        gpro_t.link_wifi_step = 0xfe;
	       

            

            break;


            default:


            break;


        }

}
#else 


/* 建议在接收解析中拆成两个标志，避免互相覆盖 */
 volatile uint8_t g_wifi_ready_flag;          /* 收到模组 "ready" 后置 1 */
volatile uint8_t g_mqtt_connected_flag;    /* 收到 MQTT 连接成功响应后置 1 */

enum
{
    WIFI_STEP_RST = 0,
    WIFI_STEP_WAIT_READY,
    WIFI_STEP_CWMODE,
    WIFI_STEP_INFOSET,
    WIFI_STEP_DEVREG,
    WIFI_STEP_LINK_FLAG,
    WIFI_STEP_SAP,
    WIFI_STEP_WAIT_SAP,
    WIFI_STEP_MQTT_CONN,
    WIFI_STEP_WAIT_MQTT,
    WIFI_STEP_SUCCESS,
    WIFI_STEP_FAIL = 0xFE
};

void link_wifi_net_handler(void)
{
    static uint32_t uid;
    static uint32_t step_deadline = 0U;
    static uint8_t  retry_cnt = 0U;
    uint32_t now = tx_time_get();

    message[0] = '\0';

    switch (gpro_t.link_wifi_step)
    {
        case WIFI_STEP_RST:
            g_wifi_ready_flag = 0U;
            g_mqtt_connected_flag = 0U;
            retry_cnt = 0U;

            send_usart2_data((const uint8_t *)"AT+RST\r\n", (uint8_t)strlen("AT+RST\r\n"));
            step_deadline = now + 500U; /* 最长等 5s（按 10ms/tick 估算） */
            gpro_t.link_wifi_step = WIFI_STEP_WAIT_READY;
            break;

        case WIFI_STEP_WAIT_READY:
            /* 优先等模组打印 ready，超时再兜底继续，避免卡死 */
            if (g_wifi_ready_flag == 1U || (int32_t)(now - step_deadline) >= 0)
            {
                g_wifi_ready_flag = 0U;
                gpro_t.link_wifi_step = WIFI_STEP_CWMODE;
            }
            break;

        case WIFI_STEP_CWMODE:
            send_usart2_data((const uint8_t *)"AT+CWMODE=3\r\n", (uint8_t)strlen("AT+CWMODE=3\r\n"));
             uid = Get_Unique_ID_32bit(); 
        
            step_deadline = now + 80U;
            gpro_t.link_wifi_step = WIFI_STEP_INFOSET;
            break;

        case WIFI_STEP_INFOSET:
            if ((int32_t)(now - step_deadline) < 0)
            {
                break;
            }
            message_len = (uint16_t)snprintf(
                (char *)message,
                sizeof(message),
                "AT+TCPRDINFOSET=1,\"%s\",\"%s\",\"UYIJIA01-%lu\"\r\n",
                PRODUCT_ID,
                DEVICE_SECRET,
                (unsigned long)uid
            );
            send_usart2_data((const uint8_t *)message, (uint8_t)message_len);
            step_deadline = now + 80U;
            gpro_t.link_wifi_step = WIFI_STEP_DEVREG;
            break;

        case WIFI_STEP_DEVREG:
            if ((int32_t)(now - step_deadline) < 0)
            {
                break;
            }
            send_usart2_data((const uint8_t *)"AT+TCDEVREG\r\n", (uint8_t)strlen("AT+TCDEVREG\r\n"));
            step_deadline = now + 100U;
            gpro_t.link_wifi_step = WIFI_STEP_LINK_FLAG;
            break;

        case WIFI_STEP_LINK_FLAG:
            if ((int32_t)(now - step_deadline) < 0)
            {
                break;
            }
            gpro_t.wifi_linking_tencent_flag = 1U;
            gpro_t.link_wifi_step = WIFI_STEP_SAP;
            break;

        case WIFI_STEP_SAP:
            message_len = (uint16_t)snprintf(
                (char *)message,
                sizeof(message),
                "AT+TCSAP=\"UYIJIA01-%lu\"\r\n",
                (unsigned long)uid
            );
            send_usart2_data((const uint8_t *)message, (uint8_t)message_len);
            step_deadline = now + 60U;
            gpro_t.link_wifi_step = WIFI_STEP_WAIT_SAP;
            break;

        case WIFI_STEP_WAIT_SAP:
            if ((int32_t)(now - step_deadline) < 0)
            {
                break;
            }
            /* 若之前把 wifi_connected_success_flag 当作 SAP/Wi-Fi 连上标志，可在此判断 */
            if (gpro_t.wifi_connected_success_flag == 1U)
            {
                gpro_t.wifi_connected_success_flag = 0U;
                retry_cnt = 0U;
                gpro_t.link_wifi_step = WIFI_STEP_MQTT_CONN;
            }
            else if (++retry_cnt < 5U)
            {
                step_deadline = now + 100U; /* 再等一轮 */
            }
            else
            {
                gpro_t.link_wifi_step = WIFI_STEP_FAIL;
            }
            break;

        case WIFI_STEP_MQTT_CONN:
            g_mqtt_connected_flag = 0U;
            send_usart2_data(
                (const uint8_t *)"AT+TCMQTTCONN=1,5000,240,0,1\r\n",
                (uint8_t)strlen("AT+TCMQTTCONN=1,5000,240,0,1\r\n")
            );
            step_deadline = now + 300U; /* 给 MQTT 建连留足超时窗口 */
            gpro_t.link_wifi_step = WIFI_STEP_WAIT_MQTT;
            break;

        case WIFI_STEP_WAIT_MQTT:
            if (g_mqtt_connected_flag == 1U)
            {
                gpro_t.link_wifi_step = WIFI_STEP_SUCCESS;
            }
            else if ((int32_t)(now - step_deadline) >= 0)
            {
                gpro_t.link_wifi_step = WIFI_STEP_FAIL;
            }
            break;

        case WIFI_STEP_SUCCESS:
            MqttData_Publish_SetOpen(0x01);
            SendData_Set_Command(0x1F, 0x01);
            Subscriber_Data_FromCloud_Handler();
            gpro_t.wifi_run_step = 0;
            gpro_t.link_wifi_step = WIFI_STEP_FAIL;
            break;

        case WIFI_STEP_FAIL:
            SendData_Set_Command(0x1F, 0x00);
            break;

        default:
            gpro_t.link_wifi_step = WIFI_STEP_RST;
            break;
    }
}






#endif 





