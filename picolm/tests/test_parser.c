#include "model.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_fails = 0;

static void expect_true(int cond, const char *msg) {
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        g_fails++;
    }
}

static int write_file(const char *path, const void *data, size_t n) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    size_t w = fwrite(data, 1, n, f);
    fclose(f);
    return w == n ? 0 : -1;
}

static void test_missing_file(void) {
    model_t m;
    int rc = model_load(&m, "definitely-missing-femtolm.gguf", 0);
    expect_true(rc != 0, "missing file fails");
}

static void test_bad_magic(void) {
    const char *path = "femtolm_bad_magic.gguf";
    unsigned char buf[16];
    memset(buf, 0, sizeof(buf));
    buf[0] = 'N'; buf[1] = 'O'; buf[2] = 'P'; buf[3] = 'E';
    expect_true(write_file(path, buf, sizeof(buf)) == 0, "write bad magic");
    model_t m;
    int rc = model_load(&m, path, 0);
    expect_true(rc != 0, "bad magic fails");
    remove(path);
}

static void test_truncated_header(void) {
    const char *path = "femtolm_trunc.gguf";
    unsigned char buf[6] = { 'G', 'G', 'U', 'F', 0x03, 0x00 };
    expect_true(write_file(path, buf, sizeof(buf)) == 0, "write truncated header");
    model_t m;
    int rc = model_load(&m, path, 0);
    expect_true(rc != 0, "truncated header fails");
    remove(path);
}

static void test_truncated_counts(void) {
    const char *path = "femtolm_trunc_counts.gguf";
    unsigned char buf[16];
    memset(buf, 0, sizeof(buf));
    buf[0] = 'G'; buf[1] = 'G'; buf[2] = 'U'; buf[3] = 'F';
    buf[4] = 3;
    expect_true(write_file(path, buf, sizeof(buf)) == 0, "write truncated counts");
    model_t m;
    int rc = model_load(&m, path, 0);
    expect_true(rc != 0, "truncated counts fail");
    remove(path);
}

int main(void) {
    test_missing_file();
    test_bad_magic();
    test_truncated_header();
    test_truncated_counts();
    if (g_fails) {
        fprintf(stderr, "%d parser tests failed\n", g_fails);
        return 1;
    }
    printf("parser tests passed\n");
    return 0;
}
