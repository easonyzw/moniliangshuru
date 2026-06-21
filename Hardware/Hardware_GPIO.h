#ifndef _Hardware_GPIO_H
#define _Hardware_GPIO_H

#include "Hardware.h"
#include "stm32f0xx.h"





/* BUS GPIO Pin*/
#define BUS_input   PBout(2)
#define BUS_output  PBout(1)

/***********************************    Function    **************************************/
/* GPIO initializes */
void GPIO_initializes(void);
/* LED */
void GPIO_LED_Configuration(void);
/* Input pin */
void GPIO_GP8301_Configuration(void);
/* BUS */
void GPIO_BUS_Configuration(void);
/* USART */
void GPIO_usart1_Configuration(void);

void timer2_set_duty(unsigned short duty1,unsigned short duty2,unsigned short duty3,unsigned short duty4);

void timer3_set_duty(unsigned short duty1,unsigned short duty2,unsigned short duty3,unsigned short duty4);


#endif

