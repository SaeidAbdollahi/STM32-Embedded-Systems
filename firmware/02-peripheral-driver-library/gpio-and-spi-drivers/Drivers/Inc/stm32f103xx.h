#ifndef INC_STM32F103XX_H_
#define INC_STM32F103XX_H_

#include <stdint.h>
#include <stddef.h>

#define __IO volatile

/**********************************************START: Processor Specific Detail**********************************************/

/*
	ARM Cortex Mx Processor NVIC ISERx register Address
*/

#define NVIC_ISER0									((__IO uint32_t *)0xE000E100)
#define NVIC_ISER1									((__IO uint32_t *)0xE000E104)
#define NVIC_ISER2									((__IO uint32_t *)0xE000E108)
#define NVIC_ISER3									((__IO uint32_t *)0xE000E10C)

/*
	ARM Cortex Mx Processor NVIC ICERx register Address
*/

#define NVIC_ICER0									((__IO uint32_t *)0XE000E180)
#define NVIC_ICER1									((__IO uint32_t *)0XE000E184)
#define NVIC_ICER2									((__IO uint32_t *)0XE000E188)
#define NVIC_ICER3									((__IO uint32_t *)0XE000E18C)


/*
	ARM Cortex Mx Processor NVIC IPRx register Address
*/
#define NVIC_PR_BASE_ADDR						((__IO uint32_t *)0xE000E400)


/*
	ARM Cortex Mx Processor NVIC Number of Priority Bits Implemented in Priority Register
*/
#define NO_PR_BITS_IMPLEMENTED        4


/*
  Base Addresses of Flash and SRAM Memories
*/

#define FLASH_BASEADDR              0x08000000U  /*<explain this macro briefly here>*/
#define SRAM_BASEADDR 							0x20000000U  /*<explain this macro briefly here>*/
#define ROM_BASEADDR								0x1FFFF000U  /*<explain this macro briefly here>*/
#define SRAM												SRAM_BASEADDR  /*<explain this macro briefly here>*/


/*
  AHB and APBx Bus Peripheral Base Addresses
*/

#define PERIPH_BASE 								0x40000000U
#define APB1PERIPH_BASE							PERIPH_BASE
#define APB2PERIPH_BASE             0x40010000U
#define AHBPERIPH_BASE              0x40018000U


/*
	Base Addresses of peripherals which are hanging on AHB Bus
*/

#define RCC_BASE                    (AHBPERIPH_BASE + 0x9000)

 
/*
	Base Addresses of peripherals which are hanging on APB2 Bus
*/

#define AFIO_BASE                   (APB2PERIPH_BASE + 0x0000)

#define GPIOA_BASEADDR							(APB2PERIPH_BASE + 0x0800)
#define GPIOB_BASEADDR							(APB2PERIPH_BASE + 0x0C00)
#define GPIOC_BASEADDR							(APB2PERIPH_BASE + 0x1000)
#define GPIOD_BASEADDR							(APB2PERIPH_BASE + 0x1400)
#define GPIOE_BASEADDR							(APB2PERIPH_BASE + 0x1800)
#define GPIOF_BASEADDR							(APB2PERIPH_BASE + 0x1C00)
#define GPIOG_BASEADDR							(APB2PERIPH_BASE + 0x2000)

#define SPI1_BASEADDR								(APB2PERIPH_BASE + 0x3000)

#define USART1_BASEADDR							(APB2PERIPH_BASE + 0x3800)

#define EXTI_BASEADDR								(APB2PERIPH_BASE + 0x0400)


/*
	Base Addresses of peripherals which are hanging on APB1 Bus
*/

#define I2C1_BASEADDR							(APB1PERIPH_BASE + 0x5400)
#define I2C2_BASEADDR							(APB1PERIPH_BASE + 0x5800)

#define SPI2_BASEADDR							(APB1PERIPH_BASE + 0x3800)
#define SPI3_BASEADDR							(APB1PERIPH_BASE + 0x3C00)

#define USART2_BASEADDR						(APB1PERIPH_BASE + 0x4400)
#define USART3_BASEADDR						(APB1PERIPH_BASE + 0x4800)
#define UART4_BASEADDR						(APB1PERIPH_BASE + 0x4C00)
#define UART5_BASEADDR						(APB1PERIPH_BASE + 0x5000)



