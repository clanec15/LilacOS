#include "./kprint.h"
#include "../drivers/uart.h"

char lookup[] = "0123456789ABCDEF";

void hexPrint(uint32_t hex)
{
	uart_puts("0x");
	for(int shift = 28; shift >= 0; shift = shift - 4)
	{
		uint8_t nibble = (hex >> shift) & 0xF;
		uart_putc(lookup[nibble]);
	}
}

void udecPrint(uint32_t dec)
{
	char buf[11];
	if(dec == 0)
	{
		uart_putc('0');
	} else {
		int index = 0;

		while(dec > 0){
			int reminder = dec%10;
			buf[index] = reminder + '0';
			index++;
			dec/=10;
		}

		index -= 1;
		for(;index >= 0; index--){
			uart_putc(buf[index]);
		}		
	}
}

void decPrint(int32_t dec)
{
	if(dec < 0)
	{
		uart_putc('-');
		uint32_t newdec = (uint32_t)dec;
		newdec = -newdec;
		udecPrint(newdec);
	} else {
		udecPrint(dec);
	}	
}