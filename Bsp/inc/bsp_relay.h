#ifndef __BSP_RELAY_H
#define __BSP_RELAY_H

#include "ys32t031.h"
#include "main.h"



#define PTC_ON()          do{RELAY_CTL_GPIO_Port->BSRR = LL_RELAY_CTL_Pin ;}while(0)
#define PTC_OFF()         do{RELAY_CTL_GPIO_Port->BSRR = (uint16_t)LL_RELAY_CTL_Pin << 16 ;}while(0)



#endif 


