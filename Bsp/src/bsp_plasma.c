#include "bsp.h"

/**
  * @brief  
  * @note  
  * @param: 
  *
**/
void Plasma_Ctrl(void)
{
	  if(cycle_timer_t.wr_rest_ten_minutes_flag == false){
        if(plasma_open_f==true)
		    {
		        PLASMA_ON();
				//LED_PLASMA_ON();
		    }
		    else if(plasma_open_f==false)
		    {
		        PLASMA_OFF();
				//LED_PLASMA_OFF();
		    }
        }
		
}




