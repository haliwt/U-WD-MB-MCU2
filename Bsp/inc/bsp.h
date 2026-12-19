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
#include "delay.h"
#include "system_init.h"
#include "uart.h"  
#include "tim.h"
#include "iwdg.h"
#include "key.h"
#include "adc.h"
#include "gpio.h"


//#include "ys32t031_tsc.h"
//#include "ys32t031_tsc_lib.h"
//#include "ys32t031_tsc_config.h"

#include "tx_api.h"



#include "tm1639.h"
#include "key.h"
#include "system_init.h"

//
#include "bsp_power.h"
#include "bsp_led.h"
#include "bsp_peripheral.h"
#include "bsp_key.h"
#include "bsp_cmd_link.h"
#include "bsp_xdp.h"
#include "bsp_tm1639.h"
#include "bsp_smg.h"
#include "bsp_dht11.h"
#include "bsp_threadx.h"
#include "bsp_ntc.h"
#include "bsp_buzzer.h"
#include "bsp_plasma.h"
#include "bsp_fan.h"
#include "bsp_ultrasonic.h"
#include "bsp_relay.h"
#include "bsp_adc.h"
#include "bsp_fan.h"
#include "bsp_tim.h"
#include "bsp_cycle_time.h"
#include "bsp_version.h"

//wifi
#include "bsp_usart_wifi.h"
#include "bsp_mqtt_iot.h"
#include "bsp_esp8266.h"
#include "bsp_mqtt_iot.h"

#define Enable_EventRecorder  0

#define DEBUG_ENABLE    0


#define SECONDS_TO_TICKS(s)    ((s) * 100) // 1秒100个tick (10ms一个tick)

#define MILLISENCOD_TO_TICKS(ms)    ((ms) /10) // 10毫秒 1个tick (10ms一个tick)
//wait_timeout = tx_time_get() + SECONDS_TO_TICKS(20);

#if(Enable_EventRecorder == 1)
	#include "EventRecorder.h"
#endif


typedef struct _main_ref{



 bool  g_power_flag ;
 bool  external_display_flag ;
 bool  app_open_ptc_flag;
 bool  g_answer_power_flag ;
 bool  key_inc_or_dec_f;
 bool  ptc_high_temperature_f;

 uint8_t get_rx_beijing_time_enable;
 bool temp_value_to_wifi_flag;
 bool beijing_time_flag;
 bool set_temp_flag ;
 uint8_t send_cmd_0x09_waiting_ack ;
 uint8_t setting_temperature;
 int8_t  setting_timing_hour;
 uint8_t soft_version;



 volatile uint8_t time_10ms_f;
 volatile uint8_t time_20ms_f;
 volatile uint8_t time_50ms_f;

 //volatile uint8_t time_200ms_f;
 volatile uint8_t time_100ms_fast_led_f;

 volatile uint8_t time_400ms_f;
 volatile uint8_t time_500ms_f;
 volatile uint8_t time_600ms_f;
 volatile uint8_t time_900ms_f;

 volatile uint8_t time_base_1s_counter;
 volatile uint8_t time_2s_f;
 volatile uint8_t time_1s_f;
 volatile uint8_t time_3s_f;
 
 volatile uint8_t time_7s_f;
 volatile uint8_t  gTimer_get_beijing_counter;

 volatile uint8_t  gTimer_cmd_ack ;
 volatile uint8_t  gTimer_fan_one_minute_cuonter;




}main_ref;

extern main_ref gpro_t;



void bsp_init(void);


void task_scheduler(void);

void Task_beep_called_100ms(void);



uint32_t Get_Unique_ID_32bit(void);
uint8_t bcc_check(const unsigned char *data, int len) ;



#endif 

