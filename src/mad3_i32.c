#include <statelis/statelis_mad3_i32.h>
#include <stddef.h>

static uint32_t ordered_gap(int32_t high, int32_t low)
{
    return (uint32_t)high - (uint32_t)low;
}

bool statelis_mad3_i32(int32_t a, int32_t b, int32_t c, uint32_t *mad)
{
    int32_t tmp;
    uint32_t left, right;
    if (mad == NULL) return false;
    if (a > b) { tmp = a; a = b; b = tmp; }
    if (b > c) { tmp = b; b = c; c = tmp; }
    if (a > b) { tmp = a; a = b; b = tmp; }
    left = ordered_gap(b, a);
    right = ordered_gap(c, b);
    *mad = (left < right) ? left : right;
    return true;
}
