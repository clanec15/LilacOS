#include <stdint.h>
#include "../drivers/uart.h"
#include "../lib/kprint.h"
void exception(uint32_t cause, uint32_t epc, uint32_t status, uint32_t badvaddr)
{
	uint32_t excCode = (cause >> 2) & 0x1f;

	uart_puts("[---   EXCEPTION   ---]\n");
	uart_puts("[X] EXCEPTION CODE: ");
	hexPrint(excCode);
	uart_puts("\n[1] EPC: ");
	hexPrint(epc);
	uart_puts("\n[2] STATUS: ");
	hexPrint(status);
	uart_puts("\n[3] BADVADDR: ");
	hexPrint(badvaddr);
	uart_puts("\n[4] CAUSE: ");
	hexPrint(cause);
	uart_putc('\n');
}