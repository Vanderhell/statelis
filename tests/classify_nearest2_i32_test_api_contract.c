#include <statelis/statelis_classify_nearest2_i32.h>

#include <stddef.h>
#include <stdint.h>

int main(void)
{
    uint8_t index = UINT8_C(77);
    if (!statelis_classify_nearest2_i32(0, -1, 1, &index) || index != 0u) return 1;
    if (!statelis_classify_nearest2_i32(0, 1, -1, &index) || index != 0u) return 2;
    if (statelis_classify_nearest2_i32(0, 0, 1, NULL)) return 3;
    if (!statelis_classify_nearest2_i32(0, INT32_MIN, INT32_MAX, &index) ||
        index != 1u) return 4;
    if (!statelis_classify_nearest2_i32(INT32_MIN, INT32_MAX, INT32_MIN, &index) ||
        index != 1u) return 5;
    return 0;
}
