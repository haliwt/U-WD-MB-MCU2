/*
  ******************************************************************************
  * Copyright (c) 2024 Yspring.
  * All rights reserved..
  * @file    user.C
  * @author  Yspring Firmware Team  
  * @brief   user Source Code.
  ******************************************************************************      
*/

#include "bsp.h"

#define FAN_THRESHOLD_ADC   305


power_state gon_t;







/**
  * @brief  fan run is error
  * @note  
  * @param: 
  *
**/



// æ ¹æ® ThreadX é…ç½®å®šä¹‰ï¼š1ç§’ = 100ä¸ªtickï¼Œå³ 1 tick = 10ms
#define TICKS_PER_SEC       100
#define MS_TO_TICKS(ms)     ((ms) / (1000 / TICKS_PER_SEC))



/* 1 tick = 10msï¼Œå³ 1s = 100 ticksï¼Œçº¯ä¹˜æ³•/å¸¸é‡ï¼Œæ— é™¤æ³• */
#define SEC_TO_TICKS(s)     ((uint32_t)(s) * 100U)

#define HB_PERIOD_TICKS       1


typedef struct{

	uint32_t last_tick;
	uint32_t  period;
	void (*task_handler)(void);

}TimeSharingTask_t;



static void handler_wifi_update_data(void);
static void handler_works_hours(void);
static void handler_fan_adc(void);
static void handler_wifi_update_temp_humidity(void);

static void handler_fan_speed_state(void);

static void handler_read_dht11_to_outside_diplay(void);

static void handler_link_wifi(void);
static void handler_auto_check_wifi_state(void);

static void handler_wifi_report(void);
static void handler_wifi_get_beijing_time(void);

static void handler_report_wifi_tecent(void);

static void handler_wifi_notice(void);

static void handler_disp_heartbeat(void);

//volatile uint8_t time_slot ;


// --- 4. åˆå§‹åŒ–åˆ†æ—¶ä»»åŠ¡è¡¨ ---
TimeSharingTask_t g_tasks[] = {
 
    {0, 20,        handler_wifi_update_data},      //3s = 3 *100ms = 
    {0, 2000,      handler_works_hours},            //30s= 5000 * 10ms =5000*10ms = 50000ms =50s
    {0, 770,       handler_fan_adc},                //
    {0, 24000,     handler_wifi_update_temp_humidity},//240s = 24000*10ms
    {0, 2200,      handler_fan_speed_state},          //22s
    {0, 10,        handler_link_wifi},               //14*1ms =140ms
    {0, 18000,     handler_auto_check_wifi_state},    //3 minutes = 18000*10ms =180000ms = 180s
    {0, 500,       handler_read_dht11_to_outside_diplay}, // 5s = 500 *10ms= 5000ms 
    {0, 6000,      handler_wifi_get_beijing_time},   /* 1minute = 6000 * 10ms=   */
    {0, 6700,      handler_report_wifi_tecent},  /*67s = 6700 * 10ms =  6700   */
    {0, 12400,     handler_wifi_notice},         // 124s = 124 *100ms =124 *1000ms= 124s = 2 minutes 4s (1 tick = 10ms)
    {0, 60,        handler_wifi_report},
    {0, 18300,     handler_disp_heartbeat}        //
	
};

#define TASK_NUM (sizeof(g_tasks) / sizeof(TimeSharingTask_t))


static void power_on_cycle_handler(void);
static void module_wifi_report_handler(void);
static void power_on_handler(void);
static void power_off_handler(void);
static void power_on_initial(void);






/************************************************************************
 * Function Name: LED_Power_Breathing(void)
 * åŠŸèƒ½:
 * å‚æ•°:æ— 
 * è¿”å›žå€¼:æ— 
 ************************************************************************/
