#include "bsp.h"

process_t wifi_t;

DateTime_t time_t;


uint8_t rx_wifi_counter;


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
    STATE_TIMER_MODEL_ITEM,
    STATE_AI_MODEL_ITEM,
    TEMPERATURE_ITEM=11,
    FAN_ITEM=12,
    WIFI_EVT_MAX
} wifi_event_t;










 uint8_t set_temperature_value,power_on_f;
 static void Wifi_Event_Process(void);

 static bool json_get_int_value(const char *json_str, const char *key, int *out_val);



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

  //Tencent_Cloud_Rx_Handler();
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
  
   switch(gpro_t.wifi_linking_tencent_flag){

	 case 1:
             wifi_t.rx_inputBuf[0] =data;

			wifi_t.rx_data_array[gpro_t.wifi_rx_numbers] =wifi_t.rx_inputBuf[0];
			gpro_t.wifi_rx_numbers++;//wifi_t.rx_numbers++;

			if(*wifi_t.rx_inputBuf==0x0A) // 0x0A = "\n"
			{
				gpro_t.wifi_read_net_data_flag = true;
			    gpro_t.wifi_rx_numbers=0;//wifi_t.rx_numbers=0;
				
			}

	  
	 break;

	 case 0:
	
	 	  wifi_t.rx_inputBuf[0] =data;
	 	
		  
		  if (gpro_t.wifi_check_net_f == 1)
		  {
			  if (gpro_t.rx_wifi_data_counter < (sizeof(wifi_t.rx_check_wifi) - 1))
			  {
				  wifi_t.rx_check_wifi[gpro_t.rx_wifi_data_counter++] = data;
				  wifi_t.rx_check_wifi[gpro_t.rx_wifi_data_counter] = '\0';
		  
				  // 只要收到换行且长度 > 5（过滤空行 \r\n），交由主循环校验关键字
				  if (data == 0x0A && gpro_t.rx_wifi_data_counter > 20)
				  {
					  gpro_t.wifi_check_net_f = 2;
					  gpro_t.rx_wifi_data_counter = 0;
				  }
			  }
			  else
			  {
				  // 防溢出复位
				  gpro_t.rx_wifi_data_counter = 0;
				  gpro_t.wifi_check_net_f = 2;
			  }
		  }
		  else if(gpro_t.get_rx_beijing_time_enable==1){

		        wifi_t.rx_beijing_time[gpro_t.rx_wifi_data_counter] =wifi_t.rx_inputBuf[0];
		        gpro_t.rx_wifi_data_counter++;
                  
				//if(rx_wifi_data_counter  > 20  && *wifi_t.rx_inputBuf==0x0A && wifi_check_net_f ==1){
                if(gpro_t.rx_wifi_data_counter  > 20  && *wifi_t.rx_inputBuf==0x0A){  
             
				    gpro_t.get_rx_beijing_time_enable=2;
				    gpro_t.rx_wifi_data_counter =0;

				}		
          }
		  else if(gpro_t.rx_tencent_data_success==0){
			  wifi_t.rx_data_array[gpro_t.rx_wifi_data_counter] =wifi_t.rx_inputBuf[0];
		      gpro_t.rx_wifi_data_counter++;
			  if(*wifi_t.rx_inputBuf==0x0A &&  gpro_t.rx_tencent_data_success==0 && gpro_t.rx_wifi_data_counter > 10) // 0x0A = "\n"
			  {
	             gpro_t.rx_tencent_data_success=1;
				 wifi_t.rx_recoder_counter=gpro_t.rx_wifi_data_counter;
				 gpro_t.rx_wifi_data_counter=0;
				 
				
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
void Parse_Tencent_Data(void) 
{
   
	char *p =  NULL;
	char *p1 = NULL;
	static uint8_t rc_counter = 0;
	 if(gpro_t.rx_tencent_data_success==1){
	   gpro_t.rx_tencent_data_success=0;
      

		
	    //gpro_t.phone_app_timer_power_on_flag= 1;
	    // 寻找 "open": 之后的值
	    if(gpro_t.g_power_flag == false){
		     // 寻找 "ptc": 之后的值
		

            if(strstr((const char *)wifi_t.rx_data_array, "\"sonic\":1"))
		    {
		        gpro_t.g_mouse_flag = 1;
				gpro_t.phone_app_timer_power_on_flag= 1;
				gpro_t.wifi_connected_success_flag =1;
				
				
		    }
			else if(strstr((const char *)wifi_t.rx_data_array, "\"sonic\":0")){
				 gpro_t.g_mouse_flag = 0;

				 gpro_t.phone_app_timer_power_on_flag= 1;
			     gpro_t.wifi_connected_success_flag =1;
			     

			}
		    // 寻找 "Anion": 之后的值
		    if(strstr((const char *)wifi_t.rx_data_array, "\"Anion\":1")){
                   gpro_t.g_plasma_flag =1;
				   gpro_t.phone_app_timer_power_on_flag= 1;
			       gpro_t.wifi_connected_success_flag =1;

			}
	        else if(strstr((const char *)wifi_t.rx_data_array, "\"Anion\":0")){
		          gpro_t.g_plasma_flag =0;
				   gpro_t.phone_app_timer_power_on_flag= 1;
			       gpro_t.wifi_connected_success_flag =1;
	        }

		    if(strstr((const char *)wifi_t.rx_data_array, "\"ptc\":0")){
			
				gpro_t.ptc_manual_off_lock_flag = 1;
		        gpro_t.phone_app_timer_power_on_flag= 1;
				gpro_t.wifi_connected_success_flag =1;
				gpro_t.g_dry_flag = 0;
			}
			else if(strstr((const char *)wifi_t.rx_data_array, "\"ptc\":1")){
			
				gpro_t.ptc_manual_off_lock_flag = 0;
			    gpro_t.phone_app_timer_power_on_flag= 1;
				gpro_t.wifi_connected_success_flag =1;
				gpro_t.g_dry_flag = 1;

			}
		
	    }
	

	
   
	
	 if(strstr((const char *)wifi_t.rx_data_array,"\"open\":0")){
	 	
		   wifi_t.rx_data_array[0]='\0';
		   memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
		   wifi_t.wifi_rx_signal_f= OPEN_OFF_ITEM;
	       gpro_t.phone_app_timer_power_on_flag= 0;

		   return ;
	 }
	 else if(strstr((const char *)wifi_t.rx_data_array,"\"open\":1")){
		
        

		 memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
		wifi_t.wifi_rx_signal_f= OPEN_ON_ITEM;
	


	     return ;
	   
	 }
     else if(strstr((const char *)wifi_t.rx_data_array,"\"ptc\":0") && gpro_t.g_power_flag == 1){
                
			
			 memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
	            wifi_t.wifi_rx_signal_f= PTC_OFF_ITEM;
			   
               
				return;
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"ptc\":1") && gpro_t.g_power_flag == 1){
        
		
	    memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);    
		wifi_t.wifi_rx_signal_f= PTC_ON_ITEM;
		
	 

		return ;
	}
	else if(strstr((const char *)wifi_t.rx_data_array,"\"Anion\":0") && gpro_t.g_power_flag == 1){
        
	        gpro_t.g_plasma_flag =0; //  esp_t.gPlasma=0;
	        
			wifi_t.rx_data_array[0]='\0';
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.wifi_rx_signal_f= ANION_OFF_ITEM;
	
			

		     return ;
		  
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"Anion\":1") &&  gpro_t.g_power_flag == 1){
     
            gpro_t.g_plasma_flag =1;//esp_t.gPlasma=1;
            
			wifi_t.rx_data_array[0]='\0';
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.wifi_rx_signal_f= ANION_ON_ITEM;
			
	
		     return ;
            
    }
	else if(strstr((const char *)wifi_t.rx_data_array,"\"sonic\":0") && gpro_t.g_power_flag == 1){  // {//if(strstr((char *)wifi_t.rx_data_array,"sonic\":0")){
       
           // Ultra_Sound_open_f =0;// esp_t.gUlransonic=0;
            
			wifi_t.rx_data_array[0]='\0';

			 memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.wifi_rx_signal_f= SONIC_OFF_ITEM;
			

        return ;
                
            
		
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"sonic\":1") && gpro_t.g_power_flag == 1){//else if(strstr((char *)wifi_t.rx_data_array,"sonic\":1")){ 
       
           // Ultra_Sound_open_f = 1;//esp_t.gUlransonic=1;
            
			wifi_t.rx_data_array[0]='\0';
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.wifi_rx_signal_f= SONIC_ON_ITEM;
	
         

		return ;
       
           
			
    }
	else if(strstr((const char *)wifi_t.rx_data_array,"\"state\":1") && gpro_t.g_power_flag == 1){
          
          
            gpro_t.g_ai_flag = 1;
			wifi_t.rx_data_array[0]='\0';
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.wifi_rx_signal_f= STATE_AI_MODEL_ITEM;

		
			return ;

        	
		  
    }
    else if(strstr((const char *)wifi_t.rx_data_array,"\"state\":2") && gpro_t.g_power_flag == 1){
        
            
            gpro_t.g_ai_flag = 0;
			wifi_t.rx_data_array[0]='\0';
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
			wifi_t.wifi_rx_signal_f= STATE_TIMER_MODEL_ITEM;
		   
			 return ;
            
			
    }

	
	 if((p=strstr((const char *)wifi_t.rx_data_array,"\"find\":"))!=NULL && gpro_t.g_power_flag == 1){ //fan){


		   gpro_t.fan_speed_level =  atoi(p + 7);
		   wifi_t.rx_data_array[0]='\0';
	        memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);
		   wifi_t.wifi_rx_signal_f= FAN_ITEM;

		
		    return ;

		} 
        else if((p1 = strstr((const char *)wifi_t.rx_data_array, "\"temperature\":")) != NULL && gpro_t.g_power_flag == 1){
	 

       gpro_t.set_up_temperature_value =  atoi(p1 + 14);
	
	   memset(wifi_t.rx_data_array, 0, wifi_t.rx_recoder_counter);

	   wifi_t.wifi_rx_signal_f= TEMPERATURE_ITEM;

        return ;
		}


		if (strstr((const  char *)wifi_t.rx_data_array, "+TCMQTTRECONNECTING") != NULL)
        {
             //wifi_state = WIFI_MQTT_RECONNECTING;
             rc_counter ++;
			 if(rc_counter > 7){
                rc_counter =0;
                 gpro_t.wifi_connected_success_flag  = 0;
				 gpro_t.dc_connect_net_step = 0;
				 gpro_t.wifi_off_step=0;
			     gpro_t.wifi_run_step = 0;
			     gpro_t.wifi_connected_success_flag =0;
				 gpro_t.phone_app_timer_power_on_flag = 0;
			 }

			 return ;
        }

		if(strstr((const char*)wifi_t.rx_data_array, "+TCMQTTCONN:FAIL,202") != NULL){

                
			
					 gpro_t.wifi_connected_success_flag  = 0;
					 gpro_t.dc_connect_net_step = 0;
					 gpro_t.wifi_off_step=0;
				     gpro_t.wifi_run_step = 0;
				     gpro_t.wifi_connected_success_flag =0;
					 gpro_t.phone_app_timer_power_on_flag = 0;
                 
                return ;
				
		}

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
static void evt_open_on(void)
{
    if (gpro_t.wifi_connected_success_flag == 1)
    {
        beep_short_beep();
		
			gpro_t.g_power_flag = 1;
	        System_Status_PowerOn();
	      

	      if(gpro_t.phone_app_timer_power_on_flag==0){
	        SendWifiData_To_Cmd(0x01,0x01); 
			tx_thread_sleep(3);
			SendWifiData_To_Cmd(0x31,0x01); 
			tx_thread_sleep(3);
	      	}
		    else{
               SendWifiData_To_Cmd(0x21,0x01); //smart phone is open that App timer 
			   tx_thread_sleep(3);//HAL_Delay(10);

            }
			MqttData_Publish_SetOpen(1);  
			tx_thread_sleep(20);
	

		
        

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_open_off(void)
{
    if (gpro_t.wifi_connected_success_flag == 1)
    {
        beep_short_beep();
        gpro_t.g_power_flag = 0;
        System_Status_PowerOff();

        
         SendWifiData_To_Cmd(0x01,0); //smart phone is power off
         tx_thread_sleep(3);
		 SendWifiData_To_Cmd(0x31,0); //smart phone is power off
         tx_thread_sleep(3);
        

        MqttData_Publish_PowerOff_Ref();
		tx_thread_sleep(20);
       
        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_ptc_on(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
        gpro_t.g_dry_flag = 1;
        gpro_t.ptc_manual_off_lock_flag = 0;

        if(cycle_timer_t.wr_new_rest_ten_minutes_flag == false && gpro_t.fan_warning_flag == false){
           PTC_ON();//RELAY_ON();

        }

    
        SendWifiData_To_Cmd(0x02, 0x01);
	    tx_thread_sleep(2);
        

        MqttData_Publish_SetPtc(1);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_ptc_off(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
        gpro_t.g_dry_flag = false;
      
        gpro_t.ptc_manual_off_lock_flag = 1;

       // LED_PTC_OFF();
        PTC_OFF();//RELAY_OFF();

       // key_input_temp_f = 1;

  
         SendWifiData_To_Cmd(0x02, 0x00);
		 tx_thread_sleep(2);
        

        MqttData_Publish_SetPtc(0);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_anion_on(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
        gpro_t.g_plasma_flag = 1;

 
         SendWifiData_To_Cmd(0x03, 0x01);
	     tx_thread_sleep(2);
        if(cycle_timer_t.wr_new_rest_ten_minutes_flag == false && gpro_t.fan_warning_flag == false){
	      Plasma_Ctrl();
       	}

        MqttData_Publish_SetPlasma(1);
		
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_anion_off(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
        gpro_t.g_plasma_flag = 0;

        
         SendWifiData_To_Cmd(0x03, 0x00);

		  tx_thread_sleep(2);
       
       Plasma_Ctrl();
      //Ultra_Sound_Ctrl();
        MqttData_Publish_SetPlasma(0);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_sonic_on(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
        //Ultra_Sound_open_f = 1;
         gpro_t.g_mouse_flag = true;
    
         SendWifiData_To_Cmd(0x04, 0x01);
		  tx_thread_sleep(2);
        
        if(cycle_timer_t.wr_new_rest_ten_minutes_flag == false){ 
        	Ultra_Sound_Ctrl();
        }
        MqttData_Publish_SetUltrasonic(1);
		

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_sonic_off(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
       
		 gpro_t.g_mouse_flag = false;

      
         SendWifiData_To_Cmd(0x04, 0x00);

		tx_thread_sleep(2);

        Ultra_Sound_Ctrl();
        MqttData_Publish_SetUltrasonic(0);

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_timer_mode(void)
{
    if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
        gpro_t.g_ai_flag = 0;

        //LED_AI_OFF();
        //disp_set_hours_time_f = 1;
        //time_set_hours_counter = 0;

       
		
         SendWifiData_To_Cmd(0x27, 0x02);
		 tx_thread_sleep(2);

        

        MqttData_Publish_AitState(2);
	

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_ai_mode(void)
{
 
	SendWifiData_To_Cmd(0x27, 0x01);
	tx_thread_sleep(2);//wait_timeout = tx_time_get()+ 10;//tx_thread_sleep(10);


	MqttData_Publish_AitState(1);
	wifi_t.wifi_rx_signal_f = 0xfe;
    
}

static void evt_temperature(void)
{
  
	if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();

        gpro_t.ptc_manual_off_lock_flag = 0;
        gpro_t.set_temperature_value_flag = 1;
        

      
         SendWifiData_To_Data(0x2A, gpro_t.set_up_temperature_value);
		 tx_thread_sleep(3);
         SendWifiData_To_Data(0x3A, gpro_t.set_up_temperature_value); //smart phone set temperature value .
		 tx_thread_sleep(3);//tx_thread_sleep(1);//HAL_Delay(10);
        
		//direct_compare_set_temp_value();

        MqttData_Publis_SetTemp(gpro_t.set_up_temperature_value);
		
		

        wifi_t.wifi_rx_signal_f = 0xfe;
    }
}

static void evt_fan(void)
{

	if (gpro_t.g_power_flag == 1)
    {
        beep_short_beep();//BEEP_ON();
		fan_run_state();
        MqttData_Publis_SetFan(gpro_t.fan_speed_level);
		SendWifiData_To_PanelWindSpeed(gpro_t.fan_speed_level);
        tx_thread_sleep(3);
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
    evt_timer_mode,     // STATE_TIMER_MODEL_ITEM
    evt_ai_mode,        // STATE_AI_MODEL_ITEM
    evt_temperature,    // TEMPERATURE_ITEM
    evt_fan,             // FAN_ITEM
    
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
     gpro_t.wifi_connected_tencent_flag=1;
  }

  if(strstr((const char*)wifi_t.rx_data_array,"+TCMQTTCONN:OK")){
    gpro_t.wifi_connected_success_flag=1 ;//gpro_t.wifi_connected_success_flag=1;
    gpro_t.wifi_linking_tencent_flag =0;// wifi_t.linking_tencent_cloud_doing=0;
   
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+CME ERROR:208")){

    gpro_t.wifi_linking_tencent_flag =0;//wifi_t.linking_tencent_cloud_doing=0; //release this flag. usart

    gpro_t.wifi_connected_success_flag=0;//gpro_t.wifi_connected_success_flag=0;

  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCPRDINFOSET:1,\"EHQB1P53IH\"")){ //WT.EDIT 2024.07.22

  // wifi_t.serch_for_wifi_flag=1;
  //  wifi_t.gTime_link_time_start =0;

  }
  else  if(strstr((char*)wifi_t.rx_data_array,"+TCMQTTCONN:FAIL,202")){

    //  wifi_t.esp8266_login_cloud_success =0;
    gpro_t.wifi_connected_success_flag=0;
   // key_net_config_f =0;//key_net_config_f=0;   //WT.EDIT .2024.07.31

    //wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
    gpro_t.wifi_linking_tencent_flag = 0;//wifi_t.linking_tencent_cloud_doing=0;
    //wifi_t.get_rx_beijing_time_enable=0;
  }
  else if(strstr((const char*)wifi_t.rx_data_array,"+TCMQTTCONN:OK")){
    gpro_t.wifi_connected_success_flag=1;
    gpro_t.wifi_linking_tencent_flag =0;//wifi_t.linking_tencent_cloud_doing=0;
   
   
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+CME ERROR:208")){


    gpro_t.wifi_connected_success_flag =0;//gpro_t.wifi_connected_success_flag=0;//wifi_t.esp8266_login_cloud_success =0;
    gpro_t.wifi_linking_tencent_flag =1;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
   // wifi_t.get_rx_beijing_time_enable=0;

  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCMQTTCONN:FAIL,202")){

    gpro_t.wifi_connected_success_flag=0;//gpro_t.wifi_connected_success_flag=0; //wifi_t.esp8266_login_cloud_success =0;
   // key_net_config_f =0;//key_net_config_f=0;   //WT.EDIT .2024.07.31

    gpro_t.wifi_linking_tencent_flag = 1 ;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart

    
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCMQTTDISCON")){

    gpro_t.wifi_connected_success_flag=0;//gpro_t.wifi_connected_success_flag=0;//wifi_t.esp8266_login_cloud_success =0;
 
    gpro_t.wifi_linking_tencent_flag = 1;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
  }
  else if(strstr((char*)wifi_t.rx_data_array,"+TCSAP:WIFI_CONNECT_FAILED")){

    gpro_t.wifi_connected_success_flag=0;//wifi_t.esp8266_login_cloud_success =0;
   
    gpro_t.wifi_linking_tencent_flag = 1;//wifi_t.linking_tencent_cloud_doing=1;//wifi_t.linking_tencent_cloud_doing=1; //release this flag. usart
    }

  gpro_t.wifi_rx_numbers=0;//wifi_t.rx_numbers=0;
  wifi_t.once_rx_data_done = 1;
 
         
}
/**
 * @brief  UART2_SendByte
 * @param  Data: 数据
 * @retval None
 */

#if 0
void send_usart2_data(const uint8_t* pdata,uint8_t length)
{
  uint8_t i;
  for(i = 0; i < length; i++){
    
   while(UART_GetFlagStatus(UART2, UART_FLAG_TXE) == RESET);
   UART_SendData(UART2,pdata[i]); 

   }

 
}

void send_usart2_data(const uint8_t *pdata, uint8_t length)
{
    uint8_t i;

    /* 安全边界检查：防止空指针或长度为 0 */
    if (pdata == NULL || length == 0)
    {
        return;
    }

    for (i = 0; i < length; i++)
    {
        /* 1. 等待发送数据寄存器为空 (TXE) */
        while (!LL_UART_IsActiveFlag_TXE(UART2))
        {
        }

        /* 2. 写入 1 字节数据到发送寄存器 (TDR) */
        LL_UART_TransmitData8(UART2, pdata[i]);
    }

    /* 3. 等待最后一字节完全发送完成 (TC)，防止函数返回后立即关闭串口或进入休眠导致尾字节丢失 */
    while (!LL_UART_IsActiveFlag_TC(UART2))
    {
    }
}
#endif 
/* 建议定义为 static 全局数组，确保 DMA 后台搬运期间内存绝对安全有效 */
//static uint8_t s_uart2_tx_dma_buf[256];

#if 0 
void send_usart2_data(const uint8_t *pdata, uint8_t length)
{
    
	UART2_DMA_Disp_Send(pdata, length);
	
}

#else

void send_usart2_data(const uint8_t *pdata, uint8_t length)
{
#if 1
    uint8_t i;
    uint32_t timeout;

    /* 1. 边界检查 */
    if (pdata == NULL || length == 0)
    {
        return;
    }

    /* 2. 防止从 DMA 模式切回轮询模式时，硬件仍挂着 DMAT 请求或 TE 未使能导致 TXE 永远为 0 */
   // LL_UART_DisableDMAReq_TX(UART2);
	#if 0
	    if (!LL_UART_IsEnabled(UART2))
	    {
	        LL_UART_Enable(UART2);
	    }
	    LL_UART_EnableDirectionTx(UART2);
	#endif 

    /* 3. 逐字节发送（带超时保护，彻底杜绝死循环） */
    for (i = 0; i < length; i++)
    {
        timeout = 600000; // 64MHz 主频下约 5~10ms 超时
        while (!LL_UART_IsActiveFlag_TXE(UART2))
        {
            if (--timeout == 0)
            {
                return;
            }
        }

        LL_UART_TransmitData8(UART2, pdata[i]);
    }

    /* 4. 等待最后一字节完全发送完成 (TC) */
    timeout = 600000;
    while (!LL_UART_IsActiveFlag_TC(UART2))
    {
        if (--timeout == 0)
        {
            return;
        }
    }
#else 

	if (pdata == NULL || length == 0U)
	  {
		  return;
	  }
	
	  for (uint8_t i = 0U; i < length; i++)
	  {
		  /* 等待发送数据寄存器为空（TXE / TXFE），按实际 LL 宏替换 */
		  while (!LL_UART_IsActiveFlag_TXE(UART2))
		  {
		  }
	
		  /* 写入发送数据，按实际 LL 函数与实例名替换 */
		  LL_UART_TransmitData8(UART2, pdata[i]);
	  }
	
	  /* 若后续要关时钟、进低功耗或切换 485 方向，建议再等发送完成（TC） */
	  while (!LL_UART_IsActiveFlag_TC(UART2))
	  {
	  }


#endif
}


#endif 




	



/**
 * 通用解析函数
 * @param rx_str 串口接收到的完整字符串（例如包含 +CIPSNPTIME: ...）
 * @param dt     输出的时间结构体指针
 * @return 1 表示成功，0 表示失败
 */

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
uint16_t matched;
int8_t parse_wifi_time(void) //, DateTime_t *dt) 
{
    char week[8], mon[8];
    int d, h, m, s, y;

	if(gpro_t.get_rx_beijing_time_enable==2){

    // 1. 先用 strstr 找到关键标志位，防止前面有其他乱码或前缀
   // char *p = strstr(rx_str, "+CIPSNPTIME:");
   
    
     char *p = strstr((const  char *)wifi_t.rx_beijing_time,  "+CIPSNTPTIME:");
	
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



#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief  从 JSON 字符串中安全提取指定整数键值（兼容 "key":val 与 \"key\":val）
 * @param  json_str : 接收到的完整字符串（必须以 '\0' 结尾）
 * @param  key      : 键名（不带引号，例如 "Anion"）
 * @param  out_val  : 输出解析到的整数值指针
 * @retval true: 找到并成功提取; false: 未找到该字段
 */
static bool json_get_int_value(const char *json_str, const char *key, int *out_val)
{
    char pattern[28];
    const char *p = NULL;

    if (json_str == NULL || key == NULL || out_val == NULL)
    {
        return false;
    }

    // 1. 优先匹配标准 JSON 键名: "key":
    snprintf(pattern, sizeof(pattern), "\"%s\":", key);
    p = strstr(json_str, pattern);

    // 2. 若未找到，兼容带反斜杠转义的键名: \"key\":
    if (p == NULL)
    {
        snprintf(pattern, sizeof(pattern), "\\\"%s\\\":", key);
        p = strstr(json_str, pattern);
    }

    if (p != NULL)
    {
        p += strlen(pattern); // 跳过键名与冒号

        // 跳过冒号后可能存在的空格或制表符
        while (*p == ' ' || *p == '\t')
        {
            p++;
        }

        // 确认紧跟的是数字或负号（防止误解析 null 或字符串）
        if ((*p >= '0' && *p <= '9') || *p == '-')
        {
            *out_val = atoi(p);
            return true;
        }
    }

    return false;
}

/**
 * @brief  解析腾讯云下发的设备控制参数（Anion, ptc, sonic, state, find, temperature）
 * @param  rx_buf : UART2 接收到的完整帧字符串
 */
void Parse_Tencent_Cloud_Params(const char *rx_buf)
{
    int val = 0;

    // 1. 过滤掉上报回执（report_reply）或空指针，仅处理控制下发或包含 params 的消息
    if (rx_buf == NULL || strstr(rx_buf, "\"report_reply\"") != NULL)
    {
        return;
    }

    // 2. 逐个独立解析各属性（用独立的 if，支持单字段下发或多字段同时下发）
    if (json_get_int_value(rx_buf, "open", &val))
    {
        gpro_t.g_power_flag = (val != 0) ? 1 : 0;
        // TODO: 触发开机/关机动作标志
    }

    if (json_get_int_value(rx_buf, "Anion", &val))
    {
        // 负离子开关 (0 或 1)
        gpro_t.g_plasma_flag = (uint8_t)val; // 请替换为你的实际结构体成员名
    }

    if (json_get_int_value(rx_buf, "ptc", &val))
    {
        // PTC 加热开关 (0 或 1)
        gpro_t.g_dry_flag = (uint8_t)val;   // 请替换为你的实际结构体成员名
    }

    if (json_get_int_value(rx_buf, "sonic", &val))
    {
        // 超声波/驱蚊等模块开关 (0 或 1)
        gpro_t.g_mouse_flag = (uint8_t)val; // 请替换为你的实际结构体成员名
    }

    if (json_get_int_value(rx_buf, "state", &val))
    {
        // 工作模式/状态
        gpro_t.g_ai_flag = (uint8_t)val; // 请替换为你的实际结构体成员名
    }

    if (json_get_int_value(rx_buf, "find", &val))
    {
        // 风速档位/百分比 (例如 100)
        gpro_t.fan_speed_level = (uint8_t)val;  // 请替换为你的实际结构体成员名
    }

    if (json_get_int_value(rx_buf, "temperature", &val))
    {
        // 设定目标温度 (例如 40)
        gpro_t.set_up_temperature_value = (uint8_t)val;
       // gpro_t.setting_temperature_value = true;
    }
}

