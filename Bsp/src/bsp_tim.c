#include "bsp.h"


void tm6_10ms_isq(void)
{

    volatile static uint8_t cnt10 =0,cnt100 =0,cnt1000,cnt1m=0,cnt20ms=0;

	volatile static uint8_t c100ms;

     
		cnt10++;  

		if(cnt10 > 0){//10ms*1 =10ms

			cnt10 =0; 
		   time_10ms_f = 1;
		
			gpro_t.time_50ms_f++;

			if(++cnt100 >=10){ //10ms* 10 = 100ms .
				cnt100 =0;
				
			    wifi_fast_led_state();
	            
                 if(++cnt1000> 9){ //10ms *100 =1000ms=1s 
					cnt1000 = 0;
					time_1s_counter ++ ;

				    gpro_t.time_1s_f =1;
				
					time_link_net_counter++;

					disp_switch_temp_humi++;
					time_set_hours_counter++;
					setting_timing_second ++;
					time_autolink_counter++;
					gpro_t.gTimer_fan_one_minute_cuonter++;
					key_net_config_time++;
				
					gpro_t.time_2s_f++;
					gpro_t.time_3s_f++;
				
				    gpro_t.time_7s_f++;
				    gpro_t.gTimer_get_beijing_counter++;
					CycleTimer_Process();
				
				     if(++gpro_t.time_base_1s_counter > 59){//1s *60 =60s 
					     gpro_t.time_base_1s_counter = 0;
						 
					 }

				} 

			}
		}

}
