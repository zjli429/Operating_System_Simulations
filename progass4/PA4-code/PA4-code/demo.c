#include "kernel.h"

int main(void) {
    struct Kernel *k = init_kernel();
    if (!k) { fputs("Kernel initialization failed\n", stderr); return 1; }
    int pid = proc_create_vm(k, 65);
    if (pid < 0) {
        puts("proc_create_vm failed. Complete the TODO functions in kernel.c.");
        destroy_kernel(k); return 1;
    }
    char input[12] = {'C','S','C','I',0,'3','1','5','0',1,2,3};
    char output[12] = {0};
    printf("Created PID %d: reserved=%d, before first access\n", pid, k->allocated_pages);
    print_memory_mappings(k, pid);
    if (vm_write(k, pid, (char *)(uintptr_t)28, 12, input) != 0 ||
        vm_read(k, pid, (char *)(uintptr_t)28, 12, output) != 0 ||
        memcmp(input, output, sizeof input) != 0) {
        fputs("Cross-page round trip failed\n", stderr);
        destroy_kernel(k); return 1;
    }
    puts("Cross-page round trip: PASS (12 binary bytes at offset 28)");
    print_memory_mappings(k, pid);
    print_kernel_free_space(k);
    if (proc_exit_vm(k, pid) != 0) { destroy_kernel(k); return 1; }
    printf("After exit: reserved=%d\n", k->allocated_pages);
    print_kernel_free_space(k);
    destroy_kernel(k);
    return 0;
}
