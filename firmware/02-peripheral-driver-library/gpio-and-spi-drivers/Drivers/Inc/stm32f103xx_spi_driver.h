#ifndef INC_STM32F103XX_SPI_DRIVER_H_
#define INC_STM32F103XX_SPI_DRIVER_H_

#include "stm32f103xx.h"

/* 
  Configuration Structure for SPIx peripherals
*/

typedef struct
{
  uint16_t SPI_DeviceMode;    /*!< Specifies the SPI operating mode.
                                   This parameter can be a value of @SPI_DeviceMode */
	
	uint16_t SPI_BusConfig;     /*!< Specifies the SPI unidirectional or bidirectional data mode.
                                   This parameter can be a value of @SPI_BusConfig */
	
	uint16_t SPI_ScklSpeed;     /*!< Specifies the Baud Rate prescaler value which will be
                                   used to configure the transmit and receive SCK clock.
                                   This parameter can be a value of @SPI_ScklSpeed.
                                   @note The communication clock is derived from the master
                                   clock. The slave clock does not need to be set. */

  uint16_t SPI_DFF;           /*!< Specifies the SPI data size.
                                   This parameter can be a value of @SPI_DFF */

  uint16_t SPI_CPOL;          /*!< Specifies the serial clock steady state.
                                    This parameter can be a value of @SPI_CPOL */

  uint16_t SPI_CPHA;          /*!< Specifies the clock active edge for the bit capture.
                                    This parameter can be a value of @SPI_CPHA */

  uint16_t SPI_SSM;           /*!< Specifies whether the NSS signal is managed by
                                    hardware (NSS pin) or by software using the SSI bit.
                                    This parameter can be a value of @ref SPI_Slave_Select_management */
}SPIConfig_TypeDef;


/* 
  Handle Structure for SPIx peripherals
*/

typedef struct
{
	SPI_TypeDef *pSPIx;                     /* !< This holds the base address of the SPIx(x:0, 1, 2) pheripheral>*/
	SPIConfig_TypeDef SPI_Config; 			    /* !< This holds SPIx configuration settings >*/
	
	uint8_t 		*pTxBuffer; 								/* !< To store the app. Tx buffer address > */
	uint8_t 		*pRxBuffer;									/* !< To store the app. Rx buffer address > */
	uint32_t 		TxLen;											/* !< To store Tx len > */
	uint32_t 		RxLen;											/* !< To store Tx len > */
	uint8_t 		TxState;										/* !< To store Tx state > */
	uint8_t 		RxState;										/* !< To store Rx state > */

}SPIHandle_TypeDef;


/*
  SPI Application States
 */
#define SPI_READY 				   	0
#define SPI_BUSY_IN_RX 				1
#define SPI_BUSY_IN_TX 				2

/*
  Possible SPI Application Events
 */
#define SPI_EVENT_TX_CMPLT   1
#define SPI_EVENT_RX_CMPLT   2
#define SPI_EVENT_OVR_ERR    3
#define SPI_EVENT_CRC_ERR    4

/*
  @SPI_DeviceMode
*/

#define SPI_DEVICE_MODE_SLAVE       0
#define SPI_DEVICE_MODE_MASTER      1

/*
  @SPI_BusConfig
*/

#define SPI_BUS_CONFIG_FULLDUPLEX          1
#define SPI_BUS_CONFIG_HALFDUPLEX          2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY      3

/*
  @SPI_ScklSpeed
*/

#define  SPI_SCLK_SPEED_DIV2         0
#define  SPI_SCLK_SPEED_DIV4         1
#define  SPI_SCLK_SPEED_DIV8         2
#define  SPI_SCLK_SPEED_DIV16        3
#define  SPI_SCLK_SPEED_DIV32        4
#define  SPI_SCLK_SPEED_DIV64        5
#define  SPI_SCLK_SPEED_DIV128       6
#define  SPI_SCLK_SPEED_DIV256       7

/*
  @SPI_DFF
*/

#define SPI_DFF_8BITS   0
#define SPI_DFF_16BITS  1

/*
  @SPI_CPOL
*/

#define SPI_CPOL_LOW   0
#define SPI_CPOL_HIGH  1

/*
  @SPI_CPHA
*/

#define SPI_CPHA_LOW   0
#define SPI_CPHA_HIGH  1

/*
  @SPI_SSM
*/

#define SPI_SSM_DI  0
#define SPI_SSM_EN  1



/*************************************************************************************************************

																		          APIs supported by this driver

***************************************************************************************************************/

/*
	Pheripheral Clock Setup
*/
void SPI_PeriClockControl(SPI_TypeDef *pSPIx, uint8_t EnorDi);


/*
	Init and De-Init
*/
void SPI_Init(SPIHandle_TypeDef *pSPIHandle);
void SPI_DeInit(SPI_TypeDef *pSPIx);


/*
	Data Send and Receive
*/
void SPI_SendData(SPI_TypeDef *pSPIx, uint8_t* pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_TypeDef *pSPIx, uint8_t* pRxBuffer, uint32_t Len);

uint8_t SPI_SendDataIT(SPIHandle_TypeDef *pSPIHandle, uint8_t* pTxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPIHandle_TypeDef *pSPIHandle, uint8_t* pRxBuffer, uint32_t Len);


/*
	IRQ Configuration and ISR Handling
*/

void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void SPI_IRQHandling(SPIHandle_TypeDef *pHandle);


/*
	Other Pheripheral Control APIs
*/

void SPI_PeripheralControl(SPI_TypeDef *pSPIx, uint8_t EnorDi);
void SPI_SSIConfig(SPI_TypeDef *pSPIx, uint8_t EnorDi);
void SPI_SSOEConfig(SPI_TypeDef *pSPIx, uint8_t EnorDi);

void SPI_ClearOVRFlag(SPI_TypeDef *pSPIx);
void SPI_CloseTransmisson(SPIHandle_TypeDef *pSPIHandle);
void SPI_CloseReception(SPIHandle_TypeDef *pSPIHandle);

/*
 * Application callback
 */
void SPI_ApplicationEventCallback(SPIHandle_TypeDef *pSPIHandle, uint8_t AppEv);


#endif /* INC_STM32F103XX_SPI_DRIVER_H_ */


