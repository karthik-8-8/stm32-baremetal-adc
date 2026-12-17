#ifndef UART_H
#define UART_H
#include "stm32f401_baremetal.h"

void USART2_Init(void);
void USART2_ITR_Init(void);
void USART2_Read(uint32_t *status,uint8_t *data);
void USART2_WriteChar(uint8_t msg);
void USART2_WriteString(const char *buffer);
uint8_t USART2_IsDataAvailable(void);
uint8_t USART2_QueueChar(uint8_t data);
uint8_t USART2_QueueString(const char *str);
uint8_t USART2_RxDequeue(uint8_t *data);

#endif