static void power_on_initial(void)
{

   
   switch(gon_t.on_step){

   case 0:
   	  gon_t.off_step = 0;

      gpro_t.wifi_off_step =0; //WT.EDT 2026.05.15
      
      System_Status_PowerOn() ;
	  dht11_read_temp_humidity_value();

	  sendData_Real_TimeHum(gpro_t.dht11_humidity_value,gpro_t.dht11_temperature_value);
	  tx_thread_sleep(2);
      gon_t.on_step =1;
	  
	

   break;

   case 1:
   // dht11_read_temp_humidity_value();
    CycleTimer_Init();
	sendData_Real_TimeHum(gpro_t.dht11_humidity_value,gpro_t.dht11_temperature_value);
    tx_thread_sleep(2);
    gon_t.on_step =2;


   break;


   case 2:
   	 
       if(gpro_t.wifi_connected_success_flag ==1){
	      	SendData_Set_Command(0x1F,0X01);
	        tx_thread_sleep(2);
       	}
	    gon_t.on_step =0xfe;

   break;

   	}
}
/************************************************************************
*
* Function Name: LED_Power_Breathing(void)
* åŠŸèƒ½:
* å‚æ•°:æ— 
* è¿”å›žå€¼:æ— 
*
************************************************************************/
void power_on_handler(void)
{

       if(gon_t.on_step  < 8){
		  power_on_initial();
        }
		else{
		
        #if WD_MB01_S01_S02 

		  
         if(gpro_t.time_10ms_f ==1 &&  gpro_t.ptc_high_temperature_f == 0 && gpro_t.fan_warning_flag ==0 ){
		    gpro_t.time_10ms_f=0;
            //gpro_t.key_inc_or_dec_f = false;
		    //disp_key_input_handler();

			//if(gpro_t.set_temp_flag == true && gpro_t.ptc_high_temperature_f == 0 && fan_warning_f ==0)
	        //{
	            
	         //  compare_set_temp_value(); //set_temperature_value_handler(); 
	        //}
	     }
	     #endif 
		
		  power_on_cycle_handler();
		}

}
/************************************************************************************
*
*Function Name: static void power_on_cycle_handler(void)
*Fucntion :
*Input Ref:NO
*Return Ref:NO
*
************************************************************************************/
static void power_on_cycle_handler(void)
{

    #if 1 
	uint32_t current_tick = tx_time_get();
    for (uint8_t i = 0; i < TASK_NUM; i++) 
    {
        if ((current_tick - g_tasks[i].last_tick) >= g_tasks[i].period) 
        {
             // 【工业级进化：防轰炸饱和截断】
            // 如果卡顿/被高优先级抢占的时间超过了 2 个周期，直接对齐当前时间，放弃追赶
            if ((current_tick - g_tasks[i].last_tick) > (g_tasks[i].period * 2)) 
            {
                g_tasks[i].last_tick = current_tick;
            }
            else 
            {
               g_tasks[i].last_tick += g_tasks[i].period;
            }
            
         
            if (g_tasks[i].task_handler != NULL)
            {
                g_tasks[i].task_handler(); 
            }
        }
    }
	#else
	uint32_t current_tick = tx_time_get();

    for (uint8_t i = 0; i < TASK_NUM; i++) 
    {
        if ((current_tick - g_tasks[i].last_tick) >= g_tasks[i].period) 
        {
            if ((current_tick - g_tasks[i].last_tick) > (g_tasks[i].period * 2)) 
            {
                g_tasks[i].last_tick = current_tick;
            }
            else 
            {
                g_tasks[i].last_tick += g_tasks[i].period;
            }

            if (g_tasks[i].task_handler != NULL)
            {
                g_tasks[i].task_handler(); 
            }
            
            break; // 关键：每次调用只处理 1 个到期任务，立即让出执行流，防止多任务叠加阻塞 UI
        }
    }




	#endif 
	  

}

