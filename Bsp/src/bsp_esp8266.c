#include "bsp.h"


 

 /**
 *
 *@brief 
 *@param  
 *
 **/

static void smartphone_timer_power_on_handler(void);

static void Update_Dht11_Totencent_Value(void);






/**********************************************************************
	**
	*Function Name : void wifi_update_data_handler(void)
	*Function: 
	*Input Ref: 
	*Return Ref:NO
	*
************************************************************************/
void wifi_update_data_handler(void)
{
    static uint8_t sw_flag=0;
	static uint16_t send_times=0,send_cloud;
	static uint32_t wait_timeout = 0; // 新增：用于非阻塞等待的时间戳
    
    
    // 如果当前正处于“等待响应”的时间段内，直接跳出，让 UI 任务跑别的 Slot
    if (tx_time_get() < wait_timeout) {
        return; 
    }

	if(gpro_t.is_doing_connet_wifi_flag == true || gpro_t.g_power_flag == 0 || gpro_t.wifi_connected_success_flag==0) return ;
		
     switch(gpro_t.wifi_run_step){

	 case 0:

	   if(gpro_t.phone_app_timer_power_on_flag ==1){

	        smartphone_timer_power_on_handler();
	        gpro_t.wifi_run_step =1;


	   }
	   else{
    
		      MqttData_Publish_SetOpen(1);  
			   wait_timeout=tx_time_get()+20;// tx_thread_sleep(20);
			    gpro_t.wifi_run_step =1;
		  
		
	  }
	 
	 break;

	 case 1:
	 	if(gpro_t.phone_app_timer_power_on_flag ==1){

	      
	       gpro_t.wifi_run_step =2;


	   }
	   else{
		    MqttData_Publish_Update_Data();  
		    wait_timeout=tx_time_get()+20;//tx_thread_sleep(20);//delay_ms(100);
	        gpro_t.wifi_run_step =2;
		}
		
	 break;
	 
	 case 2:
			
	 	if(gpro_t.phone_app_timer_power_on_flag == 1){

           	gpro_t.fan_speed_level = 100;//gctl_t.set_wind_speed_value=100;
            MqttData_Publis_SetFan(gpro_t.fan_speed_level);//WT.EDIT 2025.12.19
            wait_timeout=tx_time_get()+20;//tx_thread_sleep(20);//delay_ms(100);
			gpro_t.wifi_run_step = 4;

	 		}
		    else{
			gpro_t.wifi_run_step = 4;

			}

	 break;

	 case 4:
	 	
		 if(gpro_t.phone_app_timer_power_on_flag == 1){   
            gpro_t.set_up_temperature_value=40;
           
            MqttData_Publis_SetTemp(gpro_t.set_up_temperature_value);
			wait_timeout=tx_time_get()+20;//tx_thread_sleep(20);//delay_ms(100);
			    
		    gpro_t.phone_app_timer_power_on_flag++;
			gpro_t.wifi_run_step = 5;
           #if 0
              printf("wifi_app_f = %d \r\n",gpro_t.phone_app_timer_power_on_flag);
		   #endif 
			
	      }
		  else{
		   gpro_t.wifi_run_step = 5;
		  }

	    break;


	 case 5: 

	 

        if(gpro_t.phone_app_timer_power_on_flag ==0 ){
      
	        Subscriber_Data_FromCloud_Handler();
    	   wait_timeout=tx_time_get()+20; //tx_thread_sleep(20);//delay_ms(100);
	         gpro_t.wifi_run_step = 6;
		}
		else{
		 gpro_t.wifi_run_step = 6;
		}
    
     
     break; 

	 case 6:
		
        gpro_t.fan_warning_flag = 0;
		Publish_Data_fan_Warning(0); //fan warning .
		wait_timeout=tx_time_get()+20;//tx_thread_sleep(20);//delay_ms(100);
		gpro_t.wifi_run_step = 7;
    
		 
	break;

	case 7:

       	SendWifiData_olderCmd(0x1F,0x01);//SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
		tx_thread_sleep(3);//delay_ms(100);
			
				
		SendWifiData_To_Data(0x1F,0x01);
		tx_thread_sleep(3);//delay_ms(100);

	    gpro_t.wifi_run_step = 8;


	break;


	case 8:
	    Update_Dht11_Totencent_Value();

	    gpro_t.wifi_run_step = 9;

	break;
		 


	 case 9:
	  	  send_times ++ ;
		  gpro_t.phone_app_timer_power_on_flag = false ;
	  	  if(gpro_t.wifi_connected_success_flag ==1 &&  send_times > 900 ){//200ms
		  	    send_times=0;
			
				Update_Dht11_Totencent_Value();
                 wait_timeout=tx_time_get()+10;//tx_thread_sleep(20);// delay_ms(200);
        }

	    gpro_t.wifi_run_step =10;

	 break;


	 case 10:
          send_cloud++;
		  if(send_cloud > 330){//200ms * 300=
		  	send_cloud=0;
	      Subscriber_Data_FromCloud_Handler();
    	   wait_timeout=tx_time_get()+20; //tx_thread_sleep(20);//delay_ms(100);
		  }
	        gpro_t.wifi_run_step = 9;
		break;


     }

}



