#include "uart.h"
#include "gpio.h"

#define RX_BUFFER_SIZE 64

volatile uint8_t rx_buffer[RX_BUFFER_SIZE];

volatile uint8_t rx_head=0;
volatile uint8_t rx_tail=0;

volatile uint32_t rx_overflow_count =0;

volatile uint32_t uart_pe_count=0;
volatile uint32_t uart_fe_count=0;
volatile uint32_t uart_ore_count=0;
volatile uint32_t uart_ne_count=0;


#define TX_BUFFER_SIZE 64

volatile uint8_t tx_buffer[TX_BUFFER_SIZE];
volatile uint8_t tx_head=0;
volatile uint8_t tx_tail=0;

void USART2_IRQHandler(void)
{
	uint32_t status=USART2_SR;
	uint8_t data=0;
	if(status & 0xFU)
	{
		if(status & (1U<<0))
		 uart_pe_count++;

		if(status & (1U<<1))
		 uart_fe_count++;


        if(status & (1U << 2))
            uart_ne_count++;

        if(status & (1U << 3))
            uart_ore_count++;

        data=USART2_DR;
	}
	else if(status & (1U<<5)) //RX section
	{
		data=USART2_DR;

		uint8_t next_head;

		next_head=(rx_head+1U) % RX_BUFFER_SIZE;

		if(next_head != rx_tail)
		{
			rx_buffer[rx_head]=data;
			rx_head= next_head;
		}
		else
		{
			rx_overflow_count++;
		}

	}
	if((status & (1U<<7)) && (USART2_CR1 & (1U <<7))) //TXE section
	{

		if(tx_head != tx_tail)
		{
			data=tx_buffer[tx_tail];
			USART2_DR = data;
			tx_tail=(tx_tail+1) % TX_BUFFER_SIZE;
		}
		else
		{
			USART2_CR1 &= ~(1U<<7);
		}

	}

}




uint8_t USART2_QueueChar(uint8_t data)
{

	uint8_t next_head;

	next_head=(tx_head+1U) % TX_BUFFER_SIZE;

	if(next_head == tx_tail)
			return 0;

	tx_buffer[tx_head]=data;

	tx_head=next_head;

	USART2_CR1 |= (1U<<7);

	return 1;

}

uint8_t USART2_QueueString(const char *str)
{
    while (*str)
    {
        if (!USART2_QueueChar(*str))
            return 0;

        str++;
    }

    return 1;
}


uint8_t USART2_RxDequeue(uint8_t *data)
{
    if(rx_head == rx_tail)
        return 0;

    *data = rx_buffer[rx_tail];

    rx_tail = (rx_tail + 1U) % RX_BUFFER_SIZE;

    return 1;
}


void USART2_Init(void)
{

	 GPIO_Config_t pin_config2={
		 .pin=2,
		 .mode=GPIO_MODE_AF,
		 .pull=GPIO_NOPULL,
		 .speed=GPIO_SPEED_LOW,
		 .output_type=GPIO_PUSH_PULL,
		 .alternate=7
	 };
	 GPIO_Config_t pin_config3={
			 	 .pin=3,
			 	 .mode=GPIO_MODE_AF,
			 	 .pull=GPIO_NOPULL,
			 	 .speed=GPIO_SPEED_LOW,
			 	 .output_type=GPIO_PUSH_PULL,
			 	 .alternate=7
	 };
	 RCC_AHB1ENR |=(1U<<0); //CLK for GPIOA

	 GPIO_Init(GPIOA,&pin_config2);
	 GPIO_Init(GPIOA,&pin_config3);
	 RCC_APB1ENR |=(1U<<17);//CLK FOR USART2

	 USART2_CR1 &=~(1U<<13);// USART disable
	 uint32_t bcal=0;
	 bcal=(22U<<4)|(13U<<0);

	 USART2_BRR	=bcal;// baud rate =115200

	 USART2_CR1 &=~(1U<<12);// 8-bit word length.

	 USART2_CR1 |=(3U<<2);//Receiver and transmitter enable

	 USART2_CR1 |=(1U<<13); //USART enable


}

void USART2_ITR_Init(void)
{
	USART2_Init();


	USART2_CR1 |= (1U<<5); //turning on RXNEIE
	USART2_CR3  |= (1U<<0); //interrupt for other error bits except parity
	NVIC_ISER1 |= (1U<<6); // turning ISR required number..


}





void USART2_Read(uint32_t *status,uint8_t *data)
{
	 *status=USART2_SR;
	 *data=USART2_DR;

}

void USART2_WriteChar(uint8_t msg)
{
	while(!(USART2_SR&(1<<7)))
	{
	}
	USART2_DR=msg;

}


void USART2_WriteString(const char *buffer)
{
	while(*buffer)
	{
		USART2_WriteChar(*buffer);
		buffer++;
	}
}


uint8_t USART2_IsDataAvailable(void)
{
	if(USART2_SR &(1<<5)) //checking read buffer consist anything or not..
		return 1;
	else
		return 0;
}

