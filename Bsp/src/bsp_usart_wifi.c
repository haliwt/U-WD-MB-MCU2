#include "bsp.h"

DateTime_t time_t;


uint8_t TCMQTTRCVPUB[40];

uint8_t rx_app_timer_power_on_flag;



typedef enum
{
    WIFI_EVT_NONE = 0,
    OPEN_ON_ITEM,
    OPEN_OFF_ITEM,
    PTC_ON_ITEM,
    PTC_OFF_ITEM,
    ANION_ON_ITEM,
    ANION_OFF_ITEM,
    SONIC_ON_ITEM,
    SONIC_OFF_ITEM,
    STATE_TIMER_MODEL_ITEM,//9
    STATE_AI_MODEL_ITEM,
    TEMPERATURE_ITEM,
    FAN_ITEM,
    WIFI_EVT_MAX
} wifi_event_t;





uint8_t rx_wifi_counter;


typedef struct PROCESS_T{

   uint8_t  rx_data_array[256];//150
   uint8_t  rx_inputBuf[1];
 
   uint8_t  rx_check_wifi[100];
   uint8_t  once_rx_data_done;
   uint8_t  rx_data_state;
  // uint16_t rx_counter;
   uint16_t rx_recoder_counter;

 //  uint8_t  rx_data_success;
   uint8_t  wifi_rx_signal_f;
   
 }process_t;

process_t wifi_t;



 uint8_t set_temperature_value,power_on_f;
 static void Wifi_Event_Process(void);




 /********************************************************************************
	*
	*Functin Name:void wifi_parse_tencennt_hadler(void)
	*Functin :
	*Input Ref: NO
	*Return Ref:NO
	*
********************************************************************************/
void wifi_parse_tencennt_hadler(void)
{

   Parse_Tencent_Data() ;	
   Wifi_Event_Process();
		 
}
/*******************************************************************************
   **
   *Function Name:void usart2_rx_callback_invoke(uint8_t data)
   *Function: receive data 
   *Input Ref: module , str ->data
   *Return Ref:NO
   *
********************************************************************************/
void usart2_rx_callback_invoke(uint8_t data)
{
  
   switch(wifi_linking_tencent_f){

	 case 1:
             wifi_t.rx_inputBuf[0] =data;

            if(wifi_rx_numbers < 255){
		        wifi_t.rx_data_array[wifi_rx_numbers] =wifi_t.rx_inputBuf[0];
				wifi_rx_numbers++;//wifi_t.rx_numbers++;
            }

			if(*wifi_t.rx_inputBuf==0x0A) // 0x0A = "\n"
			{
                wifi_t.rx_data_array[wifi_rx_numbers] = '\0'; // 强制补结束符
				wifi_read_net_data_f = 1;
			    wifi_rx_numbers=0;//wifi_t.rx_numbers=0;
				
			}

            

	  
	 break;

	 case 0:
	
	 	  wifi_t.rx_inputBuf[0] =data;
	 	
		  if(wifi_check_net_f ==1){
               if(rx_wifi_data_counter < 99){
			       wifi_t.rx_check_wifi[rx_wifi_data_counter] =wifi_t.rx_inputBuf[0];
			       rx_wifi_data_counter++;
               	}
                  
				if(rx_wifi_data_counter  > 20  && *wifi_t.rx_inputBuf==0x0A && wifi_check_net_f ==1){
                    wifi_t.rx_check_wifi[rx_wifi_data_counter] = '\0'; // 切断旧数据残留
             
				    wifi_check_net_f =2;
				    rx_wifi_data_counter =0;

				}		

				
          }
		  else if(gpro_t.get_rx_beijing_time_enable==1){

		        if(rx_wifi_data_counter < 99){
		         wifi_t.rx_check_wifi[rx_wifi_data_counter] =wifi_t.rx_inputBuf[0];
		          rx_wifi_data_counter++;
		        }
                  
				//if(rx_wifi_data_counter  > 20  && *wifi_t.rx_inputBuf==0x0A && wifi_check_net_f ==1){
                if(rx_wifi_data_counter  > 20  && *wifi_t.rx_inputBuf==0x0A){  
                    wifi_t.rx_check_wifi[rx_wifi_data_counter] = '\0'; // 切断旧数据残留
				    gpro_t.get_rx_beijing_time_enable=2;
				    rx_wifi_data_counter =0;

				}		
          }
		  else if(rx_wifi_data_success==false){
		  	  if(rx_wifi_data_counter < 255){
				  wifi_t.rx_data_array[rx_wifi_data_counter] =wifi_t.rx_inputBuf[0];
			      rx_wifi_data_counter++;
		  	  }
			  if(*wifi_t.rx_inputBuf==0x0A &&  rx_wifi_data_success== false && rx_wifi_data_counter > 10) // 0x0A = "\n"
			  {
                 wifi_t.rx_data_array[rx_wifi_data_counter] = '\0'; // 强制补结束符
				 rx_wifi_data_success= true;
				 wifi_t.rx_recoder_counter=rx_wifi_data_counter;
				 rx_wifi_data_counter=0;
				 
				
			   }
	 	  }
   
		
	 break;
	 }
}