/**
*@breif : power off connector to tencent cloud .
*@note:
*@param:
*@return:
*
*/
void wifi_power_off_handler(void)
{
   
  static uint32_t wait_timeout  = 0;

  if(tx_time_get() < wait_timeout){

  	  return ;

  }
	  static uint8_t  counter=0,sw_flag=0;
	
	   switch(gpro_t.wifi_off_step){
	
		case 0:
		  if(gpro_t.wifi_connected_success_flag ==1){
		  	
		        MqttData_Publish_SetOpen(0);  
				wait_timeout = tx_time_get()+ 20;//20 *10ms =200ms //tx_thread_sleep(200);
				   gpro_t.wifi_off_step = 1;
           }
		   
	    break;
	
		case 1:
			if(gpro_t.wifi_connected_success_flag ==1){
			  
				 MqttData_Publish_PowerOff_Ref(); 
				 wait_timeout = tx_time_get()+ 20;   //tx_thread_sleep(200);///delay_ms(100);
				   
				 gpro_t.wifi_off_step = 2;
				 gpro_t.g_timer_wifi_counter =0;
	
			   }
			 
		break;
	
	
		case 2: 
	
		
	
		   if(gpro_t.wifi_connected_success_flag ==1 && gpro_t.g_timer_wifi_counter > 1){
		 
		     gpro_t.g_timer_wifi_counter =0;
			  Subscriber_Data_FromCloud_Handler();
			  wait_timeout = tx_time_get()+ 20; //tx_thread_sleep(200);//delay_ms(100);
		     
			   gpro_t.wifi_off_step = 3;
		   }
	   
		 
		break; 
	
		case 3:
		
			if(gpro_t.wifi_connected_success_flag ==1 && gpro_t.g_timer_wifi_counter > 1){
			 
			    gpro_t.g_timer_wifi_counter =0;
				gpro_t.fan_warning_flag = 0;
				 Publish_Data_fan_Warning(0); //fan warning .
			    wait_timeout = tx_time_get()+ 20;//tx_thread_sleep(200);
				gpro_t.g_timer_wifi_counter =0;
				gpro_t.wifi_off_step = 4;
	        }
		

		 case 4:
				
			
			if(gpro_t.wifi_connected_success_flag ==1	&& gpro_t.soft_version == 0){ //WT.EDIT 2026.02.27
	
			   sw_flag = sw_flag ^ 0x01;
			   if(sw_flag == 1){
				  
				   	SendWifiData_olderCmd(0x1F,0x01);//SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
				     wait_timeout = tx_time_get()+ 10;//delay_ms(100);
				   	
			   }
			   else{
				 
				   	SendWifiData_To_Data(0x1F,0x01);
				    wait_timeout = tx_time_get()+ 10;//delay_ms(100);
				   	
			   }
	
		   }
		   else if(gpro_t.wifi_connected_success_flag ==0 && counter > 1 && gpro_t.soft_version ==0){ //WT.EDIT 2026.02.27
			  
			   sw_flag = sw_flag ^ 0x01;
			   if(sw_flag == 1){
				
				   	SendWifiData_olderCmd(0x1F,0x0);//SendWifiData_To_Cmd(0x1F,0x01); //link wifi order 1 --link wifi net is success.
				    wait_timeout = tx_time_get()+ 10;//delay_ms(100);
				   
			   }
			   else{
				  
				   	SendWifiData_To_Data(0x1F,0x0);
				    wait_timeout = tx_time_get()+ 10;//delay_ms(100);
				   	
			   }
		   }
	    gpro_t.g_timer_wifi_counter =0;
		gpro_t.wifi_off_step = 5;
	
		break;
	
	     case 5:
			
			 if(gpro_t.wifi_connected_success_flag ==1 &&  gpro_t.g_timer_wifi_counter > 1){
				   gpro_t.g_timer_wifi_counter =0;
			   
				   Update_Dht11_Totencent_Value();
				   wait_timeout = tx_time_get()+ 20;//tx_thread_sleep(200); // delay_ms(200);

				    gpro_t.g_timer_wifi_counter =0;
				    gpro_t.wifi_off_step =6 ;
		   }
	
		 
	
		break;


		case 6:

		   gpro_t.wifi_off_step =2 ;

		break;


	

		default:

		break;
	
	
		   }


}

