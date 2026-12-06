/*
 * stm32f103xx_gpio_driver.c
 *
 *  Created on: June 15, 2020
 *      Author: Saeed Abdollahi
 */


#include "stm32f103xx_gpio_driver.h"


/*********************************************************************
 * @fn      		  - GPIO_PeriClockControl
 *
 * @brief             - This function enables or disables peripheral clock for the given GPIO port
 *
 * @param[in]         - base address of the gpio peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */

void GPIO_PeriClockControl(GPIO_TypeDef *pGPIOx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
		{
			if(pGPIOx == GPIOA)
			{
				GPIOA_PCLK_EN();
			} else if(pGPIOx == GPIOB)
			{
				GPIOB_PCLK_EN();
			} else if(pGPIOx == GPIOC)
			{
				GPIOC_PCLK_EN();
			} else if(pGPIOx == GPIOD)
			{
				GPIOD_PCLK_EN();
			} else if(pGPIOx == GPIOE)
			{
				GPIOE_PCLK_EN();
			}
		} else 
		{
			if(pGPIOx == GPIOA)
			{
				GPIOA_PCLK_DI();
			} else if(pGPIOx == GPIOB)
			{
				GPIOB_PCLK_DI();
			} else if(pGPIOx == GPIOC)
			{
				GPIOC_PCLK_DI();
			} else if(pGPIOx == GPIOD)
			{
				GPIOD_PCLK_DI();
			} else if(pGPIOx == GPIOE)
			{
				GPIOE_PCLK_DI();
			}
		}
	}




/*********************************************************************
 * @fn      		  - GPIO_Init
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


void GPIO_Init(GPIOHandle_TypeDef *pGPIOHandle)
{
	uint8_t currentpin    = pGPIOHandle->GPIO_PinConfig.GPIO_Pin;
	uint8_t currentmode   = pGPIOHandle->GPIO_PinConfig.GPIO_Mode;
	uint8_t currentconfig = pGPIOHandle->GPIO_PinConfig.GPIO_Cnf;
	uint8_t cuurentit     = pGPIOHandle->GPIO_PinConfig.GPIO_IT_Control;
	uint8_t currentpupd   = pGPIOHandle->GPIO_PinConfig.GPIO_PuPdControl;
	
	uint32_t pinmask = 0x00;
	uint32_t tmpreg = 0x00;
	
	/*---------------------------- GPIO CRL Configuration ------------------------*/
		/* Configure the eight low port pins */
		if(pGPIOHandle->GPIO_PinConfig.GPIO_Pin <= GPIO_Pin_7){
			
			uint32_t tmpreg = pGPIOHandle->pGPIOx->CRL;
			
			// Configure the MODE and CNF Bits of gpio pin
			/* Clear the corresponding low control register bits */
			pinmask = ((uint32_t)0x0F) << 4*currentpin;
			tmpreg &= ~pinmask;
			
			/* Write bits in the corresponding bits */
			tmpreg |= ((currentconfig<<2)| currentmode)<<4*currentpin;
			
				pGPIOHandle->pGPIOx->CRL = tmpreg;
		}
		
	/*---------------------------- GPIO CRH Configuration ------------------------*/	
		/* Configure the eight high port pins */
		else 
		{
			currentpin -= 0x08;
			
			tmpreg = pGPIOHandle->pGPIOx->CRH;
			
			// Configure the MODE and CNF Bits of gpio pin
			/* Clear the corresponding high control register bits */
			pinmask = ((uint32_t)0x0F) << 4*currentpin;
			tmpreg &= ~pinmask;
			
			/* Write bits in the corresponding bits */
			tmpreg |= ((currentconfig<<2)| currentmode)<<4*currentpin;
			
				pGPIOHandle->pGPIOx->CRH = tmpreg;
			
			currentpin += 0x08;
		}
	

	if(currentconfig == GPIOCnf_IPUPD){
				
			if(currentpupd == GPIO_IPU)
			{
				/* Set the corresponding ODR bit */
				pGPIOHandle->pGPIOx->BSRR = (0x1)<<currentpin;
			} 
			if(currentpupd == GPIO_IPD)
			{
				/* Reset the corresponding ODR bit */
				pGPIOHandle->pGPIOx->BRR = (0x1)<<currentpin;
			}
	}
	
	
	if(cuurentit != GPIO_NO_IT){
		// Interrupt Mode
		
		if(cuurentit == GPIO_IT_FT){
			
			//1. Configure the FTSR
				EXTI->FTSR |= ((uint32_t)0x1) << currentpin;
			//2. Clear the Corresponding RTST Bit
				EXTI->RTSR &= ~(((uint32_t)0x1) << currentpin);
		
		} else if(cuurentit == GPIO_IT_RT){
			
			//1. Configure the RTST
				EXTI->RTSR |= ((uint32_t)0x1) << currentpin;
			//2. Clear the Corresponding FTSR Bit
				EXTI->FTSR &= ~(((uint32_t)0x1) << currentpin);
		
		} else if(cuurentit == GPIO_IT_RFT){
			
			// Configure both FTSR and RTSR 
				EXTI->FTSR |= ((uint32_t)0x1) << currentpin;
				EXTI->RTSR |= ((uint32_t)0x1) << currentpin;
		}
		
		//2. Configure the GPIO Port Selection in AFIO_EXTICR (SYSCFG_EXTICR in Cortex M4)
			uint8_t temp1 = currentpin/4;
			uint8_t temp2 = currentpin%4;
			
			AFIO_PCLK_EN();
			AFIO->EXTICR[temp1] = (uint8_t)(GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx) << (temp2 * 4));
			
		//3. Enable the EXTI Interrput Delivery using IMR
			EXTI->IMR |= ((uint32_t)0x1) << currentpin;
	}
}


