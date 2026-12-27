#include "../drivers/uart.h"

void kmain(void)
{
	uart_puts("Hello From Lilac OS!!\n");
	while(1){
		char in = uart_getc();
		if(in == '\r'){
			uart_puts("\r\n");
		} else {
			uart_putc(in);
		}
	}
}