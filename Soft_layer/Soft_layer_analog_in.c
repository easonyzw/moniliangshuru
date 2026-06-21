#include "soft_layer_analog_in.h"
#include "Hardware_GPIO.h"


sAnalog_parameter analog_parameter;



 
void analog_state_update(void)                          
{
 /*get adc data*/
  SPI2_send_data();
  
  delay_ms(1);
  module_show_status_running();
}

/******************************************************************
 * @brief  LED status of station number waiting
 * @input  none
 * @return  none
******************************************************************/
void module_show_status(void)
{
  if(timer_counter.LED_ms>500)
  {
    LED_all_close();
    timer_counter.LED_ms=0;
  }
  else if(timer_counter.LED_ms>250)
  {    
    LED_all_open();
  }
}

void module_show_status_running(void)
{
  if(modbus_management.data_output!=0)
  {
    return;
  }
  
  if(timer_counter.LED_ms>5200)
  {
    LED_all_close();
    timer_counter.LED_ms=0;
  }
  else if(timer_counter.LED_ms>5000)
  {    
    LED_all_open();
  }
}

void LED_all_open(void)
{
	PBout(3)=0;
  PBout(4)=0;
  PBout(5)=0;
  PBout(6)=0;
  PBout(7)=0;
  PBout(8)=0;
  PBout(9)=0;
  PAout(15)=0;
}


void LED_all_close(void)
{
	PBout(3)=1;
  PBout(4)=1;
  PBout(5)=1;
  PBout(6)=1;
  PBout(7)=1;
  PBout(8)=1;
  PBout(9)=1;
  PAout(15)=1;  
}


