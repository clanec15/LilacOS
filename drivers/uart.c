#include "./uart.h"
#define BASE_ADDR 0xb80003f8
#define THRE_MASK 0x20
#define DR_MASK 0x01
#define THR (*(volatile uint8_t *)(BASE_ADDR + 0x00u))
#define LSR (*(volatile uint8_t *)(BASE_ADDR + 0x05u))
#define RBR (*(volatile uint8_t *)(BASE_ADDR + 0x00u))



void uart_putc(char c)
{
	while((LSR & THRE_MASK) == 0){}
	THR = (uint8_t)c;
}

void uart_puts(const char *s)
{
	while(*s != '\0')
	{
		if(*s == '\n'){
			uart_putc('\r');
		}
		uart_putc(*s++);
	}
}

char uart_getc(void)
{
	while((LSR & DR_MASK) == 0){}
	return (char)RBR;
}