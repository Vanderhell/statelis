#include <statelis/statelis_classify_nearest3_i32.h>

#include <stddef.h>
#include <stdint.h>

int main(void)
{
    int32_t sample;
    int32_t a;
    int32_t b;
    int32_t c;
    uint8_t candidate;
    uint64_t comparisons = 0u;

    for (sample = -32; sample <= 31; ++sample) {
        for (a = -32; a <= 31; ++a) {
            for (b = -32; b <= 31; ++b) {
                for (c = -32; c <= 31; ++c) {
                    int32_t sorted[3] = {a, b, c};
                    int32_t temporary;
                    uint64_t distances[3];
                    uint8_t expected = 0u;
                    if (sorted[0] > sorted[1]) {
                        temporary = sorted[0]; sorted[0] = sorted[1]; sorted[1] = temporary;
                    }
                    if (sorted[1] > sorted[2]) {
                        temporary = sorted[1]; sorted[1] = sorted[2]; sorted[2] = temporary;
                    }
                    if (sorted[0] > sorted[1]) {
                        temporary = sorted[0]; sorted[0] = sorted[1]; sorted[1] = temporary;
                    }
                    distances[0] = (uint64_t)(sample >= sorted[0] ? (int64_t)sample - sorted[0] : (int64_t)sorted[0] - sample);
                    distances[1] = (uint64_t)(sample >= sorted[1] ? (int64_t)sample - sorted[1] : (int64_t)sorted[1] - sample);
                    distances[2] = (uint64_t)(sample >= sorted[2] ? (int64_t)sample - sorted[2] : (int64_t)sorted[2] - sample);
                    if (distances[1] < distances[expected]) expected = 1u;
                    if (distances[2] < distances[expected]) expected = 2u;
                    if (!statelis_classify_nearest3_i32(sample, sorted[0], sorted[1],
                                                  sorted[2], &candidate)) return 1;
                    if (candidate != expected) return 2;
                    ++comparisons;
                }
            }
        }
    }
    return comparisons == UINT64_C(16777216) ? 0 : 3;
}
