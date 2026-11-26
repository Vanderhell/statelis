#include <statelis/statelis_mad5_i32.h>
#include <stddef.h>

static void sort_i32(int32_t *values, unsigned count)
{
    unsigned i, j;
    for (i = 1; i < count; ++i) {
        int32_t value = values[i];
        j = i;
        while (j > 0 && values[j - 1] > value) {
            values[j] = values[j - 1];
            --j;
        }
        values[j] = value;
    }
}

static void sort_u32(uint32_t *values, unsigned count)
{
    unsigned i, j;
    for (i = 1; i < count; ++i) {
        uint32_t value = values[i];
        j = i;
        while (j > 0 && values[j - 1] > value) {
            values[j] = values[j - 1];
            --j;
        }
        values[j] = value;
    }
}

bool statelis_mad5_i32(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e,
                 uint32_t *mad)
{
    int32_t values[5], center;
    uint32_t deviations[5];
    unsigned i;
    if (mad == NULL) return false;
    values[0]=a; values[1]=b; values[2]=c; values[3]=d; values[4]=e;
    sort_i32(values, 5);
    center = values[2];
    for (i=0; i<5; ++i) {
        deviations[i] = values[i] >= center
            ? (uint32_t)values[i] - (uint32_t)center
            : (uint32_t)center - (uint32_t)values[i];
    }
    sort_u32(deviations, 5);
    *mad = deviations[2];
    return true;
}
