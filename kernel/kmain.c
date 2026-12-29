#include "../drivers/uart.h"
#include "../lib/kprint.h"

extern void timer_init(void);

void kmain(void)
{
	uart_puts("Hello From Lilac OS!!\n");
	uart_puts("Interrupt Test\n");
	timer_init();
	while(1){};
}