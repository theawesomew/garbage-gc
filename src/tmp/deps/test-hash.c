#include "hash.h"
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

int main () {
	void *ptr = malloc(0x20);
	uintptr_t h = hash(ptr);
	printf("%u\n", h);

	// How big can the arrays get?
	
	uintptr_t arr[2 << 16] = { 0 }; 

	for (int i = 0; i < 10; ++i) {
		printf("%u\n", arr[i]);
	}

	return 0;
}
