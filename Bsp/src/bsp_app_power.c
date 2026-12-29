#include "bsp.h"


static void Get_BeiJing_Time_Cmd(void);
static void Get_Beijing_Time(void);


/**
	*
	*@brief 
	*@notice
	*@param
	*@retval
	*
**/

static void Get_BeiJing_Time_Cmd(void)
{

  send_usart2_data((const uint8_t *)"AT+CIPSNTPCFG=1,8\r\n", strlen("AT+CIPSNTPCFG=1,8\r\n"));

}

static void Get_Beijing_Time(void)
{

//   HAL_UART_Transmit(&huart2, "AT+CIPSNTPTIME?\r\n", strlen("AT+CIPSNTPTIME?\r\n"), 0xffff);//ï¿½?å§‹è¿žï¿½?
     send_usart2_data((const uint8_t *)"AT+CIPSNTPTIME?\r\n", strlen("AT+CIPSNTPTIME?\r\n"));


}

/**
* @brief  : 
* @note    
* @param   None
* @retval  None
*/
void get_beijing_thime_handler(void)
{

  static uint8_t beijing_counter_flag;

  if(gpro_t.is_doing_connet_wifi_flag == true || gpro_t.wifi_connected_tencent_flag == true) return ;
  
  if(gpro_t.beijing_time_flag == false && beijing_counter_flag ==0){
  	  beijing_counter_flag ++;
     gpro_t.get_rx_beijing_time_enable=1;

  }
  else if(gpro_t.beijing_time_flag == true &&  beijing_counter_flag != 100){

      beijing_counter_flag ++;
	  if(beijing_counter_flag ==20){
	     gpro_t.get_rx_beijing_time_enable =1;
	      beijing_counter_flag =100;

	  }
  }

   if(gpro_t.get_rx_beijing_time_enable !=1 || gpro_t.get_rx_beijing_time_enable !=2){
        //disable publish data to tencent cloud.
        Get_BeiJing_Time_Cmd();
	    tx_thread_sleep(5);//tx_thread_sleep(100);//HAL_Delay(20); //WT.EDIT .2024.08.10//HAL_Delay(20);
	    gpro_t.get_rx_beijing_time_enable=1;
        gpro_t.gTimer_get_beijing_counter = 0;
    	gpro_t.rx_wifi_data_counter=0;
    	Get_Beijing_Time();
		tx_thread_sleep(5);//tx_thread_sleep(100);//HAL_Delay(20); //WT.EDIT .2024.08.10
         
   	} 
   
   if(gpro_t.get_rx_beijing_time_enable ==2){

		   beijing_counter_flag =0;

	       parse_wifi_time();


	}
 

}
/**
* @brief  : 
* @note    
* @param   None
* @retval  None
*/
void System_Status_PowerOn(void) 
{
	// 1. å¼€å¯æ ¸å¿ƒå·¥ä½œæ ‡å¿—ä½
	gpro_t.g_power_flag = true; 
	fan_wind_speed_full();


	if(gpro_t.phone_app_timer_power_on_flag !=1){ //æ‰‹æœºå®šæ—¶å¼€æœº
	
		power_on_peripheral_handler();
    }

	


	gpro_t.fan_speed_level =100;		// é»˜è®¤é£Žæ‰‡æœ€å¤§é£Žé€Ÿ 
	gpro_t.ptc_high_temperature_f =0;	//é«˜æ¸©æŠ¥è­¦æ ‡å¿—ä½,æ¸…é›¶


	//wifi
	gpro_t.wifi_run_step=0;
	gpro_t.wifi_off_step=0;
	gpro_t.get_rx_beijing_time_enable=0;


	// 2. è®¾å®šå¯åŠ¨é»˜è®¤å‚æ•°
	gpro_t.set_up_temperature_value = 40;	// é»˜è®¤è®¾å®šæ¸©åº¦ 40Â°C
	cycle_timer_t.wr_rest_ten_minutes_flag = 0 ; // device_rest_f = 0;		  // é€€å‡ºä¼‘æ¯æ¨¡å¼

	gpro_t.is_doing_connet_wifi_flag =0;

	
	gpro_t.fan_warning_flag = 0;	

	 #if DEBUG_FLAG
	      cycle_timer_t.work_duration_min = 3;
		  cycle_timer_t.rest_duration_min = 3;
       #else 
	     cycle_timer_t.work_duration_min = 120;
		 cycle_timer_t.rest_duration_min = 10;
	 #endif 
	#if WD_MB01_S01_S02
	 gpro_t.is_time_setting_flag = 0;
	
	 
	  gpro_t.is_time_setting_flag = 0;


	#endif 




}
/**
* @brief  : 
* @note    
* @param   None
* @retval  None
*/
void System_Status_PowerOff(void) 
{
	// 1. å…³é—­æ‰€æœ‰è¾“å‡ºè´Ÿè½½æ ‡å¿—
    gon_t.on_step =0;
	gpro_t.g_power_flag = false;
	gpro_t.phone_app_timer_power_on_flag =0; //smart app power on by timer timing clear .

    gpro_t.g_ai_flag = true;
	gpro_t.g_mouse_flag = 0;

	gpro_t.g_plasma_flag = 0;
	
	gpro_t.is_doing_connet_wifi_flag= false;


	gpro_t.g_dry_flag= false;		// é»˜è®¤--from smart phone define.
	gpro_t.g_mouse_flag = false;	 // é»˜
	gpro_t.g_plasma_flag = false; 		 // é»˜
	cycle_timer_t.wr_rest_ten_minutes_flag = false ;
	//wifi
	gpro_t.wifi_run_step=0;
	gpro_t.wifi_off_step =0;
	gpro_t.ptc_high_temperature_f =0;

    gpro_t.fan_warning_flag = false;
	
	 power_off_peripheral_handler();

	#if WD_MB01_S01_S02
	 gpro_t.is_time_setting_flag = 0;


	#endif 
	
   
	
}



