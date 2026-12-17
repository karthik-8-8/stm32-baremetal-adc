#include "adc.h"

#define RIGHT_ALIGNMENT 11U
#define SWSTART	30U
#define EOC	1U

void ADC_Init(void)
	{
		RCC_AHB1ENR |=(1U<<0);// CLK enable for GPIOA
		RCC_APB2ENR |=(1U<<8);// CLK enable for ADC

		GPIO_Config_t pin_config2={
				 .pin=0,
				 .mode=GPIO_MODE_ANALOG,
				 .pull=GPIO_NOPULL,
				 .speed=GPIO_SPEED_LOW,
				 .output_type=GPIO_PUSH_PULL,
				 .alternate=0
			 };
		GPIO_Init(GPIOA,&pin_config2);

		ADC1_CCR=((ADC1_CCR)&(~(3U<<16)))|(1U<<16); //ADC PRESCALER=/4 = 21MHz

		ADC1_CR1 = ADC1_CR1 & (~((3U<<24)|(1U<<8)|(1U<<5))); // we have configures res="00" meaning 12bit SCAN disabled EOCIE interrupt disabled check manual for meaning

		ADC1_CR2 = ADC1_CR2 & (~((3U<<0)|(3U<<8)|(1U<<RIGHT_ALIGNMENT)|(1U<<SWSTART)));

		ADC1_SMPR2 = (ADC1_SMPR2 & ~(7U<<0)) | (4U<<0); //WE HAVED SET SAMPLING TIME AS 84 ADC CYCLES


		ADC1_SQR1 &=~(15U<<20); // NOW WE SETTED SEQUENCE LENGTH THAT IS HOW MANY SEQUENCE , WE USE ONLY ONE CHANNEL SO SET IT AS 0 MEANING 0+1 SEQUQNCE LENGTH
		ADC1_SQR3 &=~(31U<<0);// WE HAVE SETTED RANK1 AS CHANNEL0


		ADC1_CR2 |=(1U<<0); // ADC1 enable;
	}

uint16_t ADC_Read(void)
	{

	ADC1_CR2 |=(1U<<SWSTART); // sequence started

	while(!(ADC1_SR & (1U<<EOC)))
	{
	}

	return (uint16_t) ADC1_DR;

	}



