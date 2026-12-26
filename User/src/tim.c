#include "tim.h"

// TIM1 初始化配置
//ULTRASONIC PWM  25KHZ 
void TIM1_Configuration(void)
{
  LL_TIM_InitTypeDef TIM_InitStruct = {0};
  LL_TIM_OC_InitTypeDef TIM_OC_InitStruct = {0};

  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_TIM1);

  // Overflow time = ((Auto-reload 2559 + 1) * (Prescaler 0 + 1)) / 64000000 = 40 μs, frequency= 25 kHz
  LL_TIM_StructInit(&TIM_InitStruct);
  TIM_InitStruct.Prescaler = 0;
  TIM_InitStruct.Autoreload = 2559; // TIM_ARR
  TIM_InitStruct.CounterMode = LL_TIM_COUNTERMODE_UP;
  TIM_InitStruct.ClockDivision = 0;
  TIM_InitStruct.RepetitionCounter = 0;
  LL_TIM_Init(TIM1, &TIM_InitStruct);

  LL_TIM_OC_StructInit(&TIM_OC_InitStruct);
  TIM_OC_InitStruct.OCMode = LL_TIM_OCMODE_PWM1;
  TIM_OC_InitStruct.OCState = LL_TIM_OCSTATE_ENABLE;
  TIM_OC_InitStruct.CompareValue = 0; // TIM_CCR, Duty = TIM_CCR/(TIM_ARR+1)
  TIM_OC_InitStruct.OCPolarity = LL_TIM_OCPOLARITY_LOW;
  TIM_OC_InitStruct.OCIdleState = LL_TIM_OCIDLESTATE_LOW;
  LL_TIM_OC_Init(TIM1,LL_TIM_CHANNEL_CH1, &TIM_OC_InitStruct);

  /* 开启通道 1 并触发更新事件加载寄存器，初始先关闭计数器 */
  LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH1);

  LL_TIM_EnableCounter(TIM1);
  LL_TIM_EnableAllOutputs(TIM1);
}

// TIM3 初始化配置
// FAN PWM IS 25KHZ 
void TIM3_Configuration(void)
{
  LL_TIM_InitTypeDef TIM_InitStruct = {0};
  LL_TIM_OC_InitTypeDef TIM_OC_InitStruct = {0};

  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM3);

  // Overflow time = ((Auto-reload 2559 + 1) * (Prescaler 0 + 1)) / 64000000 = 40 μs, frequency= 25 kHz
  LL_TIM_StructInit(&TIM_InitStruct);
  TIM_InitStruct.Prescaler = 0;
  TIM_InitStruct.Autoreload = 2559; // TIM_ARR
  TIM_InitStruct.CounterMode = LL_TIM_COUNTERMODE_UP;
  TIM_InitStruct.ClockDivision = 0;
  LL_TIM_Init(TIM3, &TIM_InitStruct);

  LL_TIM_OC_StructInit(&TIM_OC_InitStruct);
  TIM_OC_InitStruct.OCMode = LL_TIM_OCMODE_PWM1;
  TIM_OC_InitStruct.OCState = LL_TIM_OCSTATE_ENABLE;
  TIM_OC_InitStruct.CompareValue = 0; // TIM_CCR, Duty = TIM_CCR/(TIM_ARR+1)
  TIM_OC_InitStruct.OCPolarity = LL_TIM_OCPOLARITY_LOW;
  TIM_OC_InitStruct.OCIdleState = LL_TIM_OCIDLESTATE_LOW;
  LL_TIM_OC_Init(TIM3,LL_TIM_CHANNEL_CH1, &TIM_OC_InitStruct);
  
  /* 开启通道 1 并触发更新事件加载寄存器，初始先关闭计数器 */
  LL_TIM_CC_EnableChannel(TIM3, LL_TIM_CHANNEL_CH1);

  LL_TIM_EnableCounter(TIM3);
  LL_TIM_EnableAllOutputs(TIM3);
}

// TIM6 初始化配置
// GENERAL TIMER 10ms
void TIM6_Configuration(void)
{
  LL_TIM_InitTypeDef TIM_InitStruct = {0};

  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM6);

  // Overflow time = ((Auto-reload 9999 + 1) * (Prescaler 63 + 1)) / 64000000 = 10 ms, frequency= 100 Hz
  LL_TIM_StructInit(&TIM_InitStruct);
  TIM_InitStruct.Prescaler = 63;
  TIM_InitStruct.Autoreload = 9999; // TIM_ARR
  LL_TIM_Init(TIM6, &TIM_InitStruct);

  LL_TIM_EnableIT_UPDATE(TIM6);
  LL_TIM_EnableCounter(TIM6);
}

// TIM14 初始化配置
// BUZZER PWM 4KHz
void TIM14_Configuration(void)
{
  LL_TIM_InitTypeDef TIM_InitStruct = {0};
  LL_TIM_OC_InitTypeDef TIM_OC_InitStruct = {0};

  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_TIM14);

  // Overflow time = ((Auto-reload 15999 + 1) * (Prescaler 0 + 1)) / 64000000 = 250 μs, frequency= 4 kHz
  LL_TIM_StructInit(&TIM_InitStruct);
  TIM_InitStruct.Prescaler = 0;
  TIM_InitStruct.Autoreload = 15999; // TIM_ARR
  TIM_InitStruct.ClockDivision = 0;
  LL_TIM_Init(TIM14, &TIM_InitStruct);

  LL_TIM_OC_StructInit(&TIM_OC_InitStruct);
  TIM_OC_InitStruct.OCMode = LL_TIM_OCMODE_PWM1;
  TIM_OC_InitStruct.OCState = LL_TIM_OCSTATE_ENABLE;
  TIM_OC_InitStruct.CompareValue = 0; // TIM_CCR, Duty = TIM_CCR/(TIM_ARR+1)
  TIM_OC_InitStruct.OCPolarity = LL_TIM_OCPOLARITY_LOW;
  TIM_OC_InitStruct.OCIdleState = LL_TIM_OCIDLESTATE_LOW;
  LL_TIM_OC_Init(TIM14,LL_TIM_CHANNEL_CH1, &TIM_OC_InitStruct);

  LL_TIM_EnableCounter(TIM14);
  LL_TIM_EnableAllOutputs(TIM14);
}

