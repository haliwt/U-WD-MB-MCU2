#include "bsp.h"



/**
  * @brief  
  * @note  
  * @param: 
  *
**/
void Plasma_Ctrl(void)
{
	  
       if(gpro_t.g_plasma_flag)
	    {
	        PLASMA_ON();
			
	    }
	    else
	    {
	        PLASMA_OFF();
			
	    }
        
		
}

