#ifndef __BSP_H
#define __BSP_H
#include "main.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>




#include "ys32t031.h"
#include "main.h"

#include "uart.h"  
#include "tim.h"
#include "iwdg.h"

#include "adc.h"
#include "gpio.h"
#include "dma.h"

#include "tx_api.h"

//main board bsp 
#include "bsp_power.h"
#include "bsp_app_power.h"
#include "bsp_led.h"
#include "bsp_esp8266.h"
#include "bsp_key.h"
#include "bsp_relay.h"
#include "bsp_cmd_link.h"
#include "bsp_xdp.h"
#include "bsp_key_app.h"
#include "bsp_tim.h"
#include "bsp_dht11.h"
#include "bsp_mqtt_iot.h"

#include "bsp_usart_wifi.h"
#include "bsp_buzzer.h"
#include "bsp_fan.h"
#include "bsp_ultrasonic.h"
#include "bsp_plasma.h"
#include "bsp_cycle_time.h"
#include "bsp_adc.h"





#include "bsp_threadx.h"


//wifi


#define Enable_EventRecorder  0

#if(Enable_EventRecorder == 1)
	#include "EventRecorder.h"
#endif


typedef enum{

  turn_on = 1,
  turn_off = 2

}main_ctl_t;


typedef struct _main_ref{

 //process ref
 bool g_power_flag ;
 uint8_t on_step;
 uint8_t off_step;


 //temperature or humidity ref 
 uint8_t set_up_temperature_value;
 uint8_t set_temperature_decade_value;
 uint8_t set_temperature_unit_value;
 bool    set_temperature_special_flag;
 bool    g_manual_shutoff_dry_flag ;
 bool    direct_compare_temp_flag ;
 uint8_t    disp_set_temp_rx_flag;

 /***********end*******************/

 //key ctl

 bool  is_time_setting_flag;
 
 

 /*display board ctl*/
 uint8_t  rx_ptc_notice;
 uint8_t  rx_mouse_notice;
 uint8_t rx_plasma_notice;
 /************end**************/
 //outside display board ref
 bool external_display_flag;

 
 //wifi ref 
 uint8_t wifi_off_step;
 uint8_t dc_connect_net_step;
 uint8_t wifi_rx_numbers ;
 uint8_t wifi_run_step;
 uint8_t get_rx_beijing_time_enable;
 uint8_t rx_wifi_data_counter;
 uint8_t  wifi_check_net_f;
 uint8_t link_wifi_step;

 bool wifi_read_net_data_flag;
 bool wifi_linking_tencent_flag;
 bool wifi_connected_success_flag;
 
 bool phone_app_timer_power_on_flag;
 bool  is_doing_connet_wifi_flag;
 bool  wifi_led_fast_blink; 
 bool  connect_wifi_state;
 bool  rx_tencent_data_success;
 bool  rx_wifi_temp_flag;
 bool  wifi_connected_tencent_flag;
 bool   beijing_time_flag;
 /*wifi ref end*/


 //KEY REF 

 uint8_t set_timer_timing_doing_value;
 bool set_temperature_value_flag;

 bool key_model_short_flag ;
 bool key_add_dec_pressed_flag;

 /*key ref end*/
 


 //main board ref 

 bool g_plasma_flag;
 bool g_dry_flag;
 bool g_mouse_flag;
 bool g_ai_flag;


 bool set_timer_timing_value_success;
 bool ui_time_mode;
 bool one_minute_flag;
 bool timer_one_minute_flag;
 bool fan_warning_flag;
 bool  ptc_high_temperature_f;
 bool  ptc_manual_off_lock_flag;

 uint8_t fan_speed_level;

 //DHT11 SENSOR
 uint8_t dht11_temperature_value;
 uint8_t dht11_humidity_value;

 /*main board ref end*/
 
 // software version ref
  uint8_t soft_version;

 //the second diplay board ref
 bool second_disp_flag;

 uint16_t  disp_heartbeat_counter;
 uint16_t  disp_ack_heartbeat_counter;
 bool disp_not_connected_flag;
 bool      disp_heartbeat_flag;

 /*end*/


  //timer

 uint8_t first_temp_compare_f;
 uint8_t setting_temperature_value;
 /********************************/
 
 //S01 OR S02 REF
  volatile uint8_t works_dispTime_minutes;
  volatile uint8_t works_dispTime_hours  ;
 /*end*/

  volatile uint8_t time_10ms_f;

  volatile uint8_t gTimer_key_temp_timing  ;
  volatile uint8_t gTimer_key_timing ;
 
  volatile uint8_t gTimer_wifi_connect_counter;
  volatile uint8_t gTimer_timer_seconds_counter;
  volatile uint8_t gTimer_timing_seconds_counter;

  volatile uint8_t g_timer_wifi_counter;
  volatile uint8_t gTimer_get_beijing_counter;
  volatile uint8_t g_timer_1s_counter;

}main_ref;

extern main_ref gpro_t;



void bsp_init(void);


void task_scheduler(void);





uint32_t Get_Unique_ID_32bit(void);




#endif 

