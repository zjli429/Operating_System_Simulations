#include "kernel.h"
#include <assert.h>

#define ADDR(x) ((char *)(uintptr_t)(x))

int main(void) {
    struct Kernel *k = init_kernel();
    assert(k);
    int pid = proc_create_vm(k, 65);
    assert(pid == 0 && k->allocated_pages == 3);
    for (int i = 0; i < 3; ++i) {
        assert(k->mm[pid].page_table->ptes[i].present == 0);
        assert(k->mm[pid].page_table->ptes[i].PFN == -1);
    }
    puts("PASS create and lazy initialization");

    char input[40], output[40];
    for (int i = 0; i < 40; ++i) input[i] = (char)i;
    memset(output, 0x55, sizeof output);
    assert(vm_write(k, pid, ADDR(25), 40, input) == 0);
    assert(vm_read(k, pid, ADDR(25), 40, output) == 0);
    assert(memcmp(input, output, 40) == 0);
    puts("PASS binary cross-page read/write");

    assert(vm_read(k, pid, ADDR(0), 32, output) == 0);
    assert(vm_read(k, pid, ADDR(0), 32, output) == 0);
    puts("PASS repeated page-aligned access");

    assert(vm_read(k, pid, ADDR(65), 0, NULL) == 0);
    assert(vm_read(k, pid, ADDR(65), 1, output) == -1);
    assert(vm_write(k, MAX_PROCESS_NUM, ADDR(0), 1, input) == -1);
    puts("PASS range and PID validation");

    assert(proc_exit_vm(k, pid) == 0 && k->allocated_pages == 0);
    assert(proc_exit_vm(k, pid) == -1);
    assert(proc_create_vm(k, 1) == 0);
    assert(vm_read(k, 0, ADDR(0), 1, output) == 0 && output[0] == 0);
    assert(proc_exit_vm(k, 0) == 0);
    puts("PASS release, PID reuse and zero-filled reused frame");
    destroy_kernel(k);
    puts("All public checks passed. Private tests also cover the full specification.");
    return 0;
}
