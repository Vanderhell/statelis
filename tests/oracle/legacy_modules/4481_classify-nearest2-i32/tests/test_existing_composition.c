#include "pc_classify_nearest2_i32.h"

#include <stdint.h>

static uint64_t distance(int32_t a, int32_t b)
{
    int64_t d = (int64_t)a - (int64_t)b;
    return d < 0 ? (uint64_t)(-d) : (uint64_t)d;
}

int main(void)
{
    int32_t sample;
    int32_t first;
    int32_t second;
    uint64_t checks = 0u;

    for (sample = -128; sample <= 127; ++sample) {
        for (first = -128; first <= 127; ++first) {
            for (second = -128; second <= 127; ++second) {
                uint8_t actual = UINT8_C(0xff);
                uint8_t expected = distance(sample, first) <=
                                           distance(sample, second)
                                       ? UINT8_C(0)
                                       : UINT8_C(1);
                if (!pc_classify_nearest2_i32(sample, first, second,
                                              &actual) || actual != expected) {
                    return 1;
                }
                ++checks;
            }
        }
    }

    return checks == UINT64_C(16777216) ? 0 : 2;
}
