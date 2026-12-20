#ifndef GC
#define GC

#include "shared.h"
#include "tree.h"

#include<stddef.h>
#include<stdlib.h>
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<setjmp.h>
#include<string.h>
#include<ucontext.h>

typedef struct GarbageGC {
	void *stack_bottom;
	size_t size;
	//Entry *traced_objects; // We sort this by the base address on every run
	Tree *traced_objects;
} GarbageGC;

void gc_init();
void *gc_alloc(size_t size);
void gc_run();
void gc_end();

#endif
