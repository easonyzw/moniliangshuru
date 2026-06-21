#include "Hardware_spi.h"

 unsigned short SPI2_SendBuff[50];
 unsigned short SPI2_RecieveBuff[50];


/******************************************************************
 * @brief  SPI Initializes
 * @input  none
 * @return  none
******************************************************************/
void spi_initializes(void)
{
  spi2_gpio_configuration();
  SPI2_Configuration();
}
/******************************************************************
 * @brief  SPI 2   Configuration
 * @input  none
 * @return  none
******************************************************************/


void spi2_gpio_configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;


  GPIO_PinAFConfig(GPIOB, GPIO_PinSource13, GPIO_AF_0);
  GPIO_PinAFConfig(GPIOB, GPIO_PinSource14, GPIO_AF_0);
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13|GPIO_Pin_14;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_3;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
	/*cs*/
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_3;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  /*CONVERT START*/
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
  
   /*AD reset (out)*/
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
   
}

void SPI2_Configuration(void)
{
  
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1 , ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);
  
  
	 /* SPI2 */
  SPI_InitTypeDef  SPI_InitStructure;

  SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
  SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
  SPI_InitStructure.SPI_DataSize = SPI_DataSize_16b;
  SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
  SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
  SPI_InitStructure.SPI_NSS  = SPI_NSS_Soft;
  SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;
  SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
  SPI_InitStructure.SPI_CRCPolynomial = 7;
  SPI_Init(SPI2, &SPI_InitStructure);

	SPI_CalculateCRC(SPI2,DISABLE);
  SPI_RxFIFOThresholdConfig(SPI2, SPI_RxFIFOThreshold_QF);
	SPI_I2S_DMACmd(SPI2,SPI_I2S_DMAReq_Rx|SPI_I2S_DMAReq_Tx,ENABLE);

	spi_DMA_Config_TX(DMA1_Channel5,(unsigned int)&SPI2->DR,(unsigned int)SPI2_SendBuff,50); 
  spi_DMA_Config_RX(DMA1_Channel4,(unsigned int)&SPI2->DR,(unsigned int)SPI2_RecieveBuff,50);

  SPI_Cmd(SPI2, ENABLE);

}

/******************************************************************
 * @brief  SPI send data 
 * @input  none
 * @return  none
******************************************************************/
void SPI2_send_data(void)
{
  
  /*reset adc chip*/
  GPIO_ResetBits(GPIOC,GPIO_Pin_15);
  delay_us(2);
  GPIO_SetBits(GPIOC,GPIO_Pin_15);
  delay_us(2);
  
  /*start convert*/
  GPIO_SetBits(GPIOC,GPIO_Pin_14);
  delay_us(2);
  GPIO_ResetBits(GPIOC,GPIO_Pin_14);
  delay_us(120);
  
  DMA_Cmd(DMA1_Channel4,DISABLE); 
  DMA_Cmd(DMA1_Channel5, DISABLE);
  
  analog_parameter.module_channel_description[0].current_value=SPI2_RecieveBuff[0];
  analog_parameter.module_channel_description[1].current_value=SPI2_RecieveBuff[1];
  analog_parameter.module_channel_description[2].current_value=SPI2_RecieveBuff[2];
  analog_parameter.module_channel_description[3].current_value=SPI2_RecieveBuff[3];
  analog_parameter.module_channel_description[4].current_value=SPI2_RecieveBuff[4];
  analog_parameter.module_channel_description[5].current_value=SPI2_RecieveBuff[5];
  analog_parameter.module_channel_description[6].current_value=SPI2_RecieveBuff[6];
  analog_parameter.module_channel_description[7].current_value=SPI2_RecieveBuff[7];
  
    
	DMA1_CH4_SPI2_Enable(50);
  
	DMA_ClearFlag(DMA1_FLAG_TC5);


  /*cs*/
  GPIO_ResetBits(GPIOB,GPIO_Pin_12); 
  delay_us(10);
	DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  DMA1_CH5_SPI2_Enable(1);
  delay_us(10);
  GPIO_SetBits(GPIOB,GPIO_Pin_12);
}

unsigned char SPI2_writeread_byte(int TxData)
{
  unsigned char retry=0;

  while((SPI2->SR & SPI_I2S_FLAG_TXE) == (unsigned short int)RESET)
  {
    retry++;
    if(retry>200)return 0;
  }

  SPI_SendData8(SPI2, TxData);
  retry=0;

  while((SPI2->SR & SPI_I2S_FLAG_RXNE) == (unsigned short int)RESET)
  {
    retry++;
    if(retry>200)return 0;
  }

  return SPI_ReceiveData8(SPI2);
}


void DMA_Enable(DMA_Channel_TypeDef*DMA_CHx,unsigned short int CNDTR)
{
    DMA_CHx->CCR&=~(1<<0);      
    DMA_CHx->CNDTR = CNDTR; 
    DMA_CHx->CCR|=1<<0;         
}

void DMA1_CH5_SPI2_Enable(unsigned short int CNDTR)
{
    DMA1_Channel5->CCR&=~(1<<0);       
    DMA1_Channel5->CNDTR = CNDTR;
    DMA1_Channel5->CCR|=1<<0;        
}

void DMA1_CH4_SPI2_Enable(unsigned short int CNDTR)
{
    DMA1_Channel4->CCR&=~(1<<0);    
    DMA1_Channel4->CNDTR = CNDTR;
    DMA1_Channel4->CCR|=1<<0;        
}




/******************************************************************
 * @brief   DMA_Config_TX
 * @input   DMA_CHx :
 *          cpar    :  DMA_PeripheralBaseAddr
 *          cmar    :  DMA_MemoryBaseAddr
 *          cndtr   :  DMA_BufferSize
 * @return  none
******************************************************************/
void spi_DMA_Config_TX(DMA_Channel_TypeDef* DMA_CHx,unsigned int cpar,unsigned int cmar,unsigned short int cndtr)
{
    DMA_InitTypeDef DMA_InitStructure;
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
	
    DMA_InitStructure.DMA_PeripheralBaseAddr = cpar;
    DMA_InitStructure.DMA_MemoryBaseAddr = cmar;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;
    DMA_InitStructure.DMA_BufferSize = cndtr;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable; 
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
    DMA_Init(DMA_CHx, &DMA_InitStructure);
}
/******************************************************************
 * @brief   DMA_Config_RX
 * @input   DMA_CHx :
 *          cpar    :  DMA_PeripheralBaseAddr
 *          cmar    :  DMA_MemoryBaseAddr
 *          cndtr   :  DMA_BufferSize
 * @return  none
******************************************************************/
void spi_DMA_Config_RX(DMA_Channel_TypeDef* DMA_CHx,unsigned int cpar,unsigned int cmar,unsigned short int cndtr)
{
    DMA_InitTypeDef DMA_InitStructure;
	
    DMA_DeInit(DMA_CHx);
    DMA_InitStructure.DMA_PeripheralBaseAddr = cpar;
    DMA_InitStructure.DMA_MemoryBaseAddr = cmar;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
    DMA_InitStructure.DMA_BufferSize = cndtr;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
    DMA_Init(DMA_CHx, &DMA_InitStructure);

    DMA_Cmd(DMA_CHx, ENABLE);
}
