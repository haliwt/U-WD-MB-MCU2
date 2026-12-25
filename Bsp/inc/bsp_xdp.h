#ifndef __BSP_XDP_H
#define  __BSP_XDP_H
#include "main.h"
#include "ys32t031.h"


#define UART1_RX_BUF_SIZE 64

typedef struct RETRY_CMD{

  uint8_t  retry_cmd;
  bool  wait_ack_flag ;
  uint8_t  retry_count;


}CMD_RETRY_T;

extern CMD_RETRY_T g_cmd_retry;




uint8_t bcc_check(const uint8_t *data, int len) ;



//void parse_recieve_data_handler(void);

//void callback_register_usart1_rx(void);

//void decoder_handler(void);

void usart1_isr_callback_handler(uint8_t data);



void parse_cmd_or_data(uint8_t *pdata);

void parse_copy_cmd_or_data_handler(uint8_t *pddata);

#endif 



