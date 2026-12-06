/*
 * stm32f103xx_usart_driver.c
 *
 *  Created on: December 7, 2020
 *      Author: Saeed Abdollahi
 */

#include "stm32f103xx_usart_driver.h"


/*********************************************************************
 * @fn      		  - USART_PeriClockControl
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_PeriClockControl(USART_TypeDef *pUSARTx, uint8_t EnorDi)
 {
		 	if(EnorDi == ENABLE)
		{
			if(pUSARTx == USART1)
			{
				USART1_PCLK_EN();
			} else if(pUSARTx == USART2)
			{
				USART2_PCLK_EN();
			} else if(pUSARTx == USART3)
			{
				 USART3_PCLK_EN();
		  }else if(pUSARTx == UART4)
			{
				 UART4_PCLK_EN();
		  }else if(pUSARTx == UART5)
			{
				 UART5_PCLK_EN();
		  }
		}
		else 
		{
			if(pUSARTx == USART1)
			{
				USART1_PCLK_DI();
			} else if(pUSARTx == USART2)
			{
				USART2_PCLK_DI();
			} else if(pUSARTx == USART3)
			{
				USART3_PCLK_DI();
			} else if(pUSARTx == UART4)
			{
				UART4_PCLK_DI();
			} else if(pUSARTx == UART5)
			{
				UART5_PCLK_DI();
			} 
		}
 }
 
 
 /*********************************************************************
 * @fn      		  - USART_Init
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_Init(USARTHandle_TypeDef *pUSARTHandle)
 {
		//Temporary variable
		uint32_t tempreg=0;

/******************************** Configuration of CR1******************************************/

	//Enable the Clock for given USART peripheral
	 USART_PeriClockControl(pUSARTHandle->pUSARTx, ENABLE);

	//Enable USART Tx and Rx engines according to the USART_Mode configuration item
	if ( pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_RX)
	{
		//Enable the Receiver bit field 
		tempreg|= (1 << USART_CR1_RE);
	}else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_TX)
	{
		//Enable the Transmitter bit field 
		tempreg |= ( 1 << USART_CR1_TE );

	}else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_TXRX)
	{
		//Enable the both Transmitter and Receiver bit fields 
		tempreg |= ( ( 1 << USART_CR1_TE) | ( 1 << USART_CR1_RE) );
	}

    //Configure the Word length configuration item 
	tempreg |= pUSARTHandle->USART_Config.USART_WordLength << USART_CR1_M ;


    //Configuration of parity control bit fields
	if ( pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN)
	{
		//Eenale the parity control 
		tempreg |= ( 1 << USART_CR1_PCE);

		//Enable EVEN parity 
		//Not required because by default EVEN parity will be selected once you enable the parity control 

	}else if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD )
	{
		//Enable the parity control 
	    tempreg |= ( 1 << USART_CR1_PCE);

	    //Enable ODD parity 
	    tempreg |= ( 1 << USART_CR1_PS);

	}

   //Program the CR1 register 
	pUSARTHandle->pUSARTx->CR1 = tempreg;

/******************************** Configuration of CR2******************************************/

	tempreg=0;

	//Configure the number of stop bits inserted during USART frame transmission 
	tempreg |= pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP;

	//Program the CR2 register 
	pUSARTHandle->pUSARTx->CR2 = tempreg;

