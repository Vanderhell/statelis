#include "pc_classify_nearest3_i32.h"

#include <stdint.h>

static uint64_t distance(int32_t a, int32_t b)
{
    int64_t d = (int64_t)a - (int64_t)b;
    return d < 0 ? (uint64_t)(-d) : (uint64_t)d;
}

int main(void)
{
    int32_t sample;
    int32_t a;
    int32_t b;
    int32_t c;
    uint64_t checks = 0u;

    for (sample = -32; sample <= 31; ++sample) {
        for (a = -32; a <= 31; ++a) {
            for (b = -32; b <= 31; ++b) {
                for (c = -32; c <= 31; ++c) {
                    uint8_t actual = UINT8_C(0xff);
                    uint8_t expected = UINT8_C(0);
                    uint64_t best = distance(sample, a);
                    uint64_t candidate = distance(sample, b);
                    if (candidate < best) {
                        best = candidate;
                        expected = UINT8_C(1);
                    }
                    candidate = distance(sample, c);
                    if (candidate < best) expected = UINT8_C(2);
                    if (!pc_classify_nearest3_i32(sample, a, b, c,
                                                  &actual) ||
                        actual != expected) {
                        return 1;
                    }
                    ++checks;
                }
            }
        }
    }

    return checks == UINT64_C(16777216) ? 0 : 2;
}
