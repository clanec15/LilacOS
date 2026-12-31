#include "./liblic.h"
#include "./liblicm.h"

int kstrcmp(const char *a, const char *b)
{
	const char *lhs = a;
	const char *rhs = b;
	while(*lhs != '\0' && *rhs != '\0'){
		if(*lhs != *rhs){
			return (unsigned char)*lhs - (unsigned char)*rhs;
		} else {
			lhs++;
			rhs++;
		}
	}
	return (unsigned char)*lhs - (unsigned char)*rhs;
}

int kstrlen(const char *in)
{
	const char* tmp = in;
	while(*tmp != '\0'){
		tmp++;
	}

	return tmp - in;
}

int stoint(const char *str, uint32_t *out)
{
	int base = 0;
	if(str == ((void*)0) || *str == '\0' || out == ((void*)0)){
		return -1;
	}

	if(str[0] == '0' && (str[1] == 'x' || str[1] == 'X')){
		base = 16;
		str+=2;
	} else {
		base = 10;
	}

	if(*str == '\0'){
		return -1;
	}

	uint32_t accum = 0;
	while(*str != '\0'){
		char cleaned = (*str >= 'A' && *str <= 'Z') ? (*str + ('a' - 'A')) : *str;
		int digit = 0;
		if(cleaned >= 48 && cleaned <= 57){
			digit = (cleaned - 48);
		} else if(cleaned >= 97 && cleaned <= 102 && base == 16){
			digit = ((cleaned - 97) + 10);
		} else {
			return -1;
		}

		if(accum > (0xFFFFFFFFU - digit)/base){
			return -1;
		}
		accum *= base;
		accum += digit;

		str++;
	}

	*out = accum;
	return 0;
}