#include "bsp.h"


/*================= ???????? =================*/

static void DHT11_GPIO_Output(void);
static void DHT11_GPIO_Input(void);
static void DHT11_WritePin(uint8_t val);
static uint8_t DHT11_ReadPin(void);

static void TIM17_Init_1MHz(void);
//static void Delay_US_dht11(uint16_t us);


static uint8_t DHT11_ReadByte(void);

/*================= ?????? =================*/

void delay_ms_dht11(uint16_t ms)
{
    ms = 1000*ms;
	Delay_US_dht11(ms);

}

void DHT11_Init(void)
{
    /* GPIO ?????????? */
   // RCC_AHB2PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);
	//LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOB);
    //DHT11_GPIO_Output();
    DHT11_WritePin(1);

    /* ??? TIM14 ? 1MHz ?? */
    TIM17_Init_1MHz();
}

/**
 * @brief  ?? DHT11 ???
 * @param  humi: ??????
 * @param  temp: ??????
 * @retval 0: ??,??: ??
 */
uint8_t DHT11_ReadData(uint8_t *humi, uint8_t *temp)
{
    uint8_t data[5] = {0};
    uint32_t timeout;


    /* 2. ???? 18ms */
    DHT11_GPIO_Output();
    DHT11_WritePin(0);
    Delay_US_dht11(18000);

    /* 3. ?? 20~40us */
    DHT11_WritePin(1);
    Delay_US_dht11(30);

    /* 4. ????,?? DHT11 ?? */
    DHT11_GPIO_Input();
    Delay_US_dht11(5);

    /* ?? DHT11 ??(80us) */
    timeout = 0;
    while (DHT11_ReadPin())
    {
        if (++timeout > 1000) return 3; // ????????
        Delay_US_dht11(1);
    }

    /* ?? DHT11 ??(80us) */
    timeout = 0;
    while (!DHT11_ReadPin())
    {
        if (++timeout > 1000) return 3; // ????????
        Delay_US_dht11(1);
    }

    /* ?? DHT11 ????,?????? */
    timeout = 0;
    while (DHT11_ReadPin())
    {
        if (++timeout > 1000) return 3; // ????????
        Delay_US_dht11(1);
    }

    /* 5. ?? 5 ??(40bit) */
    for (uint8_t i = 0; i < 5; i++)
    {
        data[i] = DHT11_ReadByte();
        if (data[i] == 0xFF) return 3;
    }

    /* 7. ?? */
    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
        return 2;

    *humi = data[0];
    *temp = data[2];

    return 0;
}

/*================= ?????? =================*/

static void DHT11_GPIO_Output(void)
{
 
     LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
	 
	 LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOB);
	
     // GPIO_Output
	 LL_GPIO_ResetOutputPin(GPIOB, DHT11_DATA_PIN);
	 LL_GPIO_StructInit(&GPIO_InitStruct);
	 GPIO_InitStruct.Pin = DHT11_DATA_PIN;
	 GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;
	 GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
	 GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_HIGH;
	 GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
	 LL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void DHT11_GPIO_Input(void)
{
     LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
	 
	 LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOB);
	
     // GPIO_Input
	  LL_GPIO_StructInit(&GPIO_InitStruct);
	  GPIO_InitStruct.Pin = DHT11_DATA_PIN;
	  GPIO_InitStruct.Mode = LL_GPIO_MODE_INPUT;
	  GPIO_InitStruct.Pull = LL_GPIO_PULL_UP;
	  LL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void DHT11_WritePin(uint8_t val)
{
    if (val)
        LL_GPIO_SetOutputPin(GPIOB, DHT11_DATA_PIN);//GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    else
        LL_GPIO_ResetOutputPin(GPIOB, DHT11_DATA_PIN);//GPIO_ResetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
}

static uint8_t DHT11_ReadPin(void)
{
    return  (DHT11_GPIO_PORT->IDR & DHT11_DATA_PIN) ? 1 : 0;
}

/*---------------- TIM14 1MHz ?? ----------------*/

static void TIM17_Init_1MHz(void)
{
    LL_TIM_InitTypeDef TIM_InitStruct = {0};

    /* 1. 使能 TIM17 时钟（注意：在 YS32T031/STM32F0 LL 库中挂载在 APB1_GRP2） */
    LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_TIM17);

    /* 2. 配置时基参数 */
    LL_TIM_StructInit(&TIM_InitStruct);
    TIM_InitStruct.Prescaler     = 64 - 1;               /* 重点：若系统主频为 64MHz 请填 64-1；若为 48MHz 则保持 48-1 */
    TIM_InitStruct.Autoreload    = 0xFFFF;               /* 16位最大重装载值 (1us 计数一次，最大 65535us) */
    TIM_InitStruct.CounterMode   = LL_TIM_COUNTERMODE_UP;
    TIM_InitStruct.ClockDivision = LL_TIM_CLOCKDIVISION_DIV1;

    LL_TIM_Init(TIM17, &TIM_InitStruct);

    /* 3. 触发一次软件更新事件，使预分频器(PSC)立刻加载生效，避免首次计数频率不准 */
    LL_TIM_GenerateEvent_UPDATE(TIM17);
    LL_TIM_ClearFlag_UPDATE(TIM17);

    /* 4. 使能 TIM17 计数器 */
    LL_TIM_EnableCounter(TIM17);
}

