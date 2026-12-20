#include "gc.h"

int main() {
    gc_init();
    char *big = gc_alloc(1024 * 1024);
    for (int i = 0; i < 1024 * 1024; i++) big[i] = (char)(i + 1);

    gc_run();

    unsigned long sum = 0;
    for (int i = 0; i < 1024 * 1024; i += 4096) {
        sum += (unsigned char)big[i];
    }

    gc_end();

    /* big[4096*k] = (char)(4096*k + 1) = 1 for every k → sum = 256 */
    return sum == 256 ? 0 : 1;
}
