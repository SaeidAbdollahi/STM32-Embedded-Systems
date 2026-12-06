#ifndef INC_STM32F103XX_GPIO_DRIVER_H_
#define INC_STM32F103XX_GPIO_DRIVER_H_

#include "stm32f103xx.h"


/* 
    This is a Configuration Structure for a GPIO Pin
*/

typedef struct
{
  uint8_t GPIO_Pin;             /*!< Specifies the GPIO pins to be configured. 
                                     This parameter can be any value of @GPIO_PINS >*/

  uint8_t GPIO_Mode;            /*!< Specifies the GPIO Mode for the selected pins.
                                      This parameter can be a value of @GPIO_PIN_MODES >*/
	
	uint8_t GPIO_Cnf;   					/*!< Specifies the GPIO Configuration for the selected pins.
                                      This parameter can be a value of @GPIO_PIN_CNF > */
	
	uint8_t GPIO_IT_Control;			/*!< Specifies the Interrupt Mode for the selected pins.
                                      This parameter can be a value of @GPIO_IT_Control >*/
	
	uint8_t GPIO_PuPdControl;		  /*!< Specifies the Pull-Up Pull-Down Mode for the selected pins.
                                      This parameter can be a value of @GPIO_PuPdControl >*/

}GPIOPinConfig_TypeDef;


/* 
  This is a Handle Structure for GPIO a Pin  
*/

typedef struct
{
	GPIO_TypeDef *pGPIOx;                       /* !< This holds the base address of the GPIO port to which the pin blongs >*/
	GPIOPinConfig_TypeDef GPIO_PinConfig; 			/* !< This holds GPIO pin configuration settings >*/

}GPIOHandle_TypeDef;


/*
  @GPIO_PIN_MODES
	GPIO Pin Possible Modes
*/

#define GPIOMode_Input                  0
#define GPIOMode_Output_10MHz           1
#define GPIOMode_Output_2MHz            2
#define GPIOMode_Outout_50MHz           3


/*
	@GPIO_PIN_CNF
	GPIO Pin Possible Configuration
*/
	// In input mode (MODE[1:0]=00):
#define  GPIOCnf_AIN                    0
#define  GPIOCnf_IN_FLOATING            1
#define  GPIOCnf_IPUPD                  2               
 
 // In output mode (MODE[1:0] > 00):
#define	 GPIOCnf_Out_PP                 0
#define  GPIOCnf_Out_OD                 1
#define  GPIOCnf_AF_PP                  2
#define  GPIOCnf_AF_OD                  3


/*
	@GPIO_PuPdControl
	GPIO Pin Pull-Up and Pull-Down Configuration
*/

#define GPIO_IPD                        0
#define GPIO_IPU                        1
#define GPIO_NO_PUPD                    2


/*
	@GPIO_IT_Control
	EXTI Configuration
*/

#define GPIO_IT_FT                 			0
#define GPIO_IT_RT                  		1
#define GPIO_IT_RFT                 		2
#define GPIO_NO_IT                  		3


/* 
	@GPIO_PINS
	GPIO_pins_define 
*/

#define GPIO_Pin_0                 0
#define GPIO_Pin_1                 1
#define GPIO_Pin_2                 2
#define GPIO_Pin_3                 3
#define GPIO_Pin_4                 4
#define GPIO_Pin_5                 5
#define GPIO_Pin_6                 6
#define GPIO_Pin_7                 7
#define GPIO_Pin_8                 8
#define GPIO_Pin_9                 9
#define GPIO_Pin_10                10
#define GPIO_Pin_11                11
#define GPIO_Pin_12                12
#define GPIO_Pin_13                13
#define GPIO_Pin_14                14
#define GPIO_Pin_15                15



/*************************************************************************************************************

																		          APIs supported by this driver

***************************************************************************************************************/


/*
	Peripheral Clock Setup
*/

void GPIO_PeriClockControl(GPIO_TypeDef *pGPIOx, uint8_t EnorDi);

/*
	Init and De-init
*/
	
void GPIO_Init(GPIOHandle_TypeDef *pGPIOHandle);
void GPIO_DeInit(GPIO_TypeDef *pGPIOx);

/*
	Data read and write
*/

uint8_t GPIO_ReadFromInputPin(GPIO_TypeDef *pGPIOx, uint8_t GPIO_Pin);
uint16_t GPIO_ReadFromInputPort(GPIO_TypeDef *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_TypeDef *pGPIOx, uint8_t GPIO_Pin, uint8_t PinVal);
void GPIO_WriteToOutputPort(GPIO_TypeDef *pGPIOx, uint16_t PortVal);
void GPIO_ToggleOutputPin(GPIO_TypeDef *pGPIOx, uint8_t GPIO_Pin);

/* 
		IRQ Configuration and ISR Handling
*/

void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void GPIO_IRQHandling(uint16_t GPIO_Pin);


#endif /* INC_STM32F103XX_GPIO_DRIVER_H_ */



