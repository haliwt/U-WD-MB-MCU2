#ifndef __GPIO_H
#define __GPIO_H
#include "ys32t031.h"
#include "main.h"

//KEY GPIO INPUT
#define KEY_DEC_GPIO_Port GPIOB
#define LL_KEY_DEC_Pin LL_GPIO_PIN_3

#define KEY_INC_GPIO_Port GPIOF
#define LL_KEY_INC_Pin LL_GPIO_PIN_6

#define KEY_POWER_GPIO_Port GPIOF
#define LL_KEY_POWER_Pin LL_GPIO_PIN_7

#define KEY_MODE_GPIO_Port GPIOA
#define LL_KEY_MODE_Pin LL_GPIO_PIN_15



//LED GPIO 
#define LED_POWER_GPIO_Port GPIOB
#define LL_LED_POWER_Pin LL_GPIO_PIN_4

#define LED_TIME_GPIO_Port GPIOB
#define LL_LED_TIME_Pin LL_GPIO_PIN_5

#define LED_BACK_LIGHT_GPIO_Port GPIOB
#define LL_LED_BACK_LIGHT_Pin LL_GPIO_PIN_6

//TM1732 GPIO 
#define MCU_DIO_GPIO_Port GPIOB
#define LL_MCU_DIO_Pin LL_GPIO_PIN_7

#define MCU_CLK_GPIO_Port GPIOB
#define LL_MCU_CLK_Pin LL_GPIO_PIN_8

#define MCU_STB_GPIO_Port GPIOB
#define LL_MCU_STB_Pin LL_GPIO_PIN_9

//MAIN BOARD CTL
#define RELAY_CTL_GPIO_Port 			GPIOB
#define LL_RELAY_CTL_Pin 				LL_GPIO_PIN_12

#define PLASMA_CTL_GPIO_Port 			GPIOA
#define LL_PLASMA_CTL_Pin 				LL_GPIO_PIN_7


#define TEMP_GPIO_Port 					GPIOB
#define LL_TEMP_Pin 					LL_GPIO_PIN_13

#define MUTE_CTL_GPIO_Port 				GPIOB
#define LL_MUTE_CTL_Pin 				LL_GPIO_PIN_15





void GPIO_Configuration(void);

#endif 


