#include "adc.h"




volatile uint8_t CCF=0;

int main(void)
{
SystemClock_Config();
USART2_Init();
ADC_ITR_Init();
ADC_StartConversion();


while(1)
	{
	 if(CCF)
	 {
		ADC1_CR1 &=~(1U<<INTERRUPT_EN_EOC);
		NVIC_ISER0&=~(1U<<ADC_IRQ);
		USART2_WriteString("PA0: ");
		ADC_PrintValue(results[0]);
		USART2_WriteString("PA1: ");
		ADC_PrintValue(results[1]);
		USART2_WriteString("\r\n");
		CCF=0;
		ADC1_CR1 |=(1U<<INTERRUPT_EN_EOC);
		NVIC_ISER0|=(1U<<ADC_IRQ);
		ADC_StartConversion();
	 }

	}


}
