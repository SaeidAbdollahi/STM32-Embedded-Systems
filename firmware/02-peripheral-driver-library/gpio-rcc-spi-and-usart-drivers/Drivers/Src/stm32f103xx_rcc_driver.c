/*
 * stm32f103xx_RCC_driver.c
 *
 *  Created on: December 29, 2020
 *      Author: Saeed Abdollahi
 */

#include "stm32f103xx_rcc_driver.h"


/*********************************************************************
 * @fn      		  - RCC_GetPLLOutputClock
 *
 * @brief             - 
 *
 * @param[in]         - 
 * @param[in]         - 
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */

uint32_t RCC_GetPLLOutputClock(void)
{
	
	/* STM32F103, non-connectivity line; board HSE defaults to 8 MHz. */
#ifndef DRIVER_HSE_HZ
#define DRIVER_HSE_HZ 8000000U
#endif
    uint32_t cfgr = RCC->CFGR;
    uint32_t input = (cfgr & (1U << 16)) ?
        DRIVER_HSE_HZ / ((cfgr & (1U << 17)) ? 2U : 1U) : 4000000U;
    uint32_t code = (cfgr >> 18) & 0xFU;
    return input * ((code >= 14U) ? 16U : code + 2U);
}


/*********************************************************************
 * @fn      		  - RCC_GetPCLK1Value
 *
 * @brief             - 
 *
 * @param[in]         - 
 * @param[in]         - 
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */

uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1, SystemCLK = 0;
	uint8_t clksrc, temp, apb1;
	uint16_t ahbp;
	
	uint16_t AHB_PreScaler[8] = {2, 4, 8, 16, 64, 128, 256, 512};
	uint8_t APB1_PreScaler[8] = {2, 4, 8, 16};
	
	// Read the System Clock Source HSI, HSE, PLL
	clksrc = ((RCC->CFGR >> 2) & 0x3);
	
	if(clksrc == 0)
	{
		SystemCLK = 8000000;
	} 
	else if(clksrc == 1)
	{
		SystemCLK = DRIVER_HSE_HZ;
	} 
	else if(clksrc == 2)
	{
		SystemCLK = RCC_GetPLLOutputClock();
	}
	
	
	// Read the AHB Prescaler
	temp = ((RCC->CFGR >> 4) & 0xF);
	
	if(temp < 8)
	{
		ahbp = 1;
	}
	else{
		ahbp = AHB_PreScaler[temp - 8];
	}
	
	// Read the APB1 Prescaler
	temp = ((RCC->CFGR >> 8) & 0x7);
	
	if(temp < 4)
	{
		apb1 = 1;
	}
	else{
		apb1 = APB1_PreScaler[temp - 4];
	}
	
	pclk1 = (SystemCLK/ahbp)/apb1;
	
	return pclk1;
}


/*********************************************************************
 * @fn      		  - RCC_GetPCLK2Value
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              -

 */
uint32_t RCC_GetPCLK2Value(void)
{
	uint32_t pclk2, SystemCLK = 0;
	uint8_t clksrc, temp, apb2;
	uint16_t ahbp;
	
	uint16_t AHB_PreScaler[8] = {2, 4, 8, 16, 64, 128, 256, 512};
	uint8_t  APB2_PreScaler[8] = {2, 4, 8, 16};
	
	// Read the System Clock Source HSI, HSE, PLL
	clksrc = ((RCC->CFGR >> 2) & 0x3);
	
	if(clksrc == 0)
	{
		SystemCLK = 8000000;
	} 
	else if(clksrc == 1)
	{
		SystemCLK = DRIVER_HSE_HZ;
	} 
	else if(clksrc == 2)
	{
		SystemCLK = RCC_GetPLLOutputClock();
	}
	
	
	// Read the AHB Prescaler
	temp = ((RCC->CFGR >> 4) & 0xF);
	
	if(temp < 8)
	{
		ahbp = 1;
	}
	else{
		ahbp = AHB_PreScaler[temp - 8];
	}
	
	// Read the APB2 Prescaler
	temp = ((RCC->CFGR >> 11) & 0x7);
	
	if(temp < 4)
	{
		apb2 = 1;
	}
	else{
		apb2 = APB2_PreScaler[temp - 4];
	}
	
	pclk2 = (SystemCLK/ahbp)/apb2;
	
	return pclk2;
}
