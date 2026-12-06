#include "stm32f103xx.h"

void delay()
{
	for(uint32_t i=0; i< 500000; i++);
}


int main(){
	
	GPIOHandle_TypeDef GpioLed;
	
	GpioLed.pGPIOx =GPIOA;
	GpioLed.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_0;
	GpioLed.GPIO_PinConfig.GPIO_Mode = GPIOMode_Output_2MHz;
	GpioLed.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_Out_OD;
	GpioLed.GPIO_PinConfig.GPIO_PuPdControl = GPIO_NO_PUPD;
	
	GPIO_PeriClockControl(GPIOA, ENABLE);
	
	GPIO_Init(&GpioLed);
	
	while(1)
	{
		GPIO_ToggleOutputPin(GPIOA, GPIO_Pin_0);
		delay();
	}
	
	return 0;
}

