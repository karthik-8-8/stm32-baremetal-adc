#include "adc.h"

#define SCAN_MODE 8U

#define RIGHT_ALIGNMENT 11U
#define SWSTART	30U
#define EOC	1U
#define EOCS 10U


volatile uint16_t results[2];
static uint8_t count=0;


void ADC_PrintValue(uint16_t value)
{

 char buffer[5];
 int i=0;
 if(value == 0)
 {
     buffer[i++] = '0';
 }
 while(value)
 {
	 buffer[i++]= (char)((value%10U)+'0');
	 value/=10;
 }
 int temp=0;
 for(int j=0;(j<i/2);j++)
 {
	 temp=buffer[j];
	 buffer[j]=buffer[i-j-1];
	 buffer[i-j-1]=temp;
 }

 buffer[i]='\0';

 USART2_WriteString(buffer);
 USART2_WriteString("\r\n");

}


void ADC_IRQHandler(void)
{
	if(ADC1_SR & (1U<<EOC))
	{
	results[count]=ADC1_DR;
	count=(count+1);

	if(count==2)
	{
		CCF=1;
		count=0;
	}

	}

}




void ADC_Init(void)
	{
		RCC_AHB1ENR |=(1U<<0);// CLK enable for GPIOA
		RCC_APB2ENR |=(1U<<8);// CLK enable for ADC

		GPIO_Config_t pin_config0={
				 .pin=0,
				 .mode=GPIO_MODE_ANALOG,
				 .pull=GPIO_NOPULL,
				 .speed=GPIO_SPEED_LOW,
				 .output_type=GPIO_PUSH_PULL,
				 .alternate=0
			 };
		GPIO_Config_t pin_config1 = {
		    .pin = 1,
		    .mode = GPIO_MODE_ANALOG,
		    .pull = GPIO_NOPULL,
		    .speed = GPIO_SPEED_LOW,
		    .output_type = GPIO_PUSH_PULL,
		    .alternate = 0
		};

		GPIO_Init(GPIOA, &pin_config0);
		GPIO_Init(GPIOA,&pin_config1);

		ADC1_CCR=((ADC1_CCR)&(~(3U<<16)))|(1U<<16); //ADC PRESCALER=/4 = 21MHz

		ADC1_CR1 = ADC1_CR1 & (~((3U<<24)|(1U<<SCAN_MODE)|(1U<<INTERRUPT_EN_EOC))); // we have configures res="00" meaning 12bit SCAN disabled EOCIE interrupt disabled check manual for meaning

		ADC1_CR2 = ADC1_CR2 & (~((3U<<0)|(3U<<8)|(1U<<RIGHT_ALIGNMENT)|(1U<<SWSTART)));

		ADC1_SMPR2 = (ADC1_SMPR2 & ~(7U<<0)) | (4U<<0); //WE HAVED SET SAMPLING TIME AS 84 ADC CYCLES for channel 0


		ADC1_SQR1 &=~(15U<<20); // NOW WE SETTED SEQUENCE LENGTH THAT IS HOW MANY SEQUENCE , WE USE ONLY ONE CHANNEL SO SET IT AS 0 MEANING 0+1 SEQUQNCE LENGTH
		ADC1_SQR3 &=~(31U<<0);// WE HAVE SETTED RANK1 AS CHANNEL0

// MULTICHANNEL/MULTISEQUENCE ADC
		ADC1_CR1 |=(1U<<SCAN_MODE);//SCAN MODE ENABLED
		ADC1_SQR1 |=(1U<<20); //NOW SETTING SEQUUENCE LENGTH AS 2
		ADC1_SQR3 |=(1U<<5); //NOW SETTING RANK 2 AS CHANNEL 1(PA1);
		ADC1_SMPR2 = (ADC1_SMPR2 & ~(7U<<3)) | (4U<<3); //WE HAVED SET SAMPLING TIME AS 84 ADC CYCLES for channel 1
		ADC1_CR2 |=(1U << EOCS);//EOCS = 1 means EOC is set after each individual conversion, not at the end of the entire sequence


		ADC1_CR2 |=(1U<<0); // ADC1 enable;
	}

void ADC_ITR_Init(void)
{
 ADC_Init();
 ADC1_CR1 |=(1U<<INTERRUPT_EN_EOC);

 NVIC_ISER0|=(1U<<ADC_IRQ);
}

uint16_t ADC_Read(void)
	{

	ADC1_CR2 |=(1U<<SWSTART); // sequence started

	while(!(ADC1_SR & (1U<<EOC)))
	{
	}

	return (uint16_t) ADC1_DR;

	}

void ADC_ReadMulti(uint16_t *results)
	{
	if(results == NULL)
		return;
	ADC1_CR2 |=(1U << SWSTART);
	for(int i=0;i<2;i++)
	{
		while(!(ADC1_SR & (1U<<EOC)))
			{
			}
		results[i]=ADC1_DR;
	}

	}
void ADC_StartConversion(void)
{
	ADC1_CR2 |=(1U << SWSTART);
}

