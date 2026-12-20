#include "gc.h"

typedef struct node {
    struct node *next;
    int value;
} node;

int main() {
    gc_init();
    node *head = gc_alloc(sizeof(node));
    head->value = 0;
    head->next = NULL;
    node *cur = head;
    for (int i = 1; i < 100; i++) {
        node *n = gc_alloc(sizeof(node));
        n->value = i;
        n->next = NULL;
        cur->next = n;
        cur = n;
    }
    gc_run();
    int sum = 0;
    for (node *p = head; p; p = p->next) sum += p->value;
    gc_end();
    return sum == 4950 ? 0 : 1;
}
