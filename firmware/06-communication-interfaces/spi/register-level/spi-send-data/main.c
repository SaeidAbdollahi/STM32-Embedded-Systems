#include "stm32f103xx.h"
#include <string.h>

void Delay (uint32_t Time)
{
    uint32_t i;
    
    i = 0;
    while (Time--) {
        for (i = 0; i < 5000; i++);
    }
}

void SPI2_GOIOInits()
{
/*
 PB12 --> SPI2_NSS, PB13 --> SPI2_SCK, PB14 --> SPI2_MISO, PB15 --> SPI2_MOSI
*/
	GPIO_PeriClockControl(GPIOB, ENABLE);
	
	GPIOHandle_TypeDef SPIPins;
	
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_Mode = GPIOMode_Outout_50MHz;
	SPIPins.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_AF_PP;
	SPIPins.GPIO_PinConfig.GPIO_PuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_IT_Control = GPIO_NO_IT;
	
	//NSS	
	//SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_12;
	//GPIO_Init(&SPIPins);
	
  //SCLK	
	SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_13;
	GPIO_Init(&SPIPins);
	
	//MISO	
	//SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_14;
	//GPIO_Init(&SPIPins);
	
	//MOSI	
	SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_15;
	GPIO_Init(&SPIPins);
}

void SPI2_Inits(){
	
	SPI_PeriClockControl(SPI2, ENABLE);

	SPIHandle_TypeDef SPI2Handle;
	
	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPI_Config.SPI_BusConfig = SPI_BUS_CONFIG_FULLDUPLEX;
	SPI2Handle.SPI_Config.SPI_ScklSpeed = SPI_SCLK_SPEED_DIV8;
	SPI2Handle.SPI_Config.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPI_Config.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPI_Config.SPI_SSM = SPI_SSM_EN;
	
	SPI_Init(&SPI2Handle);
}

int main(){
	
	char user_data[] = "Hello World";
	
	//This function is used to initialize the GPIO pins to behave as SPI2 pins
	SPI2_GOIOInits();
	
	//This function is used to initialized the SPI2 peripheral parameters
	SPI2_Inits();
	
	//This make NSS signal internally high and avoid MODF error
	SPI_SSIConfig(SPI2, ENABLE);
	
	//Enable the SPI2 peripheral 
	SPI_PeripheralControl(SPI2, ENABLE);
	
	//Send the data
	SPI_SendData(SPI2, (uint8_t*)user_data, strlen(user_data));
	
	//Let's confirm SPI is not busy
	while(SPI2->SR & (SPI_SR_BSY)){};
		
	//Disable the SPI2 peripheral
	SPI_PeripheralControl(SPI2, DISABLE);
		
	while(1)
	{
		
	}
	
	return 0;
}
