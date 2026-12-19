#include "bsp.h"


// 为协议中的魔术字节定义常量，提高可读性
#define FRAME_HEADER        0xA5        //receive display board header  
#define FRAME_NUM           0x02          //main deviece number is 0x10 
#define FRAME_OLD_NUM       0x01          //older version device NUM
#define FRAME_ACK_NUM       0x80          //new version from main answer singnal 0x80 new version . 
#define FRAME_END_BYTE              0xFE
#define DATA_FRAME_TYPE_INDICATOR   0x0F
#define FRAME_COPY_NUM              0xFF   //this is older version .

#define ACK_SUCCESS 0x00U
#define ACK_FAILURE 0x01U




volatile uint8_t uart1_rx_buf[UART1_RX_BUF_SIZE];
volatile uint16_t uart1_rx_head ;
volatile uint16_t uart1_rx_tail ;





typedef void (*Usart1RxCallback)(uint8_t data);

static Usart1RxCallback usart1_rx_cb = NULL;  //定义一个全局静态函数指针


static void parse_recieve_copy_data(uint8_t *pddata);


uint8_t rx_inputBuf[12];
uint8_t check_bcc_code;
uint8_t rx1_data;

uint8_t ptc_onoff_default ;


//提供注册接口
void usart1_register_rx_callback(Usart1RxCallback cb)
{
   usart1_rx_cb = cb;

}

void usart1_invoke_callback(uint8_t data)
{
   if(usart1_rx_cb !=NULL){

       usart1_rx_cb(data);
   }


}


void callback_register_usart1_rx(void)
{

   usart1_register_rx_callback(usart1_isr_callback_handler);

}


volatile uint8_t rx_state;

#if 0
typedef struct Msg
{
    
	uint8_t   cmd_notice;
	uint8_t   execuite_cmd_notice;
	uint8_t   copy_cmd_flag;
	uint8_t   rx_data_flag;	
    uint8_t   bcc_check_code;
	uint8_t   check_code_hex;
    uint8_t   receive_data_length;
    uint8_t   data_length;
	uint8_t   rc_data_length;
	uint8_t   total_data_length;
    uint8_t   rx_end_code;
	uint8_t   rx_total_numbers;
	bool     decoder_copy_cmd_flag ;
	uint8_t   rx_data[4];
	uint8_t   usData[12];
	uint8_t   desData[12];

}MSG_T;

MSG_T   gl_tMsg; 

uint8_t inputBuf[1];



//static void usart1_protocol_state_machine(uint8_t *pdata);

volatile uint8_t rx_usart1_data_counter=0;

uint8_t parse_exit_flag,parse_decoder_flag;

#endif 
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
void usart1_isr_callback_handler(uint8_t data)
{
    static uint8_t rx_state = 0;
    static UartRxFrame_t rx_frame;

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
                tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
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
                tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
            }
            rx_state = 0;
            break;

        default:
            rx_state = 0;
            break;
    }
}