/******************************** Configuration of CR3******************************************/

	tempreg=0;
	
	//Configuration of USART hardware flow control 
	if ( pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS)
	{
		//Enable CTS flow control 
		tempreg |= ( 1 << USART_CR3_CTSE);


	}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_RTS)
	{
		//Enable RTS flow control 
		tempreg |= ( 1 << USART_CR3_RTSE);

	}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
	{
		//Enable both CTS and RTS Flow control 
		tempreg |= ( 1 << USART_CR3_CTSE);
		tempreg |= ( 1 << USART_CR3_RTSE);
	}


	pUSARTHandle->pUSARTx->CR3 = tempreg;

	// Configuration of BRR(Baudrate register)
	USART_SetBaudRate(pUSARTHandle->pUSARTx, pUSARTHandle->USART_Config.USART_Baud);
 }

 
 /*********************************************************************
 * @fn      		  - USART_DeInit
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_DeInit(USARTHandle_TypeDef *pUSARTHandle)
 {
		if(pUSARTHandle->pUSARTx == USART1)
		{
			USART1_REG_RESET();
		} else if(pUSARTHandle->pUSARTx == USART2)
		{
			USART2_REG_RESET();
		} else if(pUSARTHandle->pUSARTx == USART3)
		{
			USART3_REG_RESET();
		} else if(pUSARTHandle->pUSARTx == UART4)
		{
			UART4_REG_RESET();
		} else if(pUSARTHandle->pUSARTx == UART5)
		{
			UART5_REG_RESET();
		} 
 }
 
 
 /*********************************************************************
 * @fn      		  - USART_SetBaudRate
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              -  Resolve all the TODOs

 */
