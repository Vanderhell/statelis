#include <statelis/statelis_classify_nearest2_i32.h>

#include <stddef.h>
#include <stdint.h>

int main(void)
{
    int32_t sample;
    int32_t first;
    int32_t second;
    uint8_t candidate;
    uint64_t comparisons = 0u;
    uint64_t reversed_ties = 0u;

    for (sample = -128; sample <= 127; ++sample) {
        for (first = -128; first <= 127; ++first) {
            for (second = -128; second <= 127; ++second) {
                int64_t d0 = (int64_t)sample - (int64_t)first;
                int64_t d1 = (int64_t)sample - (int64_t)second;
                uint64_t m0 = d0 < 0 ? (uint64_t)(-d0) : (uint64_t)d0;
                uint64_t m1 = d1 < 0 ? (uint64_t)(-d1) : (uint64_t)d1;

                if (!statelis_classify_nearest2_i32(sample, first, second,
                                              &candidate)) return 1;
                if (candidate != (m0 <= m1 ? UINT8_C(0) : UINT8_C(1))) return 2;
                if (m0 == m1) ++reversed_ties;
                ++comparisons;
            }
        }
    }

    if (statelis_classify_nearest2_i32(0, 0, 1, NULL)) return 3;
    return comparisons == UINT64_C(16777216) && reversed_ties != 0u ? 0 : 4;
}
