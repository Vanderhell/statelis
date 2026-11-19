#include "pc_classify_nearest2_i32.h"
#include "roundmath/pc_nearest_sorted_i32.h"

#include <stddef.h>
#include <stdint.h>

int main(void)
{
    int32_t sample;
    int32_t first;
    int32_t second;
    uint8_t candidate;
    size_t generic_index;
    uint64_t comparisons = 0u;
    uint64_t reversed_ties = 0u;

    for (sample = -128; sample <= 127; ++sample) {
        for (first = -128; first <= 127; ++first) {
            for (second = -128; second <= 127; ++second) {
                int32_t sorted[2];
                uint8_t mapped;
                int64_t d0 = (int64_t)sample - (int64_t)first;
                int64_t d1 = (int64_t)sample - (int64_t)second;
                uint64_t m0 = d0 < 0 ? (uint64_t)(-d0) : (uint64_t)d0;
                uint64_t m1 = d1 < 0 ? (uint64_t)(-d1) : (uint64_t)d1;

                sorted[0] = first <= second ? first : second;
                sorted[1] = first <= second ? second : first;
                if (!pc_classify_nearest2_i32(sample, first, second,
                                              &candidate) ||
                    !pc_nearest_sorted_i32(sorted, 2u, sample,
                                           &generic_index)) return 1;
                if (first <= second) {
                    mapped = (uint8_t)generic_index;
                } else {
                    mapped = generic_index == 0u ? UINT8_C(1) : UINT8_C(0);
                }
                if (first > second && m0 == m1) {
                    ++reversed_ties;
                    if (candidate != 0u || mapped != 1u) return 2;
                } else if (candidate != mapped) {
                    return 3;
                }
                ++comparisons;
            }
        }
    }

    return comparisons == UINT64_C(16777216) && reversed_ties != 0u ? 0 : 4;
}
