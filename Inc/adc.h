#ifndef ADC_H
#define ADC_H

#include "gpio.h"
#include "stm32f401_baremetal.h"
#include "uart.h"
#include <stddef.h>

void ADC_Init(void);
uint16_t ADC_Read(void);
void ADC_ReadMulti(uint16_t *results);
void ADC_StartConversion(void);
uint8_t ADC_GetConversionStatus(void);









#endif
