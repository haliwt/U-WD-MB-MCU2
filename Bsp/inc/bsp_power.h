/*
  ******************************************************************************
  * Copyright (c) 2024 Yspring.
  * All rights reserved..
  * @file    user.H
  * @version V1.0.0
  * @date    2024
  * @author  Yspring Firmware Team  
  * @brief   user Header Code.
  ******************************************************************************      
*/
#ifndef __BSP_POWER_H
#define __BSP_POWER_H

#ifdef __cplusplus
extern "C" {
#endif
   
#include "ys32t031.h"
#include "system_ys32t031.h"  
#include <stdint.h> 


#define WD_MB01_S01_S02    0

#define DEBUG_FLAG     0


typedef struct  _power_state{

    uint8_t on_step;
	uint8_t  off_step;


}power_state;

extern power_state gon_t;


void power_on_off_handler(void);

void ptc_adc_detected_voltage(void);








#ifdef __cplusplus
}
#endif

#endif /* __USER_H */
