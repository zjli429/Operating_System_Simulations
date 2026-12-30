#include "kernel.h"

static int map_pages(struct Kernel *kernel, int pid, int first_vpn, int last_vpn) {
    struct PageTable *pt = kernel->mm[pid].page_table;
    //check pte for every vpn, find free frame on first access
    for(int vpn = first_vpn; vpn <= last_vpn; vpn++) {
        if(pt->ptes[vpn].present == 0) { //first access
            int pfn = -1;
            for(int i = 0; i < KERNEL_SPACE_SIZE / PAGE_SIZE; i++) {
                if(kernel->occupied_pages[i] == 0) {
                    pfn = i;
                    break;
                }
            }
            if(pfn == -1) { //no free frame found, but usually wont happen because we reserved space
                return -1;
            }
            //zero the frame
            memset(kernel->space + pfn * PAGE_SIZE, 0, PAGE_SIZE);
            pt->ptes[vpn].PFN = pfn;
            pt->ptes[vpn].present = 1;
            kernel->occupied_pages[pfn] = 1;
        }
    }
    return 0;
}

int proc_create_vm(struct Kernel *kernel, int size) {
    /* TODO: validate, reserve capacity, allocate and initialize a page table.
     * Physical frames are assigned on first read/write, not at creation.
     */
    if (kernel == NULL || size <= 0 || size > VIRTUAL_SPACE_SIZE) {
        return -1;
    }
    int page_num = (size - 1) / PAGE_SIZE + 1; 
    if(page_num > KERNEL_SPACE_SIZE / PAGE_SIZE - kernel->allocated_pages) {
        return -1;
    }

    int pid = -1;
    for(int i = 0; i < MAX_PROCESS_NUM; i++) {
        if(kernel->running[i] == 0) {
            pid = i;
            break;
        }
    }
    if(pid == -1) {
        return -1;
    }
    //create the pagetable structure and the ptes array
    struct PageTable *pt = (struct PageTable *)malloc(sizeof(struct PageTable));
    if(pt == NULL) {
        return -1;
    }
    pt->ptes = (struct PTE *)malloc(page_num * sizeof(struct PTE));
    if(pt->ptes == NULL) {
        free(pt);
        return -1; 
    }
    
    for(int i = 0; i < page_num; i++) {
        pt->ptes[i].PFN = -1; 
        pt->ptes[i].present = 0; 
    }

    kernel->mm[pid].page_table = pt;
    kernel->mm[pid].size = size;
    kernel->running[pid] = 1;
    kernel->allocated_pages += page_num;
    return pid;
}

int vm_read(struct Kernel *kernel, int pid, char *addr, int size, char *buf) {
    /* TODO: validate the full range, map missing pages by first fit, then copy. */
    if(kernel == NULL || pid < 0 || pid >= MAX_PROCESS_NUM || kernel->running[pid] == 0 || size < 0) {
        return -1;
    }
    uintptr_t offset = (uintptr_t)addr;
    uintptr_t process_size = (uintptr_t)kernel->mm[pid].size;
/*        if(offset + size > kernel->mm[pid].size || offset < 0) {
        return -1;
    }*/
    if(offset> process_size || (uintptr_t)size > process_size - offset) { //overflow detection, offset is unsigned so no check for negative
        return -1;
    }

    if(size == 0) {
        return 0;
    }

    if(size > 0 && buf == NULL) {
        return -1;
    }

    int first_vpn = offset / PAGE_SIZE;
    int last_vpn = (offset + size - 1) / PAGE_SIZE;
    //finish mapping
    if (map_pages(kernel, pid, first_vpn, last_vpn) == -1) {
        return -1;
    }

    //start read
    int bytes_read = 0; //what bytes have been read so far； so bites_read+offset = curent position
    while (bytes_read < size) {
        int vpn = (offset + bytes_read) / PAGE_SIZE; 
        int pfn = kernel->mm[pid].page_table->ptes[vpn].PFN;
        int page_offset = (offset + bytes_read) % PAGE_SIZE; //vpn and page offset of curent positon
        int bytes_to_read = PAGE_SIZE - page_offset; 
        if (bytes_to_read > size - bytes_read) { //read entire page or all remaining bytes
            bytes_to_read = size - bytes_read;
        }
        memcpy(buf + bytes_read, kernel->space + pfn * PAGE_SIZE + page_offset, bytes_to_read);
        bytes_read += bytes_to_read;
    }
    return 0;
}

int vm_write(struct Kernel *kernel, int pid, char *addr, int size, char *buf) {
    /* TODO: validate the full range, map missing pages by first fit, then copy. */
    if(kernel == NULL || pid < 0 || pid >= MAX_PROCESS_NUM || kernel->running[pid] == 0 || size < 0) {
        return -1;
    }
    uintptr_t offset = (uintptr_t)addr;
    uintptr_t process_size = (uintptr_t)kernel->mm[pid].size;
    if(offset> process_size || (uintptr_t)size > process_size - offset) { //overflow detection, offset is unsigned so no check for negative
        return -1;
    }
    if(size == 0) {
        return 0;
    }
    if(size > 0 && buf == NULL) {
        return -1;
    }

    int first_vpn = offset / PAGE_SIZE;
    int last_vpn = (offset + size - 1) / PAGE_SIZE;
    if (map_pages(kernel, pid, first_vpn, last_vpn) == -1) {
        return -1;
    }
    int bytes_write = 0; //what bytes have been read so far； so bites_read+offset = curent position
    while (bytes_write < size) {
        int vpn = (offset + bytes_write) / PAGE_SIZE; 
        int pfn = kernel->mm[pid].page_table->ptes[vpn].PFN;
        int page_offset = (offset + bytes_write) % PAGE_SIZE; //vpn and page offset of curent positon
        int bytes_to_write = PAGE_SIZE - page_offset; 
        if (bytes_to_write > size - bytes_write) { //read entire page or all remaining bytes
            bytes_to_write = size - bytes_write;
        }
        memcpy( kernel->space + pfn * PAGE_SIZE + page_offset, buf + bytes_write, bytes_to_write);
        bytes_write += bytes_to_write;
    }
    return 0;
}

int proc_exit_vm(struct Kernel *kernel, int pid) {
    /* TODO: free mapped frames, release the table and reservation, reset PID. */
    if(kernel == NULL || pid < 0 || pid >= MAX_PROCESS_NUM || kernel->running[pid] == 0) {
        return -1;
    }
    struct PageTable *pt = kernel->mm[pid].page_table;
    int page_num = (kernel->mm[pid].size - 1) / PAGE_SIZE + 1;
    for(int i = 0; i < page_num; i++) {
        if(pt->ptes[i].present == 1) {
            int pfn = pt->ptes[i].PFN;
            kernel->occupied_pages[pfn] = 0; //free the frame
        }
    }
    free(pt->ptes);
    free(pt);
    kernel->mm[pid].page_table = NULL;
    kernel->mm[pid].size = 0;
    kernel->running[pid] = 0;
    kernel->allocated_pages -= page_num;

    return 0;
}
