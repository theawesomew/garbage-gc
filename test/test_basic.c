#include "gc.h"

int main() {
    gc_init();
    int *x = gc_alloc(sizeof(int));
    *x = 42;
    gc_run();
    if (*x != 42) return 1;
    gc_end();
    return 0;
}
