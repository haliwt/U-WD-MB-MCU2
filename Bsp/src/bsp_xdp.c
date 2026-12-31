#include "bsp.h"


// 为协议中的魔术字节定义常量，提高可读性--rx-
#define FRAME_HEADER        0xA5        //receive display board header  
#define FRAME_OLD_NUM       0x01          //older version device NUM

#define FRAME_END_BYTE              0xFE
#define DATA_FRAME_TYPE_INDICATOR   0x0F
#define FRAME_COPY_NUM              0xFF   //this is older version .

#define ACK_SUCCESS 0x00U
#define ACK_FAILURE 0x01U

CMD_RETRY_T  g_cmd_retry;



/**********************************************************************
    *
    *Function Name:uint8_t bcc_check(const unsigned char *data, int len) 
    *Function: BCC????
    *Input Ref:NO
    *Return Ref:NO
    *
**********************************************************************/
uint8_t bcc_check(const uint8_t     *data, int len) 
{
    unsigned char bcc = 0;
    for (int i = 0; i < len; i++) {
        bcc ^= data[i];
    }
    return bcc;
}

/********************************************************************************
	**
	*Function Name:void usart1_isr_callback_handler(void)
	*Function :  this is receive data from mainboard.
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/
#if 0
void usart1_isr_callback_handler(uint8_t data)
{
   
	switch(rx_state){

	 case 0:
		if(data == FRAME_HEADER){
			rx_usart1_data_counter=0;
			gl_tMsg.usData[rx_usart1_data_counter]=data;
			
			rx_state =1;

		}
		else{
		   rx_state =0;

		}
	 break;

	 case 1:
			rx_usart1_data_counter++;
			gl_tMsg.usData[rx_usart1_data_counter]=data;
            if(gl_tMsg.usData[rx_usart1_data_counter]==0x01 || gl_tMsg.usData[rx_usart1_data_counter]==0x02){
			 
				rx_state = 2;
			}
			else{

               rx_state = 0;
			}
			 

	 break;
	 
	 case 2:
	       rx_usart1_data_counter++;
           gl_tMsg.usData[rx_usart1_data_counter]=data;

		   if(rx_usart1_data_counter == 0x02 && gl_tMsg.usData[rx_usart1_data_counter]==0xFF){

			   rx_state = 4;

          }
		  else if(gl_tMsg.usData[rx_usart1_data_counter]==0xFE && rx_usart1_data_counter> 4){
		      rx_state = 3;
		  }
	 
	 
	 break;

	 case 3:
		       rx_usart1_data_counter++;
	           gl_tMsg.usData[rx_usart1_data_counter]=data;
			 
	           rx_state = 0;
               gl_tMsg.rx_total_numbers = rx_usart1_data_counter;

			   gl_tMsg.rx_end_code = 0;
			   
		       //gpro_t.decoder_success_flag=1;
		       gl_tMsg.decoder_copy_cmd_flag = false;

			   gl_tMsg.bcc_check_code = data;

               wifi_semaphore_xtask();//display_board_xtask_notice();

	 break;

	 case 4:
	 	rx_usart1_data_counter++;
		gl_tMsg.usData[rx_usart1_data_counter]=data;
	     if(gl_tMsg.usData[rx_usart1_data_counter]==0xFE && rx_usart1_data_counter> 4){//if(gl_tMsg.usData[rx_usart1_data_counter]==0x01 || gl_tMsg.usData[rx_usart1_data_counter]==0x02){
				  
				 rx_state = 5;
		}

	 break;

	 case 5:
		rx_usart1_data_counter++;
		gl_tMsg.usData[rx_usart1_data_counter]=data;

		rx_state = 0;
		gl_tMsg.rx_total_numbers = rx_usart1_data_counter;

		gl_tMsg.rx_end_code = 0;

		gl_tMsg.decoder_copy_cmd_flag = true;

		gl_tMsg.bcc_check_code = data;

		wifi_semaphore_xtask();//display_board_xtask_notice();


	 break;

	

	 default:
	   rx_state =0;

	 break;

	 }

}
#else 
UartRxFrame_t rx_frame;

void usart1_isr_callback_handler(uint8_t data)
{
    static uint8_t rx_state = 0;
   // static UartRxFrame_t rx_frame;

    switch (rx_state)
    {
        case 0:
            if (data == FRAME_HEADER) {
                rx_frame.len = 0;
                rx_frame.data[rx_frame.len] = data;
			    rx_state = 1;
            }
            break;

        case 1:
			rx_frame.len++;
            /* 防止异常干扰导致数组越界 */
            if (rx_frame.len >= FRAME_MAX_LEN) {
                rx_state = 0;
                break;
            }
            rx_frame.data[rx_frame.len] = data;

            if (data == FRAME_COPY_NUM && rx_frame.len == 2){ // 对应原 tx_counter_nums == 2
                rx_state = 3;
            } else if (data == FRAME_END_BYTE && rx_frame.len > 4){ // 对应原 tx_counter_nums > 4
                rx_state = 2;
            }
            break;

        case 2: // 接收普通帧的最后一个字节（BCC校验码）
            rx_frame.len ++;
            if (rx_frame.len < FRAME_MAX_LEN) {
                rx_frame.data[rx_frame.len] = data; // 存入 BCC
                rx_frame.is_copy_cmd = 0;
                /* 中断中必须使用 TX_NO_WAIT，队列满则丢弃当前帧，绝不阻塞 */
                //decoder_semaphore_xtask();//tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
                decoder_quenu_xtask(&rx_frame);
                
            }
            rx_state = 0;
            break;

        case 3: // copy cmd
            rx_frame.len ++;
            if (rx_frame.len >= FRAME_MAX_LEN) {
                rx_state = 0;
                break;
            }
            rx_frame.data[rx_frame.len] = data;

            if (data == FRAME_END_BYTE && rx_frame.len > 4) {
                rx_state = 4;
            }
            break;

        case 4: // 接收 copy cmd 的最后一个字节（BCC校验码）
            rx_frame.len ++;
            if (rx_frame.len < FRAME_MAX_LEN) {
                rx_frame.data[rx_frame.len] = data; // 存入 BCC
                rx_frame.is_copy_cmd = 1;
               //decoder_semaphore_xtask();// tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
                decoder_quenu_xtask(&rx_frame);
            }
            rx_state = 0;
            break;

        default:
            rx_state = 0;
            break;
    }
}


