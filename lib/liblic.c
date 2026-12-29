#include "./liblic.h"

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