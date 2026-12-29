#include <stdint.h>
#include "../drivers/uart.h"
#include "../lib/kprint.h"

typedef struct
{
	uint32_t gpr[32];
	uint32_t hi;
	uint32_t lo;
	uint32_t status;
	uint32_t cause;
	uint32_t epc;
	uint32_t badvaddr;
} TrapFrame;
volatile uint32_t tick;

void exception(TrapFrame *tp)
{
	uint32_t excCode = (tp->cause >> 2) & 0x1f;
	uint32_t bd_flag = (tp->cause & 0x80000000);

	if ((excCode == 0) & ((tp->cause & 0x8000) != 0))
	{
		__asm__ __volatile__(
			"mfc0 $t0, $9, 0\n\t"
			"li $t1, 5000000\n\t"
			"addu $t0, $t0, $t1\n\t"
			"mtc0 $t0, $11, 0\n\t"
			"ehb\n\t"
			:
			:
			: "$t0", "$t1");
		tick += 1;
		udecPrint(tick);
		uart_putc('\n');
		return;
	}

	uart_puts("[---   what   ---]\n");
	uart_puts("[X] EXCEPTION CODE: ");
	hexPrint(excCode);
	uart_putc('\n');
	uart_puts("[X] EXCEPTION TYPE: ");
	switch (excCode)
	{
	case 0:
	{
		uart_puts("INTERRUPT");
		break;
	}
	case 4:
		uart_puts("ADDRESS ERROR LOAD");
		break;
	case 5:
		uart_puts("ADDRESS ERROR STORE");
		break;

	case 8:
	case 9:
	{
		if (bd_flag)
		{
			uart_puts("Warning!\n");
			while (1)
			{
			}
		}
		else
		{
			uart_puts("Message!\n");
			tp->epc += 4;
			return;
		}
	}
	case 10:
		uart_puts("RESERVED INSTRUCTION");
		break;
	case 12:
		uart_puts("ARITHMETIC OVERFLOW");
		break;
	default:
		uart_puts("UNKNOWN CODE");
		break;
	}
	uart_puts("\n[1] EPC: ");
	hexPrint(tp->epc);
	uart_puts("\n[2] STATUS: ");
	hexPrint(tp->status);
	uart_puts("\n[3] BADVADDR: ");
	hexPrint(tp->badvaddr);
	uart_puts("\n[4] CAUSE: ");
	hexPrint(tp->cause);
	uart_putc('\n');
	while (1)
		;
}