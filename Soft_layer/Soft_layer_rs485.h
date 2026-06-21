#ifndef __SOFT_LAYER_RS485_H
#define __SOFT_LAYER_RS485_H
#include "Hardware.h"



extern unsigned char rs485_send_02_buffer[13];
extern unsigned char rs485_send_04_buffer[71];
extern unsigned char rs485_send_05_buffer[7];
extern unsigned char rs485_03_buffer[24];


void rs485_send_02(void);
void rs485_send_04(void);
void rs485_send_05(void); 
void rs485_receive_data_handler(void);



#endif



