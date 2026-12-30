#include "call.h"

int main(void)
{
    char filename[5][MAX_COMMAND_LENGTH] = {
        "/", "/dir5", "/dir5/dir1", "/dir5/dir1/file1", "/dir5/dir8/dir12/file2"
    };
    const int expected[5] = {0, 1, 5, 13, 14};
    int passed = 0;
    for (int i = 0; i < 5; ++i) {
        int actual = open_t(filename[i]);
        printf("open '%s': got %d, expected %d [%s]\n",
               filename[i], actual, expected[i], actual == expected[i] ? "PASS" : "FAIL");
        passed += actual == expected[i];
    }
    printf("%d/5 open cases passed\n", passed);
    return passed == 5 ? 0 : 1;
}
