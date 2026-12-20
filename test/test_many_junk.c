#include "gc.h"

int main() {
    gc_init();
    for (int i = 0; i < 1000; i++) {
        int *p = gc_alloc(64);
        *p = i;
    }
    gc_run();
    gc_end();
    return 0;
}
