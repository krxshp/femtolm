#include "quant.h"

#include <math.h>
#include <stdio.h>
#include <stdint.h>

static int g_fails = 0;

static void expect_true(int cond, const char *msg) {
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        g_fails++;
    }
}

static void expect_eq_u16(uint16_t got, uint16_t want, const char *msg) {
    if (got != want) {
        fprintf(stderr, "FAIL: %s (got 0x%04X want 0x%04X)\n", msg, got, want);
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

int main(void) {
    expect_eq_u16(fp32_to_fp16(0.0f), 0x0000, "fp32 +0 to fp16");
    expect_eq_u16(fp32_to_fp16(-0.0f), 0x8000, "fp32 -0 to fp16");
    expect_near(fp16_to_fp32(0x0000), 0.0f, 0.0f, "fp16 +0 to fp32");
    expect_true(signbit(fp16_to_fp32(0x8000)), "fp16 -0 keeps sign");

    expect_eq_u16(fp32_to_fp16(1.0f), 0x3C00, "fp32 1.0 to fp16");
    expect_near(fp16_to_fp32(0x3C00), 1.0f, 0.0f, "fp16 1.0 to fp32");

    expect_eq_u16(fp32_to_fp16(-2.0f), 0xC000, "fp32 -2.0 to fp16");
    expect_near(fp16_to_fp32(0xC000), -2.0f, 0.0f, "fp16 -2.0 to fp32");

    expect_near(fp16_to_fp32(fp32_to_fp16(0.5f)), 0.5f, 0.0f, "roundtrip 0.5");
    expect_near(fp16_to_fp32(fp32_to_fp16(3.140625f)), 3.140625f, 0.0f,
                "roundtrip value exact in fp16");

    /* Overflow becomes Inf. */
    expect_eq_u16(fp32_to_fp16(1.0e20f), 0x7C00, "fp32 overflow to +Inf");
    expect_true(isinf(fp16_to_fp32(0x7C00)), "fp16 +Inf");
    expect_true(isinf(fp16_to_fp32(0xFC00)), "fp16 -Inf");

    /* Smallest positive normal fp16 is 2^-14. */
    expect_near(fp16_to_fp32(0x0400), 6.103515625e-05f, 0.0f, "fp16 min normal");

    if (g_fails) {
        fprintf(stderr, "%d fp16 tests failed\n", g_fails);
        return 1;
    }
    printf("fp16 tests passed\n");
    return 0;
}
