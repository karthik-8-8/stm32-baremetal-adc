#include "adc.h"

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





int main(void)
{
SystemClock_Config();
ADC_Init();
USART2_Init();

uint16_t results[2];

while(1)
	{
		ADC_ReadMulti(results);
		USART2_WriteString("PA0: ");
		ADC_PrintValue(results[0]);
		USART2_WriteString("PA1: ");
		ADC_PrintValue(results[1]);

		USART2_WriteString("\r\n");

	}


}