/*******************************************************************************
**
*Function Name:
*Function: 
*Input Ref: 
*Return Ref:NO
*
********************************************************************************/
#if 0
void Parse_Tencent_Data(void) 
{
   
	char *p =  NULL;
	char *p1 = NULL;
	static uint8_t rc_counter = 0;

     if(rx_wifi_data_success != true) return ;

	
	 if(rx_wifi_data_success== true){
	   rx_wifi_data_success=false;
      

		
	    //wifi_app_timer_power_on_f= 1;
	    // 寻找 "open": 之后的值
	    if(gpro_t.g_power_flag == false){
		     // 寻找 "ptc": 之后的值
		

            if(strstr((const char *)wifi_t.rx_data_array, "\"sonic\":1"))
		    {
		        ultra_sound_open_f =1;
				wifi_app_timer_power_on_f= 1;
				wifi_connected_success_f =1;
		    }
			else if(strstr((const char *)wifi_t.rx_data_array, "\"sonic\":0")){

			     ultra_sound_open_f= 0;
				 wifi_app_timer_power_on_f= 1;
			     wifi_connected_success_f =1;

			}
		    // 寻找 "Anion": 之后的值
		    if(strstr((const char *)wifi_t.rx_data_array, "\"Anion\":1")){
                   plasma_open_f =1;
				   wifi_app_timer_power_on_f= 1;
			       wifi_connected_success_f =1;

			}
	        else if(strstr((const char *)wifi_t.rx_data_array, "\"Anion\":0")){
		          plasma_open_f =0;
				   wifi_app_timer_power_on_f= 1;
			       wifi_connected_success_f =1;
	        }

		  #if 0
		    char *p2 = strstr((char *)wifi_t.rx_data_array, "\"ptc\":");
			if (p2)
			{
               #if 0
				p2 = strchr(p2, ':');   // 找到真正的冒号
				if (p2)
				{
					ptc_heat_open_f= atoi(p2 + 1);	 // 冒号后面一定是数字
					set_temperature_value_f =0;
				     wifi_app_timer_power_on_f= 1;
				}
				#else 
					 // 速度比 strchr 快，兼容性比固定字符串好
				    ptc_heat_open_f= atoi(p2 + 6); 
				    //ptc_prohibit_off_f = (ptc_heat_open_f== 0) ? 1 : 0; // 自动处理联动逻辑
				    set_temperature_value_f =0;
				    wifi_app_timer_power_on_f = 1;

				#endif 
				 
			}
          #else  
		    if(strstr((const char *)wifi_t.rx_data_array, "\"ptc\":0")){
				ptc_heat_open_f=0; 
				ptc_prohibit_off_f = 1; //disable open ptc heat.
		        wifi_app_timer_power_on_f= 1;
				wifi_connected_success_f =1;
			}
			else if(strstr((const char *)wifi_t.rx_data_array, "\"ptc\":1")){
				ptc_heat_open_f=1; 
				ptc_prohibit_off_f = 0;
			    wifi_app_timer_power_on_f= 1;
				wifi_connected_success_f =1;

			}
			#endif 
		
	    }
	

	
   
	
	 if(strstr((const char *)wifi_t.rx_data_array,"\"open\":0")){
	 	
		
	
		   wifi_t.wifi_rx_signal_f= OPEN_OFF_ITEM;
		 
	 
	       memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
	       wifi_t.rx_recoder_counter = 0;
	   

		   return ;
	 }
	 else if(strstr((const char *)wifi_t.rx_data_array,"\"open\":1")){
		
        
		wifi_t.wifi_rx_signal_f= OPEN_ON_ITEM;
		memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
	     wifi_t.rx_recoder_counter = 0;
	    return ;
	   
	 }
     else if(strstr((const char *)wifi_t.rx_data_array,"\"ptc\":0") && gpro_t.g_power_flag == 1){
                
			
			 
	         wifi_t.wifi_rx_signal_f= PTC_OFF_ITEM;
			 memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			  wifi_t.rx_recoder_counter = 0; 
               
				return;
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"ptc\":1") && gpro_t.g_power_flag == 1){
        
		
	   
		wifi_t.wifi_rx_signal_f= PTC_ON_ITEM;
		memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);    
	 wifi_t.rx_recoder_counter = 0;

		return ;
	}
	else if(strstr((const char *)wifi_t.rx_data_array,"\"Anion\":0") && gpro_t.g_power_flag == 1){
        
	        plasma_open_f =0; //  esp_t.gPlasma=0;
	        
			
	       
			wifi_t.wifi_rx_signal_f= ANION_OFF_ITEM;
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.rx_recoder_counter = 0;

		     return ;
		  
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"Anion\":1") &&  gpro_t.g_power_flag == 1){
     
            plasma_open_f =1;//esp_t.gPlasma=1;
            
			
	       
			wifi_t.wifi_rx_signal_f= ANION_ON_ITEM;
			 memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			 wifi_t.rx_recoder_counter = 0;
	
		     return ;
            
    }
	else if(strstr((const char *)wifi_t.rx_data_array,"\"sonic\":0") && gpro_t.g_power_flag == 1){  // {//if(strstr((char *)wifi_t.rx_data_array,"sonic\":0")){
       
            ultra_sound_open_f =0;// esp_t.gUlransonic=0;
            
		

			 
			wifi_t.wifi_rx_signal_f= SONIC_OFF_ITEM;
			memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.rx_recoder_counter = 0;

        return ;
                
            
		
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"sonic\":1") && gpro_t.g_power_flag == 1){//else if(strstr((char *)wifi_t.rx_data_array,"sonic\":1")){ 
       
            ultra_sound_open_f = 1;//esp_t.gUlransonic=1;
            
			
	        
			wifi_t.wifi_rx_signal_f= SONIC_ON_ITEM;
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
           wifi_t.rx_recoder_counter = 0;

		return ;
       
           
			
    }
	else if(strstr((const char *)wifi_t.rx_data_array,"\"state\":1") && gpro_t.g_power_flag == 1){
          
            AI_led_open_f = 1;//esp_t.gModel=1;
            
		
	       
			wifi_t.wifi_rx_signal_f= STATE_AI_MODEL_ITEM;
			memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.rx_recoder_counter = 0;

		
			return ;

        	
		  
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"state\":2") && gpro_t.g_power_flag == 1){
        
            AI_led_open_f = 0; //esp_t.gModel=2;
            
			
	        
			wifi_t.wifi_rx_signal_f= STATE_TIMER_MODEL_ITEM;
		    memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.rx_recoder_counter = 0;
			 return ;
            
			
    }

	
	 if((p=strstr((const char *)wifi_t.rx_data_array,"\"find\":"))!=NULL && gpro_t.g_power_flag == 1){ //fan){


		   fan_speed_level =  atoi(p + 7);
		   wifi_t.rx_data_array[0]='\0';
	        
		   wifi_t.wifi_rx_signal_f= FAN_ITEM;
		  memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.rx_recoder_counter = 0;
		
		    return ;

		}
	 
        if((p1 = strstr((const char *)wifi_t.rx_data_array, "\"temperature\":")) != NULL && gpro_t.g_power_flag == 1){
	 

       gpro_t.setting_temperature =  atoi(p1 + 14);
	
	 

	   wifi_t.wifi_rx_signal_f= TEMPERATURE_ITEM;
		  memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
		  wifi_t.rx_recoder_counter = 0;

        return ;
		}


		if (strstr((const  char *)wifi_t.rx_data_array, "+TCMQTTRECONNECTING") != NULL)
        {
             //wifi_state = WIFI_MQTT_RECONNECTING;
          
                 wifi_connected_success_f  = 0;
				 dc_connect_net_step = 0;
				 wifi_off_step=0;
			     wifi_run_step = 0;
			
				 wifi_app_timer_power_on_f = 0;
			  memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
              wifi_t.rx_recoder_counter = 0;
			 return ;
        }

		if(strstr((const char*)wifi_t.rx_data_array, "+TCMQTTCONN:FAIL,202") != NULL){

               
				 
					 wifi_connected_success_f  = 0;
					 dc_connect_net_step = 0;
					 wifi_off_step=0;
				     wifi_run_step = 0;
				    
					 wifi_app_timer_power_on_f = 0;
                  memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
				  wifi_t.rx_recoder_counter = 0;
                return ;
				
		}

		if(strstr((const char*)wifi_t.rx_data_array, "+CME ERROR:208") != NULL){

                
					 wifi_connected_success_f  = 0;
					 dc_connect_net_step = 0;
					 wifi_off_step=0;
				     wifi_run_step = 0;
				  
					 wifi_app_timer_power_on_f = 0;
                  memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
				  wifi_t.rx_recoder_counter = 0;
                return ;
				
		}

		}
}
#endif 
#if 0
static void Reset_Mqtt_Link_Steps(void)
{
    wifi_connected_success_f  = 0;
    dc_connect_net_step       = 0;
    wifi_off_step             = 0;
    wifi_run_step             = 0;
    wifi_app_timer_power_on_f = 0;
}

