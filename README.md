# STM32 Embedded Systems

## 1. Introduction and Motivation

In a robotic system, the microcontroller connects application software to the physical world. A sensor measurement, for example, begins as an electrical signal, passes through a peripheral and its driver, and ultimately becomes a value that the application can interpret. In the opposite direction, a software command must be translated into a precisely timed electrical output. Understanding this path is essential when designing firmware that interacts reliably with hardware.

I explored these relationships using the STM32F103 family and two complementary development methods: direct register access with custom peripheral interfaces, and configuration through STM32CubeMX with the STM32 Hardware Abstraction Layer (HAL). The work brings together independent implementations of digital interfaces, timing, analog conversion and serial communication, supported by configuration screenshots and laboratory observations. This portfolio brings together selected complete firmware implementations, project configurations and experimental evidence.

## Table of Contents

- [STM32 System Architecture](#2-stm32-system-architecture)
- [Firmware Development Methodology](#3-firmware-development-methodology)
- [Peripheral Driver Development](#4-peripheral-driver-development)
- [Digital Interfaces and External Events](#5-digital-interfaces-and-external-events)
- [Timing, PWM and Event Coordination](#6-timing-pwm-and-event-coordination)
- [Analog Signal Acquisition and Generation](#7-analog-signal-acquisition-and-generation)
- [Embedded Communication Interfaces](#8-embedded-communication-interfaces)
- [Real-Time Clock and Timekeeping](#9-real-time-clock-and-timekeeping)
- [Hardware Testing and Experimental Verification](#10-hardware-testing-and-experimental-verification)
- [Repository Structure and Scope](#11-repository-structure-and-scope)
- [Tools and Technologies](#12-tools-and-technologies)
- [About the Author](#about-the-author)
- [License](#license)

## 2. STM32 System Architecture

The Cortex-M3 processor accesses Flash, SRAM and peripheral registers through the microcontroller's memory and bus architecture. The AHB connects the core-side system resources to peripheral bridges, while APB1 and APB2 distribute access to peripheral groups. Consequently, a C expression that writes a peripheral register is translated into a hardware bus transaction rather than a conventional modification of application data.

<p align="center"><img src="docs/figures/system-architecture.svg" width="65%" alt="Conceptual STM32 processor, bus and peripheral access paths."></p>
<p align="center"><em>Conceptual STM32 processor, bus and peripheral access paths.</em></p>

### 2.1 Startup and Register Access

Before the application enters `main`, the startup environment establishes the initial stack and exception vector table, and the runtime initializes memory as required. The vector table associates exceptions and peripheral interrupts with their handlers. At the peripheral level, register structures represent fixed hardware addresses, with reserved fields preserving the register offsets. The `volatile` qualifier ensures that the compiler treats hardware accesses as observable operations; it does not itself make shared data atomic.

The custom device header implements this mapping directly. For GPIO, the register structure follows the hardware register order, and the port pointer resolves to the corresponding APB2 address. The following excerpt is from `stm32f103xx.h` (formatting normalized).

```c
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

#define APB2PERIPH_BASE 0x40010000U
#define GPIOA_BASEADDR  (APB2PERIPH_BASE + 0x0800)
#define GPIOA           ((GPIO_TypeDef*)GPIOA_BASEADDR)
```

With this representation, accessing `GPIOA->ODR` addresses the output data register rather than an ordinary variable. The same approach provides the foundation for the custom GPIO, RCC, SPI and USART interfaces. The [system architecture implementations](firmware/01-system-architecture) also cover startup, clock switching and volatile register access.

### 2.2 Clock Distribution

Register access alone is insufficient if the peripheral clock is disabled. RCC establishes the clock source, prescalers and peripheral clock gates. The original clock-switching implementation enables HSE, waits for its ready flag and selects the external oscillator. In a robust design, the switch status must also be checked and oscillator failure handled. The clock tree then determines the timing available to the timers and serial interfaces.

<p align="center"><img src="docs/figures/clock-tree.jpg" width="85%" alt="STM32CubeMX clock-tree configuration from the original material."></p>
<p align="center"><em>STM32CubeMX clock-tree configuration from the original material.</em></p>

## 3. Firmware Development Methodology

Once the hardware resources are understood, the next design decision is how much of their configuration should be exposed to the application. Direct register access provides control over individual bit fields, whereas a driver interface encapsulates those details. HAL provides another level of abstraction through standardized configuration structures and peripheral handles. Both methods ultimately operate on the same hardware registers, but the application-facing interfaces differ.

<p align="center"><img src="docs/figures/firmware-abstraction.svg" width="65%" alt="Two firmware development approaches using the same hardware."></p>
<p align="center"><em>Two firmware development approaches using the same hardware.</em></p>

### 3.1 Development Toolchain

The original projects include Keil and IAR project configurations and CubeMX `.ioc` files. CubeMX provides a graphical view of pin multiplexing, clock distribution and peripheral parameters. These settings are translated into initialization code, which is compiled and linked with the application and startup files. A debug interface such as SWD can then be used to program the target, inspect registers and step through execution. Breakpoints and watch variables help investigate software state; an oscilloscope provides a complementary view of what actually happens at the pins.

<p align="center"><img src="docs/figures/gpio-pinout.jpg" width="85%" alt="CubeMX pin assignment and peripheral configuration view."></p>
<p align="center"><em>CubeMX pin assignment and peripheral configuration view.</em></p>

## 4. Peripheral Driver Development

Repeating register manipulations in every application would couple the application to the hardware layout. The custom driver implementations instead separate configuration structures, register definitions and public functions. GPIO handles pin modes and external interrupts; RCC provides clock-frequency calculations; SPI and USART provide blocking and interrupt-driven transfers.

| Driver | Responsibilities represented in the original code |
|---|---|
| GPIO | Clock gating, pin configuration, input/output, EXTI and NVIC |
| RCC | PLL and APB clock-frequency calculations (reviewed for STM32F103) |
| SPI | Initialization, transfer state, blocking and interrupt-driven communication |
| USART | Baud-rate calculation, transmission, reception and event callbacks |

### 4.1 Register-Level Library Organization

Once the register layout is defined, the next step is to separate the hardware representation from the operations exposed to the application. In the custom library, `Drivers/Inc` contains the device definitions and public driver interfaces, while `Drivers/Src` contains their implementations. The Keil project connects these modules to the application entry point and startup environment. This organization allows application code to use a peripheral through its interface rather than repeat the underlying register operations.

```text
Drivers/
├── Inc/
│   ├── stm32f103xx.h
│   ├── stm32f103xx_gpio_driver.h
│   ├── stm32f103xx_rcc_driver.h
│   ├── stm32f103xx_spi_driver.h
│   └── stm32f103xx_usart_driver.h
└── Src/
    ├── stm32f103xx_gpio_driver.c
    ├── stm32f103xx_rcc_driver.c
    ├── stm32f103xx_spi_driver.c
    └── stm32f103xx_usart_driver.c
```

### 4.2 Configuration Structures and Driver Interfaces

A GPIO handle associates a peripheral instance with its configuration. The application specifies the pin, operating mode, electrical configuration and interrupt behavior, while the driver translates these parameters into register operations. The following declarations are taken from the custom GPIO header, with comments omitted for clarity.

```c
typedef struct
{
    uint8_t GPIO_Pin;
    uint8_t GPIO_Mode;
    uint8_t GPIO_Cnf;
    uint8_t GPIO_IT_Control;
    uint8_t GPIO_PuPdControl;
} GPIOPinConfig_TypeDef;

typedef struct
{
    GPIO_TypeDef *pGPIOx;
    GPIOPinConfig_TypeDef GPIO_PinConfig;
} GPIOHandle_TypeDef;

void GPIO_Init(GPIOHandle_TypeDef *pGPIOHandle);
```

The benefit of this separation becomes clearer when considering an output operation. Instead of modifying the output data register in the application, the driver uses the dedicated bit set and reset registers. The following function is taken from the GPIO implementation, with formatting normalized.

```c
void GPIO_WriteToOutputPin(GPIO_TypeDef *pGPIOx,
                           uint8_t GPIO_Pin, uint8_t PinVal)
{
    if (PinVal == GPIO_PIN_SET)
    {
        pGPIOx->BSRR = (0x1 << GPIO_Pin);
    }
    else
    {
        pGPIOx->BRR = (0x1 << GPIO_Pin);
    }
}
```

This operation changes the selected output bit without a read-modify-write sequence on ODR. The public function therefore hides the register-specific mechanism while retaining explicit control over the peripheral and pin. The same interface-oriented approach extends to serial communication, where a driver must additionally retain state across multiple hardware events.

Source: [Register-Level Driver Library](firmware/02-peripheral-driver-library/gpio-rcc-spi-and-usart-drivers).

### 4.3 Interrupt-Driven Transfer Architecture

The SPI transmit interface below is taken from the included register-level driver. It illustrates how a request is accepted and how the peripheral interrupt is enabled.

```c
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
```

A transfer handle retains the buffer, remaining length and busy state. When the hardware raises an interrupt, the handler services the relevant flag and advances the transfer. Completion is reported to the application through a callback. This separation is useful because the driver can manage hardware events without embedding application-specific decisions. Buffer ownership and shared-state access remain important design considerations whenever foreground code and interrupts interact.

## 5. Digital Interfaces and External Events

With the driver interface established, the next step is to connect the processor to external components. A GPIO output can actively drive both logic levels in push-pull mode or pull the line low in open-drain mode, where an appropriate pull-up establishes the high level. Input configuration must likewise account for the electrical state of the external circuit.

The original implementations include external buttons, seven-segment displays and a character LCD. The LCD interface separates initialization, cursor positioning and character output, allowing the application to display measurements without managing every electrical transition itself.

<p align="center"><img src="docs/figures/lcd-hardware.jpg" width="48%" alt="lcd-hardware"> <img src="docs/figures/lcd-display.jpg" width="48%" alt="lcd-display"></p>
<p align="center"><em>Original STM32 breadboard and character LCD experiments.</em></p>

Polling ties event detection to the foreground loop. EXTI and NVIC instead allow an external transition to invoke an interrupt handler. A typical design acknowledges the event and records the information needed by the foreground application, keeping lengthy processing outside the handler. This introduces the same event-driven principle used by the timer and communication interfaces that follow.

## 6. Timing, PWM and Event Coordination

### 6.1 Hardware Timers

Periodic sensor acquisition and actuator updates require a timing reference that does not depend entirely on the execution speed of the main loop. A hardware timer counts peripheral clock cycles; its prescaler and auto-reload register establish the nominal update frequency in conventional up-counting operation:

$$f_{update}=\frac{f_{TIM}}{(PSC+1)(ARR+1)}.$$

The original periodic implementation uses TIM1 and TIM6 with prescalers of 7999 and reload values of 999 and 249. For an 8 MHz timer clock, these settings correspond to 1 s and 250 ms update intervals. The callbacks update separate counters and the foreground code displays them on the LCD. The timer clock must be derived from the actual RCC configuration, including the APB timer-clock multiplier where applicable.

<p align="center"><img src="docs/figures/timer-configuration.jpg" width="85%" alt="Original CubeMX timer configuration."></p>
<p align="center"><em>Original CubeMX timer configuration.</em></p>

<p align="center"><img src="docs/figures/timer-interrupt-configuration.jpg" width="85%" alt="Timer configuration and interrupt-related settings."></p>
<p align="center"><em>Timer configuration and interrupt-related settings.</em></p>

<p align="center"><img src="docs/figures/timer-hardware.jpg" width="85%" alt="Original timer and LCD hardware setup."></p>
<p align="center"><em>Original timer and LCD hardware setup.</em></p>

### 6.2 Pulse-Width Modulation

The same counter can generate an electrical output by comparing its current value against a compare register. In conventional edge-aligned PWM mode 1 with active-high output, the duty fraction is approximately $CCR/(ARR+1)$. The original PWM configuration uses TIM1 channel 1, PSC = 0, ARR = 255 and CCR = 127, corresponding to approximately 49.6% duty. The frequency follows the timer update equation above.

<p align="center"><img src="docs/figures/pwm-configuration.jpg" width="85%" alt="Original PWM configuration in CubeMX."></p>
<p align="center"><em>Original PWM configuration in CubeMX.</em></p>

Changing the compare value modifies the active interval without requiring software to toggle the pin on every edge. In a robotic application, the same mechanism can be used to command a motor driver. An oscilloscope can independently check the output period and pulse width; the archived PWM configuration is evidence of the setup, not a measured duty-cycle result.

## 7. Analog Signal Acquisition and Generation

### 7.1 ADC Acquisition

Digital inputs are sufficient for discrete events, but many sensors produce a continuous voltage. The ADC converts this voltage into a numerical sample. Channel selection, reference voltage, sampling time and conversion mode determine how the acquisition is performed. Sampling time is especially relevant when the source impedance is high, because the internal sampling capacitor must settle before conversion.

<p align="center"><img src="docs/figures/adc-configuration.jpg" width="85%" alt="Original ADC conversion configuration in CubeMX."></p>
<p align="center"><em>Original ADC conversion configuration in CubeMX.</em></p>

<p align="center"><img src="docs/figures/adc-channel-settings.jpg" width="85%" alt="Original ADC channel and parameter configuration."></p>
<p align="center"><em>Original ADC channel and parameter configuration.</em></p>

The original application acquires two channels using HAL polling and displays estimated voltages on the LCD. Its conversion uses a nominal 3.3 V reference and 12-bit resolution:

$$V_{in}\approx\frac{N}{4095}\times3.3\;\mathrm{V}.$$

The following pseudocode summarizes the acquisition sequence without distributing the original application:

```text
select/configure ADC channel
start conversion
if conversion completes before timeout:
    read digital sample
    scale sample using reference voltage
    update display
stop conversion
```

<p align="center"><img src="docs/figures/adc-hardware.jpg" width="48%" alt="adc-hardware"> <img src="docs/figures/adc-wiring.jpg" width="48%" alt="adc-wiring"></p>
<p align="center"><em>Original ADC breadboard setup and analog input wiring.</em></p>

For a sensor system requiring uniform sample intervals, a timer-triggered conversion would be a natural extension. DMA could reduce processor intervention, but neither mechanism is claimed as part of this polling implementation. A function generator would provide a controlled input for checking amplitude and sampling behavior, provided its offset and amplitude remain within the ADC input range.

### 7.2 DAC Output

The complementary operation is to convert a numerical command into an analog voltage. The original DAC implementation starts channel 1 and writes successive 12-bit right-aligned values from an array. This makes the relationship between the software sample sequence and the physical output directly observable. The update interval determines waveform timing; a hardware trigger would be appropriate where precise sample spacing is required.

<p align="center"><img src="docs/figures/dac-configuration.jpg" width="85%" alt="Original DAC configuration in CubeMX."></p>
<p align="center"><em>Original DAC configuration in CubeMX.</em></p>

<p align="center"><img src="docs/figures/dac-hardware.jpg" width="48%" alt="dac-hardware"> <img src="docs/figures/dac-oscilloscope.jpg" width="48%" alt="dac-oscilloscope"></p>
<p align="center"><em>Original DAC experiment: probe connected to the hardware and stepped waveform observed on the oscilloscope.</em></p>

The oscilloscope photograph shows the resulting stepped waveform. It is qualitative evidence of analog output generation; the archived photograph does not establish a calibrated amplitude or frequency measurement.

## 8. Embedded Communication Interfaces

### 8.1 SPI Communication

Once measurements are available locally, they often need to be exchanged with another device. SPI uses a shared clock, data lines and peripheral selection. Both devices must agree on clock polarity, phase, frame size and bit order. The clock prescaler determines the transfer rate relative to the peripheral clock.

<p align="center"><img src="docs/figures/spi-interface.svg" width="65%" alt="SPI signal directions between controller and peripheral."></p>
<p align="center"><em>SPI signal directions between controller and peripheral.</em></p>

<p align="center"><img src="docs/figures/spi-configuration.jpg" width="85%" alt="Original SPI peripheral configuration in CubeMX."></p>
<p align="center"><em>Original SPI peripheral configuration in CubeMX.</em></p>

<p align="center"><img src="docs/figures/spi-settings.jpg" width="85%" alt="Additional SPI configuration view."></p>
<p align="center"><em>Additional SPI configuration view.</em></p>

The register-level projects include SPI2 transmission, reception and STM32-to-Arduino exchanges, including a command acknowledgement. In the interrupt-driven version, the application initiates a transfer, the driver retains its state, and the SPI interrupt handler advances the operation. The HAL example instead uses SPI1 with a baud-rate prescaler of 64. These are complementary demonstrations of the same communication mechanism at different abstraction levels.

### 8.2 USART Communication

Unlike SPI, asynchronous USART does not distribute a shared clock. The transmitter and receiver agree on baud rate and framing; the peripheral derives its bit timing from its local clock. This is why the RCC frequency calculation is part of the custom USART driver's configuration logic.

<p align="center"><img src="docs/figures/uart-configuration.jpg" width="85%" alt="Original USART configuration in CubeMX."></p>
<p align="center"><em>Original USART configuration in CubeMX.</em></p>

<p align="center"><img src="docs/figures/uart-reception-configuration.jpg" width="85%" alt="Original reception project configuration."></p>
<p align="center"><em>Original reception project configuration.</em></p>

The original implementations include communication with an Arduino and a PC, as well as a HAL reception example configured at 9600 baud with a 16-byte receive request. The received data is displayed on the LCD. An interrupt-driven interface allows the processor to handle reception events while foreground work continues, although the application must still manage buffer lifetime and decide when to restart reception.

```text
configure baud rate and frame format
request reception into a valid buffer
on receive interrupt: service data and update transfer state
on completion: notify application
foreground: consume data and request next reception
```

<p align="center"><img src="docs/figures/uart-transmit-hardware.jpg" width="48%" alt="uart-transmit-hardware"> <img src="docs/figures/uart-reception.jpg" width="48%" alt="uart-reception"></p>
<p align="center"><em>Original UART transmission and reception hardware setups.</em></p>

## 9. Real-Time Clock and Timekeeping

Where hardware timers measure elapsed intervals, the RTC maintains time information using its dedicated clock domain. The original HAL project retrieves the current time through `HAL_RTC_GetTime` and displays it on the LCD. The RTC clock source and prescaler determine the time base, linking this application back to the clock configuration discussed earlier.

<p align="center"><img src="docs/figures/rtc-configuration.jpg" width="85%" alt="Original RTC configuration in CubeMX."></p>
<p align="center"><em>Original RTC configuration in CubeMX.</em></p>

<p align="center"><img src="docs/figures/rtc-display.jpg" width="85%" alt="Original RTC time display on the character LCD."></p>
<p align="center"><em>Original RTC time display on the character LCD.</em></p>

## 10. Hardware Testing and Experimental Verification

Firmware verification extends beyond checking that the program compiles. The original breadboard experiments provide a way to observe the interaction between peripheral configuration, external wiring and application behavior. The DAC oscilloscope photograph is a particularly useful example because it connects a sequence of software values to an observable electrical waveform.

A practical laboratory workflow begins by checking supply and ground connections, then confirming pin assignments and peripheral configuration. A debugger can inspect internal state, while external instruments reveal signal behavior that cannot be inferred from register values alone. An oscilloscope can check voltage levels and timing; a function generator can supply a known analog stimulus; a multimeter can check supply voltages and continuity. These latter instrument uses describe the verification methodology, not additional measurements established by the archived photographs.

## 11. Repository Structure and Scope

```text
STM32-Embedded-Systems/
├── firmware/
│   ├── 01-system-architecture/
│   ├── 02-peripheral-driver-library/
│   ├── 03-digital-interfaces/
│   ├── 04-timing-and-event-management/
│   ├── 05-analog-signal-interfaces/
│   ├── 06-communication-interfaces/
│   └── 07-real-time-clock/
├── docs/figures/
├── README.md
└── LICENSE
```

The firmware directory preserves selected complete application sources, driver headers and implementations, and the available original project configurations. The driver revisions remain separate because their interfaces evolved over time. For a register-level application, inspect the matching Keil project and its source list, then select the corresponding application entry point. For HAL applications, open the `.ioc` file in STM32CubeMX, restore the STM32F1 firmware package and generate the missing vendor dependencies for the indicated toolchain. Preserve the application code before regeneration and compare the generated initialization with the archived source. Some standalone applications require manual integration with the matching driver revision; the archive is not a turnkey build.

The source has received a focused static cleanup of clock calculations, EXTI masks and SPI buffer advancement. These changes have not been verified on hardware. SPI blocking calls still require timeout handling for production use, and 16-bit transfers require aligned buffers and even byte counts. The photographs document the original experiments, not tests of the revised firmware.

## 12. Tools and Technologies

STM32F103, ARM Cortex-M3, Embedded C, memory-mapped registers, CMSIS, STM32 HAL, STM32CubeMX, Keil MDK-ARM, IAR Embedded Workbench, RCC, NVIC, EXTI, GPIO, timers, PWM, ADC, DAC, SPI, USART, RTC, LCD interfacing and oscilloscope observation.

## About the Author

**Saeed Abdollahi | Robotics Software Engineer**

My work focuses on robotics software for autonomous systems, including ROS 2, perception, state estimation, simulation, navigation, and control across wheeled and legged robotic platforms. My background in electrical and electronics engineering complements this work through embedded firmware, hardware interfaces and signal processing.

Based in Bolzano, Italy, and open to robotics engineering opportunities across Europe.

- Email: [saeed.abdollahi.t@gmail.com](mailto:saeed.abdollahi.t@gmail.com)
- LinkedIn: [saeed-abdollahi](https://www.linkedin.com/in/saeed-abdollahi-88467b17a)

## License

See [LICENSE](LICENSE) for details.
