#include "../drivers/uart.h"
#include "../lib/liblic.h"
#include "../lib/kprint.h"
#include <stdint.h>
#define BUF_SIZE 128
extern volatile uint32_t tick;

void shell()
{
	int len = 0;
	char buf[BUF_SIZE];
	uart_puts("shelly >> ");
	while (1)
	{

		char in = uart_getc();
		switch (in)
		{
		case '\n':
		case '\r':
		{
			uart_putc('\n');
			if (len > 0)
			{
				buf[len] = '\0';
				len = 0;
				if (kstrcmp(buf, "help") == 0)
				{
					uart_puts("help: Print Available Commands\nticks: Print Current system tick\nsyscall: Test\nclear: Clear Terminal\n");
				}
				else if (kstrcmp(buf, "ticks") == 0)
				{
					udecPrint(tick);
					uart_putc('\n');
				}
				else if (kstrcmp(buf, "syscall") == 0)
				{
					__asm__ __volatile__("syscall");
				}
				else if (kstrcmp(buf, "clear") == 0)
				{
					uart_puts("\033[2J\033[H");
				}
				else
				{
					uart_puts("Unknown Command\n");
				}
			}
		}
			uart_puts("shelly >> ");
			break;
		case '\b':
		case 0x7f:
		{
			if (len > 0)
			{
				len--;
				uart_puts("\b \b");
			}
		}
		break;
		default:
		{
			if (len < BUF_SIZE - 1)
			{
				{
					if (in >= 0x20 && in <= 0x7e)
					{
						buf[len++] = in;
						uart_putc(in);
					}
				}
			}
		}
		break;
		}
	}
}