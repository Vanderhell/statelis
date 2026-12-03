#include <statelis/statelis_predict_median3_i32.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t rng_state = UINT32_C(0x948361a5);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t next_i32(void)
{
    const uint32_t value = next_u32();
    if (value <= (uint32_t)INT32_MAX) return (int32_t)value;
    return (int32_t)(-(int64_t)(UINT32_MAX - value + 1u));
}

static int32_t oracle(int32_t a, int32_t b, int32_t c)
{
    int32_t minimum = a < b ? a : b;
    int32_t maximum = a > b ? a : b;
    const int32_t lower_two = maximum < c ? maximum : c;
    return minimum > lower_two ? minimum : lower_two;
}

int main(void)
{
    static const int32_t edges[] = { INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX };
    uint32_t iteration;
    size_t i, j, k;
    int32_t a, b, c;

    for (a = -128; a < 128; ++a) {
        for (b = -128; b < 128; ++b) {
            for (c = -128; c < 128; ++c) {
                const int32_t got = statelis_predict_median3_i32(a, b, c);
                CHECK(got == oracle(a, b, c));
                CHECK(got == statelis_predict_median3_i32(c, a, b));
            }
        }
    }
    for (i = 0u; i < sizeof edges / sizeof edges[0]; ++i)
        for (j = 0u; j < sizeof edges / sizeof edges[0]; ++j)
            for (k = 0u; k < sizeof edges / sizeof edges[0]; ++k)
                CHECK(statelis_predict_median3_i32(edges[i], edges[j], edges[k]) == oracle(edges[i], edges[j], edges[k]));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        a = next_i32(); b = next_i32(); c = next_i32();
        CHECK(statelis_predict_median3_i32(a, b, c) == oracle(a, b, c));
        CHECK(statelis_predict_median3_i32(a, b, c) == statelis_predict_median3_i32(c, a, b));
    }
    return 0;
}
