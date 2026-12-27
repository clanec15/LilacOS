#include "../drivers/uart.h"
#include "../lib/kprint.h"



void kmain(void)
{
	uart_puts("Hello From Lilac OS!!\n");
	uart_puts("im gonna except\n");
	__asm__ volatile ("lw $t0, 0(%0)" :: "r"(0x80100001) : "$t0");
	uart_puts("I RECOVERED\n");
}