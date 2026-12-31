#include "./liblicm.h"


int pow(int x, int y){
	if(y == 0) return 1;
	if(y == 1) return x;
	if(y == 2) return x*x;
	int result = 1;
	for(int i = 0; i < y; i++){
		result *= x;
	}
	return result;
}