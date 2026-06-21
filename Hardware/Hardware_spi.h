#ifndef __Hardware_SPI_H
#define __Hardware_SPI_H
#include "Hardware.h"



/*Function***********************************************************************************/
void            spi_initializes(void);
void            SPI2_send_data(void);
void            SPI2_Configuration(void);
void            data_analysis(void);
unsigned char   SPI2_writeread_byte(int TxData);
void            spi2_gpio_configuration(void);
void            DMA1_CH5_SPI2_Enable(unsigned short int CNDTR);
void            DMA1_CH4_SPI2_Enable(unsigned short int CNDTR);
void            spi_DMA_Config_TX(DMA_Channel_TypeDef* DMA_CHx,unsigned int cpar,unsigned int cmar,unsigned short int cndtr);
void            spi_DMA_Config_RX(DMA_Channel_TypeDef* DMA_CHx,unsigned int cpar,unsigned int cmar,unsigned short int cndtr);


#endif