/**
*
*@brief 
*@notice
*@param
*@retval
*
**/
static void handler_wifi_update_data(void)
{
   static uint8_t rx_wifi_counter;
    rest_ten_minutes_handler(&cycle_timer_t);

	if(gpro_t.is_doing_connet_wifi_flag == true ||gpro_t.wifi_connected_success_flag== false || gpro_t.ptc_high_temperature_f == true || gpro_t.fan_warning_flag ==true) return ;
   	      

           if(gpro_t.disp_set_temp_rx_flag== 1){
			  
				MqttData_Publis_SetTemp(gpro_t.set_up_temperature_value);
		        //tx_thread_sleep(20);
		        gpro_t.disp_set_temp_rx_flag ++;

				
			}
            if(gpro_t.wifi_check_net_f == 2){//at once run process
			   //1.检查连接网络状态
			   // 2. 连网流程已走完但未成功时，才周期性查询 MQTT 状态并解析
			
					wifi_parse_connect_state();
					
			}

			if(gpro_t.rx_ptc_notice == 1 && gpro_t.ptc_manual_off_lock_flag == false){
                 
			   gpro_t.rx_ptc_notice =0; 
			   MqttData_Publish_SetPtc(1);

            }
			else if(gpro_t.rx_ptc_notice == 2){
                 
			   gpro_t.rx_ptc_notice =0; 
			   MqttData_Publish_SetPtc(0);

            }

			if(gpro_t.rx_plasma_notice == 1  ){
                 
			   gpro_t.rx_plasma_notice  =0; 
			    MqttData_Publish_SetPlasma(1);

            }
			else if(gpro_t.rx_plasma_notice  == 2){
                 
			   gpro_t.rx_plasma_notice  =0;
			    MqttData_Publish_SetPlasma(0);

            }

			if(gpro_t.rx_mouse_notice == 1 ){
                 
			   gpro_t.rx_mouse_notice  =0; 
			    MqttData_Publish_SetUltrasonic(1);

            }
			else if(gpro_t.rx_mouse_notice  == 2){
                 
			   gpro_t.rx_mouse_notice  =0; 
			    MqttData_Publish_SetUltrasonic(0);

            }

			if(gpro_t.rx_wifi_temp_flag == true){

                 
				SendWifiData_To_Data(0x2A, gpro_t.set_up_temperature_value);
		        tx_thread_sleep(3);
			
                SendWifiData_To_Data(0x3A, gpro_t.set_up_temperature_value); //smart phone set temperature value .
		         tx_thread_sleep(2);//tx_thread_sleep(1);//HAL_Delay(10);
                 gpro_t.rx_wifi_temp_flag = false;
			}

			

			
		    wifi_update_data_handler();
}
    

 /**
 *
 *@brief 
 *@notice
 *@param
 *@retval
 *
 **/
static void handler_works_hours(void)
{
   
	if(gpro_t.ptc_high_temperature_f == 1 ||  gpro_t.fan_warning_flag == true) return ;
	
	 
	  works_run_two_hours_state();
	 
	
}
/**
*
*@brief dispatch module_hardware_control task 
*@notice
*@param
*@retval
*
**/
uint8_t flag_id;

static void handler_read_dht11_to_outside_diplay(void)
{

	if(gpro_t.external_display_flag ==1){
     flag_id = DHT11_ReadData(&gpro_t.dht11_humidity_value,&gpro_t.dht11_temperature_value);
     sendData_Real_TimeHum(gpro_t.dht11_humidity_value,gpro_t.dht11_temperature_value);
     tx_thread_sleep(2);
	}
  

}
/**
*
*@brief dispatch module_hardware_control task 
*@notice
*@param
*@retval
*
**/
static void handler_wifi_report(void)
{

  	module_wifi_report_handler();

}
/**
*
*@brief  for compatible older verstion software .
*@notice  DATA.2026-11-25
*@param
*@retval
*
**/

