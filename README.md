\# STM32 Bare-Metal ADC Driver



A register-level ADC driver developed for the \*\*STM32F401RE (ARM Cortex-M4)\*\* using bare-metal C programming without STM32 HAL libraries.



This project focuses on understanding and implementing the ADC peripheral at the hardware-register level, including clock configuration, analog GPIO configuration, conversion sequencing and polling-based data acquisition.



\## Hardware \& Development Environment



\- \*\*Microcontroller:\*\* STM32F401RE

\- \*\*Development Board:\*\* NUCLEO-F401RE

\- \*\*Core:\*\* ARM Cortex-M4

\- \*\*IDE:\*\* STM32CubeIDE

\- \*\*Programming Language:\*\* Embedded C

\- \*\*Programming Approach:\*\* Bare-metal / Direct Register Access

\- \*\*ADC Resolution:\*\* 12-bit

\- \*\*ADC Clock:\*\* 21 MHz

\- \*\*UART:\*\* USART2, 115200 baud



\## Implemented Features



\### 1. ADC Peripheral Initialization

\- Enabled GPIOA and ADC1 peripheral clocks through RCC registers.

\- Configured the ADC clock prescaler to divide PCLK2 by 4.

\- Configured ADC1 for 12-bit resolution.

\- Configured right-aligned conversion results.

\- Disabled continuous conversion and scan mode for single-channel operation.



\### 2. Analog GPIO Configuration

\- Configured PA0 as an analog input.

\- Disabled internal GPIO pull-up and pull-down resistors.

\- Configured the ADC sampling time.



\### 3. Single-Channel Polling Conversion

\- Configured ADC1 Channel 0 (PA0).

\- Configured a single-conversion sequence.

\- Started conversions using the software trigger (SWSTART).

\- Monitored the End of Conversion (EOC) flag through ADC\_SR.

\- Retrieved conversion results from ADC\_DR.



\### 4. UART-Based ADC Data Monitoring

\- Integrated the existing bare-metal USART2 driver.

\- Implemented decimal-to-ASCII conversion for ADC results.

\- Transmitted ADC readings through USART2.

\- Verified real-time ADC readings using a serial terminal.



\## Hardware Connections



| Potentiometer | NUCLEO-F401RE |

|---|---|

| Outer terminal 1 | 3.3V |

| Middle terminal (wiper) | PA0 |

| Outer terminal 2 | GND |



\*\*Note:\*\* Never apply 5V to the ADC input pin.



\## Expected Output



```text

ADC Test Started

ADC Value: 125

ADC Value: 1024

ADC Value: 2048

ADC Value: 3072

ADC Value: 4095

```



The readings vary according to the potentiometer position.



\## ADC Conversion Principle



For a 12-bit ADC:



\- Minimum digital output: 0

\- Maximum digital output: 4095

\- Reference voltage: 3.3V



The approximate conversion relationship is:



\\\[

ADC\_{value} = \\frac{V\_{IN}}{V\_{REF}}\\times4095

\\]



\## Learning Objectives



\- Understand STM32 ADC architecture and conversion sequence.

\- Configure ADC registers directly without HAL.

\- Understand ADC sampling time and conversion time.

\- Implement polling-based peripheral communication.

\- Integrate ADC and UART bare-metal drivers.



\## Future Improvements



\- Multi-channel ADC conversion using SCAN mode.

\- ADC interrupt-based conversion using NVIC.

\- ADC data acquisition using DMA.

\- Circular DMA buffer implementation.

\- Improved driver APIs and error handling.



\---



\*\*Project Status:\*\* Single-channel ADC polling implementation completed and hardware-tested.



\*\*Repository:\*\* `stm32-baremetal-adc`

