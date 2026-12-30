# Programming Assignment 4: student package

Complete the four TODO functions in `kernel.c`. The accompanying PDF is the full
specification; it defines every assessed boundary and error rule.

Unzip **PA4-code.zip**. The folder `PA4-code/` contains the starter code,
Makefile, this README and the public tests in `tests/test_public.c`. Then:

```sh
cd PA4-code
make
./Demo
make public-tests
```

The starter compiles but deliberately fails functional checks until implemented.
Submit only `kernel.c`. Keep your complete implementation and any private
helper functions in that file, without extra student-supplied files, external
libraries or custom build steps. No declaration, report, ZIP or executable is required.

For marking, your `kernel.c` replaces the starter in a clean copy of this
package. It must compile using the original, unmodified `Makefile`, `kernel.h`,
`utilities.c` and `demo.c`. The Makefile compiles the provided support files
together with your `kernel.c`; do not define another `main()` in `kernel.c`.

The default model has 8192 physical bytes, a maximum virtual process size of 512
bytes, 32-byte pages and 8 process slots. Tests can vary these settings before
kernel initialization. This is a **single-level** paging simulator.

Useful checks: invalid PIDs, a request ending exactly on a page boundary,
zero-length IO, repeated access, binary bytes including zero, fragmented frames,
and exit followed by PID/frame reuse. The public tests are examples, not the
complete marking suite.

The provided helpers print free space and mappings. The grader checks functional
state and byte contents; it does not require exact diagnostic-print formatting.

Use the course Linux environment or compatible Linux with a C11 compiler and
make. `make clean` removes locally built demo/test executables only.
