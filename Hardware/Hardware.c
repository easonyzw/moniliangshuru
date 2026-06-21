#include "Hardware.h"

/******************************************************************
 * @brief  hardware init
 * @input 
 * @return 
******************************************************************/
void hardware_init(void)
{
	
  Rcc_Init();
	NVIC_initializes();
  delay_init();
  Timer6_Initializes();
	GPIO_initializes();
  EXTI2_Config();
	RS485_initializes();
  spi_initializes();
//  FLASH_OB_RDPConfig(OB_RDP_Level_1);
//  FLASH_ReadOutProtection(DISABLE);
  
}

