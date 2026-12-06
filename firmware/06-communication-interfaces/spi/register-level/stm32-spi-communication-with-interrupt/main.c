#include "stm32f103xx.h"
#include <string.h>


SPIHandle_TypeDef SPI2Handle;

void Delay (uint32_t Time)
{
    uint32_t i;
    
    i = 0;
    while (Time--) {
        for (i = 0; i < 5000; i++);
    }
}

void SPI2_GPIOInits()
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
	SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_12;
	GPIO_Init(&SPIPins);
	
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

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPI_Config.SPI_BusConfig = SPI_BUS_CONFIG_FULLDUPLEX;
	SPI2Handle.SPI_Config.SPI_ScklSpeed = SPI_SCLK_SPEED_DIV16;
	SPI2Handle.SPI_Config.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPI_Config.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPI_Config.SPI_SSM = SPI_SSM_DI;
	
	SPI_Init(&SPI2Handle);
}


void GPIO_ButtonInit(){
	
	GPIO_PeriClockControl(GPIOA, ENABLE);
	
	GPIOHandle_TypeDef GPIOBtn;
	
	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_0;
	GPIOBtn.GPIO_PinConfig.GPIO_Mode = GPIOMode_Input;
	GPIOBtn.GPIO_PinConfig.GPIO_Cnf =GPIOCnf_IPUPD;
	GPIOBtn.GPIO_PinConfig.GPIO_PuPdControl = GPIO_IPD;
	
	GPIO_Init(&GPIOBtn);
}

void GPIO_LEDInit(){
	
	GPIO_PeriClockControl(GPIOA, ENABLE);
	
	GPIOHandle_TypeDef GPIOLed;
	
	GPIOLed.pGPIOx = GPIOA;
	GPIOLed.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_8;
	GPIOLed.GPIO_PinConfig.GPIO_Mode = GPIOMode_Outout_50MHz;
	GPIOLed.GPIO_PinConfig.GPIO_Cnf =GPIOCnf_Out_PP;
	GPIOLed.GPIO_PinConfig.GPIO_PuPdControl = GPIO_NO_PUPD;
	
	GPIO_Init(&GPIOLed);
}


int main(){
	
	char user_data[] = "I Love ARM Programming!";
	
	GPIO_ButtonInit();
	
	GPIO_LEDInit();
	
	//This function is used to initialize the GPIO pins to behave as SPI2 pins
	SPI2_GPIOInits();
	
	//This function is used to initialized the SPI2 peripheral parameters
	SPI2_Inits();
	
	/*
		The NSS pin is automatically managed by the hardware
		i.e when SPE=1, NSS will be pulled to low and NSS will
		be pulled to low and NSS will be high when SPE=0
	*/
	SPI_SSOEConfig(SPI2, ENABLE);
	
	SPI_IRQInterruptConfig(IRQ_NO_SPI2,ENABLE);
	
	while(1)
	{
	
	//Wait till button is pressed
	while(!GPIO_ReadFromInputPin(GPIOA, GPIO_Pin_0)){};
	//To avoid button de-bouncing related issues	
	Delay(1000);
		
  //Enable the SPI2 peripheral 
	SPI_PeripheralControl(SPI2, ENABLE);
		
	//First send length information
	uint8_t length = strlen(user_data);	
	SPI_SendDataIT(&SPI2Handle, (uint8_t*)&length, 1);
		
	//Send the data
	SPI_SendDataIT(&SPI2Handle, (uint8_t*)user_data, strlen(user_data));
		
	//Let's confirm SPI is not busy
	while(SPI2->SR & (1<<SPI_SR_BSY)){};
				
	//Disable the SPI2 peripheral
	SPI_PeripheralControl(SPI2, DISABLE);	
	
	}
	return 0;
}


void SPI2_IRQHandler(void)
{
	SPI_IRQHandling(&SPI2Handle);
}


void SPI_ApplicationEventCallback(SPIHandle_TypeDef *pSPIHandle,uint8_t AppEv)
{
	if(AppEv == SPI_EVENT_TX_CMPLT){
		
		GPIO_WriteToOutputPin(GPIOA, GPIO_Pin_8, SET);
		
		Delay(10);
		
		GPIO_WriteToOutputPin(GPIOA, GPIO_Pin_8, RESET);
		
		Delay(10);
	}
}

