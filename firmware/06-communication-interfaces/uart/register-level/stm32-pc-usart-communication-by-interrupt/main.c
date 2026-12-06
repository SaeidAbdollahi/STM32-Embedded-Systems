#include "stm32f103xx.h"
#include <string.h>

//USART Tx Buffer
char tx_buf[1024] ;

//USART Rx Buffer
char rx_buf[1024] ;

//Receive Character
uint8_t ch;

//Counter
uint32_t cnt;

USARTHandle_TypeDef USART1Handle;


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
	
	cnt = 0;
	
	//USART GPIO Initialization
	USART1_GPIOInit();
	
	//USART Initialization
	USART1_Init();
	
	//Enable USART Interrupt
	USART_IRQInterruptConfig(IRQ_NO_USART1,ENABLE);
	
	//Enable USART Peripheral
	USART_PeripheralControl(USART1, ENABLE);
	
	
	while(1){
		//Enable USART Receive Interrupt                           
		while(USART_ReceiveDataIT(&USART1Handle, &ch, 1) != USART_READY);  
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
		 if(ch == 0x0D){ // Enter Pressed
			   USART_SendData(&USART1Handle,(uint8_t*)"Received Message: ",strlen("Received Message: "));
				 USART_SendData(&USART1Handle,(uint8_t*)rx_buf,strlen(rx_buf));
			   USART_SendData(&USART1Handle,(uint8_t*)"\n\n",2);
			   memset(rx_buf, 0, sizeof(rx_buf));
			   cnt = 0; 
		 }
		 else {
			rx_buf[cnt] = ch;
			cnt++;
		 }
   }else if (ApEv == USART_EVENT_TX_CMPLT)
   {
	   ;
   }
}



