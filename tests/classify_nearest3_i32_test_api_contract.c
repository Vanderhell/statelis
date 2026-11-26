#include <statelis/statelis_classify_nearest3_i32.h>

#include <stddef.h>
#include <stdint.h>

int main(void)
{
    uint8_t index = UINT8_C(77);
    if (!statelis_classify_nearest3_i32(0, -1, 1, 10, &index) || index != 0u) return 1;
    if (!statelis_classify_nearest3_i32(8, 0, 10, 20, &index) || index != 1u) return 2;
    if (!statelis_classify_nearest3_i32(5, 0, 10, 5, &index) || index != 2u) return 3;
    if (!statelis_classify_nearest3_i32(0, 0, 0, 0, &index) || index != 0u) return 4;
    if (statelis_classify_nearest3_i32(0, 0, 1, 2, NULL)) return 5;
    if (!statelis_classify_nearest3_i32(INT32_MIN, INT32_MAX, INT32_MIN, 0, &index) ||
        index != 1u) return 6;
    return 0;
}
