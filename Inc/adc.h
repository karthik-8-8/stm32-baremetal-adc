#ifndef ADC_H
#define ADC_H

#include "gpio.h"
#include "stm32f401_baremetal.h"
#include "uart.h"
#include <stddef.h>

extern volatile uint16_t results[2];
extern volatile  uint8_t CCF;


#define INTERRUPT_EN_EOC 5U
#define ADC_IRQ 18

void ADC_Init(void);
void ADC_ITR_Init(void);
uint16_t ADC_Read(void);
void ADC_ReadMulti(uint16_t *results);
void ADC_StartConversion(void);
uint8_t ADC_GetConversionStatus(void);
void ADC_PrintValue(uint16_t value);








#endif