void USART_SetBaudRate(USART_TypeDef *pUSARTx, uint32_t BaudRate)
{

	//Variable to hold the APB clock
	uint32_t PCLKx;

	uint32_t usartdiv;

	//variables to hold Mantissa and Fraction values
	uint32_t M_part,F_part;

  uint32_t tempreg=0;

  //Get the value of APB bus clock in to the variable PCLKx
  if(pUSARTx == USART1)
  {
	   //USART1 is hanging on APB2 bus
	   PCLKx = RCC_GetPCLK2Value();
  }else
  {
	   PCLKx = RCC_GetPCLK1Value();
  }

//Check for OVER8 configuration bit (OVR8 bit not exists is STM32F103 Microcontroller)
//  if(pUSARTx->CR1 & (1 << TODO))
//  {
//	   //OVER8 = 1 , over sampling by 8
//	   usartdiv = ((25 * PCLKx) / (2 *BaudRate));
//  }else
//  {
//	   //over sampling by 16
//	   TODO
//  }
	
	//over sampling by 16
	usartdiv = ((25 * PCLKx) / (4 *BaudRate));

  //Calculate the Mantissa part
  M_part = usartdiv/100;

  //Place the Mantissa part in appropriate bit position . refer USART_BRR
  tempreg |= M_part << 4;

  //Extract the fraction part
  F_part = (usartdiv - (M_part * 100));

//Calculate the final fractional (OVR8 bit not exists is STM32F103 Microcontroller)
//  if(pUSARTx->CR1 & ( 1 << USART_CR1_OVER8))
//   {
//	  //OVER8 = 1 , over sampling by 8
//	  F_part = ((( F_part * TODO)+ 50) / 100)& ((uint8_t)0x07);

//   }else
//  {
//	   //over sampling by 16
//	   F_part = ((( F_part * TODO)+ 50) / 100) & ((uint8_t)0x0F);

//   }

	F_part = ((( F_part * 16)+ 50) / 100) & ((uint8_t)0x0F);

  //Place the fractional part in appropriate bit position . refer USART_BRR
  tempreg |= F_part;

  //copy the value of tempreg in to BRR register
  pUSARTx->BRR = tempreg;
}
 
 
 /*********************************************************************
 * @fn      		  - USART_SendData
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_SendData(USARTHandle_TypeDef *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len)
 {
		uint16_t *pdata;
	 
   //Loop over until "Len" number of bytes are transferred
		for(uint32_t i = 0 ; i < Len; i++)
		{
			//Wait until TXE flag is set in the SR
			while(! (pUSARTHandle->pUSARTx->SR & USART_FLAG_TXE) );

      //Check the USART_WordLength item for 9BIT or 8BIT in a frame
			if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
			{
				//if 9BIT, load the DR with 2bytes masking the bits other than first 9 bits 
				pdata = (uint16_t*) pTxBuffer;
				pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t)0x01FF);
			
				//check for USART_ParityControl
				if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
				{
					//No parity is used in this transfer. so, 9bits of user data will be sent
					//Increment pTxBuffer twice 
					pTxBuffer++;
					pTxBuffer++;
				}
				else
				{
					//Parity bit is used in this transfer . so , 8bits of user data will be sent
					//The 9th bit will be replaced by parity bit by the hardware
					pTxBuffer++;
				}
			}
			else
			{
				//This is 8bit data transfer 
				pUSARTHandle->pUSARTx->DR = (*pTxBuffer  & (uint8_t)0xFF);
			
				//Increment the buffer address
				pTxBuffer++;
			}
		}

		//Wait till TC flag is set in the SR
		while( ! (pUSARTHandle->pUSARTx->SR & USART_FLAG_TC) );
 }

 
 /*********************************************************************
 * @fn      		  - USART_ReceiveData
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void  USART_ReceiveData(USARTHandle_TypeDef *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len)
 {
   //Loop over until "Len" number of bytes are transferred
	for(uint32_t i = 0 ; i < Len; i++)
	{
		//Wait until RXNE flag is set in the SR
		while(! (pUSARTHandle->pUSARTx->SR & USART_FLAG_RXNE) );

		//Check the USART_WordLength to decide whether we are going to receive 9bit of data in a frame or 8 bit
		if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
			//We are going to receive 9bit data in a frame

			//check are we using USART_ParityControl control or not
			if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				//No parity is used. so, all 9bits will be of user data

				//read only first 9 bits. so, mask the DR with 0x01FF
				*((uint16_t*) pRxBuffer) = (pUSARTHandle->pUSARTx->DR  & (uint16_t)0x01FF);

				//Now increment the pRxBuffer two times
				pRxBuffer++;
				pRxBuffer++;
			}
			else
			{
				//Parity is used, so, 8bits will be of user data and 1 bit is parity
				 *pRxBuffer = (pUSARTHandle->pUSARTx->DR  & (uint8_t)0xFF);
				 
				//Increment the pRxBuffer
				 pRxBuffer++;
			}
	}
	else
	{
		//We are going to receive 8bit data in a frame

		//check are we using USART_ParityControl control or not
		if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
		{
			//No parity is used , so all 8bits will be of user data

			//read 8 bits from DR
			*pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->DR  & (uint8_t)0xFF);
		}
		else
		{
			//Parity is used, so , 7 bits will be of user data and 1 bit is parity

			//read only 7 bits , hence mask the DR with 0X7F
			*pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->DR  & (uint8_t)0x7F);
		}

		//Increment the pRxBuffer
		pRxBuffer++;
	 }
 }
}

 
 /*********************************************************************
 * @fn      		  - USART_SendDataIT
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 uint8_t USART_SendDataIT(USARTHandle_TypeDef *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len)
 {
  	uint8_t txstate = pUSARTHandle->TxBusyState;

	if(txstate != USART_BUSY_IN_TX)
	{
		pUSARTHandle->TxLen = Len;
		pUSARTHandle->pTxBuffer = pTxBuffer;
		pUSARTHandle->TxBusyState = USART_BUSY_IN_TX;

		//Enable interrupt for TXE
		pUSARTHandle->pUSARTx->CR1 |= (1<<USART_CR1_TXEIE);
		
		//Enable interrupt for TC 
		pUSARTHandle->pUSARTx->CR1 |= (1<<USART_CR1_TCIE);		
		
	}

	return txstate;
 }

 
 /*********************************************************************
 * @fn      		  - USART_ReceiveDataIT
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 uint8_t USART_ReceiveDataIT(USARTHandle_TypeDef *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len)
 {
 	uint8_t rxstate = pUSARTHandle->RxBusyState;

	if(rxstate != USART_BUSY_IN_RX)
	{
		pUSARTHandle->RxLen = Len;
		pUSARTHandle->pRxBuffer = pRxBuffer;
		pUSARTHandle->RxBusyState = USART_BUSY_IN_RX;

		//Enable interrupt for RXNE
		pUSARTHandle->pUSARTx->CR1 |= (1<<USART_CR1_RXNEIE);
	}
	return rxstate;
 }
 

 /*********************************************************************
 * @fn      		  - USART_IRQInterruptConfig
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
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
 * @fn      		  - USART_IRQPriorityConfig
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	// Find out the IPR Register
		 uint8_t iprx = IRQNumber/4;
		 uint8_t iprx_SECTION = IRQNumber%4;
		 uint8_t shift_amount = (8*iprx_SECTION) + (8 - NO_PR_BITS_IMPLEMENTED);
	
		*(NVIC_PR_BASE_ADDR + iprx) |= (IRQPriority << shift_amount);
}

 
 /*********************************************************************
 * @fn      		  - USART_IRQHandling
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_IRQHandling(USARTHandle_TypeDef *pUSARTHandle)
 {
 uint32_t temp1 , temp2, temp3;
 uint16_t *pdata;

/*************************Check for TC flag ********************************************/

  //Check the state of TC bit in the SR
	temp1 = pUSARTHandle->pUSARTx->SR & ( 1 << USART_SR_TC);
	
	 //Check the state of TCEIE bit 
	temp2 = pUSARTHandle->pUSARTx->SR & ( 1 << USART_CR1_TCIE);

	if(temp1 && temp2 )
	{
		//This interrupt is because of TC
		
		//Close transmission and call application callback if TxLen is zero
		if ( pUSARTHandle->TxBusyState == USART_BUSY_IN_TX)
		{
			//Check the TxLen . If it is zero then close the data transmission
			if(! pUSARTHandle->TxLen )
			{
				//Clear the TC flag
				pUSARTHandle->pUSARTx->SR &= ~( 1 << USART_SR_TC);
				
				//Clear the TCIE control bit
				pUSARTHandle->pUSARTx->CR1 &= ~( 1 << USART_CR1_TCIE);
				
				//Reset the application state
				pUSARTHandle->TxBusyState = USART_READY;
				
				//Reset Buffer address to NULL
				pUSARTHandle->pTxBuffer = NULL;
				
				//Reset the length to zero
				pUSARTHandle->TxLen = 0;
				
				//Call the applicaton call back with event USART_EVENT_TX_CMPLT
				USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_TX_CMPLT);
			}
		}
	}

