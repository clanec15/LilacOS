#include "../drivers/uart.h"
#include "../lib/kprint.h"

extern void timer_init(void);
extern void shell(void);

void kmain(void)
{
	uart_puts("Hello From Lilac OS!!\n");
	timer_init();
	shell();
}