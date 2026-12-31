#include "bsp.h"






/**
  * @brief  
  * @note  
  * @param: 
  *
**/



/**
*
*@brief 
*@notice
*@param
*
**/





/**
*
*@brief 
*@notice
*@param
*
**/

void beep_short_beep(void)
{
	/* 1. 设置 TIM14 通道 1 比较值（开启蜂鸣器占空比） */
	LL_TIM_OC_SetCompareCH1(TIM14, 8000); //15999
	
	/* 2. 使能 TIM14 计数器（对应 TIM_Cmd(TIM14, ENABLE)） */
	LL_TIM_EnableCounter(TIM14);
	
	/* 3. 持续发声 2 个 ThreadX 节拍 */
	tx_thread_sleep(2);
	
	/* 4. 停止计数器并清零占空比（对应 TIM_SetCompare1(TIM14, 0) 和 TIM_Cmd(TIM14, DISABLE)） */
	LL_TIM_DisableCounter(TIM14);
	LL_TIM_OC_SetCompareCH1(TIM14, 0);
	     

}

void fan_err_beep_on(void)
{
   /* 1. 设置 TIM14 通道 1 比较值（开启蜂鸣器占空比） */
	 LL_TIM_OC_SetCompareCH1(TIM14, 8000);
	 
	 /* 2. 使能 TIM14 计数器（对应 TIM_Cmd(TIM14, ENABLE)） */
	 LL_TIM_EnableCounter(TIM14);
	 
	 /* 3. 持续发声 2 个 ThreadX 节拍 */
	 tx_thread_sleep(1);
	 
	 /* 4. 停止计数器并清零占空比（对应 TIM_SetCompare1(TIM14, 0) 和 TIM_Cmd(TIM14, DISABLE)） */
	 LL_TIM_DisableCounter(TIM14);
	 LL_TIM_OC_SetCompareCH1(TIM14, 0);
		  
}





//��������
void buzzer_off(void)
{
     LL_TIM_OC_SetCompareCH1(TIM14, 0);
	
	 /* 4. 停止计数器并清零占空比（对应 TIM_SetCompare1(TIM14, 0) 和 TIM_Cmd(TIM14, DISABLE)） */
	 LL_TIM_DisableCounter(TIM14);
	
}

void beep_high_temperature_sound(void)
{
	fan_err_beep_on();
	tx_thread_sleep(300);
	fan_err_beep_on();
	tx_thread_sleep(300);
	fan_err_beep_on();
	tx_thread_sleep(300);
	fan_err_beep_on();
	tx_thread_sleep(300);
	fan_err_beep_on();
	tx_thread_sleep(300);
	fan_err_beep_on();
	tx_thread_sleep(300);

}

void beep_fan_default_sound(void)
{
	fan_err_beep_on();
	tx_thread_sleep(30);
	fan_err_beep_on();
	tx_thread_sleep(30);
	fan_err_beep_on();
	tx_thread_sleep(30);
	fan_err_beep_on();
	tx_thread_sleep(30);
	fan_err_beep_on();
	tx_thread_sleep(30);
	fan_err_beep_on();
	tx_thread_sleep(30);

}