#endif 

#if 0

/********************************************************************************
	**
	*Function Name:void usart1_protocol_state_machine(void)
	*Function :  in process bsp_freertos.c xTaskMsgPro
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/
void usart1_protocol_state_machine(uint8_t *pdata)
{

   static uint8_t ptc_set_wifi = 0xff;
   switch(pdata[2]){

   case 0:

   break;

   case 0x01: 

         
        if(pdata[3] == 0x01){ //open
                
	        gon_t.on_step=0;
	        BEEP_ON();//buzzer_sound_fun();
	        gpro_t.external_display_flag = true;
	        SendWifiData_Answer_Cmd(0x01,0x01);
	        tx_thread_sleep(2);//10ms *2 
			gpro_t.g_power_flag  = true;//gpro_t.gpower_on = power_on;
			fan_wind_speed_full();//fan_full_run();//WT.EDIT 2026.01.26
			PLASMA_ON();
	        ultra_sound_on(20);
	        RELAY_ON();


	    }
        else if(pdata[3] == 0x0){ //close 


			 BEEP_ON();
		     gon_t.off_step=0;
             gpro_t.g_power_flag  = false ;//gpro_t.gpower_on = power_off;
             gpro_t.external_display_flag = true;
			 RELAY_OFF();
			 PLASMA_OFF();
			 ultra_sound_off();
             
              SendWifiData_Answer_Cmd(0x01,0x0); //power off .
              tx_thread_sleep(2); 
			  SendWifiData_Answer_Cmd(0x01,0x02); //compatible older version 
	          tx_thread_sleep(2);
           
		}
      
       

     break;

	 case 0x10 : //power on or power off don't buzzer sound .

	 	if(pdata[3]== 0x01){

		   if(gpro_t.g_power_flag == true){


		   }
		   else{
				
				gon_t.on_step=0;
				gpro_t.external_display_flag = true;
				SendWifiData_Answer_Cmd(0x01,0x01);
				tx_thread_sleep(2);//10ms *2 
				gpro_t.g_power_flag  = true;//gpro_t.gpower_on = power_on;
				fan_wind_speed_full();//fan_full_run();//WT.EDIT 2026.01.26
				PLASMA_ON();//PLASMA_ON();;
				ultra_sound_on(20);//(159); //ultra_sound_on(uint16_t us_duty);   //ultra_sound_on(40);   //ultrasnoic ON 
				RELAY_ON();//RELAY_ON();
           }

        }
		else{
             if(gpro_t.g_power_flag == false){


             }
			 else{
				 gon_t.off_step=0;
	             gpro_t.g_power_flag  = false ;//gpro_t.gpower_on = power_off;
	             gpro_t.external_display_flag = true;
				 RELAY_OFF();
				 PLASMA_OFF();
				 ultra_sound_off();
	             
	              SendWifiData_Answer_Cmd(0x01,0x0); //power off .
	              tx_thread_sleep(2); 
				  SendWifiData_Answer_Cmd(0x01,0x02); //compatible older version 
		          tx_thread_sleep(2);
            }
	
         }
       break;

	 

	  case 0x02: //PTC key of command .

       if(pdata[3] == 0x01 ){//phone_cmd_power

			BEEP_ON();
			gpro_t.g_dry_flag= true;
			gpro_t.ptc_manual_off_lock_flag =0; // 

			if(cycle_timer_t.wr_rest_ten_minutes_flag==0){//two hours have a rest ten minutes .
					if(fan_warning_f  ==0 && gpro_t.ptc_high_temperature_f ==0){ //PTC warning flag

					RELAY_ON();
				}

				SendWifiData_Answer_Cmd(0x02,0x01); //
				tx_thread_sleep(2); 

			}
	   }
       else if(pdata[3]== 0x0){
	   
			BEEP_ON();
		    gpro_t.g_dry_flag= false;
			gpro_t.ptc_manual_off_lock_flag = 1;//disable  ptc head .
			RELAY_OFF();
            SendWifiData_Answer_Cmd(0x02,0x0); //
			tx_thread_sleep(2); 

       }
      break;

	  
     case 0x03: //PLASMA ACTIVE OPEN OR CLOSE
   
		  if(pdata[3]== 0x01){
			 
			BEEP_ON();
			
			 gpro_t.g_plasma_flag = true;
			 if(cycle_timer_t.wr_rest_ten_minutes_flag==0){
				 PLASMA_ON(); ;
   
			}
            SendWifiData_Answer_Cmd(0x03,0x01); //
			tx_thread_sleep(2); 
			 
		  }
		  else if(pdata[3]  == 0x0){
			 BEEP_ON();
			
			 
			 gpro_t.g_plasma_flag = false;
			  PLASMA_OFF();

			SendWifiData_Answer_Cmd(0x03,0x0); //
			tx_thread_sleep(10); 
			  
		  
		  }
   
   
	break;

	   
   	case 0x04: //ultrasonic	ACTIVE OPEN OR CLOSE
          
		  if(pdata[3]  == 0x01){  //open 
			 BEEP_ON();
			gpro_t.g_mouse_flag =1;
   
			if(cycle_timer_t.wr_rest_ten_minutes_flag==0){
				 ultra_sound_on(20);//(159);
   
			}
			
			SendWifiData_Answer_Cmd(0x04,0x01); //
			tx_thread_sleep(2); 
   
		  }
		  else if(pdata[3] == 0x0){ //close 
              BEEP_ON();
			gpro_t.g_mouse_flag = 0;
   
			ultra_sound_off();
			
			SendWifiData_Answer_Cmd(0x04,0x0); //
			tx_thread_sleep(2); 
   
		  }
   
   
    break;

	
     case  0x05: // link wifi command

       if(pdata[3] == 0x01){  // link wifi 
        
          BEEP_ON();
          gpro_t.link_wifi_step =0;
	      gpro_t.wifi_connected_success_flag= false ;
         
		  gpro_t.g_timer_wifi_counter =0;
		  gpro_t.is_doing_connet_wifi_flag = true;
         
		  SendWifiData_Answer_Cmd(0x05,0x01); //WT.EDIT 2024.12.28
          tx_thread_sleep(2);
         
      
        }


     break;

	  case 0x06: //buzzer sound command 
          if(pdata[3] == 0x01)BEEP_ON();
		 
     break;



      case 0x11:
		    gpro_t.external_display_flag  = pdata[3];
	  break; 

	  
	  case 0x16 : //buzzer sound command with answer .

  
		BEEP_ON();
        
        SendWifiData_Answer_Cmd(0x16,0x01); //WT.EDIT 2025.07.28
	    tx_thread_sleep(2);
      break;
	  
      case 0x27: //AI command without buzzer sound
	  case 0x17: //AI notice
	  case 0x07:
	  
	  if(pdata[3] == 0x02 || pdata[3]==0){
	 
		
            AI_led_open_f =0;
           if(wifi_connected_success_f ==1){
	          MqttData_Publish_AitState(2);
			   tx_thread_sleep(20);//tx_thread_sleep(200);//HAL_Delay(350);
	       }
        
          
       }
       else if(pdata[3] == 0x01){ //AI mode 
       
	      AI_led_open_f=1;

         if(wifi_connected_success_f ==1){
	         MqttData_Publish_AitState(1);
			 tx_thread_sleep(20);//tx_thread_sleep(200);//HAL_Delay(350);
	      }
		 
       }


	 break;

	 case 0x0D://s06s display board AI of key

	    if(pdata[3] == 0x01){
		    BEEP_ON();

        }


	 break;

	 case 0x18: 
       
	 break;

	  case 0x19: //works 2 hours ,then have a rest 10 minutes ->notice 

	    if(pdata[3]==1){ // arrive  2 hours ,then have a rest 10 minutes.

             cycle_timer_t.wr_rest_ten_minutes_flag= true;//works 2 hours .
	         RELAY_OFF(); //ptc off;
			 PLASMA_OFF() ; //plasma turn off.
             ultra_sound_off();
			 SendWifiData_Answer_Cmd(0x19,0x01); //WT.EDIT 2024.12.28
             tx_thread_sleep(2);
			
		}
		else if(pdata[3]==0){
			  cycle_timer_t.wr_rest_ten_minutes_flag=false;//WT.EDIT 2026.01.26
		
			
		      if(gpro_t.ptc_manual_off_lock_flag==false && gpro_t.g_dry_flag == true){
			  	       RELAY_ON();
				
              }
			  if(gpro_t.g_plasma_flag== true)PLASMA_ON();
			  if(gpro_t.g_mouse_flag==true) ultra_sound_on(20);
			  if(wifi_connected_success_f == true){
			    	wifiFan_Ctrl_Process();
			  }
			  else{
				fan_wind_speed_full();
         
			  }
			  SendWifiData_Answer_Cmd(0x19,0); //WT.EDIT 2024.12.28
              tx_thread_sleep(2);
		
			  
		}
	   

	  break;

	
     case 0x1B: //
	  
      break;
     
 
	  
    case 0x1C: // is time data: hours,minutes,sencodes.
		   
	break;


	case 0x22: //PTC ON OR OFF by compare gpro_t.dht11_temperature value .don't buzzer sound.

	    if(gpro_t.ptc_manual_off_lock_flag  == true)return ;
		
        if(pdata[3]== 0x01){ //ptc open 
		   
		   if(cycle_timer_t.wr_rest_ten_minutes_flag ==0 && gpro_t.ptc_manual_off_lock_flag==false){
			     gpro_t.g_dry_flag = true;
			     ptc_onoff_default++;
                 RELAY_ON();

			     SendWifiData_Answer_Cmd(0x22,0x01); //WT.EDIT 2025.07.28
			     tx_thread_sleep(2);
				 gpro_t.app_open_ptc_flag = true;
		   	}
  	
	   }
       else if(pdata[3]== 0x0){
	         gpro_t.g_dry_flag =false;
		   gpro_t.ptc_manual_off_lock_flag =0 ;//gctl_t.gDry =0;
            ptc_onoff_default++;
	    
	          RELAY_OFF();
			   gpro_t.app_open_ptc_flag = false;
           
		      SendWifiData_Answer_Cmd(0x22,0x0); //WT.EDIT 2025.07.28
			  tx_thread_sleep(2);

		  
         
	  }
	
   
     break;

	 case 0x23: // key adjust gpro_t.dht11_temperature open ptc and off. don't buzzer sound .

	     if(pdata[3]==1){

	        gpro_t.g_dry_flag = true;
			gpro_t.ptc_manual_off_lock_flag = false;
		    if(cycle_timer_t.wr_rest_ten_minutes_flag == false){
		      RELAY_ON();
		    }

	     }
		 else if(pdata[3]==0){

           gpro_t.g_dry_flag = false ;
		   gpro_t.ptc_manual_off_lock_flag = false;
		   RELAY_OFF();

		 }


	 break;


	 case 0x1A: //older version protocol
	 case 0x2A: // is data //phone or display  board set gpro_t.dht11_temperature .receive.
	 
		   if(pdata[4]==0x01 && gpro_t.g_power_flag == true){//pdata[4] :表示数据的长度。

		      
			    gpro_t.gpro_t.set_up_temperature_value = pdata[5] ;

		        gpro_t.disp_set_tem_rx_flag = true;
			    gpro_t.ptc_manual_off_lock_flag = false;

			   if(gpro_t.gpro_t.set_up_temperature_value > gpro_t.dht11_temperature){

			       gpro_t.g_dry_flag = true;
			   	
		          if(cycle_timer_t.wr_rest_ten_minutes_flag == false){
		            RELAY_ON();
		           }
			   	}
			    else{
				   gpro_t.g_dry_flag = false;
				   RELAY_OFF();
                }
                
           }
		   else if(pdata[4]==0x01 && gpro_t.g_power_flag == false){
                  gpro_t.external_display_flag = true;
	              gpro_t.g_power_flag  = true;//gpro_t.gpower_on = power_on;

				  gpro_t.gpro_t.set_up_temperature_value = pdata[5] ;
				  
				  fan_wind_speed_full();//fan_full_run();//WT.EDIT 2026.01.26

				  
				   PLASMA_ON();//PLASMA_ON();;
                   ultra_sound_on(20);//(159); //ultra_sound_on(uint16_t us_duty);   //ultra_sound_on(40);   //ultrasnoic ON 

				   if(gpro_t.gpro_t.set_up_temperature_value > gpro_t.dht11_temperature){
                  
				       RELAY_ON();
                   }
				   else{

				      RELAY_OFF();

				   }

		   	}
	 break;

	 case 0x2B: //display or phone set timer time value 
	      if(pdata[4]==0x01 && gpro_t.g_power_flag == true){//pdata[4] :表示数据的长度。

               


	      }

	 break;

	 

	 case 0x6C: //Synchronize local time ->two display board 

	   if(pdata[4]==0x03){ 

		     if(pdata[5] < 24 && pdata[6] < 61 && pdata[7] < 61){
         
		     
			
		     }
		 }

	 break;

	 case 0xF0: //software version difference older and new sotfware 
      
            gpro_t.soft_version = pdata[3];
	 
		   #if DEBUG_ENABLE


               printf("gpro_t.soft_version = %d \r\n",gpro_t.soft_version);
		   

		   #endif 

    break;

	 case 0xF1:

	    App_PrintVersion() ;
		tx_thread_sleep(2);

	 break;
   	}
}


/**********************************************************************
	*
	*Function Name:static void parse_recieve_copy_data_handler(void)
	*Function: display board send to mainboard answer signal
	*Input Ref:NO
	*Return Ref:NO
	*
**********************************************************************/
void parse_recieve_copy_data(uint8_t *pddata)
{

    switch(pddata[3]){
    
       case 0:
    
    
       break;

	   case 0x01:

	     if(pddata[4] == 0x01){ //open

		    //gon_t.on_step=0;
	        //gpro_t.g_power_flag = true;
	        gpro_t.g_answer_power_flag = true; //表示显示板，接收到开机信息。

		 }
        else if(pddata[4] == 0x0){ //close 

		   //gon_t.off_step=0;
          //gpro_t.g_power_flag = false;
            gpro_t.g_answer_power_flag = false; //表示显示板，接收到关键信息
			 
		}
	   

	   break;

	   
    }
      
 }



