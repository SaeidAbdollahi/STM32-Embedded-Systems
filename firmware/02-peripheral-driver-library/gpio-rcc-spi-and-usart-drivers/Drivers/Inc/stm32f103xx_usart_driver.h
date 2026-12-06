#ifndef INC_STM32F103XX_USART_DRIVER_H_
#define INC_STM32F103XX_USART_DRIVER_H_

#include "stm32f103xx.h"

/*
 * Configuration structure for USARTx peripheral
 */
typedef struct
{
	uint8_t  USART_Mode;
	uint32_t USART_Baud;
	uint8_t  USART_NoOfStopBits;
	uint8_t  USART_WordLength;
	uint8_t  USART_ParityControl;
	uint8_t  USART_HWFlowControl;
}USARTConfig_TypeDef;


/*
 * Handle structure for USARTx peripheral
 */
typedef struct
{
	USART_TypeDef        *pUSARTx;
	USARTConfig_TypeDef   USART_Config;
	uint8_t 						 *pTxBuffer;
	uint8_t 						 *pRxBuffer;
	uint32_t 							TxLen;
	uint32_t							RxLen;
	uint8_t							  TxBusyState;
	uint8_t							  RxBusyState;
}USARTHandle_TypeDef;



/*
 *@USART_Mode
 *Possible options for USART_Mode
 */
#define USART_MODE_ONLY_TX 	0
#define USART_MODE_ONLY_RX 	1
#define USART_MODE_TXRX   	2

/*
 *@USART_Baud
 *Possible options for USART_Baud
 */
#define USART_STD_BAUD_2400					2400
#define USART_STD_BAUD_9600					9600
#define USART_STD_BAUD_19200 				19200
#define USART_STD_BAUD_57600 			  115200
#define USART_STD_BAUD_115200 			115200
#define USART_STD_BAUD_230400 			230400
#define USART_STD_BAUD_460800 			460800
#define USART_STD_BAUD_921600 			921600
#define USART_STD_BAUD_2M 					2250000
#define SUART_STD_BAUD_4M 					4500000


/*
 *@USART_ParityControl
 *Possible options for USART_ParityControl
 */
#define USART_PARITY_DISABLE   0
#define USART_PARITY_EN_EVEN   1
#define USART_PARITY_EN_ODD    2


/*
 *@USART_WordLength
 *Possible options for USART_WordLength
 */
#define USART_WORDLEN_8BITS  0
#define USART_WORDLEN_9BITS  1


/*
 *@USART_NoOfStopBits
 *Possible options for USART_NoOfStopBits
 */
#define USART_STOPBITS_1     0
#define USART_STOPBITS_0_5   1
#define USART_STOPBITS_2     2
#define USART_STOPBITS_1_5   3


/*
 *@USART_HWFlowControl
 *Possible options for USART_HWFlowControl
 */
#define USART_HW_FLOW_CTRL_NONE    	0
#define USART_HW_FLOW_CTRL_CTS    	1
#define USART_HW_FLOW_CTRL_RTS    	2
#define USART_HW_FLOW_CTRL_CTS_RTS	3


/*
 * USART flags
 */

#define USART_FLAG_TXE 			( 1 << USART_SR_TXE)
#define USART_FLAG_RXNE 		( 1 << USART_SR_RXNE)
#define USART_FLAG_TC 			( 1 << USART_SR_TC)


/*
 * Application states
 */
#define USART_READY      0
#define USART_BUSY_IN_RX 1
#define USART_BUSY_IN_TX 2

#define 	USART_EVENT_TX_CMPLT   0
#define		USART_EVENT_RX_CMPLT   1
#define		USART_EVENT_IDLE       2
#define		USART_EVENT_CTS        3
#define		USART_EVENT_PE         4
#define		USART_ERR_FE           5
#define		USART_ERR_NE    	     6
#define		USART_ERR_ORE    	     7


/*************************************************************************************************************

																		          APIs supported by this driver

***************************************************************************************************************/


/*
 * Peripheral Clock setup
 */
void USART_PeriClockControl(USART_TypeDef *pUSARTx, uint8_t EnOrDi);

/*
 * Init and De-init
 */
void USART_Init(USARTHandle_TypeDef *pUSARTHandle);
void USART_DeInit(USARTHandle_TypeDef *pUSARTHandle);

/*
 * Data Send and Receive
 */
void USART_SendData(USARTHandle_TypeDef *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
void  USART_ReceiveData(USARTHandle_TypeDef *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len);
uint8_t USART_SendDataIT(USARTHandle_TypeDef *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveDataIT(USARTHandle_TypeDef *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void USART_IRQHandling(USARTHandle_TypeDef *pUSARTHandle);

/*
 * Other Peripheral Control APIs
 */
uint8_t USART_GetFlagStatus(USART_TypeDef *pUSARTx, uint8_t StatusFlagName);
void USART_ClearFlag(USART_TypeDef *pUSARTx, uint16_t StatusFlagName);
void USART_PeripheralControl(USART_TypeDef *pUSARTx, uint8_t EnOrDi);
void USART_SetBaudRate(USART_TypeDef *pUSARTx, uint32_t BaudRate);


/*
 * Application Callbacks
 */
void USART_ApplicationEventCallback(USARTHandle_TypeDef *pUSARTHandle,uint8_t ApEv);


#endif /* INC_STM32F103XX_USART_DRIVER_H_ */


