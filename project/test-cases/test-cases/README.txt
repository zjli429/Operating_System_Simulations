SFS self-tests — 4096-byte block setup

Extract Prog.zip and test-cases.zip into the same parent directory.
Copy code/* from test-cases into Prog, then run the commands inside Prog:

  cp test-cases/code/* Prog/
  cd Prog
  cc -std=c11 -Wall -Wextra -g -o open_test open_test.c call.c
  cc -std=c11 -Wall -Wextra -g -o read_test read_test.c call.c
  ./open_test
  ./read_test > test_result.txt
  cmp expected_read_result.txt test_result.txt

The unimplemented starter intentionally returns -1. Its tests should fail
cleanly; they cannot pass until you implement the two functions.
After implementation, both programs and cmp should exit with status 0.
read_test sends diagnostic messages to stderr and the historical output
to stdout. Do not add debug prints to stdout in your implementation when
comparing the output file. Fixture filename is lowercase: plato.txt.

See test-cases.pdf in this directory for paths, counts, and expected results.
These are public self-checks, not a complete grading suite. Keep HD and
headers unchanged. Use only the matching 4096-byte setup.