void Delay_US_dht11(uint16_t us)
{
   #if 1

	uint16_t start = TIM17->CNT;

    while ((uint16_t)(TIM17->CNT - start) < us)
    {
        /* busy wait */
    }
	#else 
	  while (us--)
    {
        // 48MHz ?,1us ?? 48 ???
        // ?? while ?????????????(? 6~9 ???)
        // ??? 40 ?????? NOP ??
        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
        __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); __NOP();
    }


	#endif 
}

/*---------------- DHT11 bit/byte ?? ----------------*/
#if 0
static uint8_t DHT11_ReadByte(void)
{

    #if 0
     uint8_t i,dat=0;
	 for(i=0;i<8;i++) 
		  {
				while(GPIO_ReadInputDataBit(DHT11_DATA_GPIO_PORT,DHT11_DATA_PIN)==0);
			
				Delay_US_dht11(40);
				
				  if(GPIO_ReadInputDataBit(DHT11_DATA_GPIO_PORT,DHT11_DATA_PIN)==1)
					{
						while(GPIO_ReadInputDataBit(DHT11_DATA_GPIO_PORT,DHT11_DATA_PIN)==1);
					 
						
						dat|=(uint8_t)(0x01 << (7 - i)); // ??
					}
					else
					{
						dat&=(uint8_t)~(0x01 << (7 - i)); // ??
					}
			}
		  return dat;
    #else 


	#endif 
}
#endif 
static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, dat = 0;
    volatile uint32_t timeout; // ä½¿ç”¨ volatile é˜²æ­¢è¢«ç¼–è¯‘å™¨ä¼˜åŒ–

    for (i = 0; i < 8; i++) 
    {
        // ------------------ é¢„é˜²å¡æ­»ç‚¹ 1 ------------------
        // ç­‰å¾…å¼•è„šå˜ä¸ºé«˜ç”µå¹³ï¼ˆè·³è¿‡èµ·å§‹çš„ä½Žç”µå¹³é˜¶æ®µï¼‰
        timeout = 0;
        while (LL_GPIO_IsInputPinSet(DHT11_DATA_GPIO_PORT, DHT11_DATA_PIN) == 0)//(GPIO_ReadInputDataBit(DHT11_DATA_GPIO_PORT, DHT11_DATA_PIN) == 0)
        {
            timeout++;
            if (timeout > 10000) // é—¨æ§›å€¼ï¼Œé˜²æ­¢ç¡¬ä»¶æŸåæ—¶æ­»å¾ªçŽ¯
            {
                return 0xFF; // è¿”å›žé”™è¯¯æ ‡å¿—
            }
        }
        
        // å»¶æ—¶ 40å¾®ç§’ åŒºåˆ†ä¿¡å·æ˜¯ 0 è¿˜æ˜¯ 1
        Delay_US_dht11(40);
        
        // å¦‚æžœ 40us åŽä¾ç„¶æ˜¯é«˜ç”µå¹³ï¼Œè¯´æ˜Žè¿™ä¸€ä½æ˜¯æ•°æ® "1"
        if (LL_GPIO_IsInputPinSet(DHT11_DATA_GPIO_PORT, DHT11_DATA_PIN) == 1)
        {
            // ------------------ é¢„é˜²å¡æ­»ç‚¹ 2 ------------------
            // æ•°æ®æ˜¯ 1ï¼Œéœ€è¦ç­‰å¾…å¼•è„šå˜å›žä½Žç”µå¹³ï¼Œæ‰èƒ½å¼€å§‹ä¸‹ä¸€ä½çš„æŽ¥æ”¶
            timeout = 0;
            while (LL_GPIO_IsInputPinSet(DHT11_DATA_GPIO_PORT, DHT11_DATA_PIN) == 1)
            {
                timeout++;
                if (timeout > 10000) 
                {
                    return 0xFF; // è¿”å›žé”™è¯¯æ ‡å¿—
                }
            }
            
            dat |= (uint8_t)(0x01 << (7 - i)); // å†™å…¥ 1
        }
        else
        {
            // 40us åŽå˜å›žäº†ä½Žç”µå¹³ï¼Œè¯´æ˜Žè¿™ä¸€ä½æ˜¯æ•°æ® "0"
            //ï¼ˆæ­¤æ—¶å¼•è„šå·²ç»æ˜¯ä½Žç”µå¹³äº†ï¼Œæ— éœ€ç­‰å¾…ï¼Œç›´æŽ¥æ¸…é›¶å¯¹åº”ä½å³å¯ï¼‰
            dat &= (uint8_t)~(0x01 << (7 - i)); // å†™å…¥ 0
        }
    }
    
    return dat;
}



uint8_t dht11_read_temp_humidity_value(void)
{
    uint8_t dht11_read_flag;
	
	dht11_read_flag = DHT11_ReadData(&gpro_t.dht11_humidity_value,&gpro_t.dht11_temperature_value);
    if(dht11_read_flag==0) 
		return dht11_read_flag;
    else 
        return 0xff;
	
}
 

/**
*@breif :
*@note:
*@param:
*@return:
*
*/
void Update_Dht11_Totencent_Value(void)
{

    uint8_t dht11_read_flag;
	dht11_read_flag = DHT11_ReadData(&gpro_t.dht11_humidity_value,&gpro_t.dht11_temperature_value);
    if(dht11_read_flag==0){ 
	    MqttData_Publis_ReadTempHum(gpro_t.dht11_temperature_value, gpro_t.dht11_humidity_value);

    }
   

	
    

}


