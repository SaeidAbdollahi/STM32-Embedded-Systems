#include "stm32f103xx.h"
#include <string.h>

char msg[1024] = "USART Tx testing...\n\r";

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
	USART1Handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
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
	
	RCC->CFGR = 0x01;
	
	GPIO_ButtonInit();
	
	USART1_GPIOInit();
	
	USART1_Init();
	
	USART_PeripheralControl(USART1, ENABLE);
	
	while(1){
		
		while(!GPIO_ReadFromInputPin(GPIOA,GPIO_Pin_0));
		
		Delay(200);
		
		USART_SendData(&USART1Handle, (uint8_t *)msg, strlen(msg));
	}
	
	return 0;
}



