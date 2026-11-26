#include <statelis/statelis_classify_nearest3_i32.h>

#include <stddef.h>

static uint64_t distance_i32(int32_t left, int32_t right)
{
    int64_t difference = (int64_t)left - (int64_t)right;
    return difference < 0 ? (uint64_t)(-difference) : (uint64_t)difference;
}

bool statelis_classify_nearest3_i32(int32_t sample, int32_t center0,
                              int32_t center1, int32_t center2,
                              uint8_t *class_index)
{
    uint64_t best_distance;
    uint8_t best_index;
    uint64_t distance;

    if (class_index == NULL) {
        return false;
    }

    best_distance = distance_i32(sample, center0);
    best_index = UINT8_C(0);
    distance = distance_i32(sample, center1);
    if (distance < best_distance) {
        best_distance = distance;
        best_index = UINT8_C(1);
    }
    distance = distance_i32(sample, center2);
    if (distance < best_distance) {
        best_index = UINT8_C(2);
    }

    *class_index = best_index;
    return true;
}
