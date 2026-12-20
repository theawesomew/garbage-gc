#include "gc.h"

int main() {
    gc_init();
    gc_run();
    gc_run();
    gc_end();
    return 0;
}
