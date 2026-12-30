#include "kernel.h"

int KERNEL_SPACE_SIZE = 8192;
int VIRTUAL_SPACE_SIZE = 512;
int PAGE_SIZE = 32;
int MAX_PROCESS_NUM = 8;

struct Kernel *init_kernel(void) {
    if (PAGE_SIZE <= 0 || KERNEL_SPACE_SIZE <= 0 || VIRTUAL_SPACE_SIZE <= 0 ||
        MAX_PROCESS_NUM <= 0 || KERNEL_SPACE_SIZE % PAGE_SIZE != 0) return NULL;
    struct Kernel *k = calloc(1, sizeof *k);
    if (!k) return NULL;
    k->space = calloc((size_t)KERNEL_SPACE_SIZE, 1);
    k->occupied_pages = calloc((size_t)(KERNEL_SPACE_SIZE / PAGE_SIZE), 1);
    k->running = calloc((size_t)MAX_PROCESS_NUM, 1);
    k->mm = calloc((size_t)MAX_PROCESS_NUM, sizeof *k->mm);
    if (!k->space || !k->occupied_pages || !k->running || !k->mm) {
        destroy_kernel(k);
        return NULL;
    }
    return k;
}

void destroy_kernel(struct Kernel *k) {
    if (!k) return;
    if (k->mm) {
        for (int i = 0; i < MAX_PROCESS_NUM; ++i) {
            if (k->mm[i].page_table) {
                free(k->mm[i].page_table->ptes);
                free(k->mm[i].page_table);
            }
        }
    }
    free(k->space); free(k->occupied_pages); free(k->running); free(k->mm); free(k);
}

void get_kernel_free_space_info(struct Kernel *k, char *buf) {
    if (!k || !buf) return;
    int written = sprintf(buf, "free space: ");
    int count = KERNEL_SPACE_SIZE / PAGE_SIZE, runs = 0;
    for (int i = 0; i < count;) {
        if (k->occupied_pages[i]) { ++i; continue; }
        int begin = i;
        while (i < count && !k->occupied_pages[i]) ++i;
        written += sprintf(buf + written, "%s(addr:%d, size:%d)",
                           runs++ ? " -> " : "", begin * PAGE_SIZE, (i - begin) * PAGE_SIZE);
    }
    if (!runs) written += sprintf(buf + written, "none");
    sprintf(buf + written, "\n");
}

void print_kernel_free_space(struct Kernel *k) {
    if (!k) return;
    size_t capacity = 64u * ((size_t)(KERNEL_SPACE_SIZE / PAGE_SIZE) + 1u);
    char *buf = malloc(capacity);
    if (!buf) return;
    get_kernel_free_space_info(k, buf);
    fputs(buf, stdout);
    free(buf);
}

void print_memory_mappings(struct Kernel *k, int pid) {
    if (!k || pid < 0 || pid >= MAX_PROCESS_NUM || !k->running[pid]) {
        puts("The process is not running");
        return;
    }
    printf("Memory mappings of process %d\n", pid);
    int pages = (k->mm[pid].size - 1) / PAGE_SIZE + 1;
    for (int i = 0; i < pages; ++i) {
        struct PTE pte = k->mm[pid].page_table->ptes[i];
        if (!pte.present) printf("virtual page %d: Not present\n", i);
        else printf("virtual page %d -> physical page %d\n", i, pte.PFN);
    }
}