/*************************Check for TXE flag ********************************************/

	//Check the state of TXE bit in the SR
	temp1 = pUSARTHandle->pUSARTx->SR & ( 1 << USART_SR_TXE);
	
	//Check the state of TXEIE bit in CR1
	temp2 = pUSARTHandle->pUSARTx->SR & ( 1 << USART_CR1_TXEIE);


	if(temp1 && temp2 )
	{
		//This interrupt is because of TXE
		
		if(pUSARTHandle->TxBusyState == USART_BUSY_IN_TX)
		{
			//Keep sending data until Txlen reaches to zero
			if(pUSARTHandle->TxLen > 0)
			{
				//Check the USART_WordLength item for 9BIT or 8BIT in a frame
				if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
				{
					//If 9BIT , load the DR with 2bytes masking the bits other than first 9 bits
					pdata = (uint16_t*) pUSARTHandle->pTxBuffer;
					
					//Loading only first 9 bits , so we have to mask with the value 0x01FF
					pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t)0x01FF);

					//Check for USART_ParityControl
					if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
					{
						//No parity is used in this transfer , so, 9bits of user data will be sent
						//Implement the code to increment pTxBuffer twice
						pUSARTHandle->pTxBuffer++;
						pUSARTHandle->pTxBuffer++;
						
						//Decrement the length
						pUSARTHandle->TxLen--;
						pUSARTHandle->TxLen--;
					}
					else
					{
						//Parity bit is used in this transfer . so , 8bits of user data will be sent
						//The 9th bit will be replaced by parity bit by the hardware
						pUSARTHandle->pTxBuffer++;
						
						//Decrement the length
						pUSARTHandle->TxLen--;
					}
				}
				else
				{
					//This is 8bit data transfer
					pUSARTHandle->pUSARTx->DR = (*pUSARTHandle->pTxBuffer  & (uint8_t)0xFF);

					//Increment the buffer address
					pUSARTHandle->pTxBuffer++;
					
					//Decrement the length
					pUSARTHandle->TxLen--;
				}
				
			}
			if (pUSARTHandle->TxLen == 0 )
			{
				//TxLen is zero 
				//Clear the TXEIE bit (disable interrupt for TXE flag )
				pUSARTHandle->pUSARTx->CR1 &= ~( 1 << USART_CR1_TXEIE);
			}
		}
	}
	
