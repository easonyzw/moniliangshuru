#ifndef  __SOFT_LAYER_IO_H
#define  __SOFT_LAYER_IO_H
#include "Hardware.h"


void analog_state_update(void);
void PORT_Address_return(void);
void module_show_status(void);
void LED_all_open(void);
void LED_all_close(void);
void module_show_status_running(void);

typedef enum
{
	type_element_analog_in_voltage=0x01,
	type_element_analog_in_current=0x02,
	type_element_digital_in=0x03,
	type_element_digital_out=0x04,
	type_element_analog_out_voltage=0x05,
	type_element_analog_out_current=0x06,
	type_element_analog_in_rtd  = 0x07,
	type_element_affair=0xEF,
	type_element_nodefine=0xFF,
}eExtention_module_element_type;


typedef struct 
{
  signed short      current_value;             
}sModule_channel_description;

typedef struct 
{        
	unsigned char                       output_num;
	sModule_channel_description         module_channel_description[16];
}sAnalog_parameter;

extern sAnalog_parameter analog_parameter;

#endif 




