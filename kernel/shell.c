#include "../drivers/uart.h"
#include "../lib/liblic.h"
#include "../lib/kprint.h"
#include <stdint.h>
#define BUF_SIZE 128
#define MAX_ARGS 16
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
			char *argv[MAX_ARGS];
			int argc = 0;
			uart_putc('\n');
			if (len > 0)
			{
				buf[len] = '\0';
				len = 0;
				char *arr = buf;
				while (*arr != '\0' && argc < MAX_ARGS)
				{
					while (*arr == '\t' || *arr == 32)
					{
						arr++;
					}
					if (*arr == '\0')
						break;
					argv[argc] = arr;
					argc++;
					while (*arr != '\t' && *arr != 32)
					{
						if (*arr == '\0')
							break;
						arr++;
					}
					if (*arr != '\0')
					{
						*arr = '\0';
						arr++;
					}
				}
			}
			if (argc > 0)
			{

				if (kstrcmp(argv[0], "echo") == 0)
				{
					for (int i = 1; i < argc; i++)
					{
						uart_puts(argv[i]);
						if (i < argc - 1)
						{
							uart_putc(' ');
						}
					}
					uart_putc('\n');
				}
				else if (kstrcmp(argv[0], "help") == 0)
				{
					uart_puts("help: print this menu\nticks: Print current system tick\nsyscall: Test\necho: make the computer talk\nclear: Clears screen\nstoint: converts text to number\n");
				}
				else if (kstrcmp(argv[0], "ticks") == 0)
				{
					udecPrint(tick);
					uart_putc('\n');
				}
				else if (kstrcmp(argv[0], "syscall") == 0)
				{
					__asm__ __volatile__("syscall");
				}
				else if (kstrcmp(argv[0], "clear") == 0)
				{
					uart_puts("\033[2J\033[H");
				}
				else if (kstrcmp(argv[0], "stoint") == 0)
				{
					if (argc < 2)
					{
						uart_puts("Usage: stoint [HEX/DEC NUMBER]\n");
					}
					else
					{
						uint32_t out;
						int stat = stoint(argv[1], &out);
						if (stat == -1)
						{
							uart_puts("ERROR!\n");
						}
						else
						{
							udecPrint(out);
							uart_putc('\n');
						}
					}
				}
				else
				{
					uart_puts("Unknown Command...\n");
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