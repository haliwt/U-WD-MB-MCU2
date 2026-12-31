#include "bsp.h"


static void Get_BeiJing_Time_Cmd(void);
static void Get_Beijing_Time(void);



static void auto_connect_wifi_handler(void);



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

  static uint8_t beijing_counter_flag; //60s input 

  if(gpro_t.is_doing_connet_wifi_flag == true || gpro_t.wifi_connected_tencent_flag == true || gpro_t.wifi_check_net_f == 1) return ;
  
  if(gpro_t.beijing_time_flag == false && beijing_counter_flag ==0){
  	  beijing_counter_flag ++;
     gpro_t.get_rx_beijing_time_enable=1;

  }
  else if(gpro_t.beijing_time_flag == true &&  beijing_counter_flag != 100){

      beijing_counter_flag ++;
	  if(beijing_counter_flag == 2){//60s=1miute
	     gpro_t.get_rx_beijing_time_enable =1;
	     beijing_counter_flag =100;

	  }
  }

   if(gpro_t.beijing_time_flag == true &&  beijing_counter_flag ==100){

        if(gpro_t.get_rx_beijing_time_enable !=1 || gpro_t.get_rx_beijing_time_enable !=2 || gpro_t.get_rx_beijing_time_enable !=5){
		   Get_BeiJing_Time_Cmd();
		  tx_thread_sleep(5);//tx_thread_sleep(100);//HAL_Delay(20); //WT.EDIT .2024.08.10//HAL_Delay(20);
		  gpro_t.get_rx_beijing_time_enable=1;
		  gpro_t.gTimer_get_beijing_counter = 0;
		  gpro_t.rx_wifi_data_counter=0;
		  Get_Beijing_Time();
		  tx_thread_sleep(5);//tx_thread_sleep(100);//HAL_Delay(20); //WT.EDIT .2024.08.10
		   beijing_counter_flag ++;

        }
   


   }
   else if(gpro_t.beijing_time_flag == false){
   	 if(gpro_t.get_rx_beijing_time_enable !=1 || gpro_t.get_rx_beijing_time_enable !=2 || gpro_t.get_rx_beijing_time_enable !=5){
        //disable publish data to tencent cloud.
        Get_BeiJing_Time_Cmd();
	    tx_thread_sleep(5);//tx_thread_sleep(100);//HAL_Delay(20); //WT.EDIT .2024.08.10//HAL_Delay(20);
	    gpro_t.get_rx_beijing_time_enable=1;
        gpro_t.gTimer_get_beijing_counter = 0;
    	gpro_t.rx_wifi_data_counter=0;
    	Get_Beijing_Time();
		tx_thread_sleep(5);//tx_thread_sleep(100);//HAL_Delay(20); //WT.EDIT .2024.08.10
         
   	} 
   	}
   
    if(gpro_t.get_rx_beijing_time_enable ==2){

		      parse_wifi_time();
	      beijing_counter_flag=0;

      }
	  else if(gpro_t.get_rx_beijing_time_enable==0)gpro_t.get_rx_beijing_time_enable=1;
 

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


	if(gpro_t.phone_app_timer_power_on_flag == false){ //æ‰‹æœºå®šæ—¶å¼€æœº
	
		power_on_peripheral_handler();
    }
	else{
       
        smart_app_power_on_handler();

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
	gpro_t.wifi_check_net_f = 0;

	
	gpro_t.fan_warning_flag = 0;
	//display board heartbeat ref
	gpro_t.disp_heartbeat_flag = false;
    gpro_t.disp_heartbeat_counter =0;
	gpro_t.disp_ack_heartbeat_counter=0;
    gpro_t.disp_not_connected_flag = false;
	//end

	 #if DEBUG_FLAG
	      cycle_timer_t.work_duration_min = 3;
		  cycle_timer_t.rest_duration_min = 3;
       #else 
	     cycle_timer_t.work_duration_min = 120;
		 cycle_timer_t.rest_duration_min = 10;
	 #endif 
	#if WD_MB01_S01_S02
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

void smart_app_power_on_handler(void)
{
   if(gpro_t.g_dry_flag == true){
     PTC_ON();

   }
   else{
     PTC_OFF();
   }

   if(gpro_t.g_plasma_flag == true){
     PLASMA_ON();

   }
   else{
     PLASMA_OFF();
   }

   if(gpro_t.g_mouse_flag == true){
      ultra_sound_on();

   }
   else{
      ultra_sound_off();
   }
   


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
void wifi_parse_connect_state(void)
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


void auto_detected_wifi_net_state(void)
{
   
	if(gpro_t.is_doing_connet_wifi_flag == true || gpro_t.wifi_linking_tencent_flag == true|| gpro_t.get_rx_beijing_time_enable == 1) return;

	    automatic_network_reconnection();
		 //wifi_parse_connect_state();

	  // 1. 正在执行重连步骤时（step < 6），专心连网，禁止发状态查询指令干扰串口
	    if (gpro_t.dc_connect_net_step < 6 && gpro_t.wifi_connected_success_flag==false && gpro_t.wifi_check_net_f != 2)
	    {
	        auto_connect_wifi_handler();
	    }
}



/**********************************************************************
	*
	*Functin Name: 
	*Function :
	*Input Ref:  NO
	*Return Ref: NO
	*
**********************************************************************/
#if 0
void dc_power_on_wifi_run(void)
{

	static uint8_t dc_link_net;
    uint8_t link_counter_times;

	if(gpro_t.wifi_connected_success_flag== true && dc_link_net ==0){

		link_counter_times =10;
		dc_link_net ++;
		gpro_t.wifi_linking_tencent_flag =0;//wifi_t.linking_tencent_cloud_doing = 0;
	

		if(gpro_t.g_power_flag== true){
			MqttData_Publish_SetOpen(1);
			tx_thread_sleep(20);//wait_timeout = tx_time_get()+30;
			MqttData_Publish_Update_Data();//MqttData_Publish_PowerOn_Ref();
			tx_thread_sleep(20);//wait_timeout = tx_time_get()+20;//tx_thread_sleep(20);// delay_ms(200);//HAL_Delay(200);


		}
		else if(gpro_t.g_power_flag== false){
			MqttData_Publish_SetOpen(0);
			tx_thread_sleep(20);//wait_timeout = tx_time_get()+30;
			MqttData_Publish_PowerOff_Ref(); //
			tx_thread_sleep(20);//wait_timeout = tx_time_get()+20;

		}

		Subscriber_Data_FromCloud_Handler();
		tx_thread_sleep(20);//wait_timeout = tx_time_get()+20;//tx_thread_sleep(20); //delay_ms(200);//HAL_Delay(200);


		SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
		tx_thread_sleep(2);//wait_timeout = tx_time_get()+10;//tx_thread_sleep(10);//delay_ms(100);

		
	}
	
	
    if( dc_link_net > 4 && link_counter_times ==1){
	   dc_link_net =0;

      link_counter_times =5;
      if(gpro_t.wifi_connected_success_flag==0){
        
		  	SendData_Set_Command(0x1F,0);//SendWifiData_To_Data(0x1F,0x0); //WT.EDIT 2025.04.02 0x1F: wifi link net is succes 
            tx_thread_sleep(10);//wait_timeout = tx_time_get()+10; // tx_thread_sleep(10);//delay_ms(100);
          	

	  }
	  else{
	     
		  	SendData_Set_Command(0x1F,1);//SendWifiData_To_Data(0x1F,0x0); //WT.EDIT 2025.04.02 0x1F: wifi link net is succes 
		    tx_thread_sleep(10);//wait_timeout = tx_time_get()+10;//tx_thread_sleep(10);// delay_ms(100);
	      	


	  }

   }
   
   
}
#else 
void dc_power_on_wifi_run(void)
{
    static uint8_t s_dc_synced = 0;      // 0: 未完成上电云端同步, 1: 已完成同步
    static uint8_t s_last_wifi_state = 0xFF; // 记录上次发送给显示板的联网状态，防止重复刷串口

    if(gpro_t.wifi_connected_tencent_flag == true || gpro_t.is_doing_connet_wifi_flag == true || gpro_t.phone_app_timer_power_on_flag ==true ) return;
	
   // 1. 正在执行重连步骤时（step < 6），专心连网，禁止发状态查询指令干扰串口
    if (gpro_t.dc_connect_net_step < 6)
    {
        auto_connect_wifi_handler();
    }
    if(gpro_t.wifi_connected_success_flag == true)
    {
        // 只要本次联网还未同步过，立即向云端汇报当前主板状态
        if (s_dc_synced == 0)
        {
            s_dc_synced = 1;
            gpro_t.wifi_linking_tencent_flag = 0;

            // 根据当前实际状态上报（刚通电通常为 false 待机状态）
            if (gpro_t.g_power_flag == true)
            {
                MqttData_Publish_SetOpen(1);
                tx_thread_sleep(10); // 100ms 间隔，给 UART2 留出发送缓冲时间
                MqttData_Publish_Update_Data();
                tx_thread_sleep(10);
            }
            else
            {
                MqttData_Publish_SetOpen(0);
                tx_thread_sleep(20);
                MqttData_Publish_PowerOff_Ref();
                tx_thread_sleep(20);
            }

            // 订阅云端下发主题
            Subscriber_Data_FromCloud_Handler();
            tx_thread_sleep(20);

            // 通知外部显示板：联网成功
            if (s_last_wifi_state != 1)
            {
                s_last_wifi_state = 1;
                SendWifiData_To_Cmd(0x1F, 0x01);
                tx_thread_sleep(2);
            }
        }
    }
    else
    {
        // 断网时清零同步标志，确保下次重新连网后能自动补报一次状态
        s_dc_synced = 0;

        if (s_last_wifi_state != 0)
        {
            s_last_wifi_state = 0;
            SendData_Set_Command(0x1F, 0x00); // 通知显示板：网络已断开
            tx_thread_sleep(2);
        }
    }
}




#endif 

/**********************************************************************
	**
	*Function Name
	*Function: 
	*Input Ref: 
	*Return Ref:NO
	*
************************************************************************/
static void auto_connect_wifi_handler(void)
{
   static uint32_t wait_timeout = 0;
   static uint8_t retry_cnt = 0;

  if(tx_time_get()< wait_timeout){
	  return ;
  }
  switch(gpro_t.dc_connect_net_step){

	case 0:

	    
	    gpro_t.wifi_rx_numbers = 0;
        gpro_t.wifi_linking_tencent_flag =1;//linking_tencent_cloud_doing = 1;
	    gpro_t.wifi_connected_success_flag=0;
		
	   send_usart2_data((const uint8_t *)"AT+RST\r\n", strlen("AT+RST\r\n"));
        wait_timeout = tx_time_get()+ 500;//tx_thread_sleep(200);//10ms *100 =1s.
     

		gpro_t.dc_connect_net_step =1;

	break;

	case 1:
	       // 3 秒后直接进入连接腾讯云步骤
            gpro_t.wifi_linking_tencent_flag = 1;
         
            gpro_t.dc_connect_net_step = 2;
	        
	break;

	case 2:
    case 3:
  
      
      
	 // HAL_UART_Transmit(&huart2, "AT+TCMQTTCONN=1,5000,240,0,1\r\n", strlen("AT+TCMQTTCONN=1,5000,240,0,1\r\n"), 0xffff);//??
	       send_usart2_data((const uint8_t *)"AT+TCMQTTCONN=1,5000,240,0,1\r\n", strlen("AT+TCMQTTCONN=1,5000,240,0,1\r\n"));
		
	        wait_timeout = tx_time_get()+ 600;//tx_thread_sleep(200);//10*100ms = 
		   	gpro_t.dc_connect_net_step=4;
	        gpro_t.wifi_off_step = 0;
	        
	  break;

	 case 4:
   
	   if(gpro_t.wifi_connected_success_flag==1 ){
				//wifi_t.linking_tencent_cloud_doing =0;

				
				gpro_t.wifi_linking_tencent_flag =0;
	            gpro_t.dc_connect_net_step =5;
	        
			    SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
	            tx_thread_sleep(2);
	            //wait_timeout = tx_time_get()+ 10;//tx_thread_sleep(10);//10*100ms = 
	          
		}
	    else{
            // 超时未连上：释放标志位并允许重试，防止永久卡死在 case 4
                gpro_t.wifi_linking_tencent_flag = 0;
                retry_cnt++;
                if (retry_cnt < 3)
                {
                    gpro_t.dc_connect_net_step = 2; // 重新发起 MQTT 连接
                    wait_timeout = tx_time_get() + 1000; // 间隔 5s 重试
                }
                else
                {
                    gpro_t.dc_connect_net_step = 6; // 3次失败后转入后台定期巡检状态
                }



		}
	break;

	case 5:

         gpro_t.wifi_linking_tencent_flag =0;
	     gpro_t.dc_connect_net_step =6;
		 

	break;


	default:

	break;

	}
}

/******************************************************************************
	*
	*Functin Name:void automatic_network_reconnection(void)
	*Functin :
	*Input Ref: NO
	*Return Ref:NO
	*
********************************************************************************/
void automatic_network_reconnection(void)
{
    static uint32_t wait_timeout = 0; // 新增：用于非阻塞等待的时间戳

      // 巡检周期建议设为 3s (300 ticks)，避免 200ms 高频刷串口

	
    if (tx_time_get() < wait_timeout) {
        return; 
    }
	if(gpro_t.wifi_check_net_f != 1 || gpro_t.wifi_check_net_f !=2){
	    gpro_t.wifi_check_net_f = 1;
		gpro_t.rx_wifi_data_counter =0;
		send_usart2_data((const uint8_t*)"AT+TCMQTTSTATE?\r\n", strlen("AT+TCMQTTSTATE?\r\n"));
	    wait_timeout = tx_time_get() + 300; //10ms*20 = 200ms
	}
  
}

/******************************************************************************
	*
	*Functin Name:void wifi_parse_connect_state(void)
	*Functin :
	*Input Ref: NO
	*Return Ref:NO
	*
********************************************************************************/

uint8_t check_wifi_flag;

void wifi_parse_connect_state(void)
{
   uint8_t mqtt_status =0;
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
	gpro_t.rx_wifi_data_counter=0;
	memset(wifi_t.rx_check_wifi, 0, 36);

	if(mqtt_status==1){
		gpro_t.wifi_connected_success_flag =1;
		check_wifi_flag ++ ;
	}
	else if(mqtt_status==0){
		 check_wifi_flag = 0xfe;
		 gpro_t.dc_connect_net_step = 0;
		 gpro_t.wifi_off_step=0;
	     gpro_t.wifi_run_step = 0;
	     gpro_t.wifi_connected_success_flag =0;
		 gpro_t.phone_app_timer_power_on_flag = 0;
		
    }
//    #if DEBUG_ENABLE

//		printf("mqtt_status = %d\n\r",mqtt_status);

//	#endif 

    }

}

/**
*
*@brief 
*@param  
*
**/
void connect_ifnot_wifi_to_display(void)
{
   static uint8_t sw_flag;
   static uint32_t wait_timeout = 0; // 新增：用于非阻塞等待的时间戳

    if(gpro_t.is_doing_connet_wifi_flag == true || gpro_t.wifi_connected_tencent_flag == true) return;


   
    // 如果当前正处于“等待响应”的时间段内，直接跳出，让 UI 任务跑别的 Slot
    if (tx_time_get() < wait_timeout) {
        return; 
    }

  if(gpro_t.wifi_connected_success_flag == true  && gpro_t.soft_version == 0){ //WT.EDIT 2026.02.27

			sw_flag = sw_flag ^ 0x01;
			if(sw_flag == 1){
				
					SendWifiData_olderCmd(0x1F,0x01);//SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
				    wait_timeout=tx_time_get()+10;//tx_thread_sleep(10);//delay_ms(100);
				
			}
			else{
				
					SendWifiData_To_Data(0x1F,0x01);
				    wait_timeout=tx_time_get()+10;//tx_thread_sleep(10);//delay_ms(100);
			       
			}
             gpro_t.wifi_run_step = 8;
		}
		else if(gpro_t.wifi_connected_success_flag ==0  && gpro_t.soft_version ==0){ //WT.EDIT 2026.02.27
		
			sw_flag = sw_flag ^ 0x01;
			if(sw_flag == 1){
				
					SendWifiData_olderCmd(0x1F,0x0);//SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
				    wait_timeout=tx_time_get()+10;//tx_thread_sleep(10);//delay_ms(100);
					
			}
			else{
				
				SendWifiData_To_Data(0x1F,0x0);
				wait_timeout=tx_time_get()+10;//tx_thread_sleep(10);//delay_ms(100);
				
			}
			
		}
		

}
/**
*
*@brief 
*@param  
*
**/


