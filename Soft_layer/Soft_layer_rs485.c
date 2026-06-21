#include "soft_layer_rs485.h"

#include "Hardware_usart.h"

#include "string.h"
unsigned char rs485_send_02_buffer[13]={0x00,0x02,0x00,0x07,AD_CI8,0x00,0x08,0x00,0x00,0x00,0x00,0x00,0x00};
unsigned char rs485_send_04_buffer[71]={0x00,0x04,0x00,0x40,AD_CI8,
	                                   Analog_input_C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	                                   Analog_input_C,0x00,0x00,0x01,0x00,0x00,0x00,0x00,
	                                   Analog_input_C,0x00,0x00,0x02,0x00,0x00,0x00,0x00,
                                     Analog_input_C,0x00,0x00,0x03,0x00,0x00,0x00,0x00,
                                     Analog_input_C,0x00,0x00,0x04,0x00,0x00,0x00,0x00,
	                                   Analog_input_C,0x00,0x00,0x05,0x00,0x00,0x00,0x00,
	                                   Analog_input_C,0x00,0x00,0x06,0x00,0x00,0x00,0x00,
                                     Analog_input_C,0x00,0x00,0x07,0x00,0x00,0x00,0x00,0x00,0x00};

                                     
unsigned char rs485_send_05_buffer[7]={0x00,0x05,0x00,0x00,0x00,0x00,0x00};



/******************************************************************
 * @brief  02
 * @input  none
 * @return  none
******************************************************************/

void rs485_send_02(void)
{
  unsigned short temp;
  
	temp=crc16(rs485_send_02_buffer,11);
	
	rs485_send_02_buffer[11]=((temp&0xFF00)>>8);
	rs485_send_02_buffer[12]=(unsigned char)(temp&0x00FF);

	usart1_send_data(rs485_send_02_buffer,13);
  
}

/******************************************************************
 * @brief  04
 * @input  none
 * @return  none
******************************************************************/

void rs485_send_04(void)
{
  unsigned short temp;
  

	temp=crc16(rs485_send_04_buffer,69);

	rs485_send_04_buffer[69]=((temp&0xFF00)>>8);
	rs485_send_04_buffer[70]=(unsigned char)(temp&0x00FF);

	usart1_send_data(rs485_send_04_buffer,71);	
}

/******************************************************************
 * @brief  05
 * @input  none
 * @return  none
******************************************************************/


void rs485_send_05(void)
{
  unsigned short temp;
  
	rs485_send_05_buffer[4]=modbus_management.station_address;
	
  temp=crc16(rs485_send_05_buffer,5);
          
  
	rs485_send_05_buffer[5]=((temp&0xFF00)>>8);
	rs485_send_05_buffer[6]=(unsigned char)(temp&0x00FF);

	usart1_send_data(rs485_send_05_buffer,7);
	
}

/******************************************************************
 * @brief Receiving Data Processing Function   
 * @input  none
 * @return  none
******************************************************************/
void rs485_receive_data_handler(void)
{
  unsigned short temp=0;
  
	if(modbus_management.receiveBuffer[0]==modbus_management.station_address)
	{
		switch(modbus_management.receiveBuffer[1])
		{
			case 0x01:  
			{
        
				if(modbus_management.receiveBuffer[3]==0)
				{
					temp=crc16(modbus_management.receiveBuffer,4);          
          
					if(((temp&0xFF00)>>8)==modbus_management.receiveBuffer[4] && 
						 (unsigned char)(temp&0x00FF)==modbus_management.receiveBuffer[5]) 
					{
						rs485_send_02();
            memset(modbus_management.receiveBuffer,0,sizeof(modbus_management.receiveBuffer));
            DMA_SetCurrDataCounter(DMA1_Channel3,USART1_RECEIVE_BUFFER_SIZE);

					}
				}
				break;
			}

			case 0x03:  
			{
				if(modbus_management.receiveBuffer[3]== 64 && 
					 modbus_management.receiveBuffer[4] == AD_CI8)
				{
          temp=crc16(modbus_management.receiveBuffer,69);
                    
					if(((temp&0xFF00)>>8)==modbus_management.receiveBuffer[69] &&
						 (unsigned char)(temp&0x00FF)==modbus_management.receiveBuffer[70])
          {
            rs485_send_04_buffer[9]=analog_parameter.module_channel_description[0].current_value>>8;
            rs485_send_04_buffer[10]=(unsigned char)analog_parameter.module_channel_description[0].current_value;
            
            rs485_send_04_buffer[17]=analog_parameter.module_channel_description[1].current_value>>8;
            rs485_send_04_buffer[18]=(unsigned char)analog_parameter.module_channel_description[1].current_value;
            
            rs485_send_04_buffer[25]=analog_parameter.module_channel_description[2].current_value>>8;
            rs485_send_04_buffer[26]=(unsigned char)analog_parameter.module_channel_description[2].current_value;
            
            rs485_send_04_buffer[33]=analog_parameter.module_channel_description[3].current_value>>8;
            rs485_send_04_buffer[34]=(unsigned char)analog_parameter.module_channel_description[3].current_value;
            
            
            rs485_send_04_buffer[41]=analog_parameter.module_channel_description[4].current_value>>8;
            rs485_send_04_buffer[42]=(unsigned char)analog_parameter.module_channel_description[4].current_value;
            
            rs485_send_04_buffer[49]=analog_parameter.module_channel_description[5].current_value>>8;
            rs485_send_04_buffer[50]=(unsigned char)analog_parameter.module_channel_description[5].current_value;
            
            
            rs485_send_04_buffer[57]=analog_parameter.module_channel_description[6].current_value>>8;
            rs485_send_04_buffer[58]=(unsigned char)analog_parameter.module_channel_description[6].current_value;
            
            rs485_send_04_buffer[65]=analog_parameter.module_channel_description[7].current_value>>8;
            rs485_send_04_buffer[66]=(unsigned char)analog_parameter.module_channel_description[7].current_value;
                   
						rs485_send_04();
            memset(modbus_management.receiveBuffer,0,sizeof(modbus_management.receiveBuffer));
            DMA_SetCurrDataCounter(DMA1_Channel3,USART1_RECEIVE_BUFFER_SIZE);

					}
				}
				break;
			}
			default:
			{
				break;
			}
		}
    
		modbus_management.receiveBuffer[0]=0;
		modbus_management.receiveBuffer[1]=0;
	}
}

