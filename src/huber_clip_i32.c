#include <statelis/statelis_huber_clip_i32.h>
#include <limits.h>

bool statelis_huber_clip_i32(int32_t residual, uint32_t threshold, int32_t *out)
{
    int64_t limit;
    if (out == 0) return false;
    if (threshold >= UINT32_C(2147483648)) {
        *out = residual;
        return true;
    }
    limit = (int64_t)threshold;
    if ((int64_t)residual > limit) *out = (int32_t)threshold;
    else if ((int64_t)residual < -limit) *out = -(int32_t)threshold;
    else *out = residual;
    return true;
}
