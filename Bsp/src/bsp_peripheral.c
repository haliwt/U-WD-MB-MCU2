#include "bsp.h"

/**
*
*@brief environment temperature value compare set temperater value
*@notice
*@param
*@retrval 
*
**/

void workd_interval_turn_off_handle(void)
{
	RELAY_OFF();
	ultra_sound_off();
	PLASMA_OFF();
		
}
/************************************************************************
*
* Function Name: LED_Power_Breathing(void)
* ĺč˝:
* ĺć°:ć 
* čżĺĺź:ć 
*
************************************************************************/
void compare_set_temp_value(void)
{

	if(wifi_connected_success_f == 1){
		MqttData_Publis_SetTemp(gpro_t.setting_temperature);
		//wait_timeout = tx_time_get()+20;
	}

	if(ptc_heat_open_f== true && wifi_connected_success_f==1){
     	MqttData_Publish_SetPtc(1);

	}
	else if(wifi_connected_success_f==1){

	  MqttData_Publish_SetPtc(0);

	}

}

void direct_compare_set_temp_value(void)
{

    
    // 如果当前正处于“等待响应”的时间段内，直接跳出，让 UI 任务跑别的 Slot
    
   
	if(temperature >= gpro_t.setting_temperature){
	     ptc_prohibit_off_f = 0;
	     ptc_heat_open_f= 0;   // 立即关闭
	    
         RELAY_OFF();
		 //LED_PTC_OFF();
		

    }
	else{
	    ptc_prohibit_off_f = 0;
		ptc_heat_open_f= 1;   // 立即open
		//LED_PTC_ON();
		if(cycle_timer_t.wr_rest_ten_minutes_flag == false)RELAY_ON();
		 
	}

}

/**
*
*@brief 
*@notice
*@param
*
**/
void power_off_peripheral_handler(void)
{

	RELAY_OFF();
	ultra_sound_off();
	PLASMA_OFF();


}
/**
*
*@brief 
*@notice
*@param
*
**/
void power_on_peripheral_handler(void)
{

	RELAY_ON();
	ultra_sound_on(20);//(159); 
	PLASMA_ON();


}


