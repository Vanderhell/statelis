#include <statelis/statelis_classify_nearest2_i32.h>

#include <stddef.h>

static uint64_t distance_i32(int32_t left, int32_t right)
{
    int64_t difference = (int64_t)left - (int64_t)right;
    return difference < 0 ? (uint64_t)(-difference) : (uint64_t)difference;
}

bool statelis_classify_nearest2_i32(int32_t sample, int32_t center0,
                              int32_t center1, uint8_t *class_index)
{
    if (class_index == NULL) {
        return false;
    }

    *class_index = distance_i32(sample, center0) <=
                           distance_i32(sample, center1)
                       ? UINT8_C(0)
                       : UINT8_C(1);
    return true;
}