/**********************************************Peripheral Register Definition Structures**********************************************/

/*
Note :  Registers of peripheral are specific to MCU
*/


/* 
  @brief General Purpose I/O
*/

typedef struct
{
  __IO uint32_t CRL;
  __IO uint32_t CRH;
  __IO uint32_t IDR;
  __IO uint32_t ODR;
  __IO uint32_t BSRR;
  __IO uint32_t BRR;
  __IO uint32_t LCKR;
} GPIO_TypeDef;

/*
  @brief Alternate Function I/O
*/

typedef struct
{
  __IO uint32_t EVCR;
  __IO uint32_t MAPR;
  __IO uint32_t EXTICR[4];
  uint32_t RESERVED0;
  __IO uint32_t MAPR2;  
} AFIO_TypeDef;


/*
  @brief Reset and Clock Control
 */

typedef struct
{
  __IO uint32_t CR;
  __IO uint32_t CFGR;
  __IO uint32_t CIR;
  __IO uint32_t APB2RSTR;
  __IO uint32_t APB1RSTR;
  __IO uint32_t AHBENR;
  __IO uint32_t APB2ENR;
  __IO uint32_t APB1ENR;
  __IO uint32_t BDCR;
  __IO uint32_t CSR; 
} RCC_TypeDef;


/* 
  @brief External Interrupt/Event Controller
 */

typedef struct
{
  __IO uint32_t IMR;
  __IO uint32_t EMR;
  __IO uint32_t RTSR;
  __IO uint32_t FTSR;
  __IO uint32_t SWIER;
  __IO uint32_t PR;
} EXTI_TypeDef;



/* 
  @brief Serial Peripheral Interface
 */

typedef struct
{
  __IO uint16_t CR1;
  uint16_t  RESERVED0;
  __IO uint16_t CR2;
  uint16_t  RESERVED1;
  __IO uint16_t SR;
  uint16_t  RESERVED2;
  __IO uint16_t DR;
  uint16_t  RESERVED3;
  __IO uint16_t CRCPR;
  uint16_t  RESERVED4;
  __IO uint16_t RXCRCR;
  uint16_t  RESERVED5;
  __IO uint16_t TXCRCR;
  uint16_t  RESERVED6;
  __IO uint16_t I2SCFGR;
  uint16_t  RESERVED7;
  __IO uint16_t I2SPR;
  uint16_t  RESERVED8;  
} SPI_TypeDef;


/*
  Peripheral Definitions 
*/

#define GPIOA    							((GPIO_TypeDef*)GPIOA_BASEADDR)
#define GPIOB    							((GPIO_TypeDef*)GPIOB_BASEADDR)
#define GPIOC    							((GPIO_TypeDef*)GPIOC_BASEADDR)
#define GPIOD    							((GPIO_TypeDef*)GPIOD_BASEADDR)
#define GPIOE    							((GPIO_TypeDef*)GPIOE_BASEADDR)
#define GPIOF    							((GPIO_TypeDef*)GPIOF_BASEADDR)
#define GPIOG    							((GPIO_TypeDef*)GPIOG_BASEADDR)

#define AFIO                  ((AFIO_TypeDef *)AFIO_BASE)

#define RCC                   ((RCC_TypeDef *) RCC_BASE)

#define EXTI                  ((EXTI_TypeDef *) EXTI_BASEADDR) 

#define SPI1                  ((SPI_TypeDef *) SPI1_BASEADDR)
#define SPI2                  ((SPI_TypeDef *) SPI2_BASEADDR)
#define SPI3                  ((SPI_TypeDef *) SPI3_BASEADDR)


/*
	Clock Enable Macros for AFIO Peripherals
*/

#define AFIO_PCLK_EN()         (RCC->APB2ENR |= (1 << 0)) 


/*
	Clock Enable Macros for GPIOx Peripherals
*/

#define GPIOA_PCLK_EN()        (RCC->APB2ENR |= (1 << 2))
#define GPIOB_PCLK_EN()        (RCC->APB2ENR |= (1 << 3))
#define GPIOC_PCLK_EN()        (RCC->APB2ENR |= (1 << 4))
#define GPIOD_PCLK_EN()        (RCC->APB2ENR |= (1 << 5))
#define GPIOE_PCLK_EN()        (RCC->APB2ENR |= (1 << 6))


