#include "bsp.h"

static void fan_set_pwm_value(uint16_t ipwm);

static void wifiFan_Ctrl_Process(void);


void fan_wind_speed_low(void)
{
	fan_set_pwm_value(1280);//pwm duty 50% = 2560.
	
}
		 
		 
void fan_wind_speed_middle(void)
{
	fan_set_pwm_value(2048); //pwm duty 80% = 2048.
	

}
		  
		
void fan_wind_speed_full(void)
{
	fan_set_pwm_value(0);//pwm duty 100% = 2560.
	
}


/**
*
*@brief 
*@notice
*@param
*@retrval 
*
**/
void fan_run_state(void)
{
   
     if(gpro_t.g_power_flag == false || cycle_timer_t.wr_rest_ten_minutes_flag == true) return;

       if(gpro_t.wifi_connected_success_flag == true){
             fan_run_state();//wifiFan_Ctrl_Process();
	     }
		 else{
		
		  fan_wind_speed_full();
		}

}
/**
*
*@brief 
*@notice
*@param
*@retrval 
*
**/   
 static void wifiFan_Ctrl_Process(void)
{
   
	
	   if(cycle_timer_t.wr_rest_ten_minutes_flag == 0 ){
	      	
	     
		
			if(gpro_t.fan_speed_level < 34)
			{
		        fan_wind_speed_low();
			}
			else if(gpro_t.fan_speed_level > 33 && gpro_t.fan_speed_level < 67)
			{
			  fan_wind_speed_middle();
				
			}
			else if(gpro_t.fan_speed_level==100 || gpro_t.fan_speed_level > 66)
			{
			  fan_wind_speed_full();	
			}

		
    }
	
}
/**
  * @brief  // æŒ‰é”®æŒ‰ä¸‹æ—¶è°ƒç”¨
  * @note  
  * @param: 
  *
**/
void fan_stop(void)
{

    /* 1. 设置 TIM16 通道 1 的比较值（占空比） */
	LL_TIM_OC_SetCompareCH1(TIM3, 2560);//0
	
	/* 2. 使能 TIM16 计数器（对应 TIM_Cmd） */
	LL_TIM_DisableCounter(TIM3);
	
	/* 3. 使能 TIM16 主输出 MOE（TIM3 带有死区/刹车 BDTR 寄存器，必须开启主输出，对应 TIM_CtrlPWMOutputs） */
	//LL_TIM_EnableAllOutputs(TIM3);
	
}


/**
*
*@brief 
*@notice
*@param
*@retrval 
*
**/
static void fan_set_pwm_value(uint16_t fan_duty)
{
 
	
	/* 1. 设置 TIM16 通道 1 的比较值（占空比） */
	LL_TIM_OC_SetCompareCH1(TIM3, fan_duty);
	
	/* 2. 使能 TIM16 计数器（对应 TIM_Cmd） */
	LL_TIM_EnableCounter(TIM3);
	
	/* 3. 使能 TIM16 主输出 MOE（TIM3 带有死区/刹车 BDTR 寄存器，必须开启主输出，对应 TIM_CtrlPWMOutputs） */
	LL_TIM_EnableAllOutputs(TIM3);
	
	
}





