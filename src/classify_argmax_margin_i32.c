#include <statelis/statelis_classify_argmax_margin_i32.h>
#include <stddef.h>

bool statelis_classify_argmax_margin_i32(const int32_t *values, uint8_t count,
                                   uint8_t *winner, uint32_t *margin)
{
    uint8_t best_index;
    uint8_t second_index;
    uint8_t i;
    int32_t best_score;
    int32_t second_score;
    uint32_t gap;

    if (values == NULL || winner == NULL || margin == NULL || (void *)winner == (void *)margin ||
        count < 2u || count > STATELIS_CLASSIFY_ARGMAX_MARGIN_MAX_COUNT) {
        return false;
    }

    best_index = 0u;
    second_index = 1u;
    if (values[second_index] > values[best_index]) {
        uint8_t swap = best_index;
        best_index = second_index;
        second_index = swap;
    }
    for (i = 2u; i < count; ++i) {
        if (values[i] > values[best_index]) {
            second_index = best_index;
            best_index = i;
        } else if (values[i] > values[second_index]) {
            second_index = i;
        }
    }
    best_score = values[best_index];
    second_score = values[second_index];
    gap = (uint32_t)((int64_t)best_score - (int64_t)second_score);
    *winner = best_index;
    *margin = gap;
    return true;
}