static void handler_wifi_notice(void)
{
    static uint8_t send_switch;
	
   
	send_switch = send_switch ^ 0x01;
   if(send_switch ==1){

		if(gpro_t.wifi_connected_success_flag== true){
			SendData_Set_Command(0x1F,0x01);
			tx_thread_sleep(3);
		  }
		 else{

		    SendData_Set_Command(0x1F,0);
			tx_thread_sleep(3);

		 }
	}
	else{
	
	   if(gpro_t.wifi_connected_success_flag== true){ //older software DATA.2026-11-25
			SendWifiData_olderCmd(0x1F,0x01);//SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
			tx_thread_sleep(2);
		}
	    else{
		   SendWifiData_olderCmd(0x1F,0);//SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
		   tx_thread_sleep(2);
		}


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

uint8_t fan_error,fan_counter;
uint16_t fan_current;

static void handler_fan_adc(void)
{

   static uint8_t counter_sound;
   //uint16_t fan_current;

   if(cycle_timer_t.wr_rest_ten_minutes_flag ==true || gpro_t.is_doing_connet_wifi_flag == true ||gpro_t.ptc_high_temperature_f == true) return ;


     if(gpro_t.fan_warning_flag == true ){
          counter_sound ++;
		  if(counter_sound > 5){
		  	counter_sound =0;
            beep_fan_default_sound();
		  }

		 return ;
	 }
   
	  fan_counter++;
   
	   fan_current=  ADC_Read_IN2_Voltage_mV();
		    
	

	  
           if(fan_current < FAN_THRESHOLD_ADC  && gpro_t.fan_warning_flag == false){
		  	    
                 fan_error ++ ;
	
			     if(fan_error > 10){
				 	  fan_error = 0;
				  gpro_t.fan_warning_flag = true;
				 
					    PTC_OFF();//RELAY_OFF(); 
			
						
						SendData_Set_Command(0x09,0x01);
						tx_thread_sleep(2);
						if(gpro_t.wifi_connected_success_flag ==1){
                            Publish_Data_fan_Warning(0x01);//fan warning
						}
						
						beep_fan_default_sound();//beep_high_temperature_sound();
						
	            }
				 
			}
		    else if(fan_current  >= FAN_THRESHOLD_ADC  && gpro_t.fan_warning_flag == false){

			   fan_error  =0;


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
static void handler_wifi_update_temp_humidity(void)
{
    
    if(gpro_t.wifi_connected_success_flag ==true){
			
		Update_Dht11_Totencent_Value();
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
static void handler_fan_speed_state(void)
{
     if(gpro_t.ptc_high_temperature_f == false && gpro_t.fan_warning_flag ==false){
		 	
		   fan_run_state();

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
static void handler_auto_check_wifi_state(void)
{

	if(gpro_t.ptc_high_temperature_f == 1 || gpro_t.fan_warning_flag ==1 ||gpro_t.is_doing_connet_wifi_flag==true)  return ;

	if(gpro_t.get_rx_beijing_time_enable == 1 || gpro_t.get_rx_beijing_time_enable == 2 ) return;
		
	 auto_detected_wifi_net_state();
	
	

}
/**
	*
	*@brief 
	*@notice
	*@param
	*@retval
	*
**/
static void handler_link_wifi(void)
{
    if(gpro_t.ptc_high_temperature_f == 1 || gpro_t.fan_warning_flag ==1 || gpro_t.is_doing_connet_wifi_flag== false) return ;

	
    if(gpro_t.is_doing_connet_wifi_flag == true)
	{

		if(gpro_t.g_timer_wifi_counter>=130)
		{
			gpro_t.g_timer_wifi_counter = 0;

			gpro_t.is_doing_connet_wifi_flag = false;

		}
		else{ //conneting to wifi net 

			link_wifi_net_handler();
		}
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
static void handler_wifi_get_beijing_time(void)
{
    
   connect_ifnot_wifi_to_display();
  if(gpro_t.ptc_high_temperature_f == 1 || gpro_t.fan_warning_flag ==1 || gpro_t.wifi_connected_success_flag == false ) return ;
  if(gpro_t.wifi_check_net_f ==1) return ;
      get_beijing_thime_handler();
     
 }

/**
	*
	*@brief 
	*@notice
	*@param
	*@retval
	*
**/
static void handler_report_wifi_tecent(void)
{
    if(gpro_t.wifi_connected_success_flag ==1 &&  gpro_t.is_doing_connet_wifi_flag ==0 ){
        
	     Subscriber_Data_FromCloud_Handler();
	     //tx_thread_sleep(20);
		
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
static void handler_disp_heartbeat(void)
{

 
   
	if(gpro_t.disp_heartbeat_flag == true){

		if((gpro_t.disp_heartbeat_counter -  gpro_t.disp_ack_heartbeat_counter) >= 3){

                 gpro_t.disp_not_connected_flag = true;
				 beep_high_temperature_sound();
		}
		
	}
	
    send_cmd_disp_heartbeat();
	tx_thread_sleep(2);//time_out = tx_time_get()+HB_PERIOD_TICKS;//tx_thread_sleep(2);
	gpro_t.disp_heartbeat_counter++;


}


/************************************************************************
 *
 * Function Name: LED_Power_Breathing(void)
 * åŠŸèƒ½:
 * å‚æ•°:æ— 
 * è¿”å›žå€¼:æ— 
 *
 ************************************************************************/
static void power_off_handler(void)
{
   static uint16_t dc_on=0,fan_one_f=0,counter_r;
   static uint8_t times_counter,switch_flag,time_1s_counter;

   static uint32_t wait_timeout = 0;

   switch(gon_t.off_step){
	
		 case 0:
			gon_t.on_step =0;
	       
		    fan_one_f =1;
		    gpro_t.wifi_run_step = 0;
			gpro_t.wifi_off_step =0;
			gpro_t.gTimer_key_temp_timing=0;
		
			power_off_mainboard_fun();
	      
			
			times_counter =0;
			gon_t.off_step = 1;
	
		 break;
	
		 case 1:
             
		  
             if(dc_on ==0){
			    beep_short_beep();
			 	dc_on++;
				fan_one_f =0;
			
				fan_stop();
				
			  }

			if(gpro_t.wifi_connected_success_flag ==1 ){
	
               MqttData_Publish_PowerOff_Ref(); 
			}

			gon_t.off_step = 2;
			 
        break;


		case 2:
        if(gpro_t.wifi_connected_success_flag ==1){
			     
			
				gpro_t.fan_warning_flag = 0;
			    gpro_t.ptc_high_temperature_f =0;
				MqttData_Publish_PowerOff_Ref(); 
			   
		    
            
			 gpro_t.gTimer_key_temp_timing=0;
		}
             gon_t.off_step = 3;
			

		break;

		case 3:

		        if(fan_one_f == 1  && gpro_t.gTimer_key_temp_timing>59){
				      fan_stop();
					  fan_one_f ++;
				}

				 if(gpro_t.wifi_connected_success_flag ==1 && times_counter < 3){
                     times_counter++ ;
				     MqttData_Publish_SetOpen(0);  
				   	
				}
			
		
	       gon_t.off_step = 4;
            	
		break;

		 case 4 :

		    
		   if(time_1s_counter > 15){
				time_1s_counter =0;
				dht11_read_temp_humidity_value();
				   
			}

          
		    gon_t.off_step = 5;

		  break;

		  case 5:

		  case 6:

		 

			 if(gpro_t.wifi_connected_success_flag ==1 &&  gpro_t.g_timer_1s_counter> 12 ){//10ms*800 =8000ms =8s
      
			       gpro_t.g_timer_1s_counter=0;
				   Subscriber_Data_FromCloud_Handler();
		    	   wait_timeout = tx_time_get() + 20 ;//tx_thread_sleep(20);//delay_ms(100);
	    
			     }
		
		  gon_t.off_step = 7;
		break;

		case 7:
				power_off_mainboard_fun();
            switch_flag = switch_flag ^ 0x01;
		    if(gpro_t.wifi_connected_success_flag ==1 &&   gpro_t.gTimer_get_beijing_counter > 16){
				 gpro_t.gTimer_get_beijing_counter = 0;
				gpro_t.fan_warning_flag = 0;
			    gpro_t.ptc_high_temperature_f =0;
				if(switch_flag)
			       Publish_Data_fan_Warning(0); //fan warning .
                else
				   Publish_Data_Ptc_Temp_Warning(0);
				//wait_timeout=tx_time_get()+20;//tx_thread_sleep(20);///delay_ms(200);
		    }
		    gon_t.off_step = 8;

		break;

		case 8:

		  
			if(gpro_t.g_timer_1s_counter > 20 && gpro_t.wifi_connected_success_flag ==1 ){
				gpro_t.g_timer_1s_counter=0;
               MqttData_Publish_PowerOff_Ref(); 
			   wait_timeout = tx_time_get()+ 200;   
			}
			else if(gpro_t.g_timer_wifi_counter > 90 &&  gpro_t.wifi_connected_success_flag ==1){
			
				  

                get_beijing_thime_handler();
				if(gpro_t.get_rx_beijing_time_enable==5 || gpro_t.get_rx_beijing_time_enable==3 ){

				    gpro_t.g_timer_wifi_counter =0;


				}
				else if(gpro_t.get_rx_beijing_time_enable==0){
					gpro_t.get_rx_beijing_time_enable=1;
				}
			    
			}

		 
		
          gon_t.off_step = 3;
		break;

   }
}

/**
  * @brief  
  * @note  
  * @param: 
  *
**/
void power_on_off_handler(void)
{

 
	 switch(gpro_t.g_power_flag){

      case 1:
           power_on_handler();
	 
	  break;

	  case 0:
	  	   power_off_handler();
		 

	  break;
      }

   if(gpro_t.wifi_linking_tencent_flag==1 &&  gpro_t.wifi_read_net_data_flag== true){
	   gpro_t.wifi_read_net_data_flag= false;
       
	   Wifi_Rx_InputInfo_Handler();
	}

	wifi_parse_tencennt_hadler();//
	dc_power_on_wifi_run();
}

/**
* @brief  : 
* @note    
* @param   None
* @retval  None
*/


static void module_wifi_report_handler(void)
{
    if(gpro_t.wifi_connected_success_flag == false) return ;
    if (gpro_t.ptc_high_temperature_f == true || gpro_t.fan_warning_flag == true || gpro_t.is_doing_connet_wifi_flag == true \
		|| gpro_t.beijing_time_flag == 1 || gpro_t.wifi_check_net_f == 1 ||gpro_t.wifi_check_net_f == 2) {
       
        return;
    }

    // çŠ¶æ€ä¿æŒå˜é‡ç§»åˆ°è¿™é‡Œï¼Œå®ƒä»¬åªä¸ºâ€œæ•°æ®ä¸ŠæŠ¥â€æœåŠ¡
    static uint8_t ptc_default = 0xff;
    static uint8_t plasma_default = 0xff;
    static uint8_t ultrasonic_default = 0xff;

    // ==========================================
    // ä¸šåŠ¡ 2ï¼šäº‘ç«¯çŠ¶æ€åŒæ­¥â€”â€”MQTT å±žæ€§ä¸ŠæŠ¥
    // ==========================================
    if (gpro_t.wifi_connected_success_flag == true) {
        
        // PTC çŠ¶æ€æœ‰å˜åŠ¨åˆ™ä¸ŠæŠ¥
        if (ptc_default != gpro_t.g_dry_flag){
            ptc_default = gpro_t.g_dry_flag;

		   if(gpro_t.ptc_manual_off_lock_flag == true){
                gpro_t.g_dry_flag = false;
			    MqttData_Publish_SetPtc(0);

			}
		    else if(gpro_t.ptc_manual_off_lock_flag == false){
              MqttData_Publish_SetPtc(gpro_t.g_dry_flag ?  true : false);

		    }
             
        }

        // ç­‰ç¦»å­çŠ¶æ€æœ‰å˜åŠ¨åˆ™ä¸ŠæŠ¥
        if (plasma_default != gpro_t.g_plasma_flag) {
            plasma_default = gpro_t.g_plasma_flag;
            MqttData_Publish_SetPlasma(gpro_t.g_plasma_flag ?  true : false);
            
        }

        // è¶…å£°æ³¢çŠ¶æ€æœ‰å˜åŠ¨åˆ™ä¸ŠæŠ¥
        if (ultrasonic_default != gpro_t.g_mouse_flag) {
            ultrasonic_default = gpro_t.g_mouse_flag;
            MqttData_Publish_SetUltrasonic(gpro_t.g_mouse_flag ?  true : false);
           
        }

    }
}



