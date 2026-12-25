#ifndef __BSP_PLASMA_H
#define __BSP_PLASMA_H

#include "ys32t031.h"
#include "main.h"


#define  PLASMA_ON()   do{PLASMA_CTL_GPIO_Port->BSRR = LL_PLASMA_CTL_Pin;}while(0)
#define  PLASMA_OFF()  do{PLASMA_CTL_GPIO_Port->BSRR =(uint32_t) LL_PLASMA_CTL_Pin <<16;}while(0)

void Plasma_Ctrl(void);


#endif 