/*
	Clock Enable Macros for I2Cx Peripherals
*/

#define I2C1_PCLK_EN()        (RCC->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()        (RCC->APB1ENR |= (1 << 22))


/*
	Clock Enable Macros for SPIx Peripherals
*/

#define SPI1_PCLK_EN()        (RCC->APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN()        (RCC->APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN()        (RCC->APB1ENR |= (1 << 15))


/*
	Clock Enable Macros for USARTx Peripherals
*/

#define USART1_PCLK_EN()        (RCC->APB2ENR |= (1 << 14))
#define USART2_PCLK_EN()        (RCC->APB1ENR |= (1 << 17))
#define USART3_PCLK_EN()        (RCC->APB1ENR |= (1 << 18))
#define UART4_PCLK_EN()         (RCC->APB1ENR |= (1 << 19))
#define UART5_PCLK_EN()        ( RCC->APB1ENR |= (1 << 20))


/*
	Clock Disable Macros for GPIOx Peripherals
*/

#define GPIOA_PCLK_DI()        (RCC->APB2ENR &= ~ (1 << 2))
#define GPIOB_PCLK_DI()        (RCC->APB2ENR &= ~ (1 << 3))
#define GPIOC_PCLK_DI()        (RCC->APB2ENR &= ~ (1 << 4))
#define GPIOD_PCLK_DI()        (RCC->APB2ENR &= ~ (1 << 5))
#define GPIOE_PCLK_DI()        (RCC->APB2ENR &= ~ (1 << 6))


/*
	Clock Disable Macros for I2Cx Peripherals
*/

#define I2C1_PCLK_DI()        (RCC->APB1ENR &= ~ (1 << 21))
#define I2C2_PCLK_DI()        (RCC->APB1ENR &= ~ (1 << 22))


/*
	Clock Disable Macros for SPIx Peripherals
*/

#define SPI1_PCLK_DI()        (RCC->APB2ENR &= ~ (1 << 12))
#define SPI2_PCLK_DI()        (RCC->APB1ENR &= ~ (1 << 14))
#define SPI3_PCLK_DI()        (RCC->APB1ENR &= ~ (1 << 15))


/*
	Clock Disable Macros for USARTx Peripherals
*/

#define USART1_PCLK_DI()        (RCC->APB2ENR &= ~ (1 << 14))
#define USART2_PCLK_DI()        (RCC->APB1ENR &= ~ (1 << 17))
#define USART3_PCLK_DI()        (RCC->APB1ENR &= ~ (1 << 18))
#define UART4_PCLK_DI()         (RCC->APB1ENR &= ~ (1 << 19))
#define UART5_PCLK_DI()         (RCC->APB1ENR &= ~ (1 << 20))

/*
	Clock Disable Macros for AFIO Peripherals
*/

#define AFIO_PCLK_DI()         (RCC->APB2ENR &= ~ (1 << 0)) 

/* 
	Register Reset Macros for GPIOx Peripherals 
*/

#define GPIOA_REG_RESET()				do{(RCC->APB2RSTR |= (1 << 2));  (RCC->APB2RSTR &= ~(1 << 2));}while(0)
#define GPIOB_REG_RESET()				do{(RCC->APB2RSTR |= (1 << 3));  (RCC->APB2RSTR &= ~(1 << 3));}while(0)
#define GPIOC_REG_RESET()				do{(RCC->APB2RSTR |= (1 << 4));  (RCC->APB2RSTR &= ~(1 << 4));}while(0)
#define GPIOD_REG_RESET()				do{(RCC->APB2RSTR |= (1 << 5));  (RCC->APB2RSTR &= ~(1 << 5));}while(0)
#define GPIOE_REG_RESET()				do{(RCC->APB2RSTR |= (1 << 6));  (RCC->APB2RSTR &= ~(1 << 6));}while(0)

/* 
	Register Reset Macros for SPIx Peripherals 
*/