/*************************Check for RXNE flag ********************************************/

	temp1 = pUSARTHandle->pUSARTx->SR & ( 1 << USART_SR_RXNE);
	temp2 = pUSARTHandle->pUSARTx->CR1 & ( 1 << USART_CR1_RXNEIE);


	if(temp1 && temp2 )
	{
		//This interrupt is because of rxne
		if(pUSARTHandle->RxBusyState == USART_BUSY_IN_RX)
		{
			if(pUSARTHandle->RxLen > 0)
			{
				//Check the USART_WordLength to decide whether we are going to receive 9bit of data in a frame or 8 bit
				if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
				{
					//We are going to receive 9bit data in a frame

					//Now, check are we using USART_ParityControl control or not
					if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
					{
						//No parity is used. so, all 9bits will be of user data

						//Read only first 9 bits so mask the DR with 0x01FF
						*((uint16_t*) pUSARTHandle->pRxBuffer) = (pUSARTHandle->pUSARTx->DR  & (uint16_t)0x01FF);

						//Now increment the pRxBuffer two times
						pUSARTHandle->pRxBuffer++;
						pUSARTHandle->pRxBuffer++;
						
						//Decrement the length
						pUSARTHandle->RxLen--;
						pUSARTHandle->RxLen--;
					}
					else
					{
						//Parity is used. so, 8bits will be of user data and 1 bit is parity
						 *pUSARTHandle->pRxBuffer = (pUSARTHandle->pUSARTx->DR  & (uint8_t)0xFF);
						 
						 //Now increment the pRxBuffer
						 pUSARTHandle->pRxBuffer++;
						 
						 //Decrement the length
						 pUSARTHandle->RxLen--;
					}
				}
				else
				{
					//We are going to receive 8bit data in a frame

					//Now, check are we using USART_ParityControl control or not
					if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
					{
						//No parity is used , so all 8bits will be of user data

						//Read 8 bits from DR
						 *pUSARTHandle->pRxBuffer = (uint8_t) (pUSARTHandle->pUSARTx->DR  & (uint8_t)0xFF);
					}

					else
					{
						//Parity is used, so , 7 bits will be of user data and 1 bit is parity

						//Read only 7 bits , hence mask the DR with 0X7F
						 *pUSARTHandle->pRxBuffer = (uint8_t) (pUSARTHandle->pUSARTx->DR  & (uint8_t)0x7F);

					}

					//Now , increment the pRxBuffer
					pUSARTHandle->pRxBuffer++;
					
					//Decrement the length
					pUSARTHandle->RxLen--;
				}		
					
					
			}//if of >0

			if(! pUSARTHandle->RxLen)
			{
				//disable the rxne
				pUSARTHandle->pUSARTx->CR1 &= ~( 1 << USART_CR1_RXNEIE );
				pUSARTHandle->RxBusyState = USART_READY;
				USART_ApplicationEventCallback(pUSARTHandle,USART_EVENT_RX_CMPLT);
			}
		}
	}
	
	
/*************************Check for CTS flag ********************************************/
//Note : CTS feature is not applicable for UART4 and UART5

	//Check the status of CTS bit in the SR
	temp1 = pUSARTHandle->pUSARTx->SR & ( 1 << USART_SR_CTS);
	
	//Check the state of CTSE bit in CR1
	temp2 = pUSARTHandle->pUSARTx->CR3 & ( 1 << USART_CR3_CTSE);
	
	//Check the state of CTSIE bit in CR3 (This bit is not available for UART4 & UART5.)
	temp3 = pUSARTHandle->pUSARTx->CR3 & ( 1 << USART_CR3_CTSIE);


	if(temp1  && temp2 )
	{
		//Implement the code to clear the CTS flag in SR
		pUSARTHandle->pUSARTx->SR &= ~(1<<USART_SR_CTS);
		
		//This interrupt is because of cts
		USART_ApplicationEventCallback(pUSARTHandle,USART_EVENT_CTS);
	}

