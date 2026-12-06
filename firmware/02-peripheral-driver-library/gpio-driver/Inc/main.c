#include "stm32f103xx.h"

void Delay (uint32_t Time)
{
    uint32_t i;
    
    i = 0;
    while (Time--) {
        for (i = 0; i < 5000; i++);
    }
}


int main(){
	
	
	// This is LED GPIO Configuration
	GPIOHandle_TypeDef GpioLED;
	
	GpioLED.pGPIOx = GPIOA;
	
	GpioLED.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_0;
	GpioLED.GPIO_PinConfig.GPIO_Mode = GPIOMode_Output_2MHz;
	GpioLED.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_Out_PP;
	GpioLED.GPIO_PinConfig.GPIO_PuPdControl = GPIO_NO_PUPD;
	GpioLED.GPIO_PinConfig.GPIO_IT_Control = GPIO_NO_IT;
	
	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_Init(&GpioLED);
	
	
	// This is Button GPIO Configuration
	GPIOHandle_TypeDef GpioBtn;
	
	GpioBtn.pGPIOx = GPIOB;
	
	GpioBtn.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_5;
	GpioBtn.GPIO_PinConfig.GPIO_Mode = GPIOMode_Input;
	GpioBtn.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_IPUPD;
	GpioBtn.GPIO_PinConfig.GPIO_PuPdControl = GPIO_IPU;
	GpioBtn.GPIO_PinConfig.GPIO_IT_Control = GPIO_IT_FT;
	
	GPIO_PeriClockControl(GPIOB, ENABLE);
	GPIO_Init(&GpioBtn);
	
	// IRQ Configuration
	GPIO_IRQInterruptConfig(IRQ_NO_EXTI9_5, ENABLE);
	GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5, NVIC_IRQ_PRI15);
	
	
	while(1)
	{
		
	}
	
	return 0;
}


void EXTI9_5_IRQHandler(){
	
	Delay(200);
	GPIO_ToggleOutputPin(GPIOA, GPIO_Pin_0);
	
	// handle the interrupt
	GPIO_IRQHandling(GPIO_Pin_5);
}


