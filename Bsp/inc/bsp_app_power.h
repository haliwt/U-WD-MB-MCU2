#ifndef __BSP_APP_POWER_H
#define __BSP_APP_POWER_H

#include "ys32t031.h"
#include "main.h"


void System_Status_PowerOn(void) ;

void System_Status_PowerOff(void);



void power_on_peripheral_handler(void);

void power_off_peripheral_handler(void);

void get_beijing_thime_handler(void);

void works_run_two_hours_state(void);


void automatic_network_reconnection(void);

void auto_detected_wifi_net_state(void);

void wifi_parse_connect_state(void);


void dc_power_on_wifi_run(void);

void connect_ifnot_wifi_to_display(void);

void smart_app_power_on_handler(void);




#endif 