/*************************Check for IDLE detection flag ********************************************/

	//Implement the code to check the status of IDLE flag bit in the SR
	temp1 = pUSARTHandle->pUSARTx->SR & ( 1 << USART_SR_IDLE);
	
	//Implement the code to check the state of IDLEIE bit in CR1
	temp2 = pUSARTHandle->pUSARTx->CR3 & ( 1 << USART_CR3_CTSE);


	if(temp1 && temp2)
	{
		//Clear the IDLE flag. Refer to the RM to understand the clear sequence 
		temp1 = pUSARTHandle->pUSARTx->DR;
		
		//This interrupt is because of idle
		USART_ApplicationEventCallback(pUSARTHandle,USART_EVENT_IDLE);
	}

/*************************Check for Overrun detection flag ********************************************/

	//Check the status of ORE flag  in the SR
	temp1 = pUSARTHandle->pUSARTx->SR & USART_SR_ORE;
	
	//Check the status of RXNEIE  bit in the CR1
	temp2 = pUSARTHandle->pUSARTx->CR1 & USART_CR1_RXNEIE;


	if(temp1  && temp2 )
	{
		//Need not to clear the ORE flag here, instead give an api for the application to clear the ORE flag . 
		
		//This interrupt is because of Overrun error 
		USART_ApplicationEventCallback(pUSARTHandle,USART_ERR_ORE);
	}



/*************************Check for Error Flag ********************************************/

//Noise Flag, Overrun error and Framing Error in multibuffer communication
//We dont discuss multibuffer communication in this course. please refer to the RM
//The blow code will get executed in only if multibuffer mode is used. 

	temp2 =  pUSARTHandle->pUSARTx->CR3 & ( 1 << USART_CR3_EIE) ;

	if(temp2 )
	{
		temp1 = pUSARTHandle->pUSARTx->SR;
		if(temp1 & ( 1 << USART_SR_FE))
		{
			/*
				This bit is set by hardware when a de-synchronization, excessive noise or a break character
				is detected. It is cleared by a software sequence (an read to the USART_SR register
				followed by a read to the USART_DR register).
			*/
			USART_ApplicationEventCallback(pUSARTHandle,USART_ERR_FE);
		}

		if(temp1 & ( 1 << USART_SR_NE) )
		{
			/*
				This bit is set by hardware when noise is detected on a received frame. It is cleared by a
				software sequence (an read to the USART_SR register followed by a read to the
				USART_DR register).
			*/
			USART_ApplicationEventCallback(pUSARTHandle,USART_ERR_NE);
		}

		if(temp1 & ( 1 << USART_SR_ORE) )
		{
			USART_ApplicationEventCallback(pUSARTHandle,USART_ERR_ORE);
		}
	}
 }
 
 
 /*********************************************************************
 * @fn      		  - USART_GetFlagStatus
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 uint8_t USART_GetFlagStatus(USART_TypeDef *pUSARTx, uint8_t StatusFlagName)
 {
		if(pUSARTx->SR & StatusFlagName)
    {
    	return SET;
    }

   return RESET;
 }

 
 /*********************************************************************
 * @fn      		  - USART_ClearFlag
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_ClearFlag(USART_TypeDef *pUSARTx, uint16_t StatusFlagName)
 {
		pUSARTx->SR &= ~( StatusFlagName);
 }

 
 /*********************************************************************
 * @fn      		  - USART_PeripheralControl
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 void USART_PeripheralControl(USART_TypeDef *pUSARTx, uint8_t EnOrDi)
 {
		if(EnOrDi == ENABLE)
		{
			pUSARTx->CR1 |= (1 << 13);
		}
		else
		{
			pUSARTx->CR1 &= ~(1 << 13);
		}
	}


 /*********************************************************************
 * @fn      		  - USART_ApplicationEventCallback
 *
 * @brief             - This function enables or disables peripheral clock for the given USARTx 
 *
 * @param[in]         - base address of the spi peripheral
 * @param[in]         - ENABLE or DISABLE macros
 * @param[in]         -
 *
 * @return            -  none
 *
 * @Note              -  none

 */
 __weak void USART_ApplicationEventCallback(USARTHandle_TypeDef *pUSARTHandle,uint8_t ApEv)
 {
		//This is a weak implementation, the user application may override this function.
 }
 