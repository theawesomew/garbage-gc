#include "gc.h"

int main() {
    gc_init();
    for (int i = 0; i < 500; i++) {
        int *p = gc_alloc(sizeof(int));
        *p = i;
    }
    gc_run();
    for (int i = 0; i < 500; i++) {
        int *p = gc_alloc(sizeof(int));
        *p = i;
    }
    gc_run();
    gc_end();
    return 0;
}
