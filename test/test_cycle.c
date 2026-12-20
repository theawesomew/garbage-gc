#include "gc.h"

typedef struct node {
    struct node *next;
    int value;
} node;

int main() {
    gc_init();
    for (int i = 0; i < 100; i++) {
        node *a = gc_alloc(sizeof(node));
        node *b = gc_alloc(sizeof(node));
        a->next = b;
        b->next = a;
        a->value = i;
        b->value = i;
    }
    gc_run();
    gc_end();
    return 0;
}
