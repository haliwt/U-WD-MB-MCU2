#include "bsp.h"

void ultra_sound_on(void)
{

   /* 1. 设置 TIM1 通道 3 的比较值（占空比） */
	LL_TIM_OC_SetCompareCH1(TIM1,1280);//2559
	
	/* 2. 使能 TIM1 计数器（对应 TIM_Cmd） */
	LL_TIM_EnableCounter(TIM1);
	
	/* 3. 使能 TIM1 主输出 MOE（高级定时器必须开启，对应 TIM_CtrlPWMOutputs） */
	LL_TIM_EnableAllOutputs(TIM1);


}


void ultra_sound_off(void)
{

	   /* 1. 设置 TIM1 通道 3 的比较值（占空比） */
		LL_TIM_OC_SetCompareCH1(TIM1,0);
		
		/* 2. 使能 TIM1 计数器（对应 TIM_Cmd） */
		LL_TIM_DisableCounter(TIM1);
		
		/* 3. 使能 TIM1 主输出 MOE（高级定时器必须开启，对应 TIM_CtrlPWMOutputs） */
		//LL_TIM_EnableAllOutputs(TIM1);


}

/**
*
*@brief environment gpro_t.dht11_temperature value compare set temperater value
*@notice
*@param
*@retrval 
*
**/
void Ultra_Sound_Ctrl(void)
{
	if(cycle_timer_t.wr_rest_ten_minutes_flag == false)
	{
		if(gpro_t.g_mouse_flag==true)
		{
			ultra_sound_on(); //
			
		}
		else {
			ultra_sound_off();
			
		}
	}
   
}




