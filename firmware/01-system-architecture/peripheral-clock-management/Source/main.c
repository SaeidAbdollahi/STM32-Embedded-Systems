#include "stm32f10x.h"

int main()
	{
		
		RCC_TypeDef *pRCC;
		pRCC = RCC;
		
		ADC_TypeDef *pADC;
		pADC = ADC1;
		
		GPIO_TypeDef *pGPIO;
		pGPIO = GPIOA;
		
		
		// First enable the peripheral clock 
		RCC->APB2ENR |=  (1<<2);
		pRCC->APB2ENR |= (1<<9);
		
		// then access the peripheral registers
		pGPIO->ODR = 0x11;
		pADC->CR1 = 0x55;
		
	return 0;
}