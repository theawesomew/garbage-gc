#include "gc.h"

int main() {
    gc_init();
    void *keep = gc_alloc(1024);
    for (int i = 0; i < 1000; i++) {
        void *junk = gc_alloc(1024);
    }
    gc_run();
    ((char *)keep)[0] = 'x';
    gc_end();
    return 0;
}
