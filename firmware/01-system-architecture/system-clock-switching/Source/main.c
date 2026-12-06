#include "stm32f10x.h"

/* The MCU bu default uses HSI as its clock source, so that means
   SYSCLK by default rauns at 8MHz.Now we will switch the clock
	 source to HSE. */
	 
int main()
{
	RCC_TypeDef* pRCC;
	pRCC = RCC;

	//1. Turn on the HSE oscillator
	pRCC->CR |= (1<<16);
	
	//2. Wait until the HSE becomes stable. Crystal oscilator take
	//   more time than RC oscilator to become stable.
	while(!(pRCC->CR & (1<<17)));
		
	//3. Select HSE as the system clock
	pRCC->CFGR &= ~(0x3<<0); // Clear the first 2 bits
	pRCC->CFGR |= (0x01<<0); // Then change the first 2 bits
	
	return 0;
}