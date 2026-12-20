#ifndef SHARED
#define SHARED

#include<stdint.h>
#include<stdlib.h>

typedef struct Metadata {
	size_t size;
	bool marked;
} Metadata;

typedef struct Entry {
	Metadata meta;
	uintptr_t address;
} Entry;

#endif
