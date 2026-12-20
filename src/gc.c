#include "gc.h"
// TODO: You need to replace the heap-allocated array of garbage collected object entries
// with a balanced binary tree to ensure that insert and search operations are O(log n)
// we can make iteration O(n) [instead of O(nlog n)] by creating a linked-list structure
// between nodes during insertion
//
// The rule for 'the next highest' value in a binary tree is `right from the node, as far left as you can go from there`
// From there, we can do something like this
// As you insert a new node: note the _last_ right you that you took during insert order and that is the node which you are _just_ larger than and note the last _left_ you took and that is the node you should be pointing at

const int NUMBER_OF_ENTRIES = 65536; GarbageGC *gc = NULL;

void gc_init () {
	void* stackbase = __builtin_frame_address(1);

	gc = (GarbageGC *)malloc(sizeof(GarbageGC));
	gc->stack_bottom = stackbase;
	gc->size = 0;
	gc->traced_objects = new_tree();
}

void *gc_alloc (size_t size) {
	void *addr = malloc(size);

	if (addr == NULL) {
		// `malloc` failed which we need to handle
	}

	Metadata metadata = (Metadata) {
		.size = size,
		.marked = 0
	};

	Entry *entry = (Entry *)malloc(sizeof(Entry));
	entry->meta = metadata;
	entry->address = (uintptr_t)addr;

	gc->traced_objects = insert(gc->traced_objects, entry);
	gc->size++;

	return addr;
}

/*int cmp (const void *a, const void *b) {
	Entry *at = (Entry *)a;
	Entry *bt = (Entry *)b;
	return (bt->address < at->address) - (at->address < bt->address);
}

Entry *binsearch (uintptr_t addr) {
	size_t low = 0;
	size_t high = gc->size;
	
	while (low < high) {
		size_t mid = (low + high) / 2;

		if (gc->traced_objects[mid].address > addr) {
			high = mid;
		} else if (gc->traced_objects[mid].address + gc->traced_objects[mid].meta.size <= addr) {
			low = mid + 1;
		} else {
			return &gc->traced_objects[mid];
		}
	}

	return NULL;
}*/

void print_entry (Entry entry) {
	printf("size = %u, ", entry.meta.size);
	printf("marked = %u, ", entry.meta.marked);
	printf("address = %p\n", entry.address);
}

void gc_free (Entry *entry) {
	free((void *)entry->address);
	gc->traced_objects = delete(gc->traced_objects, entry);
	gc->size--;
}

/*
 * Basic FIFO queue implementation
 *
 */

struct EntryListEl {
	struct EntryListEl *next;
	struct EntryListEl *prev;
	Entry *el;
};

struct EntryList {
	struct EntryListEl *start;
	struct EntryListEl *last;
};

struct EntryList *new_list () {
	struct EntryList *list = (struct EntryList *)malloc(sizeof(struct EntryList));
	list->start = NULL;
	list->last = NULL;
	return list;
}

void free_list (struct EntryList *list) {
	struct EntryListEl *current = list->start;

	while (current != NULL) {
		struct EntryListEl *prev = current;
		current = current->next;
		free(prev);
	}

	list->start = NULL;
	list->last = NULL;
	free(list);
}
	
void push (struct EntryList *list, Entry *entry) {
	struct EntryListEl *el = (struct EntryListEl *)malloc(sizeof(struct EntryListEl));
	struct EntryListEl *start = list->start;

	el->el = entry;
	el->next = start;
	el->prev = NULL;

	if (start != NULL) {
		start->prev = el;
	}

	if (list->last == NULL) {
		list->last = el;
	}

	list->start = el;
}

Entry *pop (struct EntryList *list) {
	Entry *entry = list->last->el;
	struct EntryListEl *last = list->last;

	list->last = list->last->prev;

	if (list->last != NULL) {
		list->last->next = NULL;
	} else {
		list->start = NULL;
	}

	free(last);

	return entry;
}

bool empty (struct EntryList *list) {
	return (list->start == NULL) && (list->last == NULL);
}

void mark_entry_and_children (Entry *entry) {
	struct EntryList *list = new_list();
	push(list, entry);

	while (!empty(list)) {
		Entry *current = pop(list);

		if (current->meta.marked) {	
			continue;
		}

		current->meta.marked = true;

		for (uintptr_t s = current->address; s + sizeof(uintptr_t) <= current->address + current->meta.size; s += sizeof(uintptr_t)) {
			uintptr_t addr;
			memcpy(&addr, (void *)s, sizeof(addr));
			Entry *child = search(gc->traced_objects, addr);

			if (child != NULL) push(list, child);
		}
	}

	free_list(list);
}

void gc_run () {
	ucontext_t context;
	getcontext(&context);

	for (int i = 0; i < 14; ++i) {
		if (i == 10) continue; // TODO: remove this exclusion of the RBP pointer to support `-fomit-frame-pointer` options in gcc when we change how we get the base address of the stack
		
		uintptr_t addr = (uintptr_t)context.uc_mcontext.gregs[i];
		Entry *entry = search(gc->traced_objects, addr);

		if (entry == NULL) {
			continue;
		}

		mark_entry_and_children(entry);
	}

	void *stack_top = __builtin_stack_address();
	void *aligned_top = (void *)(((uintptr_t)stack_top + 7) & ~(uintptr_t)7);

	for (void *s = gc->stack_bottom; s > aligned_top; s -= 8) {
		uintptr_t addr = *(uintptr_t *)s;
		Entry *entry = search(gc->traced_objects, addr);

		if (entry == NULL) {
			continue;
		}

		mark_entry_and_children(entry);
	}	

	Node *curr = gc->traced_objects->first;

	while (curr != NULL) {
		if (curr->value->meta.marked) {
			curr = curr->next;
			continue;
		}

		if (curr->left != NULL && curr->right != NULL) {
			gc_free(curr->value);
			continue;
		}

		Node *next = curr->next;
		gc_free(curr->value);
		curr = next;
	}


	for (Node *node = gc->traced_objects->first; node != NULL; node = node->next) {
		node->value->meta.marked = false;
	}
}

void gc_end () {
	for (Node *node = gc->traced_objects->first; node != NULL; node = node->next) {
		free((void *)node->value->address);
	}

	free_tree(gc->traced_objects);
	free(gc);
}