#endif 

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
			ptc_heat_open_f= true;
			ptc_prohibit_off_f =0; // 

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
		    ptc_heat_open_f= false;
			ptc_prohibit_off_f = 1;//disable  ptc head .
			RELAY_OFF();
            SendWifiData_Answer_Cmd(0x02,0x0); //
			tx_thread_sleep(2); 

       }
      break;

	  
     case 0x03: //PLASMA ACTIVE OPEN OR CLOSE
   
		  if(pdata[3]== 0x01){
			 
			BEEP_ON();
			
			 plasma_open_f = true;
			 if(cycle_timer_t.wr_rest_ten_minutes_flag==0){
				 PLASMA_ON(); ;
   
			}
            SendWifiData_Answer_Cmd(0x03,0x01); //
			tx_thread_sleep(2); 
			 
		  }
		  else if(pdata[3]  == 0x0){
			 BEEP_ON();
			
			 
			 plasma_open_f = false;
			  PLASMA_OFF();

			SendWifiData_Answer_Cmd(0x03,0x0); //
			tx_thread_sleep(10); 
			  
		  
		  }
   
   
	break;

	   
   	case 0x04: //ultrasonic	ACTIVE OPEN OR CLOSE
          
		  if(pdata[3]  == 0x01){  //open 
			 BEEP_ON();
			ultra_sound_open_f =1;
   
			if(cycle_timer_t.wr_rest_ten_minutes_flag==0){
				 ultra_sound_on(20);//(159);
   
			}
			
			SendWifiData_Answer_Cmd(0x04,0x01); //
			tx_thread_sleep(2); 
   
		  }
		  else if(pdata[3] == 0x0){ //close 
              BEEP_ON();
			ultra_sound_open_f = 0;
   
			ultra_sound_off();
			
			SendWifiData_Answer_Cmd(0x04,0x0); //
			tx_thread_sleep(2); 
   
		  }
   
   
    break;

	
     case  0x05: // link wifi command

       if(pdata[3] == 0x01){  // link wifi 
        
          BEEP_ON();
          link_net_step =0;
	      wifi_connected_success_f=0;
          is_doing_connet_wifi_f =1;
		  key_net_config_time =0;
         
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
		
			
		      if(ptc_prohibit_off_f==false && ptc_heat_open_f == true){
			  	       RELAY_ON();
				
              }
			  if(plasma_open_f== true)PLASMA_ON();
			  if(ultra_sound_open_f==true) ultra_sound_on(20);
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


	case 0x22: //PTC ON OR OFF by compare temperature value .don't buzzer sound.

	    if(ptc_prohibit_off_f  == true)return ;
		
        if(pdata[3]== 0x01){ //ptc open 
		   
		   if(cycle_timer_t.wr_rest_ten_minutes_flag ==0 && ptc_prohibit_off_f==false){
			     ptc_heat_open_f = true;
			     ptc_onoff_default++;
                 RELAY_ON();

			     SendWifiData_Answer_Cmd(0x22,0x01); //WT.EDIT 2025.07.28
			     tx_thread_sleep(2);
				 gpro_t.app_open_ptc_flag = true;
		   	}
  	
	   }
       else if(pdata[3]== 0x0){
	         ptc_heat_open_f =false;
		   ptc_prohibit_off_f =0 ;//gctl_t.gDry =0;
            ptc_onoff_default++;
	    
	          RELAY_OFF();
			   gpro_t.app_open_ptc_flag = false;
           
		      SendWifiData_Answer_Cmd(0x22,0x0); //WT.EDIT 2025.07.28
			  tx_thread_sleep(2);

		  
         
	  }
	
   
     break;

	 case 0x23: // key adjust temperature open ptc and off. don't buzzer sound .

	     if(pdata[3]==1){

	        ptc_heat_open_f = true;
			ptc_prohibit_off_f = false;
		    if(cycle_timer_t.wr_rest_ten_minutes_flag == false){
		      RELAY_ON();
		    }

	     }
		 else if(pdata[3]==0){

           ptc_heat_open_f = false ;
		   ptc_prohibit_off_f = false;
		   RELAY_OFF();

		 }


	 break;


	 case 0x1A: //older version protocol
	 case 0x2A: // is data //phone or display  board set temperature .receive.
	 
		   if(pdata[4]==0x01 && gpro_t.g_power_flag == true){//pdata[4] :表示数据的长度。

		      
			    gpro_t.setting_temperature = pdata[5] ;

		        gpro_t.temp_value_to_wifi_flag = true;
			    ptc_prohibit_off_f = false;

			   if(gpro_t.setting_temperature > temperature){

			       ptc_heat_open_f = true;
			   	
		          if(cycle_timer_t.wr_rest_ten_minutes_flag == false){
		            RELAY_ON();
		           }
			   	}
			    else{
				   ptc_heat_open_f = false;
				   RELAY_OFF();
                }
                
           }
		   else if(pdata[4]==0x01 && gpro_t.g_power_flag == false){
                  gpro_t.external_display_flag = true;
	              gpro_t.g_power_flag  = true;//gpro_t.gpower_on = power_on;

				  gpro_t.setting_temperature = pdata[5] ;
				  
				  fan_wind_speed_full();//fan_full_run();//WT.EDIT 2026.01.26

				  
				   PLASMA_ON();//PLASMA_ON();;
                   ultra_sound_on(20);//(159); //ultra_sound_on(uint16_t us_duty);   //ultra_sound_on(40);   //ultrasnoic ON 

				   if(gpro_t.setting_temperature > temperature){
                  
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







