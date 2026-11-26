#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool statelis_histogram_range_u32_experiment(const uint32_t *bins,
                                       uint32_t bin_count,
                                       uint32_t *range_out)
{
    uint32_t first = 0u, last = 0u, i;
    bool found = false;
    if ((bins == NULL) || (range_out == NULL) || (bin_count == 0u)) return false;
    for (i = 0u; i < bin_count; ++i) {
        if (bins[i] != 0u) {
            if (!found) first = i;
            last = i;
            found = true;
        }
    }
    if (!found) return false;
    *range_out = last - first;
    return true;
}
