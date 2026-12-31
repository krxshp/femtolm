#include "tensor.h"
#include "sampler.h"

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

static void test_vec_ops(void) {
    float a[4] = {1, 2, 3, 4};
    float b[4] = {4, 3, 2, 1};
    float out[4];
    vec_add(a, b, 4);
    expect_near(a[0], 5.0f, 0.0f, "vec_add");
    elemwise_mul(out, a, b, 4);
    expect_near(out[1], 15.0f, 0.0f, "elemwise_mul");
}

static void test_softmax(void) {
    float x[3] = {1.0f, 2.0f, 3.0f};
    softmax(x, 3);
    float sum = x[0] + x[1] + x[2];
    expect_near(sum, 1.0f, 1e-6f, "softmax sums to 1");
    expect_true(x[2] > x[1] && x[1] > x[0], "softmax preserves order");
}

static void test_rmsnorm(void) {
    float x[4] = {1, 2, 3, 4};
    float w[4] = {1, 1, 1, 1};
    float out[4];
    rmsnorm(out, x, w, 4);
    float ss = 0.0f;
    for (int i = 0; i < 4; i++) ss += x[i] * x[i];
    float scale = 1.0f / sqrtf(ss / 4.0f + 1e-5f);
    expect_near(out[0], x[0] * scale, 1e-5f, "rmsnorm first lane");
}

static void test_silu(void) {
    float x[2] = {0.0f, 1.0f};
    silu(x, 2);
    expect_near(x[0], 0.0f, 1e-6f, "silu(0)");
    expect_near(x[1], 1.0f / (1.0f + expf(-1.0f)), 1e-6f, "silu(1)");
}

static void test_rope(void) {
    float q[4] = {1, 0, 0, 1};
    float k[4] = {1, 0, 0, 1};
    float c[2] = {1, 1};
    float s[2] = {0, 0};
    rope(q, k, 2, 2, 2, c, s);
    expect_near(q[0], 1.0f, 1e-6f, "rope identity cos=1");
}

static void test_sampler(void) {
    sampler_t s;
    float logits[4] = {0.1f, 0.2f, 3.0f, 0.0f};
    sampler_init(&s, 0.0f, 0.9f, 42);
    expect_true(sampler_sample(&s, logits, 4) == 2, "greedy picks max logit");
}

int main(void) {
    test_vec_ops();
    test_softmax();
    test_rmsnorm();
    test_silu();
    test_rope();
    test_sampler();
    if (g_fails) {
        fprintf(stderr, "%d tensor/sampler tests failed\n", g_fails);
        return 1;
    }
    printf("tensor/sampler tests passed\n");
    return 0;
}
