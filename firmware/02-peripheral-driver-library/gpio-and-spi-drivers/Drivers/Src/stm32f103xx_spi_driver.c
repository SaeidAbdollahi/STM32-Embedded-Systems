/*
 * stm32f103xx_spi_driver.c
 *
 *  Created on: June 28, 2020
 *      Author: Saeed Abdollahi
 */

#include "stm32f103xx_spi_driver.h"

/*********************************************************************
 * @fn      		  - SPI_PeriClockControl
 *
 * @brief             - This function enables or disables peripheral clock for the given SPIx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 
 void SPI_PeriClockControl(SPI_TypeDef *pSPIx, uint8_t EnorDi)
 {
	 	if(EnorDi == ENABLE)
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_EN();
			} else if(pSPIx == SPI2)
			{
				SPI2_PCLK_EN();
			} else if(pSPIx == SPI3)
			{
				 SPI3_PCLK_EN();
		  }
		}
		else 
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_DI();
			} else if(pSPIx == SPI2)
			{
				SPI2_PCLK_DI();
			} else if(pSPIx == SPI3)
			{
				SPI3_PCLK_DI();
			} 
		}
 }
 
 
 /*********************************************************************
 * @fn      		  - SPI_Init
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
 
void SPI_Init(SPIHandle_TypeDef *pSPIHandle)
{
	
	uint16_t tmpreg = 0;
	
	//Configure the SPI_CR1 Register
	
	/* Configure with SPI disabled; replace only driver-owned fields. */
	tmpreg = pSPIHandle->pSPIx->CR1;
	tmpreg &= ~((1U << SPI_CR1_MSTR) | (7U << SPI_CR1_BR) |
	            (1U << SPI_CR1_DFF) | (1U << SPI_CR1_SSM) |
	            (1U << SPI_CR1_CPOL) | (1U << SPI_CR1_CPHA) |
	            (1U << SPI_CR1_BIDIMODE) | (1U << SPI_CR1_RXONLY));
	
	//1. Configure the Device Mode
	tmpreg |= (pSPIHandle-> SPI_Config.SPI_DeviceMode << SPI_CR1_MSTR);
	
	//2. Configure the Bus Config
	if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_FULLDUPLEX)
	{
		//BIDI MODE Shoulde be Clear
		tmpreg &= ~(0x1<<SPI_CR1_BIDIMODE);
	
	} else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_HALFDUPLEX)
	{
		//BIDI MODE Shoulde be Set
		tmpreg |= (0x1<<SPI_CR1_BIDIMODE);
		
	} else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
		//BIDI MODE Shoulde be Clear
		tmpreg &= ~(0x1<<SPI_CR1_BIDIMODE);
		// RXONLY must be set
		tmpreg |= (0x1<<SPI_CR1_RXONLY);
	}
	
	//3. Configure the SPI Serial Clock Speed (Baud Rate)
	tmpreg |= (pSPIHandle->SPI_Config.SPI_ScklSpeed << SPI_CR1_BR);
	
	//4. Configure the DFF
	tmpreg |= (pSPIHandle->SPI_Config.SPI_DFF << SPI_CR1_DFF);
	
	//5. Configure the SSM
	tmpreg |= (pSPIHandle->SPI_Config.SPI_SSM << SPI_CR1_SSM);
	
	//6. Configure the CPOL
	tmpreg |= (pSPIHandle->SPI_Config.SPI_CPOL << SPI_CR1_CPOL);
	
	//7. Configure the CPHA
	tmpreg |= (pSPIHandle->SPI_Config.SPI_CPHA << SPI_CR1_CPHA);
	
	
	pSPIHandle->pSPIx->CR1 = tmpreg;
}


 /*********************************************************************
 * @fn      		  - SPI_DeInit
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

void SPI_DeInit(SPI_TypeDef *pSPIx)
{
			if(pSPIx == SPI1)
			{
				SPI1_REG_RESET();
			} else if(pSPIx == SPI2)
			{
				SPI2_REG_RESET();
			} else if(pSPIx == SPI3)
			{
				SPI3_REG_RESET();
			} 
}


 /*********************************************************************
 * @fn      		  - SPI_SendData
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

void SPI_SendData(SPI_TypeDef *pSPIx, uint8_t* pTxBuffer, uint32_t Len)
{
	// This is Blocking Call
	while(Len > 0) 
	{
		//1. Wait until TXE is reset
		while( ! (pSPIx->SR & (1<<SPI_SR_TXE) ) ){}
		
			
		//2. Check the DFF bit in CR1
	  if(pSPIx->CR1 & (0x1 << SPI_CR1_DFF))
		{
			//16 BIT DFF
			//1. Load the Data in to the DR
			pSPIx->DR = *((uint16_t*)pTxBuffer);
				
			//2. Decrement the Len
			Len--;
			Len--;
				
			//3. Increment the Buffer Address 
			pTxBuffer += sizeof(uint16_t);
		} 
		else
		{
			// 8 BIT DFF
			//1. Load the Data in to the DR
			pSPIx->DR = (*pTxBuffer);
				
			//2. Decrement the Len
			Len--;
				
			//3. Increment the Buffer Address 
			pTxBuffer++;
		}
	}
}


/*********************************************************************
 * @fn      		  - spi_txe_interrupt_handle
 *
 * @brief             - This function enables or disables peripheral clock for the given SPIx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 
static void spi_txe_interrupt_handle(SPIHandle_TypeDef *pSPIHandle)
{
	// This is Non-Blocking Call
	
		//Check the DFF bit in CR1
	  if(pSPIHandle->pSPIx->CR1 & (0x1 << SPI_CR1_DFF))
		{
			//16 BIT DFF
			//1. Load the Data in to the DR
			pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer);
				
			//2. Decrement the Len
			pSPIHandle->TxLen--;
			pSPIHandle->TxLen--;
				
			//3. Increment the Buffer Address 
			pSPIHandle->pTxBuffer += sizeof(uint16_t);
		} 
		else
		{
			// 8 BIT DFF
			//1. Load the Data in to the DR
			pSPIHandle->pSPIx->DR = *(pSPIHandle->pTxBuffer);
				
			//2. Decrement the Len
			pSPIHandle->TxLen--;
				
			//3. Increment the Buffer Address 
			pSPIHandle->pTxBuffer++;
		}
		
		if(pSPIHandle->TxLen == 0)
		{
			//TxLen is zero , so close the spi transmission and inform the application that TX is over.
			SPI_CloseTransmisson(pSPIHandle);
			
			//Inform the Application
			 SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
		}
}


 /*********************************************************************
 * @fn      		  - SPI_SendDataIT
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

uint8_t SPI_SendDataIT(SPIHandle_TypeDef *pSPIHandle, uint8_t* pTxBuffer, uint32_t Len){

	uint8_t state = pSPIHandle->TxState;
	
	if(state != SPI_BUSY_IN_TX)
	{
		//1 . Save the Tx buffer address and Len information in some global variables
		pSPIHandle->pTxBuffer = pTxBuffer;
		pSPIHandle->TxLen = Len;
		
		//2. Mark the SPI state as busy in transmission so that no other code can take over same SPI
		//  peripheral until transmission is over
		pSPIHandle->TxState = SPI_BUSY_IN_TX;
			
		//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);
	}
	
	return state;
}



 /*********************************************************************
 * @fn      		  - SPI_ReceiveData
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

void SPI_ReceiveData(SPI_TypeDef *pSPIx, uint8_t* pRxBuffer, uint32_t Len)
{
	// This is Blocking Call
	while(Len > 0) 
	{
		//1. Wait until RXNE is reset
		while( ! (pSPIx->SR & (1<<SPI_SR_RXNE) ) ){}
		
	
		//2. Check the DFF bit in CR1
	  if(pSPIx->CR1 & (0x1 << SPI_CR1_DFF))
		{
			//16 BIT DFF
			//1. Load the Data from DR to pRxBuffer
			*((uint16_t*)pRxBuffer) = pSPIx->DR;
				
			//2. Decrement the Len
			Len--;
			Len--;
				
			//3. Increment the Buffer Address 
			pRxBuffer += sizeof(uint16_t);
		} 
		else
		{
			// 8 BIT DFF
			//1. Load the Data from DR to pRxBuffer
			(*pRxBuffer) = pSPIx->DR;
				
			//2. Decrement the Len
			Len--;
				
			//3. Increment the Buffer Address 
			pRxBuffer++;
		}
	}
}


 /*********************************************************************
 * @fn      		  - spi_rxne_interrupt_handle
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

static void spi_rxne_interrupt_handle(SPIHandle_TypeDef *pSPIHandle)
{
			//Check the DFF bit in CR1
	  if(pSPIHandle->pSPIx->CR1 & (0x1 << SPI_CR1_DFF))
		{
			//16 BIT DFF
			//1. Load the Data from DR to pRxBuffer
			*((uint16_t*)pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR;
				
			//2. Decrement the Len
			pSPIHandle->RxLen--;
			pSPIHandle->RxLen--;
			
			//3. Increment the Buffer Address 
			pSPIHandle->pRxBuffer += sizeof(uint16_t);
		} 
		else
		{
			// 8 BIT DFF
			//1. Load the Data from DR to pRxBuffer
			(*pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR;
				
			//2. Decrement the Len
			pSPIHandle->RxLen--;
				
			//3. Increment the Buffer Address 
			pSPIHandle->pRxBuffer++;
		}
		
		
		if(pSPIHandle->RxLen == 0)
		{
			//RxLen is zero , so close the spi reception and inform the application that RX is over.
			SPI_CloseReception(pSPIHandle);
		
			//Inform the Application
			 SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);
		}
}


 /*********************************************************************
 * @fn      		  - SPI_ReceiveDataIT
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

uint8_t SPI_ReceiveDataIT(SPIHandle_TypeDef *pSPIHandle, uint8_t* pRxBuffer, uint32_t Len){
	
	uint8_t state = pSPIHandle->RxState;
	
	if(state != SPI_BUSY_IN_RX)
	{
		//1 . Save the Rx buffer address and Len information in some global variables
		pSPIHandle->pRxBuffer = pRxBuffer;
		pSPIHandle->RxLen = Len;
		
		//2. Mark the SPI state as busy in reception so that no other code can take over same SPI
		//   peripheral until reception is over
		pSPIHandle->RxState = SPI_BUSY_IN_RX;

		//3. Enable the RXNEIE control bit to get interrupt whenever RXNEIE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_RXNEIE );
	}
	
	return state;
}



 /*********************************************************************
 * @fn      		  - spi_ovr_err_interrupt_handle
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

static void spi_ovr_err_interrupt_handle(SPIHandle_TypeDef *pHandle)
{
	//1. Clear the OVR Flag
	 if(pHandle->TxState != SPI_BUSY_IN_TX)
	 {
		 uint8_t temp;
		 
		 temp = pHandle->pSPIx->DR;
		 temp = pHandle->pSPIx->SR;
		 
		 (void) temp;
	 }
	
	//2. Inform the Application
	SPI_ApplicationEventCallback(pHandle,SPI_EVENT_OVR_ERR);
}



 /*********************************************************************
 * @fn      		  - SPI_ClearOVRFlag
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

void SPI_ClearOVRFlag(SPI_TypeDef *pSPIx)
{
	uint8_t temp;
	//Clear the OVR Flag
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	
	(void) temp;
}



 /*********************************************************************
 * @fn      		  - SPI_CloseTransmisson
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

void SPI_CloseTransmisson(SPIHandle_TypeDef *pSPIHandle)
{
	//1. Deactivate the TX Interrupt 
			pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE); 
			//2. Reset TX Buffer and Length
			pSPIHandle->pTxBuffer = NULL; //NULL is defined in stddef.h
			pSPIHandle->TxLen = 0;
			//3. Chabge the state of SPI from SPI_BUSY_IN_TX to SPI_READY
			pSPIHandle->TxState = SPI_READY;
}


 /*********************************************************************
 * @fn      		  - SPI_CloseReception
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

void SPI_CloseReception(SPIHandle_TypeDef *pSPIHandle)
{
	//1. Deactivate the Rx Interrupt 
			pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE); 
			//2. Reset Rx Buffer and Length
			pSPIHandle->pRxBuffer = NULL; //NULL is defined in stddef.h
			pSPIHandle->RxLen = 0;
			//3. Chabge the state of SPI from SPI_BUSY_IN_RX to SPI_READY
			pSPIHandle->RxState = SPI_READY;
}


 /*********************************************************************
 * @fn      		  - SPI_IRQHandling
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

void SPI_IRQHandling(SPIHandle_TypeDef *pHandle)
{
	
	int8_t temp1, temp2;
	
	//Check for TXE
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);
	
	if(temp1 && temp2)
	{
		//Handle TXE
		spi_txe_interrupt_handle(pHandle);
	}
	
	//Check for RXNE
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);
	
	if(temp1 && temp2)
	{
		//Handle RXNE
		spi_rxne_interrupt_handle(pHandle);
	}
	
	//Check for Overrun flag
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);
	
	if(temp1 && temp2)
	{
		//Handle OVR Error
		spi_ovr_err_interrupt_handle(pHandle);
	}
}


 /*********************************************************************
 * @fn      		  - SPI_ApplicationEventCallback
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
__weak void SPI_ApplicationEventCallback(SPIHandle_TypeDef *pSPIHandle, uint8_t AppEv)
{
	//This is a weak implementation, the user application may override this function.
}



 /*********************************************************************
 * @fn      		  - SPI_IRQInterruptConfig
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

void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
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
 * @fn      		  - SPI_IRQPriorityConfig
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

void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	// Find out the IPR Register
		 uint8_t iprx = IRQNumber/4;
		 uint8_t iprx_SECTION = IRQNumber%4;
		 uint8_t shift_amount = (8*iprx_SECTION) + (8 - NO_PR_BITS_IMPLEMENTED);
	
		*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}



 /*********************************************************************
 * @fn      		  - SPI_PeripheralControl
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

void SPI_PeripheralControl(SPI_TypeDef *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR1 |= (0x1 << SPI_CR1_SPE);
	} 
	else
	{
		pSPIx->CR1 &= ~(0x1 << SPI_CR1_SPE);
	}
}



 /*********************************************************************
 * @fn      		  - SPI_SSIConfig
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

void SPI_SSIConfig(SPI_TypeDef *pSPIx, uint8_t EnorDi){
	
		if(EnorDi == ENABLE)
	{
		SPI2->CR1 |= (0x1 << SPI_CR1_SSI);
	} 
	else
	{
		SPI2->CR1 &= ~(0x1 << SPI_CR1_SSI);
	}
}


 /*********************************************************************
 * @fn      		  - SPI_SSOEConfig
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

void SPI_SSOEConfig(SPI_TypeDef *pSPIx, uint8_t EnorDi){

		if(EnorDi == ENABLE)
	{
		SPI2->CR2 |= (0x1 << SPI_CR2_SSOE);
	} 
	else
	{
		SPI2->CR2 &= ~(0x1 << SPI_CR2_SSOE);
	}
}