/**
  * @brief This function handles USART1 global interrupt 
  * @param
  * @retrval 
**/
void decoder_handler(void)
{
   #if 0
 // gpro_t.decoder_success_flag=0;
	check_bcc_code = bcc_check(gl_tMsg.usData,gl_tMsg.rx_total_numbers);
	if(check_bcc_code == gl_tMsg.bcc_check_code && gl_tMsg.decoder_copy_cmd_flag == false){
		usart1_protocol_state_machine(gl_tMsg.usData);
    }
	else if(check_bcc_code == gl_tMsg.bcc_check_code && gl_tMsg.decoder_copy_cmd_flag == true){

	     parse_recieve_copy_data(gl_tMsg.usData) ;

	}
	#endif 
}

#endif 

/********************************************************************************
	**
	*Function Name:
	*Function :  
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/

// 命令处理函数指针类型
typedef void (*cmd_handler_fn_t)(const uint8_t *pddata);

// 表驱动映射条目（存入 Flash，零 RAM 占用）
typedef struct {
    uint8_t          cmd;       // 命令字 (pddata[2])
    //bool             auto_ack;  // true: 自动回传 SendWifiData_Answer_Cmd(cmd, pddata[3])
    cmd_handler_fn_t handler;   // 专属业务处理函数（若仅需自动应答可填 NULL）
} cmd_route_t;

// 统一应答辅助函数
static inline void send_ack_with_delay(uint8_t cmd, uint8_t param)
{
    SendWifiData_Answer_Cmd(cmd, param);
    tx_thread_sleep(2);
}

// 0x01: 开关机控制
static void on_cmd_power(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
		beep_short_beep();
        gon_t.on_step = 0;
        gpro_t.g_power_flag = true;
		gpro_t.external_display_flag = true;
        SendWifiData_Answer_Cmd(0x01,0x01);
        tx_thread_sleep(3);
    } 
	else {
		beep_short_beep();
        gon_t.off_step = 0;
        gpro_t.g_power_flag = false;
		gpro_t.external_display_flag = true;
		power_off_peripheral_handler();
		SendWifiData_Answer_Cmd(0x01,0x01);
        tx_thread_sleep(3);
		SendWifiData_Answer_Cmd(0x01,0x02);
        tx_thread_sleep(3);
       
       
    }
}

//0x02: PTC Control 
static void on_cmd_ptc(const uint8_t *pddata)
{
	if(pddata[3] == 0x01){//ptc on
			 beep_short_beep();
			 gpro_t.g_dry_flag = true;
			 gpro_t.ptc_manual_off_lock_flag = false;
		     gpro_t.rx_ptc_notice = 1;
             
			 if(gpro_t.ptc_high_temperature_f ==0 && gpro_t.fan_warning_flag ==0 && cycle_timer_t.wr_rest_ten_minutes_flag  ==0){ //PTC warning flag
							
				 PTC_ON();
				 SendWifiData_Answer_Cmd(0x02,0x01); //
				 tx_thread_sleep(2); 
				   
			}
        }
		else{//power off 
			 beep_short_beep();
			 gpro_t.g_dry_flag = false;
		     gpro_t.rx_ptc_notice = 2;
		     PTC_OFF();
			 gpro_t.ptc_manual_off_lock_flag = true;
			 SendWifiData_Answer_Cmd(0x02,0x0); //close ptc 
			 tx_thread_sleep(2);
		}

}
// 0x03: 等离子 (Plasma) 控制
static void on_cmd_plasma(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
		beep_short_beep();
        gpro_t.g_plasma_flag = 1;
	    gpro_t.rx_plasma_notice = 1;
	    if(gpro_t.fan_warning_flag ==0 && cycle_timer_t.wr_rest_ten_minutes_flag  ==0){ //PTC warning flag
          PLASMA_ON();
	    }
        send_ack_with_delay(0x03, 0x01);
		tx_thread_sleep(2);
    }
	else {
		 beep_short_beep();
        gpro_t.g_plasma_flag = 0;
	    gpro_t.rx_plasma_notice = 2;
        PLASMA_OFF();
        send_ack_with_delay(0x03, 0x00);
		tx_thread_sleep(2);
    }
}
//0x04:ULTRASONIC TURN ON OR OFF
static void on_cmd_ultrasonic(const uint8_t *pddata)
{
	if(pddata[3]  == 0x01){	//open 
	  beep_short_beep();
	  gpro_t.g_mouse_flag =1;
	   gpro_t.rx_mouse_notice = 1;

	  if(cycle_timer_t.wr_rest_ten_minutes_flag  == false){
		  ultra_sound_on();

	  }
	  
	  SendWifiData_Answer_Cmd(0x04,0x01); //
	  tx_thread_sleep(2); 

	}
	else if(pddata[3] == 0x0){ //close 
	  beep_short_beep();
	   gpro_t.rx_mouse_notice = 2;
	  gpro_t.g_mouse_flag = false;
	  ultra_sound_off();
	  
	  SendWifiData_Answer_Cmd(0x04,0x0); //
	  tx_thread_sleep(2); 

	}
}
//0x05 : 连接wifi 指令 link wifi command
static void on_cmd_wifi(const uint8_t *pddata)
{

  if(pddata[3] == 0x01){  // link wifi 
	   
		 beep_short_beep();
		 gpro_t.link_wifi_step =0;
		 gpro_t.wifi_connected_success_flag= false ;
		
		 gpro_t.g_timer_wifi_counter =0;
		 gpro_t.is_doing_connet_wifi_flag = true;
		
		
		 SendWifiData_Answer_Cmd(0x05,0x01); //WT.EDIT 2024.12.28
		 tx_thread_sleep(2);
		
	 
   }

}
//0x06: buzzer sound 
static void on_cmd_sound(const uint8_t *pddata)
{
   if(pddata[3] == 0x01) beep_short_beep();
}
// 0x07: AI 模式控制
static void on_cmd_ai_mode(const uint8_t *pddata)
{
    if (pddata[3] == 0x01 || pddata[3] == 0x02) {
		 beep_short_beep();
          gpro_t.g_ai_flag = 1;
       
    } else if (pddata[3] == 0x00) {
        beep_short_beep();
        gpro_t.g_ai_flag = 0;
        
    }
}

// 0x08: 高温报警（仅开启时回传 ACK）
static void on_cmd_high_temp_warn(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        send_ack_with_delay(0x08, 0x01);
    }
}

// 0x09: 风机故障报警
static void on_cmd_fan_warn(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        gpro_t.fan_warning_flag = true;
       
        send_ack_with_delay(0x09, 0x01);
    } else if (pddata[3] == 0x00) {
        gpro_t.fan_warning_flag = false;
        send_ack_with_delay(0x09, 0x00);
    }
}

// 0x0C: 高水位报警
static void on_cmd_water_warn(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        
        send_ack_with_delay(0x0C, 0x01);
    } else {
        
        send_ack_with_delay(0x0C, 0x00);
    }
}
//0x10 :开机和关机通知，没有蜂鸣器响
static void on_power_on_off_notice(const uint8_t *pddata)
{
       if (pddata[3] == 0x01) {
	   	   if(gpro_t.g_power_flag == false){

				gon_t.on_step = 0;
		        gpro_t.g_power_flag = true;
		     
		        send_ack_with_delay(0x01, 0x01);
		   }
       }
	   else{

          if(gpro_t.g_power_flag == true){

            gon_t.off_step = 0;
            gpro_t.g_power_flag = false;
         
            send_ack_with_delay(0x01, 0x00);
		  }
	   }


}
// 0x11: 仅开启时应答,第二个显示板的命令
static void on_cmd_0x11(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
		gpro_t.second_disp_flag = pddata[3];
        send_ack_with_delay(0x11, 0x01);
    }
}
//0x16: buzzer sound with answer single
static void on_cmd_sound_answer(const uint8_t *pdata)
{
   if(pdata[3]==1){

        beep_short_beep();
        send_ack_with_delay(0x16, 0x01);
   }


}
//0x17: AI mode

// 0x19: works 2 hours ,then have a rest 10 minutes ->notice 
static void on_cmd_two_works(const uint8_t *pdata)
{

  #if 0
   if(pdata[3]==1){ // works run four recach 2 hours 

	  
		cycle_timer_t.wr_rest_ten_minutes_flag = true;
		
	    PTC_OFF(); //ptc off;
		PLASMA_OFF() ; //plasma turn off.
		ultra_sound_off();
		cycle_timer_t.rest_duration_min = 60;
		SendWifiData_Answer_Cmd(0x19 ,0x01);//copy cmd
		tx_thread_sleep(2);
	   

	}
	else if(pdata[3]==0){

		
		cycle_timer_t.wr_rest_ten_minutes_flag = false;
	    if(gpro_t.g_dry_flag ==1 && gpro_t.ptc_manual_off_lock_flag ==0){
		   PTC_ON();
		}
		if(gpro_t.g_plasma_flag==1)PLASMA_ON();
		if(gpro_t.g_mouse_flag==1) ultra_sound_on();//WT.EDIT 2026.01.26
		if(gpro_t.wifi_connected_success_flag == true){
		    	fan_run_state();//wifiFan_Ctrl_Process();
		 }
		 else{
			fan_wind_speed_full();
     
		 }
		SendWifiData_Answer_Cmd(0x19 ,0x0);//copy cmd
		tx_thread_sleep(2);

	}
  #endif 
}
	  


// 0x1E: 接收风速挡位数据
static void on_cmd_fan_speed(const uint8_t *pddata)
{
    gpro_t.fan_speed_level= pddata[5];
}

// 0x1F: 网络连接通知，是否连接到wifi
static void on_wifi_notice(const uint8_t *pddata)
{
   if(pddata[3] == 0x01){  // link wifi 

	   beep_short_beep();
		SendWifiData_Answer_Cmd(0x1F,0x01);
		tx_thread_sleep(2);

	}
	else{ //don't link wifi 
		beep_short_beep();

	 
	    SendWifiData_Answer_Cmd(0x1F,0);
		tx_thread_sleep(2);

	} 


}

//0x20: 手机开机和关机指令
//0x21: 手机通过APP 设置定时关机和开机。
//0x22: //PTC ON OR OFF by compare temperature value .
static void on_cmd_ptc_on_off(const uint8_t *pddata)
{

	if(gpro_t.ptc_manual_off_lock_flag == true)return ;
	
	if(pddata[3]== 0x01){
	  
	   gpro_t.g_dry_flag  = 1;//gctl_t.gDry = 1;
	   if(cycle_timer_t.wr_rest_ten_minutes_flag == false && gpro_t.fan_warning_flag == false){
		  
			PTC_ON();
	   }		
   }
   else if(pddata[3]== 0x0){
	 
		  gpro_t.g_dry_flag  =0 ;//gctl_t.gDry =0;
		  PTC_OFF();
   }
}

//0x23: ptc at once turn on or off by key input
static void on_cmd_ptc_enable_now(const uint8_t *pddata)
{
	if(pddata[3] == 0x01){//phone_cmd_power
	     //beep_short_beep(); //don't add buzzer sound .
	     gpro_t.g_dry_flag = 1;
		 gpro_t.ptc_manual_off_lock_flag =0;

		if(cycle_timer_t.wr_rest_ten_minutes_flag == false && gpro_t.ptc_high_temperature_f ==0 && gpro_t.fan_warning_flag ==0 ){ //PTC warning flag
			 
			 PTC_ON();
		 }
	}
	else if(pddata[3]== 0x0 ){
	  //beep_short_beep();  //don't add buzzer sound .

	  gpro_t.g_dry_flag = 0;
	  PTC_OFF();
	  gpro_t.ptc_manual_off_lock_flag =0;
	}
}

// 0x27/0x17/0x07: APP 端 AI 模式同步

//0x2A //smart phone or display  board set temperature .receive.
uint8_t rx_temp_data ;

static void on_data_set_temperature_value(const uint8_t *pddata)
{
    // static uint8_t rx_temp_data = 0xff;

	 if(pddata[4] == 0x01){

	     gpro_t.set_up_temperature_value = pddata[5];

         if(rx_temp_data !=gpro_t.set_up_temperature_value){
	        rx_temp_data =gpro_t.set_up_temperature_value;
	 	 gpro_t.disp_set_temp_rx_flag = 1;//gpro_t.dht11_temperature_value
         gpro_t.ptc_manual_off_lock_flag = false;
         
		 if(gpro_t.set_up_temperature_value > gpro_t.dht11_temperature_value){
			
			 gpro_t.g_dry_flag=1;
			 gpro_t.rx_ptc_notice = turn_on;
			if(gpro_t.soft_version == 0){

			    if(cycle_timer_t.wr_rest_ten_minutes_flag ==false){
				     PTC_ON();
                }
			}		  
		}
		else{
			  gpro_t.rx_ptc_notice = 2;//关闭
			  gpro_t.g_dry_flag=false;
			  PTC_OFF(); 
		  }

        }
		
     }
	 
}

//0xF0: 软件版本号

static void on_cmd_soft_version(const uint8_t *pdata)
{
  #if !DEBUG_FLAG
   gpro_t.soft_version = pdata[3];
  #endif 
}

// 命令路由总表（所有未实现功能的预留指令如 0x05/0x0B/0x15/0x1C/0x20/0x2A/0x2B 可暂不占表，后续随用随加）
static const cmd_route_t k_cmd_routes[] = {
    // cmd   auto_ack   handler
    { 0x01,       on_cmd_power          }, // 开关机
    { 0x02,       on_cmd_ptc            }, // PTC（自动原样回传 ACK）
    { 0x03,       on_cmd_plasma         }, // 等离子
    { 0x04,       on_cmd_ultrasonic     }, // 超声波（自动原样回传 ACK）
    { 0x05,	      on_cmd_wifi           }, // 连接网络
    { 0x06,       on_cmd_sound          }, // buzzer sound
    { 0x07,       on_cmd_ai_mode        }, // AI 模式
    { 0x08,       on_cmd_high_temp_warn }, // 高温报警
    { 0x09,       on_cmd_fan_warn       }, // 风扇风机故障
    { 0x0C,       on_cmd_water_warn     }, // 高水位报警
    { 0x10,       NULL                  },//开机和关机，通知，没有蜂鸣器声响
    { 0x11,       on_cmd_0x11           }, // 0x11 指令外接显示板通知
    { 0x16,       on_cmd_sound_answer   },// 0x16 蜂鸣器，必须有应答信号
	{ 0x17, 	  on_cmd_ai_mode		}, // AI 模式
    { 0x19,       on_cmd_two_works                },  //工作两个小时，休息10分钟
    { 0x1A,       on_data_set_temperature_value   }, //设置温度值，按键板 
    { 0x1E,       on_cmd_fan_speed      }, // 风速数据
    { 0x1F,       NULL                  }, // Wi-Fi 连接通知（自动原样回传 ACK）
    { 0x21,       NULL                  }, // APP 定时开关机（自动原样回传 ACK）
    { 0x22,       on_cmd_ptc_on_off     }, // PTC 通过温度对比，得出结论，打开还是关闭 
    { 0x23,       on_cmd_ptc_enable_now }, // 按键设置温度值，立即打开和关闭PTC.
    { 0x27,       on_cmd_ai_mode        }, // APP AI 模式同步
    { 0x2A,       on_data_set_temperature_value},//设置温度值，按键板 
    { 0xF0,       on_cmd_soft_version    }
};

// 极简的协议分发入口（以后新增任何协议指令，这个函数永远不用改！）
void parse_cmd_or_data(uint8_t *pddata)
{
    if (pddata == NULL) return;

    uint8_t cmd = pddata[2];
    const uint8_t table_len = (uint8_t)(sizeof(k_cmd_routes) / sizeof(k_cmd_routes[0]));

    for (uint8_t i = 0U; i < table_len; i++) 
    {
        if (k_cmd_routes[i].cmd == cmd) 
        {
            // 1. 执行专属业务处理函数
            if (k_cmd_routes[i].handler != NULL) {
                k_cmd_routes[i].handler(pddata);
            }
            
            return;
        }
    }
}


/********************************************************************************
	**
	*Function Name: 定义应答映射表结构与独立处理函数
	*Function :  
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/
// 应答处理函数指针类型
typedef void (*ack_handler_fn_t)(const uint8_t *pdata);


// 紧凑型应答路由条目（8字节对齐，零警告）
typedef struct {
    uint8_t          orig_cmd;     // 应答对应的原命令字 (pdata[3])
    //uint8_t          reserved[3];  // 显式对齐填充，消除 -Wpadded 警告
    ack_handler_fn_t handler;      // 专属状态同步函数
} ack_route_t;

// 0x01: 开关机状态应答处理
static void on_ack_power(const uint8_t *pdata)
{
    uint8_t state = pdata[4];

    if (state == 0x01U) 
    {
        // 主板确认已开机：若本地尚未切换，则同步切换为开机状态
        if (gpro_t.g_power_flag == false) {
            gon_t.on_step = 0;
            gpro_t.g_power_flag = true;
            //power_on_led_handler();
        }
    } 
    else if ((state == 0x00U) || (state == 0x02U)) 
    {
        // 主板确认已关机（含倾倒拒绝开机）：若本地为开机，则强制同步为关机
        if (gpro_t.g_power_flag == true) {
            gon_t.off_step = 0;
            gpro_t.g_power_flag = false;
            //power_off_led_handler();
        }
    }
}

void on_ack_wifi(const uint8_t *pdata) 
{

	uint8_t state = pdata[4];
	if (state == 0x01U) 
    {
         gpro_t.link_wifi_step =0;
		 gpro_t.wifi_connected_success_flag= false ;
		
		 gpro_t.g_timer_wifi_counter =0;
		 gpro_t.is_doing_connet_wifi_flag = true;  
    } 


}
//0xFC: 显示板心跳指令
void on_ack_heartbeat(const uint8_t *pdata)
{
    uint8_t state = pdata[4];
	if (state == 0x01U) 
    {
		
		gpro_t.disp_ack_heartbeat_counter ++;
		gpro_t.disp_heartbeat_flag = true;
	}
		
}

// 预留扩展处理函数示例（后续哪条指令需要同步状态，取消注释并实现即可）：
// static void on_ack_ptc(const uint8_t *pdata)        { ... }
// static void on_ack_plasma(const uint8_t *pdata)     { ... }
// static void on_ack_ultrasonic(const uint8_t *pdata) { ... }
// static void on_ack_wifi(const uint8_t *pdata)       { ... }
// static void on_ack_0x10(const uint8_t *pdata)       { ... }
// static void on_ack_time(const uint8_t *pdata)       { ... }

// 应答路由总表（存入 Flash，目前仅 1 条有效业务，仅占 8 字节 Flash；后续随用随加）
static const ack_route_t k_ack_routes[] = {
       { 0x01U, on_ack_power      }, // 开关机应答
    // { 0x02U, 	on_ack_ptc        }, // 预留：PTC 应答
    // { 0x03U, 	on_ack_plasma     }, // 预留：等离子应答
    // { 0x04U, 	on_ack_ultrasonic }, // 预留：超声波应答
       { 0x05U, 	on_ack_wifi       }, // Wi-Fi 配网应答
    // { 0x10U, 	on_ack_0x10       }, // 预留：0x10 应答
       { 0xFC, 		on_ack_heartbeat         }, // diplay board ack heartbeat
};

void parse_copy_cmd_or_data_handler(uint8_t *pdata)
{
    if (pdata == NULL) {
        return;
    }

    uint8_t orig_cmd = pdata[3]; // 获取应答对应的原命令字

    // 1. 通用逻辑：只要收到当前等待命令的应答，统一取消 200ms 重发监控（适配所有按键）
    if (g_cmd_retry.wait_ack_flag && (orig_cmd == g_cmd_retry.retry_cmd)) {
        g_cmd_retry.wait_ack_flag = false;
        g_cmd_retry.retry_count   = 0U;
    }

    // 2. 遍历紧凑路由表，匹配到对应原命令字后执行专属同步函数
    const uint8_t table_len = (uint8_t)(sizeof(k_ack_routes) / sizeof(k_ack_routes[0]));

    for (uint8_t i = 0U; i < table_len; i++) 
    {
        if (k_ack_routes[i].orig_cmd == orig_cmd) 
        {
            if (k_ack_routes[i].handler != NULL) {
                k_ack_routes[i].handler(pdata);
            }
            return;
        }
    }
}







