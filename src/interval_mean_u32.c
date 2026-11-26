#include <statelis/statelis_interval_mean_u32.h>
#include <stddef.h>

bool statelis_interval_mean_u32(const uint32_t *intervals, uint32_t count,
                          uint32_t *mean)
{
    uint64_t sum = 0u;
    uint32_t i;
    if (intervals == NULL || mean == NULL || count == 0u) return false;
    for (i = 0u; i < count; ++i) sum += intervals[i];
    *mean = (uint32_t)(sum / count);
    return true;
}
