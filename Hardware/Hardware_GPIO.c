#include "Hardware_GPIO.h"

/******************************************************************
 * @brief   GPIO initializes
 * @input   none
 * @return  none
******************************************************************/
void GPIO_initializes(void)
{
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA | RCC_AHBPeriph_GPIOB | RCC_AHBPeriph_GPIOC | 
	                      RCC_AHBPeriph_GPIOD | RCC_AHBPeriph_GPIOF |  RCC_AHBPeriph_DMA1, ENABLE);

  /* LED */
	GPIO_LED_Configuration();
  /* BUS port Configuiation*/
  GPIO_BUS_Configuration();
}

/******************************************************************
 * @brief   GPIO_LED_Configuration
 * @input   none
 * @return  none
******************************************************************/
void GPIO_LED_Configuration(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_9;                            
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;                      
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;                 
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;                   
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;                 
  GPIO_Init(GPIOB, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  GPIO_SetBits(GPIOB,GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_9);
  GPIO_SetBits(GPIOA,GPIO_Pin_15);
}

/******************************************************************
 * @brief   GPIO_timer2_set_duty
 * @input   duty:0~10000(0~100.00%)
 * @return  none
******************************************************************/
void timer2_set_duty(unsigned short duty1,unsigned short duty2,unsigned short duty3,unsigned short duty4)
{
  uint16_t TimerPeriod = 0;
  uint16_t Channel1Pulse = 0, Channel2Pulse = 0, Channel3Pulse = 0, Channel4Pulse = 0;

  TimerPeriod=(SystemCoreClock / 1000 ) - 1;
  
  Channel1Pulse = (uint16_t) (((uint32_t) duty1 * (TimerPeriod - 1)) / 10000);
  Channel2Pulse = (uint16_t) (((uint32_t) duty2 * (TimerPeriod - 1)) / 10000);
  Channel3Pulse = (uint16_t) (((uint32_t) duty3 * (TimerPeriod - 1)) / 10000);
  Channel4Pulse = (uint16_t) (((uint32_t) duty4 * (TimerPeriod - 1)) / 10000);
  
  TIM2->CCR1=Channel1Pulse;
  TIM2->CCR2=Channel2Pulse;
  TIM2->CCR3=Channel3Pulse;
  TIM2->CCR4=Channel4Pulse;
}
  

/******************************************************************
 * @brief   GPIO_timer3_set_duty
 * @input   duty:0~10000(0~100.00%)
 * @return  none
******************************************************************/
void timer3_set_duty(unsigned short duty1,unsigned short duty2,unsigned short duty3,unsigned short duty4)
{
  uint16_t TimerPeriod = 0;
  uint16_t Channel1Pulse = 0, Channel2Pulse = 0, Channel3Pulse = 0, Channel4Pulse = 0;

  TimerPeriod=(SystemCoreClock / 1000 ) - 1;
  
  Channel1Pulse = (uint16_t) (((uint32_t) duty1 * (TimerPeriod - 1)) / 10000);
  Channel2Pulse = (uint16_t) (((uint32_t) duty2 * (TimerPeriod - 1)) / 10000);
  Channel3Pulse = (uint16_t) (((uint32_t) duty3 * (TimerPeriod - 1)) / 10000);
  Channel4Pulse = (uint16_t) (((uint32_t) duty4 * (TimerPeriod - 1)) / 10000);
  
  TIM3->CCR1=Channel1Pulse;
  TIM3->CCR2=Channel2Pulse;
  TIM3->CCR3=Channel3Pulse;
  TIM3->CCR4=Channel4Pulse;
}

/******************************************************************
 * @brief  IO Port initialization
 * @input  none
 * @return  none
******************************************************************/
void GPIO_GP8301_Configuration(void)
{
  uint16_t TimerPeriod = 0;
  uint16_t Channel1Pulse = 0, Channel2Pulse = 0, Channel3Pulse = 0, Channel4Pulse = 0;
  
  TIM_TimeBaseInitTypeDef   TIM_TimeBaseStructure;
  TIM_OCInitTypeDef         TIM_OCInitStructure;
  GPIO_InitTypeDef          GPIO_InitStructure;

  
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 , ENABLE);
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3 , ENABLE);
  
  
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_6| GPIO_Pin_7;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP ;
  GPIO_Init(GPIOA, &GPIO_InitStructure);
  
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  
  GPIO_PinAFConfig(GPIOA, GPIO_PinSource0, GPIO_AF_2);
  GPIO_PinAFConfig(GPIOA, GPIO_PinSource1, GPIO_AF_2);
  GPIO_PinAFConfig(GPIOA, GPIO_PinSource2, GPIO_AF_2);
  GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_2);
  GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_1);
  GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_1);
  GPIO_PinAFConfig(GPIOB, GPIO_PinSource0, GPIO_AF_1);
  GPIO_PinAFConfig(GPIOB, GPIO_PinSource1, GPIO_AF_1);
  
  
  

  TimerPeriod=(SystemCoreClock / 1000 ) - 1;
  /* Compute the value to be set in ARR regiter to generate signal frequency at 17.57 Khz */
