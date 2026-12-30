#include "call.h"
#include <errno.h>

/* This fixture is an independent byte oracle for the supplied file1 only. */
int main(void)
{
    char filename[MAX_COMMAND_LENGTH] = "/dir5/dir1/file1";
    const int file_size = 1239081;
    const int offsets[10] = {0, 4100, 8500, 40965, 15, 100, 9000,
                             file_size - 50, file_size + 50, 10};
    const int counts[10] = {100, 1000, 300, 800, 5000, 50000, 60000,
                            10000, 10, MAX_FILE_SIZE - 100};
    const int expected[10] = {100, 1000, 300, 800, 5000, 50000, 60000,
                              50, 0, file_size - 10};
    unsigned char *buf = malloc((size_t)MAX_FILE_SIZE + 1);
    unsigned char *reference = malloc((size_t)file_size);
    if (!buf || !reference) {
        fprintf(stderr, "Cannot allocate test buffers\n");
        free(buf); free(reference);
        return 2;
    }
    int fd = open("plato.txt", O_RDONLY);
    struct stat st;
    if (fd < 0 || fstat(fd, &st) != 0 || st.st_size != file_size) {
        fprintf(stderr, "Need the supplied plato.txt in the working directory\n");
        if (fd >= 0) close(fd);
        free(buf); free(reference);
        return 2;
    }
    int loaded = 0;
    while (loaded < file_size) {
        ssize_t n = read(fd, reference + loaded, (size_t)(file_size - loaded));
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) {
            fprintf(stderr, "Cannot read fixture bytes\n");
            close(fd); free(buf); free(reference);
            return 2;
        }
        loaded += (int)n;
    }
    close(fd);
    int ino = open_t(filename);
    if (ino != 13) {
        fprintf(stderr, "open_t(file1) returned %d; expected inode 13. Implement open_t first.\n", ino);
        free(buf); free(reference);
        return 1;
    }
    int failures = 0;
    for (int i = 0; i < 10; ++i) {
        int off = offsets[i], cnt = counts[i];
        memset(buf, 0xA5, (size_t)MAX_FILE_SIZE + 1);
        int actual = read_t(ino, off, buf, cnt);
        /* Never use an error or oversized return as a buffer index/length. */
        if (actual < 0 || actual > cnt || actual > MAX_FILE_SIZE) {
            fprintf(stderr, "case %d: invalid/error return %d (requested %d)\n", i, actual, cnt);
            ++failures;
            continue;
        }
        int ok = actual == expected[i];
        if (ok && actual > 0)
            ok = memcmp(buf, reference + off, (size_t)actual) == 0;
        if (buf[cnt] != 0xA5) ok = 0;
        if (!ok) {
            fprintf(stderr, "case %d: length, bytes, or buffer-boundary mismatch\n", i);
            ++failures;
        }
        /* Keep historical expected_read_result.txt compatible, including bytes. */
        printf("====case %d: read %d bytes from %d offest=======\n", i, cnt, off);
        printf("read size: %d\t expected: %d\n\n", actual, expected[i]);
        printf("read bytes: ");
        if (actual > 0) fwrite(buf, 1, (size_t)actual, stdout);
        printf("\n\n");
    }
    fprintf(stderr, "%d/10 read cases passed (length and exact bytes)\n", 10 - failures);
    free(buf); free(reference);
    return failures == 0 ? 0 : 1;
}