/*********************************************************************
 * @fn      		  - GPIO_DeInit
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

void GPIO_DeInit(GPIO_TypeDef *pGPIOx)
{
		if(pGPIOx == GPIOA)
			{
				GPIOA_REG_RESET();
			} else if(pGPIOx == GPIOB)
			{
				GPIOB_REG_RESET();
			} else if(pGPIOx == GPIOC)
			{
				GPIOC_REG_RESET();;
			} else if(pGPIOx == GPIOD)
			{
				GPIOD_REG_RESET();
			} else if(pGPIOx == GPIOE)
			{
				GPIOE_REG_RESET();
			}
}



/*********************************************************************
 * @fn      		  - GPIO_ReadFromInputPin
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

uint8_t GPIO_ReadFromInputPin(GPIO_TypeDef *pGPIOx, uint8_t GPIO_Pin)
{
	return (uint8_t)((pGPIOx->IDR >>GPIO_Pin) & ((uint16_t)0x1));
}



/*********************************************************************
 * @fn      		  - GPIO_ReadFromInputPort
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

uint16_t GPIO_ReadFromInputPort(GPIO_TypeDef *pGPIOx)
{
	return (uint16_t)(pGPIOx->IDR);
}



/*********************************************************************
 * @fn      		  - GPIO_WriteToOutputPin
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

void GPIO_WriteToOutputPin(GPIO_TypeDef *pGPIOx, uint8_t GPIO_Pin, uint8_t PinVal)
{
	if(PinVal == GPIO_PIN_SET){
		pGPIOx->BSRR = (0x1 << GPIO_Pin);
	} else
	{
		pGPIOx->BRR = (0x1 << GPIO_Pin);
	}
}


/*********************************************************************
 * @fn      		  - GPIO_WriteToOutputPort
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

void GPIO_WriteToOutputPort(GPIO_TypeDef *pGPIOx, uint16_t PortVal)
{
	pGPIOx->ODR = PortVal;
}



/*********************************************************************
 * @fn      		  - GPIO_ToggleOutputPin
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

void GPIO_ToggleOutputPin(GPIO_TypeDef *pGPIOx, uint8_t GPIO_Pin)
{
	pGPIOx->ODR ^= (1<<GPIO_Pin);
}



/*********************************************************************
 * @fn      		  - GPIO_IRQInterruptConfig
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

void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if(EnorDi ==ENABLE){
		
		if(IRQNumber <=31){
			
			// Program ISER0 Register
				*NVIC_ISER0 |= ((0x1) << IRQNumber);
			
		} else if (IRQNumber >31 && IRQNumber<64){
			
			// Program ISER2 Register
				*NVIC_ISER1 |= ((0x1) << (IRQNumber%32));
		
		} else if (IRQNumber >=64 && IRQNumber <96){
			
			// Program ISER3 Register
				*NVIC_ISER2 |= ((0x1) << (IRQNumber%64));
		} 
	} 
	else {
		
		if(IRQNumber <=31){
			
			// Program ICER0 Register
				*NVIC_ICER0 |= ((0x1) << IRQNumber);
			
		} else if (IRQNumber >31 && IRQNumber<64){
			
			// Program ICER2 Register
				*NVIC_ICER1 |= ((0x1) << (IRQNumber%32));
		
		} else if (IRQNumber >=64 && IRQNumber <96){
			
			// Program ICER2 Register
				*NVIC_ICER2 |= ((0x1) << (IRQNumber%64));
		}
	}
}

/*********************************************************************
 * @fn      		  - GPIO_IRQPriorityConfig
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

void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority){
	
	// Find out the IPR Register
		 uint8_t iprx = IRQNumber/4;
		 uint8_t iprx_SECTION = IRQNumber%4;
		 uint8_t shift_amount = (8*iprx_SECTION) + (8 - NO_PR_BITS_IMPLEMENTED);
	
		 uint32_t *p= (uint32_t *) (NVIC_PR_BASE_ADDR + iprx);
	
		*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}


/*********************************************************************
 * @fn      		  - GPIO_IRQHandling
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

void GPIO_IRQHandling(uint16_t GPIO_Pin)
{
	// Clear the EXTI PR Register Corresponding to the Pin Number
	if(EXTI->PR & ((0x1) << GPIO_Pin)){
			
		// Clear
			EXTI->PR |= ((0x1) << GPIO_Pin);
	}
}


