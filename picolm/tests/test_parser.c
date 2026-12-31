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

static void put_u32(unsigned char **p, unsigned int v) {
    (*p)[0] = (unsigned char)(v);
    (*p)[1] = (unsigned char)(v >> 8);
    (*p)[2] = (unsigned char)(v >> 16);
    (*p)[3] = (unsigned char)(v >> 24);
    *p += 4;
}

static void put_u64(unsigned char **p, unsigned long long v) {
    for (int i = 0; i < 8; i++) {
        (*p)[i] = (unsigned char)(v >> (8 * i));
    }
    *p += 8;
}

static void put_str(unsigned char **p, const char *s) {
    size_t n = strlen(s);
    put_u64(p, (unsigned long long)n);
    memcpy(*p, s, n);
    *p += n;
}

static void put_kv_u32(unsigned char **p, const char *key, unsigned int v) {
    put_str(p, key);
    put_u32(p, 4); /* GGUF_META_UINT32 */
    put_u32(p, v);
}

static int write_dims_gguf(const char *path, unsigned int n_embd, unsigned int n_heads,
                           unsigned int n_layers) {
    unsigned char buf[512];
    unsigned char *p = buf;
    memset(buf, 0, sizeof(buf));
    buf[0] = 'G'; buf[1] = 'G'; buf[2] = 'U'; buf[3] = 'F';
    p = buf + 4;
    put_u32(&p, 3);
    put_u64(&p, 0); /* n_tensors */
    put_u64(&p, 4); /* n_metadata */
    put_kv_u32(&p, "llama.embedding_length", n_embd);
    put_kv_u32(&p, "llama.attention.head_count", n_heads);
    put_kv_u32(&p, "llama.block_count", n_layers);
    put_kv_u32(&p, "llama.feed_forward_length", 32);
    size_t used = (size_t)(p - buf);
    size_t padded = (used + 31u) & ~31u;
    return write_file(path, buf, padded);
}

static void test_zero_heads(void) {
    const char *path = "femtolm_zero_heads.gguf";
    expect_true(write_dims_gguf(path, 64, 0, 2) == 0, "write zero heads");
    model_t m;
    int rc = model_load(&m, path, 0);
    expect_true(rc != 0, "zero heads fail");
    remove(path);
}

static void test_too_many_layers(void) {
    const char *path = "femtolm_many_layers.gguf";
    expect_true(write_dims_gguf(path, 64, 8, 65) == 0, "write too many layers");
    model_t m;
    int rc = model_load(&m, path, 0);
    expect_true(rc != 0, "too many layers fail");
    remove(path);
}

static void test_large_head_dim(void) {
    const char *path = "femtolm_large_head.gguf";
    expect_true(write_dims_gguf(path, 512, 1, 2) == 0, "write large head_dim");
    model_t m;
    int rc = model_load(&m, path, 0);
    expect_true(rc != 0, "head_dim over 256 fails");
    remove(path);
}

int main(void) {
    test_missing_file();
    test_bad_magic();
    test_truncated_header();
    test_truncated_counts();
    test_zero_heads();
    test_too_many_layers();
    test_large_head_dim();
    if (g_fails) {
        fprintf(stderr, "%d parser tests failed\n", g_fails);
        return 1;
    }
    printf("parser tests passed\n");
    return 0;
}