//  /* Compute CCR1 value to generate a duty cycle at 50% for channel 1 and 1N */
  Channel1Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod - 1)) / 10000);
//  /* Compute CCR2 value to generate a duty cycle at 37.5%  for channel 2 and 2N */
  Channel2Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod - 1)) / 10000);
//  /* Compute CCR3 value to generate a duty cycle at 25%  for channel 3 and 3N */
  Channel3Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod - 1)) / 10000);
//  /* Compute CCR4 value to generate a duty cycle at 12.5%  for channel 4 */
  Channel4Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod- 1)) / 10000);
  
  /* Time Base configuration */
  TIM_TimeBaseStructure.TIM_Prescaler = 0;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
  TIM_TimeBaseStructure.TIM_Period = TimerPeriod ;
  TIM_TimeBaseStructure.TIM_ClockDivision = 0;
  TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
  TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);


  TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
  TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
  TIM_OCInitStructure.TIM_Pulse = Channel1Pulse;
  TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low;
  TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
  TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
  TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;
  
  TIM_OC1Init(TIM2, &TIM_OCInitStructure);
  
  TIM_OCInitStructure.TIM_Pulse = Channel2Pulse;
  TIM_OC2Init(TIM2, &TIM_OCInitStructure);

  TIM_OCInitStructure.TIM_Pulse = Channel3Pulse;
  TIM_OC3Init(TIM2, &TIM_OCInitStructure);

  TIM_OCInitStructure.TIM_Pulse = Channel4Pulse;
  TIM_OC4Init(TIM2, &TIM_OCInitStructure);
  

  TIM_Cmd(TIM2, ENABLE);
  
  
  /* Compute the value to be set in ARR regiter to generate signal frequency at 17.57 Khz */
//  /* Compute CCR1 value to generate a duty cycle at 50% for channel 1 and 1N */
  Channel1Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod - 1)) / 10000);
//  /* Compute CCR2 value to generate a duty cycle at 37.5%  for channel 2 and 2N */
  Channel2Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod - 1)) / 10000);
//  /* Compute CCR3 value to generate a duty cycle at 25%  for channel 3 and 3N */
  Channel3Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod - 1)) / 10000);
//  /* Compute CCR4 value to generate a duty cycle at 12.5%  for channel 4 */
  Channel4Pulse = (uint16_t) (((uint32_t) 0 * (TimerPeriod- 1)) / 10000);
  
  /* Time Base configuration */
  TIM_TimeBaseStructure.TIM_Prescaler = 0;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
  TIM_TimeBaseStructure.TIM_Period = TimerPeriod;
  TIM_TimeBaseStructure.TIM_ClockDivision = 0;
  TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
  TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);


  TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
  TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
  TIM_OCInitStructure.TIM_Pulse = Channel1Pulse;
  TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low;
  TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
  TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
  TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;
  
  TIM_OC1Init(TIM3, &TIM_OCInitStructure);
  
  TIM_OCInitStructure.TIM_Pulse = Channel2Pulse;
  TIM_OC2Init(TIM3, &TIM_OCInitStructure);

  TIM_OCInitStructure.TIM_Pulse = Channel3Pulse;
  TIM_OC3Init(TIM3, &TIM_OCInitStructure);

  TIM_OCInitStructure.TIM_Pulse = Channel4Pulse;
  TIM_OC4Init(TIM3, &TIM_OCInitStructure);
  

  TIM_Cmd(TIM3, ENABLE);
  
  
  
  
  
  
  

}
/******************************************************************
 * @brief   BUS output and input
 * @input   none
 * @return  none
******************************************************************/
void GPIO_BUS_Configuration(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;                            
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;                      
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;                                     
  GPIO_InitStructure.GPIO_PuPd =GPIO_PuPd_DOWN ;                 
  GPIO_Init(GPIOB, &GPIO_InitStructure);
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;          
  GPIO_Init(GPIOB, &GPIO_InitStructure);  
}




