#include "stm32f103xx.h"
#include <string.h>


//Command Codes
#define COMMAND_LED_CTRL			0x50
#define COMMAND_SENSOR_READ   0x51
#define COMMAND_LED_READ      0x52
#define COMMAND_PRINT         0x53
#define COMMAND_ID_READ       0x54

#define LED_ON   1
#define LED_OFF  0

//Arduino Analog Pins
#define ANALOG_PIN0     0
#define ANALOG_PIN1     1
#define ANALOG_PIN2     2
#define ANALOG_PIN3     3
#define ANALOG_PIN4     4

//Arduino LED
#define LED_PIN   9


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
	SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_12;
	GPIO_Init(&SPIPins);
	
  //SCLK	
	SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_13;
	GPIO_Init(&SPIPins);
	
	//MISO	
	SPIPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_14;
	GPIO_Init(&SPIPins);
	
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



int checkAck(uint8_t commandcode){
	
	uint8_t dummy_read;
	uint8_t dummy_write = 0xff;
	uint8_t ackByte;
	
	//Send command
	SPI_SendData(SPI2,&commandcode,1);
	//Do dummy read to clear off the RXNE
	SPI_ReceiveData(SPI2,&dummy_read,1);
	//Send some dummy bits (1 byte) fetch the response from the slave
	SPI_SendData(SPI2,&dummy_write,1);
	//Read the ack byte received
	SPI_ReceiveData(SPI2,&ackByte,1);
	
	return ackByte;
}



int main(){
	
	uint8_t dummy_read;
	uint8_t dummy_write = 0xff;
	uint8_t ackByte;
	
	uint8_t commandcode;
	uint8_t args[2];
	
	uint8_t state = 0;
	
	GPIO_ButtonInit();
	
	//This function is used to initialize the GPIO pins to behave as SPI2 pins
	SPI2_GOIOInits();
	
	//This function is used to initialized the SPI2 peripheral parameters
	SPI2_Inits();
	
	/*
		The NSS pin is automatically managed by the hardware
		i.e when SPE=1, NSS will be pulled to low and NSS will
		be pulled to low and NSS will be high when SPE=0
	*/
	SPI_SSOEConfig(SPI2, ENABLE);

	while(1)
	{
		//Wait till button is pressed
	  while(!GPIO_ReadFromInputPin(GPIOA, GPIO_Pin_0)){};
		//To avoid button de-bouncing related issues	
		Delay(1000);
		
		//Enable the SPI2 peripheral 
		SPI_PeripheralControl(SPI2, ENABLE);	
			
			
		switch(state){
			
			case 0: 
			{
				//1. CMD_LED_CTRL  	<pin no(1)>     <value(1)>

				commandcode = COMMAND_LED_CTRL;
				ackByte = checkAck(commandcode);	
				
				if(ackByte == 0xF5)
					{
						args[0] = LED_PIN;
						args[1] = LED_ON;

						//Send arguments
						SPI_SendData(SPI2,args,2);
						//Do dummy read to clear off the RXNE
						SPI_ReceiveData(SPI2,&dummy_read,2);
					}
				//end of COMMAND_LED_CTRL
					
					break;
			}
				
			case 1:
			{
				//2. CMD_SENOSR_READ   <analog pin number(1) >
				uint8_t analog_read;

				commandcode = COMMAND_SENSOR_READ;
				ackByte = checkAck(commandcode);

				if(ackByte == 0xF5)
					{
						args[0] = ANALOG_PIN0;

						//Send arguments
						SPI_SendData(SPI2,args,1); //sending one byte of
						//Do dummy read to clear off the RXNE
						SPI_ReceiveData(SPI2,&dummy_read,1);

						//Insert some delay so that slave can ready with the data
						Delay(10);

						//Send some dummy bits (1 byte) fetch the response from the slave
						SPI_SendData(SPI2,&dummy_write,1);
						//Receive Response
						SPI_ReceiveData(SPI2,&analog_read,1);
					}

				//end of CMD_SENOSR_READ
					
					break;
			}
			
			case 2:
			{
				//3.  CMD_LED_READ 	 <pin no(1) >	
				uint8_t led_status;

				commandcode = COMMAND_LED_READ;
				ackByte = checkAck(commandcode);

				if(ackByte == 0xF5)
					{
					args[0] = LED_PIN;

					//Send arguments
					SPI_SendData(SPI2,args,1); //sending one byte of
					//Do dummy read to clear off the RXNE
					SPI_ReceiveData(SPI2,&dummy_read,1);
					//Send some dummy bits (1 byte) fetch the response from the slave
					SPI_SendData(SPI2,&dummy_write,1);
					//Receive Response
					SPI_ReceiveData(SPI2,&led_status,1);
				}
						
				//end of CMD_CMD_LED_READ
				
				break;
			}
			
			case 3:
			{
				//4. CMD_PRINT 		<len(2)>  <message(len) >
		
				uint8_t message[] = "Hello World!";	
					
				commandcode = COMMAND_PRINT;
				ackByte = checkAck(commandcode);

				if(ackByte == 0xF5)
					{
						args[0] = strlen((char*)message);

						//Send arguments
						SPI_SendData(SPI2,args,1); //sending length
						//Do dummy read to clear off the RXNE
						SPI_ReceiveData(SPI2,&dummy_read,1);	

						for(int i=0; i<args[0]; i++ ){
							//Send message
							SPI_SendData(SPI2,&message[i],1);
							//Do dummy read to clear off the RXNE
							SPI_ReceiveData(SPI2,&dummy_read,1);
							Delay(10);
						}
					}
					
					//end of CMD_PRINT
					
					break;
			}
			
			case 4:
			{
				//5. CMD_ID_READ
				
				uint8_t id[11];
			
				commandcode = COMMAND_ID_READ;
				ackByte = checkAck(commandcode);

				if(ackByte == 0xF5)
					{
					//Read 10 bytes id from the slave
					for(int  i = 0 ; i < 10 ; i++)
					{
						//Send some dummy byte to fetch the response from the slave
						SPI_SendData(SPI2,&dummy_write,1);
						//Receive message
						SPI_ReceiveData(SPI2,&id[i],1);
						Delay(10);
					}

					id[10] = '\0';
				}	
				
				//end of CMD_ID_READ

					break;
			}
		}
			
		state +=1;
	
		if(state > 4)
			state = 0;
	
		//Let's confirm SPI is not busy
		while(SPI2->SR & (1<<SPI_SR_BSY)){};
			
		//Disable the SPI2 peripheral
		SPI_PeripheralControl(SPI2, DISABLE);
		}
			
	return 0;
}



