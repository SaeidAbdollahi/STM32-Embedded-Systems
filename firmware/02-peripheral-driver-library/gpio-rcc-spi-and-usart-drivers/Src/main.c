#include "stm32f103xx.h"
#include <string.h>

//We have 3 different messages that we transmit to arduino
char *msg[3] = {"hihihihihihi123\n\r", "Hello How are you ?\n\r" , "Today is Fruday !\n\r"};

//Reply from arduino will be stored here
char rx_buf[1024] ;

//This flag indicates reception completion
uint8_t rxCmplt = RESET;

uint8_t g_data = 0;

USARTHandle_TypeDef USART1Handle;


void GPIO_ButtonInit(){
	
	GPIO_PeriClockControl(GPIOA, ENABLE);
	
	GPIOHandle_TypeDef GPIOBtn;
	
	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_0;
	GPIOBtn.GPIO_PinConfig.GPIO_Mode = GPIOMode_Input;
	GPIOBtn.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_IPUPD;
	GPIOBtn.GPIO_PinConfig.GPIO_PuPdControl = GPIO_IPU;
	GPIOBtn.GPIO_PinConfig.GPIO_IT_Control = GPIO_NO_IT;
	GPIO_Init(&GPIOBtn);
}


void USART1_Init(){
	
	USART1Handle.pUSARTx = USART1;
	USART1Handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;
	USART1Handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	USART1Handle.USART_Config.USART_Mode = USART_MODE_TXRX;
	USART1Handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
	USART1Handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	USART1Handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	
	USART_Init(&USART1Handle);
}


void USART1_GPIOInit(){
	
	GPIO_PeriClockControl(GPIOA, ENABLE);
	
	GPIOHandle_TypeDef USARTPins;
	
	USARTPins.pGPIOx = GPIOA;
	
	//USART1 TX
	USARTPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_9;
	USARTPins.GPIO_PinConfig.GPIO_Mode = GPIOMode_Outout_50MHz;
	USARTPins.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_AF_PP;
	USARTPins.GPIO_PinConfig.GPIO_PuPdControl = GPIO_NO_PUPD;
	USARTPins.GPIO_PinConfig.GPIO_IT_Control = GPIO_NO_IT;
	GPIO_Init(&USARTPins);
	
  //USART1 RX
	USARTPins.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_10;
	USARTPins.GPIO_PinConfig.GPIO_Mode = GPIOMode_Input;
	USARTPins.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_IPUPD;
	USARTPins.GPIO_PinConfig.GPIO_PuPdControl = GPIO_IPU;
	USARTPins.GPIO_PinConfig.GPIO_IT_Control = GPIO_NO_IT;
	GPIO_Init(&USARTPins);
}


void Delay (uint32_t Time)
{
    uint32_t i;
    
    i = 0;
    while (Time--) {
        for (i = 0; i < 5000; i++);
    }
}


int main(){
	
	//Set the Clock Source (Clock Source = HSE)
	RCC->CFGR = 0x01;
	
	//Message Index
	uint32_t cnt = 0;
	
	//USART GPIO Initialization
	USART1_GPIOInit();
	
	//USART Initialization
	USART1_Init();
	
	//Enable USART Interrupt
	USART_IRQInterruptConfig(IRQ_NO_USART1,ENABLE);
	
	//Enable USART Peripheral
	USART_PeripheralControl(USART1, ENABLE);
	
	while(1){
		
		//Wait till button is pressed
		while(!GPIO_ReadFromInputPin(GPIOA,GPIO_Pin_0));
		
		//To avoid button de-bouncing related issues 200ms of delay
		Delay(200);
		
		// Next message index ; make sure that cnt value doesn't cross 2
		cnt = cnt % 3;
		
		//First lets enable the reception in interrupt mode this code enables the receive interrupt
		while ( USART_ReceiveDataIT(&USART1Handle, (uint8_t *)rx_buf,strlen(msg[cnt])) != USART_READY);
		
		//Send the msg indexed by cnt in blocking mode
    USART_SendData(&USART1Handle,(uint8_t*)msg[cnt],strlen(msg[cnt]));
		
		//Now lets wait until all the bytes are received from the arduino .
    //When all the bytes are received rxCmplt will be SET in application callback
    while(rxCmplt != SET);
		
		//just make sure that last byte should be null otherwise %s fails while printing
    rx_buf[strlen(msg[cnt])+ 1] = '\0';
		
		//Invalidate the flag
    rxCmplt = RESET;
		
		//Move on to next message indexed in msg[]
    cnt ++;
	}
	
	return 0;
}

void USART1_IRQHandler(void)
{
	USART_IRQHandling(&USART1Handle);
}


void USART_ApplicationEventCallback(USARTHandle_TypeDef *pUSARTHandle,uint8_t ApEv)
{
   if(ApEv == USART_EVENT_RX_CMPLT)
   {
			rxCmplt = SET;

   }else if (ApEv == USART_EVENT_TX_CMPLT)
   {
	   ;
   }
}



