#include "gc.h"

typedef struct {
    int *data;
    int n;
} bag;

int main() {
    gc_init();
    bag **bags = gc_alloc(100 * sizeof(bag *));
    for (int i = 0; i < 100; i++) {
        bags[i] = gc_alloc(sizeof(bag));
        bags[i]->n = 16;
        bags[i]->data = gc_alloc(16 * sizeof(int));
        for (int j = 0; j < 16; j++) bags[i]->data[j] = i * 16 + j;
    }
    gc_run();
    int total = 0;
    for (int i = 0; i < 100; i++)
        for (int j = 0; j < 16; j++)
            total += bags[i]->data[j];

    printf("%lld\n", total);
    gc_end();
    return total == 1279200 ? 0 : 1;
}