/**
	*
 	*@brief   donnot is smart phone power on 
 	*@notice
	*@param
	*@retval
	*
**/
void power_on_peripheral_handler(void)
{
  //led on 
  #if WD_MB01_S01_S02


  #endif 
	gpro_t.g_power_flag = true;			// æ€»è¾“å‡ºä½¿èƒ½
	gpro_t.g_dry_flag= true;		  // é»˜è®¤å¼€å¯åŠ çƒ­
	gpro_t.g_mouse_flag = true; 	// é»˜è®¤å¼€å¯è¶…å£°æ³¢
	gpro_t.g_plasma_flag = true;			// é»˜è®¤å¼€å¯ç­‰ç¦»å­

 //main board ctl on
	PTC_ON();
	PLASMA_ON();
	ultra_sound_on();
	fan_wind_speed_full();
}


/**
	*
 	*@brief   
 	*@notice
	*@param
	*@retval
	*
**/
void power_off_peripheral_handler(void)
{
  //led on 
  #if WD_MB01_S01_S02


  #endif 

 //main board ctl on
	PTC_OFF();
	PLASMA_OFF();
	ultra_sound_off();
	
}

/**
  * @brief  outside connect display board control two hours times
  * @note  
  * @param: 
  *
**/
void works_run_two_hours_state(void)
{
    static bool interval_10m_f = 0 ,interval_state=0; 


	if(gpro_t.soft_version==0){ //compatile older version software .DATA.2026-12-07

       CycleTimer_Countdown_Works(&cycle_timer_t); 
    }
	else{

       new_CycleTimer_Countdown_Works(&cycle_timer_t);

	}
	
}
/**
  * @brief  
  * @note  
  * @param: 
  *
**/
#if 0
void automatic_network_reconnection(void)
{

   static uint32_t wait_timeout = 0; // 新增：用于非阻塞等待的时间戳
  // 如果当前正处于“等待响应”的时间段内，直接跳出，让 UI 任务跑别的 Slot
    if (tx_time_get() < wait_timeout) {
        return; 
    }
  
    gpro_t.wifi_check_net_f = 1;
	gpro_t.rx_wifi_data_counter =0;
	send_usart2_data((const uint8_t*)"AT+TCMQTTSTATE?\r\n", strlen("AT+TCMQTTSTATE?\r\n"));
    wait_timeout = tx_time_get() + 20; //10ms*20 = 200ms


}
/**
  * @brief  outside connect display board control two hours times
  * @note  
  * @param: 
  *
**/
void wifi_check_ifnot_link_net_handler(void)
{
 
   if(gpro_t.wifi_check_net_f ==2){
	    gpro_t.wifi_check_net_f++;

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
#endif 