void Parse_Tencent_Data(void)
{
    /* 静态副本，不占用线程栈空间 */
    static char rx_copy[sizeof(wifi_t.rx_data_array)];
    char *p = NULL;
    uint16_t len = 0U;

    if (rx_wifi_data_success != 1U)
    {
        return;
    }

    /* 临界区仅做快速拷贝与标志复位，缩短关中断时间 */
    TX_INTERRUPT_SAVE_AREA

     TX_DISABLE;   /* 关中断，状态存入局部保存区 *///__disable_irq();
    len = wifi_t.rx_recoder_counter;
    if (len >= sizeof(rx_copy))
    {
        len = (uint16_t)(sizeof(rx_copy) - 1U);
    }
    memcpy(rx_copy, (const void *)wifi_t.rx_data_array, len);
    rx_copy[len] = '\0';
    wifi_t.rx_recoder_counter = 0U;
    rx_wifi_data_success = 0U;


	TX_RESTORE;   /* 恢复此前中断状态 *///__enable_irq();

    if (gpro_t.g_power_flag == false)
    {
        if (strstr(rx_copy, "\"sonic\":1"))
        {
            ultra_sound_open_f = 1;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
        else if (strstr(rx_copy, "\"sonic\":0"))
        {
            ultra_sound_open_f = 0;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }

        if (strstr(rx_copy, "\"Anion\":1"))
        {
            plasma_open_f = 1;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
        else if (strstr(rx_copy, "\"Anion\":0"))
        {
            plasma_open_f = 0;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }

        if (strstr(rx_copy, "\"ptc\":0"))
        {
            ptc_heat_open_f = 0;
            ptc_prohibit_off_f = 1;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
        else if (strstr(rx_copy, "\"ptc\":1"))
        {
            ptc_heat_open_f = 1;
            ptc_prohibit_off_f = 0;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
    }

    if (strstr(rx_copy, "\"open\":0"))
    {
        wifi_t.wifi_rx_signal_f = OPEN_OFF_ITEM;
    }
    else if (strstr(rx_copy, "\"open\":1"))
    {
        wifi_t.wifi_rx_signal_f = OPEN_ON_ITEM;
    }
    else if (strstr(rx_copy, "\"ptc\":0") && gpro_t.g_power_flag == 1)
    {
        wifi_t.wifi_rx_signal_f = PTC_OFF_ITEM;
    }
    else if (strstr(rx_copy, "\"ptc\":1") && gpro_t.g_power_flag == 1)
    {
        wifi_t.wifi_rx_signal_f = PTC_ON_ITEM;
    }
    else if (strstr(rx_copy, "\"Anion\":0") && gpro_t.g_power_flag == 1)
    {
        plasma_open_f = 0;
        wifi_t.wifi_rx_signal_f = ANION_OFF_ITEM;
    }
    else if (strstr(rx_copy, "\"Anion\":1") && gpro_t.g_power_flag == 1)
    {
        plasma_open_f = 1;
        wifi_t.wifi_rx_signal_f = ANION_ON_ITEM;
    }
    else if (strstr(rx_copy, "\"sonic\":0") && gpro_t.g_power_flag == 1)
    {
        ultra_sound_open_f = 0;
        wifi_t.wifi_rx_signal_f = SONIC_OFF_ITEM;
    }
    else if (strstr(rx_copy, "\"sonic\":1") && gpro_t.g_power_flag == 1)
    {
        ultra_sound_open_f = 1;
        wifi_t.wifi_rx_signal_f = SONIC_ON_ITEM;
    }
    else if (strstr(rx_copy, "\"state\":1") && gpro_t.g_power_flag == 1)
    {
        AI_led_open_f = 1;
        wifi_t.wifi_rx_signal_f = STATE_AI_MODEL_ITEM;
    }
    else if (strstr(rx_copy, "\"state\":2") && gpro_t.g_power_flag == 1)
    {
        AI_led_open_f = 0;
        wifi_t.wifi_rx_signal_f = STATE_TIMER_MODEL_ITEM;
    }
    else if ((p = strstr(rx_copy, "\"find\":")) != NULL && gpro_t.g_power_flag == 1)
    {
        fan_speed_level = (uint8_t)atoi(p + 7);
        wifi_t.wifi_rx_signal_f = FAN_ITEM;
    }
    else if ((p = strstr(rx_copy, "\"temperature\":")) != NULL && gpro_t.g_power_flag == 1)
    {
        gpro_t.setting_temperature = (uint8_t)atoi(p + 14);
        wifi_t.wifi_rx_signal_f = TEMPERATURE_ITEM;
    }
    else if (strstr(rx_copy, "+TCMQTTRECONNECTING") != NULL ||
             strstr(rx_copy, "+TCMQTTCONN:FAIL,202") != NULL ||
             strstr(rx_copy, "+CME ERROR:208") != NULL)
    {
        Reset_Mqtt_Link_Steps();
    }
}




#else 
static void Clear_Tencent_Rx_Buf(void)
{
    uint16_t len = wifi_t.rx_recoder_counter;
    if (len == 0U || len > sizeof(wifi_t.rx_data_array))
    {
        len = sizeof(wifi_t.rx_data_array);
    }
    memset(wifi_t.rx_data_array, 0, len);
    wifi_t.rx_recoder_counter = 0U;
}

static void Reset_Mqtt_Link_Steps(void)
{
    wifi_connected_success_f  = 0;
    dc_connect_net_step       = 0;
    wifi_off_step             = 0;
    wifi_run_step             = 0;
    wifi_app_timer_power_on_f = 0;
}

void Parse_Tencent_Data(void)
{
    const char *buf = (const char *)wifi_t.rx_data_array;
    const char *p = NULL;

    if (rx_wifi_data_success != 1U)
    {
        return;
    }
    rx_wifi_data_success = 0U;

    if (gpro_t.g_power_flag == false)
    {
        if (strstr(buf, "\"sonic\":1") != NULL)
        {
            ultra_sound_open_f = 1;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
        else if (strstr(buf, "\"sonic\":0") != NULL)
        {
            ultra_sound_open_f = 0;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }

        if (strstr(buf, "\"Anion\":1") != NULL)
        {
            plasma_open_f = 1;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
        else if (strstr(buf, "\"Anion\":0") != NULL)
        {
            plasma_open_f = 0;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }

        if (strstr(buf, "\"ptc\":0") != NULL)
        {
            ptc_heat_open_f = 0;
            ptc_prohibit_off_f = 1;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
        else if (strstr(buf, "\"ptc\":1") != NULL)
        {
            ptc_heat_open_f = 1;
            ptc_prohibit_off_f = 0;
            wifi_app_timer_power_on_f = 1;
            wifi_connected_success_f = 1;
        }
    }

    if (strstr(buf, "\"open\":0") != NULL)
    {
        wifi_t.wifi_rx_signal_f = OPEN_OFF_ITEM;
    }
    else if (strstr(buf, "\"open\":1") != NULL)
    {
        wifi_t.wifi_rx_signal_f = OPEN_ON_ITEM;
    }
    else if (strstr(buf, "\"ptc\":0") != NULL && gpro_t.g_power_flag == 1U)
    {
        wifi_t.wifi_rx_signal_f = PTC_OFF_ITEM;
    }
    else if (strstr(buf, "\"ptc\":1") != NULL && gpro_t.g_power_flag == 1U)
    {
        wifi_t.wifi_rx_signal_f = PTC_ON_ITEM;
    }
    else if (strstr(buf, "\"Anion\":0") != NULL && gpro_t.g_power_flag == 1U)
    {
        plasma_open_f = 0;
        wifi_t.wifi_rx_signal_f = ANION_OFF_ITEM;
    }
    else if (strstr(buf, "\"Anion\":1") != NULL && gpro_t.g_power_flag == 1U)
    {
        plasma_open_f = 1;
        wifi_t.wifi_rx_signal_f = ANION_ON_ITEM;
    }
    else if (strstr(buf, "\"sonic\":0") != NULL && gpro_t.g_power_flag == 1U)
    {
        ultra_sound_open_f = 0;
        wifi_t.wifi_rx_signal_f = SONIC_OFF_ITEM;
    }
    else if (strstr(buf, "\"sonic\":1") != NULL && gpro_t.g_power_flag == 1U)
    {
        ultra_sound_open_f = 1;
        wifi_t.wifi_rx_signal_f = SONIC_ON_ITEM;
    }
    else if (strstr(buf, "\"state\":1") != NULL && gpro_t.g_power_flag == 1U)
    {
        AI_led_open_f = 1;
        wifi_t.wifi_rx_signal_f = STATE_AI_MODEL_ITEM;
    }
    else if (strstr(buf, "\"state\":2") != NULL && gpro_t.g_power_flag == 1U)
    {
        AI_led_open_f = 0;
        wifi_t.wifi_rx_signal_f = STATE_TIMER_MODEL_ITEM;
    }
    else if ((p = strstr(buf, "\"find\":")) != NULL && gpro_t.g_power_flag == 1U)
    {
        fan_speed_level = (uint8_t)atoi(p + 7);
        wifi_t.wifi_rx_signal_f = FAN_ITEM;
    }
    else if ((p = strstr(buf, "\"temperature\":")) != NULL && gpro_t.g_power_flag == 1U)
    {
        gpro_t.setting_temperature = (uint8_t)atoi(p + 14);
        wifi_t.wifi_rx_signal_f = TEMPERATURE_ITEM;
    }
    else if (strstr(buf, "+TCMQTTRECONNECTING") != NULL ||
             strstr(buf, "+TCMQTTCONN:FAIL,202") != NULL ||
             strstr(buf, "+CME ERROR:208") != NULL)
    {
        Reset_Mqtt_Link_Steps();
    }

    Clear_Tencent_Rx_Buf();
}




#endif 
/*******************************************************************************
**
*Function Name:
*Function: 
*Input Ref:  
*Return Ref:NO
*
********************************************************************************/
static void evt_open_on(void)
{
    if (wifi_connected_success_f == 1)
    {
        BEEP_ON();
	   
		gpro_t.g_power_flag = 1;
		gon_t.on_step =0;
        cycle_timer_t.wr_rest_ten_minutes_flag = 0;
  

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x01, 0x01);
			tx_thread_sleep(2);

			SendWifiData_To_Cmd(0x31, 0x01);//older version software. DATA.2026.11.25
			tx_thread_sleep(2);

		
		    
        }
		MqttData_Publish_SetOpen(1);
		tx_thread_sleep(20);
        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_open_off(void)
{
    if (wifi_connected_success_f == 1)
    {
        BEEP_ON();
		
		
        gpro_t.g_power_flag = 0;
		gon_t.off_step = 0;
		cycle_timer_t.wr_rest_ten_minutes_flag = 0;
       // System_Status_PowerOff();

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x01, 0x00);
            tx_thread_sleep(3);
		    SendWifiData_To_Cmd(0x31, 0);//older version software. DATA.2026.11.25
			tx_thread_sleep(2);
        }

        MqttData_Publish_PowerOff_Ref();
		tx_thread_sleep(20);
       
        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_ptc_on(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();
		if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;
		
        ptc_heat_open_f= 1;
        ptc_prohibit_off_f = 0;

        if(cycle_timer_t.wr_rest_ten_minutes_flag == false)RELAY_ON();

        key_input_temp_f = 1;

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x02, 0x01);
			tx_thread_sleep(2);
        }

        MqttData_Publish_SetPtc(1);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_ptc_off(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();

	   if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;
        ptc_heat_open_f= 0;
        ptc_prohibit_off_f = 1;

        //LED_PTC_OFF();
        RELAY_OFF();

        key_input_temp_f = 1;

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x02, 0x00);
		   tx_thread_sleep(2);
        }

        MqttData_Publish_SetPtc(0);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_anion_on(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();
	if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;

	
        plasma_open_f = 1;
		
		if(cycle_timer_t.wr_rest_ten_minutes_flag == false) PLASMA_ON();

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x03, 0x01);
			tx_thread_sleep(2);
        }

     

        MqttData_Publish_SetPlasma(1);
		
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_anion_off(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();

	   if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;
	   
        plasma_open_f = 0;

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x03, 0x00);

		   tx_thread_sleep(2);
       }
        //Plasma_Ctrl();
        PLASMA_OFF();
        MqttData_Publish_SetPlasma(0);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_sonic_on(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();

       if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;
		
        ultra_sound_open_f = 1;

		if(ultra_sound_open_f==true)ultra_sound_on(20); 

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x04, 0x01);
			tx_thread_sleep(2);
        }
		
         MqttData_Publish_SetUltrasonic(1);
		

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_sonic_off(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();

	  if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;

		
        ultra_sound_open_f = 0;
		ultra_sound_off();

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x04, 0x00);

			tx_thread_sleep(2);

        }
  
       
        MqttData_Publish_SetUltrasonic(0);

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}
/**
	*@ brief smart phone of app timer turn on 
	*@ notice 
	*@ param 

**/
static void evt_timer_mode(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();
		
	  if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;
	  
        AI_led_open_f = 0;

       // LED_AI_OFF();
        disp_set_hours_time_f = 1;
        time_set_hours_counter = 0;

        if (disp_second_f == 1){
			
            SendWifiData_To_Cmd(0x21, 0x01);
			tx_thread_sleep(2);

        }

       // MqttData_Publish_AitState(2);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_ai_mode(void)
{
 
	if (gpro_t.g_power_flag == 1)
    {
       if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;

	   
        key_mode_short_handler();
       

        if (disp_second_f == 1){
            SendWifiData_To_Cmd(0x27, 0x01);
			tx_thread_sleep(2);//wait_timeout = tx_time_get()+ 10;//tx_thread_sleep(10);
        }

        MqttData_Publish_AitState(1);
		

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_temperature(void)
{
  
	if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();

	    if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;

        ptc_prohibit_off_f = 0;
        key_input_temp_f = 4;
        time_1s_counter = 0;

        if (disp_second_f == 1){
           
			SendWifiData_To_Data(0x2A, gpro_t.setting_temperature);
			tx_thread_sleep(2);

			if(gpro_t.soft_version==0){// compatible older version software.DATA.2026-11-25

			    SendWifiData_To_Data(0x3A, gpro_t.setting_temperature);
				tx_thread_sleep(2);
			}
		  
        }
        //TM1639_Display_Temperature(gpro_t.setting_temperature);
        direct_compare_set_temp_value();

        MqttData_Publis_SetTemp(gpro_t.setting_temperature);
		
		if(ptc_heat_open_f==1){//WT.EDIT 2026-07-03
			MqttData_Publish_SetPtc(1);
		}
		else{
		    MqttData_Publish_SetPtc(0);

		}

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_fan(void)
{

	if (gpro_t.g_power_flag == 1)
    {
        BEEP_ON();

	    if(gpro_t.ptc_high_temperature_f == 1 || fan_warning_f ==1) return ;
		SendWifiData_To_PanelWindSpeed(fan_speed_level); //EDIT.2026-11-26 Compatible older version 
		tx_thread_sleep(3);
		wifiFan_Ctrl_Process();
        MqttData_Publis_SetFan(fan_speed_level);
		

		#if 1

		 printf("fan_speed_level = %d \r\n",fan_speed_level);

		#endif 

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}
/*******************************************************************************
**
*Function Name:void Subscribe_Rx_IntHandler(void)
*Function: interrupt USART2 receive data fun
*Input Ref: 
*Return Ref:NO
*
********************************************************************************/

typedef void (*wifi_evt_handler_t)(void);

static const wifi_evt_handler_t wifi_evt_table[WIFI_EVT_MAX] =
{
    NULL,               // WIFI_EVT_NONE
    evt_open_on,        // OPEN_ON_ITEM
    evt_open_off,       // OPEN_OFF_ITEM
    evt_ptc_on,         // PTC_ON_ITEM
    evt_ptc_off,        // PTC_OFF_ITEM
    evt_anion_on,       // ANION_ON_ITEM
    evt_anion_off,      // ANION_OFF_ITEM
    evt_sonic_on,       // SONIC_ON_ITEM
    evt_sonic_off,      // SONIC_OFF_ITEM
    evt_timer_mode,     // STATE_TIMER_MODEL_ITEM 9
    evt_ai_mode,        // STATE_AI_MODEL_ITEM
    evt_temperature,    // TEMPERATURE_ITEM
    evt_fan             // FAN_ITEM
};

static void Wifi_Event_Process(void)
{
    uint8_t evt = wifi_t.wifi_rx_signal_f;

    if (evt < WIFI_EVT_MAX && wifi_evt_table[evt] != NULL)
    {
        wifi_evt_table[evt]();   // 调用事件处理函数
    }

    // 清除事件
    wifi_t.wifi_rx_signal_f = 0xf0;
}



/*******************************************************************************
**
*Function Name:void Subscribe_Rx_IntHandler(void)
*Function: interrupt USART2 receive data fun
*Input Ref: +TCMQTTCONN:OK
*Return Ref:NO
*
********************************************************************************/
void Wifi_Rx_InputInfo_Handler(void)
{
    
  if(strstr((const char*)wifi_t.rx_data_array,"+TCSAP:WIFI_CONNECT_SUCCESS")){
    wifi_cofig_success_f=1;

  }

  if(strstr((const char*)wifi_t.rx_data_array,"+TCMQTTCONN:OK")){
    wifi_connected_success_f=1 ;//wifi_connected_success_f=1;
    wifi_linking_tencent_f =0;// wifi_t.linking_tencent_cloud_doing=0;
   
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+CME ERROR:208")){

    wifi_linking_tencent_f =0;//wifi_t.linking_tencent_cloud_doing=0; //release this flag. usart

    wifi_connected_success_f=0;//wifi_connected_success_f=0;

  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCPRDINFOSET:1,\"EHQB1P53IH\"")){ //WT.EDIT 2024.07.22

  // wifi_t.serch_for_wifi_flag=1;
  //  wifi_t.gTime_link_time_start =0;

  }
  else  if(strstr((char*)wifi_t.rx_data_array,"+TCMQTTCONN:FAIL,202")){

    //  wifi_t.esp8266_login_cloud_success =0;
    wifi_connected_success_f=0;
    is_doing_connet_wifi_f =0;//is_doing_connet_wifi_f=0;   //WT.EDIT .2024.07.31

    //wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
    wifi_linking_tencent_f = 0;//wifi_t.linking_tencent_cloud_doing=0;
    //wifi_t.get_rx_beijing_time_enable=0;
  }
  else if(strstr((const char*)wifi_t.rx_data_array,"+TCMQTTCONN:OK")){
    wifi_connected_success_f=1;
    wifi_linking_tencent_f =0;//wifi_t.linking_tencent_cloud_doing=0;
   
   
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+CME ERROR:208")){


    wifi_connected_success_f =0;//wifi_connected_success_f=0;//wifi_t.esp8266_login_cloud_success =0;
    wifi_linking_tencent_f =1;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
   // wifi_t.get_rx_beijing_time_enable=0;

  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCMQTTCONN:FAIL,202")){

    wifi_connected_success_f=0;//wifi_connected_success_f=0; //wifi_t.esp8266_login_cloud_success =0;
    is_doing_connet_wifi_f =0;//is_doing_connet_wifi_f=0;   //WT.EDIT .2024.07.31

    wifi_linking_tencent_f = 1 ;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart

    
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCMQTTDISCON")){

    wifi_connected_success_f=0;//wifi_connected_success_f=0;//wifi_t.esp8266_login_cloud_success =0;
    //wifi_t.get_rx_beijing_time_enable=0;
    wifi_linking_tencent_f = 1;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCSAP:WIFI_CONNECT_FAILED")){

    wifi_connected_success_f=0;//wifi_t.esp8266_login_cloud_success =0;
    //wifi_t.get_rx_beijing_time_enable=0;
    wifi_linking_tencent_f = 1;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
    }

  wifi_rx_numbers=0;//wifi_t.rx_numbers=0;
  wifi_t.once_rx_data_done = 1;
 
         
}
/**
 * @brief  UART2_SendByte
 * @param  Data: 数据
 * @retval None
 */

void send_usart2_data(const uint8_t* pdata,uint8_t length)
{
  uint8_t i;
  for(i = 0; i < length; i++){
    
   while(UART_GetFlagStatus(UART2, UART_FLAG_TXE) == RESET);
   UART_SendData(UART2,pdata[i]); 

   }

 
}

/********************************************************************************
	*
	*Functin Name:void automatic_network_reconnection(void)
	*Functin :
	*Input Ref: NO
	*Return Ref:NO
	*
********************************************************************************/
uint8_t test_wifi_counter;

void automatic_network_reconnection(void)
{
    static uint32_t wait_timeout = 0; // 新增：用于非阻塞等待的时间戳

  //if(gpro_t.get_rx_beijing_time_enable==1 || gpro_t.get_rx_beijing_time_enable==2) return;

 if(wifi_check_net_f != 1){

	    // 如果当前正处于“等待响应”的时间段内，直接跳出，让 UI 任务跑别的 Slot
	   // if (tx_time_get() < wait_timeout) {
	    //    return; 
	   // }
	    wifi_check_net_f = 1;
		rx_wifi_data_counter =0;
		send_usart2_data((const uint8_t*)"AT+TCMQTTSTATE?\r\n", strlen("AT+TCMQTTSTATE?\r\n"));
	    tx_thread_sleep(20);//wait_timeout = tx_time_get() + 20; //10ms*20 = 200ms

	}
  
}

/********************************************************************************
	*
	*Functin Name:void automatic_network_reconnection(void)
	*Functin :
	*Input Ref: NO
	*Return Ref:NO
	*
********************************************************************************/
void check_wifi_connect_net_state(void)
{

  uint8_t  mqtt_status;

   if(gpro_t.get_rx_beijing_time_enable==1 || gpro_t.get_rx_beijing_time_enable==2) return;
	
   if(wifi_check_net_f ==2){
	    wifi_check_net_f++;

	 char *p = strstr((const  char *)wifi_t.rx_check_wifi, "+TCMQTTSTATE:");
	  if (p != NULL) {
	
		// 跳过前缀
		p += strlen("+TCMQTTSTATE:");
	
		// 跳过可能的空格
		while (*p == ' ' || *p == '\t') p++;
	
		// 解析数字
		if (*p == '0' || *p == '1') {
			mqtt_status = *p - '0';
		}
	}
	rx_wifi_data_counter=0;
	memset(wifi_t.rx_check_wifi, 0, 50);

	if(mqtt_status==1){
		wifi_connected_success_f =1;
		test_wifi_counter++;
	}
	else if(mqtt_status==0){
		 dc_connect_net_step = 0;
		 wifi_off_step=0;
	     wifi_run_step = 0;
	     wifi_connected_success_f =0;
		 wifi_app_timer_power_on_f = 0;
		
    }
//    #if DEBUG_ENABLE

//		printf("mqtt_status = %d\n\r",mqtt_status);

//	#endif 

    }

	

}
/********************************************************************************
	*
	*Functin Name:
	*Functin :
	*Input Ref: NO
	*Return Ref:NO
	*
********************************************************************************/


// 英文月份转数字
int parse_month(const char *mon_str) {
    if (strcasecmp(mon_str, "Jan") == 0) return 1;
    if (strcasecmp(mon_str, "Feb") == 0) return 2;
    if (strcasecmp(mon_str, "Mar") == 0) return 3;
    if (strcasecmp(mon_str, "Apr") == 0) return 4;
    if (strcasecmp(mon_str, "May") == 0) return 5;
    if (strcasecmp(mon_str, "Jun") == 0) return 6;
    if (strcasecmp(mon_str, "Jul") == 0) return 7;
    if (strcasecmp(mon_str, "Aug") == 0) return 8;
    if (strcasecmp(mon_str, "Sep") == 0) return 9;
    if (strcasecmp(mon_str, "Oct") == 0) return 10;
    if (strcasecmp(mon_str, "Nov") == 0) return 11;
    if (strcasecmp(mon_str, "Dec") == 0) return 12;
    return 0;
}

/**
 * 通用解析函数
 * @param rx_str 串口接收到的完整字符串（例如包含 +CIPSNPTIME: ...）
 * @param dt     输出的时间结构体指针
 * @return 1 表示成功，0 表示失败
 */
#if 0
int8_t parse_wifi_time(void) //, DateTime_t *dt) 
{
   uint16_t matched;

	char week[8], mon[8];
    int d, h, m, s, y;

	if(gpro_t.get_rx_beijing_time_enable==2){

    // 1. 先用 strstr 找到关键标志位，防止前面有其他乱码或前缀
   // char *p = strstr(rx_str, "+CIPSNPTIME:");
   

     char *p = strstr((const  char *)wifi_t.rx_check_wifi,  "+CIPSNTPTIME:");
	
    if (p == NULL) {
		gpro_t.get_rx_beijing_time_enable=4;
        return 0; // 没找到时间指令头
    }

    // 2. 从标志位后开始匹配
    // 格式如：+CIPSNPTIME:Thu Jan 1 08:00:44 1970
      matched = sscanf(p, "+CIPSNTPTIME:%7s %7s %d %d:%d:%d %d", 
                         week, mon, &d, &h, &m, &s, &y);

    if (matched == 7) {
        time_t.year = y;
        time_t.month = parse_month(mon);
        time_t.day = d;
        time_t.hour = h;
        time_t.minute = m;
        time_t.second = s;
		if(time_t.year > 2000){
		   gpro_t.beijing_time_flag = true;
	       SendWifiData_To_PanelTime(time_t.hour,time_t.minute,time_t.second);
		   tx_thread_sleep(3);
        }
		gpro_t.get_rx_beijing_time_enable=5;
        return 1;
    }
	
  	 gpro_t.get_rx_beijing_time_enable++;
    return 0;
  }
  return 0; // 防止外层 if 不满足时没有返回值
}

#else 
static inline int parse_digits(const char *str, uint8_t len)
{
    uint16_t matched;
	int val = 0;
    for (uint8_t i = 0; i < len; i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            val = val * 10 + (str[i] - '0');
        }
    }
    return val;
}

int8_t parse_wifi_time(void)
{
    if (gpro_t.get_rx_beijing_time_enable == 2)
    {
        char *p = strstr((const char *)wifi_t.rx_check_wifi, "+CIPSNTPTIME:");
        if (p == NULL)
        {
            gpro_t.get_rx_beijing_time_enable = 4;
            return 0;
        }

        /* "+CIPSNTPTIME:" 共 14 字节，跳过后紧跟星期与时间串 */
        p += (sizeof("+CIPSNTPTIME:") - 1U);

        if (strlen(p) >= 24U)
        {
            char mon[4] = {p[4], p[5], p[6], '\0'};
            int month = parse_month(mon);
            int d = parse_digits(p + 8, 2);
            int h = parse_digits(p + 11, 2);
            int m = parse_digits(p + 14, 2);
            int s = parse_digits(p + 17, 2);
            int y = parse_digits(p + 20, 4);

            if (y > 2000 && y < 2100 && month >= 1 && month <= 12)
            {
                time_t.year   = y;
                time_t.month  = month;
                time_t.day    = d;
                time_t.hour   = h;
                time_t.minute = m;
                time_t.second = s;

                gpro_t.beijing_time_flag = true;
                SendWifiData_To_PanelTime(time_t.hour, time_t.minute, time_t.second);
                tx_thread_sleep(3);

                gpro_t.get_rx_beijing_time_enable = 5;
                return 1;
            }
        }

        gpro_t.get_rx_beijing_time_enable++;
        return 0;
    }

    return 0;
}







#endif
