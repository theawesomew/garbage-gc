#include "gc.h"

int main() {
    gc_init();
    for (int round = 0; round < 10; round++) {
        void **arr = gc_alloc(100 * sizeof(void *));
        for (int i = 0; i < 100; i++) {
            arr[i] = gc_alloc(32);
        }
        gc_run();
    }
    gc_end();
    return 0;
}
