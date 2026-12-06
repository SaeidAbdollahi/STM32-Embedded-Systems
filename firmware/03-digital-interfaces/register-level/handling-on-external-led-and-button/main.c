#include "stm32f103xx.h"

void delay()
{
	for(uint32_t i=0; i< 5000000; i++);
}


int main(){
	
	GPIOHandle_TypeDef GpioBtn;
	
	GPIO_PeriClockControl(GPIOA, ENABLE);
	
	GpioBtn.pGPIOx =GPIOA;
	GpioBtn.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_0;
	GpioBtn.GPIO_PinConfig.GPIO_Mode = GPIOMode_Input;
	GpioBtn.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_IPUPD;
	GpioBtn.GPIO_PinConfig.GPIO_PuPdControl = GPIO_IPD;
	
	GPIO_Init(&GpioBtn);
	
	GpioBtn.GPIO_PinConfig.GPIO_Pin = GPIO_Pin_8;
	GpioBtn.GPIO_PinConfig.GPIO_Mode = GPIOMode_Output_2MHz;
	GpioBtn.GPIO_PinConfig.GPIO_Cnf = GPIOCnf_Out_PP;
	GpioBtn.GPIO_PinConfig.GPIO_PuPdControl = GPIO_NO_PUPD;
	
	GPIO_Init(&GpioBtn);
	
	while(1)
	{
		if(GPIO_ReadFromInputPin(GPIOA, GPIO_Pin_0))
			{
				delay();
				GPIO_ToggleOutputPin(GPIOA, GPIO_Pin_8);
			}
	}
	
	return 0;
}

