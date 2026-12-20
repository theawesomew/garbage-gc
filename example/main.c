#include "gc.h"

struct TestStruct {
	struct TestStruct *next;
	int value;
};

struct TestStruct *add (struct TestStruct *ts, int value) {
	struct TestStruct *result = (struct TestStruct *)gc_alloc(sizeof(struct TestStruct));
	result->next = NULL;
	result->value = value;

	struct TestStruct *last = ts;
	while (last->next != NULL) {
		last = last->next;
	}

	last->next = result;
	return result;
}

int main () {
	gc_init();

	struct TestStruct *list = (struct TestStruct *)gc_alloc(sizeof(struct TestStruct));
	list->next = NULL;
	list->value = 1;

	for (int i = 2; i < 99; ++i) {
		add(list, i);
	}

	struct TestStruct *last = add(list, 100);

	last->next = list;

	gc_run();

	gc_end();
	return 0;
}
