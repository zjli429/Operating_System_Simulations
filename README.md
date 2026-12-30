# Operating System Simulations 

Coursework for **CSCI 3150 Introduction to Operating Systems**, Autumn 2026.

## Contents

| Assignment | Topic | Files |
|------------|-------|-------------|
| PA3 | MLFQ scheduler | `scheduler-impl.c` |
| PA4 | Single-level lazy paging simulator | `kernel.c` |
| Project | Simple File System | `call.c` |

## PA3 — MLFQ Scheduler

Implements a Multi-Level Feedback Queue scheduler with:

- Priority-ordered queues, round-robin within a queue
- New jobs at the top queue; simultaneous arrivals ordered by smallest PID
- Demotion when a job exhausts its time allotment at a level
- Periodic priority boost every `S` ms, re-sorting all jobs by PID
- Details about implementation in specifications pdf

Input: `process.file`, `queue.cfg`. Output: `output.log` in the format
`Time_slot:x-y, pid:x1, arrival-time:x2, remaining_time:x3`.

Compile and run with the supplied `Makefile`:

```bash
make
./Scheduler process.file queue.cfg
```

## PA4 — Virtual Memory Simulator

Implements a single-level, lazily mapped paging simulator shared across
processes:

- `proc_create_vm` — reserve virtual pages, allocate page table, assign PID
- `vm_read` / `vm_write` — validate the whole request first, then first-fit
  map touched pages (zero-filling newly mapped frames) and copy bytes
- `proc_exit_vm` — release mapped frames and the full reservation, free the
  page table, reuse PID/frames

```bash
make
./Demo
make public-tests
```

## Project — Simple File System (SFS)

Implements two functions in `call.c` for a simulated disk image `HD`
(Not uploaded due to file size constraints):

- `int open_t(char *pathname)` — resolve an absolute pathname to an inode
  number
- `int read_t(int i_number, int offset, void *buf, int count)` — read up to
  `count` bytes from the file at `offset`

Read-only: no file creation, allocation, or disk modification. Supports
direct and indirect blocks and directory entries.

Test with the supplied fixtures:

```bash
cc -std=c11 -Wall -Wextra -g -o open_test open_test.c call.c
cc -std=c11 -Wall -Wextra -g -o read_test read_test.c call.c
./open_test
./read_test > test_result.txt
cmp expected_result.txt test_result.txt
```