#define SPI1_REG_RESET()				do{(RCC->APB2RSTR |= (1 << 12));  (RCC->APB2RSTR &= ~(1 << 12));}while(0)
#define SPI2_REG_RESET()				do{(RCC->APB1RSTR |= (1 << 14));  (RCC->APB1RSTR &= ~(1 << 14));}while(0)
#define SPI3_REG_RESET()				do{(RCC->APB1RSTR |= (1 << 15));  (RCC->APB1RSTR &= ~(1 << 15));}while(0)


/*
	GPIO_BASEADDR_TO_CODE Macro
*/
#define GPIO_BASEADDR_TO_CODE(x)     ((x == GPIOA) ? 0 :\
                                      (x == GPIOB) ? 1 :\
                                      (x == GPIOC) ? 2 :\
                                      (x == GPIOD) ? 3 :\
                                      (x == GPIOE) ? 4 :\
                                      (x == GPIOF) ? 6 :\
                                      (x == GPIOG) ? 7 : 0)

/*
	IRQ(Interrupt Request) Numbers of STM32F1103x MCU
*/

#define IRQ_NO_EXTI0            6
#define IRQ_NO_EXTI1            7
#define IRQ_NO_EXTI2            8
#define IRQ_NO_EXTI3            9
#define IRQ_NO_EXTI4            10
#define IRQ_NO_EXTI9_5          23
#define IRQ_NO_EXTI15_10        40

#define IRQ_NO_SPI1             35
#define IRQ_NO_SPI2             36
#define IRQ_NO_SPI3             51


/*
	Macros for all the Posible Priority Levels
*/

#define NVIC_IRQ_PRI0            0
#define NVIC_IRQ_PRI1            1
#define NVIC_IRQ_PRI2            2
#define NVIC_IRQ_PRI3            3
#define NVIC_IRQ_PRI4            4
#define NVIC_IRQ_PRI5            5
#define NVIC_IRQ_PRI6            6
#define NVIC_IRQ_PRI7            7
#define NVIC_IRQ_PRI8            8
#define NVIC_IRQ_PRI9            9
#define NVIC_IRQ_PRI10           10
#define NVIC_IRQ_PRI11           11
#define NVIC_IRQ_PRI12           12
#define NVIC_IRQ_PRI13           13
#define NVIC_IRQ_PRI14           14
#define NVIC_IRQ_PRI15           15


/* Some Generic Macros */

#define ENABLE  							  1
#define DISABLE 						   	0
#define SET 										ENABLE
#define RESET 									DISABLE
#define GPIO_PIN_SET            SET
#define GPIO_PIN_RESET          RESET


/**********************************************Bit Position Definitions of Pheripherals**********************************************/

/*
	SPI-CR1
*/

#define SPI_CR1_CPHA      0
#define SPI_CR1_CPOL      1
#define SPI_CR1_MSTR      2
#define SPI_CR1_BR        3
#define SPI_CR1_SPE       6
#define SPI_CR1_LSBFIRST  7
#define SPI_CR1_SSI       8
#define SPI_CR1_SSM       9
#define SPI_CR1_RXONLY    10
#define SPI_CR1_DFF       11
#define SPI_CR1_CRCNEXT   12
#define SPI_CR1_CRCEN     13
#define SPI_CR1_BIDIOE    14
#define SPI_CR1_BIDIMODE  15

/*
	SPI-CR2
*/

#define SPI_CR2_RXDMAEN   0
#define SPI_CR2_TXDMAEN   1
#define SPI_CR2_SSOE      2
#define SPI_CR2_ERRIE     5
#define SPI_CR2_RXNEIE    6
#define SPI_CR2_TXEIE     7

/*
	SPI-SR
*/

#define SPI_SR_RXNE       0
#define SPI_SR_TXE        1
#define SPI_SR_CHSIDE     2
#define SPI_SR_UDR        3
#define SPI_SR_CRCERR     4
#define SPI_SR_MODF       5
#define SPI_SR_OVR        6
#define SPI_SR_BSY        7

/**********************************************Stm32f103xx Drivers Include**********************************************/
#include "stm32f103xx_gpio_driver.h"
#include "stm32f103xx_spi_driver.h"

#endif /* INC_STM32F103XX_H_ */		
