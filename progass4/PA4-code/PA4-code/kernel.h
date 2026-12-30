#ifndef CSCI3150_KERNEL_H
#define CSCI3150_KERNEL_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int KERNEL_SPACE_SIZE;
extern int VIRTUAL_SPACE_SIZE;
extern int PAGE_SIZE;
extern int MAX_PROCESS_NUM;

struct PTE { int PFN; char present; };
struct PageTable { struct PTE *ptes; };
struct MMStruct { int size; struct PageTable *page_table; };
struct Kernel {
    char *space;
    int allocated_pages; /* Reserved pages, including pages not yet mapped. */
    char *occupied_pages; /* Physical frame bitmap: 0 free, 1 mapped. */
    char *running;
    struct MMStruct *mm;
};

/* Provided helpers: do not edit their implementation or these declarations. */
struct Kernel *init_kernel(void);
void destroy_kernel(struct Kernel *kernel);
void print_kernel_free_space(struct Kernel *kernel);
/* Caller supplies a buffer of at least 64 * (frame_count + 1) bytes. */
void get_kernel_free_space_info(struct Kernel *kernel, char *buf);
void print_memory_mappings(struct Kernel *kernel, int pid);

/* Implement only these four APIs in kernel.c; private helper functions are OK.
 * addr encodes a non-negative byte OFFSET, e.g. (char *)(uintptr_t)28.
 * It is not a host pointer to dereference. (char *)0 is a valid offset.
 * Success: create returns the lowest free PID; other APIs return 0.
 * Failure: return -1 with no externally visible state change.
 * Zero-length IO succeeds for a running PID and offset in [0, process_size],
 * permits buf == NULL, and allocates no physical frames.
 */
int proc_create_vm(struct Kernel *kernel, int size);
int vm_read(struct Kernel *kernel, int pid, char *addr, int size, char *buf);
int vm_write(struct Kernel *kernel, int pid, char *addr, int size, char *buf);
int proc_exit_vm(struct Kernel *kernel, int pid);

#endif