/**
*@breif :
*@note:
*@param:
*@return:
*
*/
static void Update_Dht11_Totencent_Value(void)
{

  static uint32_t wait_timeout  = 0;

  if(tx_time_get() < wait_timeout){

  	  return ;

  }
	

	MqttData_Publis_ReadTempHum(gpro_t.dht11_temperature_value,gpro_t.dht11_humidity_value);
    wait_timeout = tx_time_get()+ 500;//delay_ms(100);

}



/************************************************************************************
*
*Function Name:
*
*
*
************************************************************************************/
static void smartphone_timer_power_on_handler(void)
{

    if(gpro_t.g_plasma_flag== true){ //Anion

       SendWifiData_To_Cmd(0x03,0x01);
	   tx_thread_sleep(2);//wait_timeout = tx_time_get() + 10; //tx_thread_sleep(10);//delay_ms(100);
		

	}
	else{
	
        SendWifiData_To_Cmd(0x03,0x0);
	    tx_thread_sleep(2);//wait_timeout = tx_time_get() + 10;//tx_thread_sleep(10);//delay_ms(100);
		
	}


	if(gpro_t.g_mouse_flag== true){

        SendWifiData_To_Cmd(0x04,0x01);
	    tx_thread_sleep(2);//wait_timeout = tx_time_get() + 10;//tx_thread_sleep(10);//delay_ms(100);
		
	}
	else {
	
		SendWifiData_To_Cmd(0x04,0x0);
	    tx_thread_sleep(2);//wait_timeout = tx_time_get() + 10; //tx_thread_sleep(10);//delay_ms(100);
		
	}



	if(gpro_t.g_dry_flag== true){

	   SendWifiData_To_Cmd(0x02,0x01);
	    tx_thread_sleep(2);//wait_timeout = tx_time_get() + 10;//tx_thread_sleep(10);//delay_ms(100);
		
	}
	else {
		gpro_t.ptc_manual_off_lock_flag =1;
		
		SendWifiData_To_Cmd(0x02,0x0);

		    tx_thread_sleep(2);//wait_timeout = tx_time_get() + 10;
		PTC_OFF();//RELAY_OFF();

	}

	MqttData_Publish_Update_Data();

}
			







