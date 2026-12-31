#include "quant.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int g_fails = 0;

static void expect_true(int cond, const char *msg) {
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        g_fails++;
    }
}

static void expect_near(float got, float want, float tol, const char *msg) {
    float diff = fabsf(got - want);
    if (!(diff <= tol)) {
        fprintf(stderr, "FAIL: %s (got %.9g want %.9g)\n", msg, got, want);
        g_fails++;
    }
}

static float scalar_dot(const float *a, const float *b, int n) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) sum += a[i] * b[i];
    return sum;
}

static void fill_x(float *x, int n) {
    for (int i = 0; i < n; i++) {
        x[i] = ((i % 17) - 8) * 0.125f;
    }
}

static void test_row_sizes(void) {
    expect_true(gguf_type_block_size(GGUF_TYPE_Q4_K) == 256, "Q4_K block size");
    expect_true(gguf_type_quant_size(GGUF_TYPE_Q4_K) == 144, "Q4_K quant size");
    expect_true(gguf_type_row_size(GGUF_TYPE_Q4_K, 256) == 144, "Q4_K row size");
    expect_true(gguf_type_row_size(GGUF_TYPE_Q4_0, 32) == 18, "Q4_0 row size");
    expect_true(gguf_type_row_size(GGUF_TYPE_F32, 8) == 32, "F32 row size");
}

static void test_q4_0(void) {
    block_q4_0 blk;
    float deq[32];
    float x[32];
    memset(&blk, 0, sizeof(blk));
    blk.d = fp32_to_fp16(0.5f);
    for (int i = 0; i < 16; i++) {
        blk.qs[i] = (uint8_t)((i & 0xF) | (((15 - i) & 0xF) << 4));
    }
    dequantize_row_q4_0(&blk, deq, 32);
    expect_near(deq[0], 0.5f * (0 - 8), 1e-6f, "Q4_0 first weight");
    expect_near(deq[16], 0.5f * (15 - 8), 1e-6f, "Q4_0 high nibble");
    fill_x(x, 32);
    float fused = vec_dot(&blk, x, 32, GGUF_TYPE_Q4_0);
    float ref = scalar_dot(deq, x, 32);
    expect_near(fused, ref, 1e-4f, "Q4_0 fused vs dequant dot");
}

static void test_q8_0(void) {
    block_q8_0 blk;
    float deq[32];
    float x[32];
    memset(&blk, 0, sizeof(blk));
    blk.d = fp32_to_fp16(0.25f);
    for (int i = 0; i < 32; i++) blk.qs[i] = (int8_t)(i - 16);
    dequantize_row_q8_0(&blk, deq, 32);
    expect_near(deq[0], 0.25f * -16.0f, 1e-6f, "Q8_0 first weight");
    fill_x(x, 32);
    float fused = vec_dot(&blk, x, 32, GGUF_TYPE_Q8_0);
    float ref = scalar_dot(deq, x, 32);
    expect_near(fused, ref, 1e-4f, "Q8_0 fused vs dequant dot");
}

static void test_f32(void) {
    float w[8] = {1, -2, 3, -4, 5, -6, 7, -8};
    float x[8];
    fill_x(x, 8);
    float fused = vec_dot_f32_f32(w, x, 8);
    float ref = scalar_dot(w, x, 8);
    expect_near(fused, ref, 1e-5f, "F32 fused vs scalar dot");
}

static void test_q4_k(void) {
    block_q4_K blk;
    float deq[256];
    float x[256];
    memset(&blk, 0, sizeof(blk));
    blk.d = fp32_to_fp16(0.125f);
    blk.dmin = fp32_to_fp16(0.0625f);
    /* scales/mins of 1 for the first four groups, packed 6-bit. */
    blk.scales[0] = 1;
    blk.scales[1] = 1;
    blk.scales[2] = 1;
    blk.scales[3] = 1;
    blk.scales[4] = 1;
    blk.scales[5] = 1;
    blk.scales[6] = 1;
    blk.scales[7] = 1;
    for (int i = 0; i < 128; i++) blk.qs[i] = (uint8_t)(i * 3);
    dequantize_row_q4_K(&blk, deq, 256);
    fill_x(x, 256);
    float fused = vec_dot_q4_K_f32(&blk, x, 256);
    float ref = scalar_dot(deq, x, 256);
    expect_near(fused, ref, 1e-3f, "Q4_K fused vs dequant dot");
    /* Measured on Windows test machine MinGW GCC 6.3.0, 2026-12-31. */
    expect_near(fused, -4.609375f, 1e-5f, "Q4_K fused golden");
    expect_near(ref, -4.609375f, 1e-5f, "Q4_K dequant golden");
}

static void test_q6_k(void) {
    block_q6_K blk;
    float deq[256];
    float x[256];
    memset(&blk, 0, sizeof(blk));
    blk.d = fp32_to_fp16(0.0625f);
    for (int i = 0; i < 16; i++) blk.scales[i] = (int8_t)((i % 5) - 2);
    for (int i = 0; i < 128; i++) blk.ql[i] = (uint8_t)(i * 5);
    for (int i = 0; i < 64; i++) blk.qh[i] = (uint8_t)(i * 7);
    dequantize_row_q6_K(&blk, deq, 256);
    fill_x(x, 256);
    float fused = vec_dot_q6_K_f32(&blk, x, 256);
    float ref = scalar_dot(deq, x, 256);
    expect_near(fused, ref, 1e-3f, "Q6_K fused vs dequant dot");
    /* Measured on Windows test machine MinGW GCC 6.3.0, 2026-12-31. */
    expect_near(fused, -46.8828125f, 1e-5f, "Q6_K fused golden");
    expect_near(ref, -46.8828125f, 1e-5f, "Q6_K dequant golden");
}

static void test_q2_k_q3_k(void) {
    block_q2_K b2;
    block_q3_K b3;
    float deq2[256];
    float deq3[256];
    float x[256];
    memset(&b2, 0, sizeof(b2));
    memset(&b3, 0, sizeof(b3));
    b2.d = fp32_to_fp16(0.5f);
    b2.dmin = fp32_to_fp16(0.25f);
    b3.d = fp32_to_fp16(0.5f);
    for (int i = 0; i < 16; i++) b2.scales[i] = (uint8_t)(0x11 * (i % 4));
    for (int i = 0; i < 64; i++) {
        b2.qs[i] = (uint8_t)(i * 9);
        b3.qs[i] = (uint8_t)(i * 5);
    }
    for (int i = 0; i < 32; i++) b3.hmask[i] = (uint8_t)(i * 3);
    for (int i = 0; i < 12; i++) b3.scales[i] = (uint8_t)(i + 1);
    dequantize_row_q2_K(&b2, deq2, 256);
    dequantize_row_q3_K(&b3, deq3, 256);
    fill_x(x, 256);
    expect_near(vec_dot(&b2, x, 256, GGUF_TYPE_Q2_K), scalar_dot(deq2, x, 256),
                1e-3f, "Q2_K fallback vs dequant dot");
    expect_near(vec_dot(&b3, x, 256, GGUF_TYPE_Q3_K), scalar_dot(deq3, x, 256),
                1e-3f, "Q3_K fallback vs dequant dot");
}

int main(void) {
    test_row_sizes();
    test_q4_0();
    test_q8_0();
    test_f32();
    test_q4_k();
    test_q6_k();
    test_q2_k_q3_k();
    if (g_fails) {
        fprintf(stderr, "%d quant tests failed\n", g_fails);
        return 1;
    }
    printf("quant tests passed\n");
    return 0;
}
