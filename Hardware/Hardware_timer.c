#include "Hardware_timer.h"

sTimer_counter  timer_counter;


/*****************************************************************
 * @brief   Timer three initiated   
 * @use     Used for station number reception timing
 * @input   none
 * @return  none
******************************************************************/
void Timer6_Initializes(void)
{
  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure1;
	NVIC_InitTypeDef         NVIC_InitStructure;
  
  
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);
  
  
	TIM_TimeBaseStructure1.TIM_RepetitionCounter=0;
	TIM_TimeBaseStructure1.TIM_Period = 1000; 
	TIM_TimeBaseStructure1.TIM_Prescaler =48; 
	TIM_TimeBaseStructure1.TIM_ClockDivision = TIM_CKD_DIV1; 
	TIM_TimeBaseStructure1.TIM_CounterMode = TIM_CounterMode_Up;  
	
	TIM_TimeBaseInit(TIM6, &TIM_TimeBaseStructure1); 
	
  
  NVIC_InitStructure.NVIC_IRQChannel = TIM6_DAC_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPriority = 0x01;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
  
  
	TIM_ITConfig(TIM6,TIM_IT_Update,ENABLE );
	TIM_Cmd(TIM6,ENABLE);
}
/******************************************************************
 * @brief  timer3 transaction functions
 * @input  none
 * @return  none
******************************************************************/
void TIM6_DAC_IRQHandler(void)  
{
  
  if (TIM_GetITStatus(TIM6, TIM_IT_Update) != RESET) 
  {

    if(timer_counter.LED_ms<0xfff0)
    {
      timer_counter.LED_ms++;
    }
    
    if(timer_counter.bus<0xfff0)
    {
      timer_counter.bus++;
    }
    
    if(timer_counter.filter<0xfff0)
    {
      timer_counter.filter++;
    }
    
  }
  
  TIM_ClearITPendingBit(TIM6, TIM_IT_Update); 
}







