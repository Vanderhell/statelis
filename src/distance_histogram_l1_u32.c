#include <statelis/statelis_distance_histogram_l1_u32.h>

bool statelis_distance_histogram_l1_u32(const uint32_t *a, const uint32_t *b,
                                  size_t bin_count, uint64_t *distance_out)
{
    size_t i;
    uint64_t total = 0u;
    if ((distance_out == 0) || ((a == 0 || b == 0) && bin_count != 0u)) {
        return false;
    }
    if (bin_count <= UINT64_MAX / UINT32_MAX) {
        /* Each delta is at most UINT32_MAX, so this bound proves the sum fits. */
        for (i = 0u; i < bin_count; ++i) {
            const uint32_t delta = a[i] >= b[i] ? a[i] - b[i] : b[i] - a[i];
            total += (uint64_t)delta;
        }
    } else {
        for (i = 0u; i < bin_count; ++i) {
            const uint32_t delta = a[i] >= b[i] ? a[i] - b[i] : b[i] - a[i];
            if (total > UINT64_MAX - (uint64_t)delta) return false;
            total += (uint64_t)delta;
        }
    }
    *distance_out = total;
    return true;
}
