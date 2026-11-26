#include <stddef.h>
#include <statelis/statelis_hist_cdf_normalize_q.h>
#include "internal/packet_loss_rate.h"

bool statelis_hist_cdf_normalize_q(const uint32_t *cdf, size_t bin_count,
                             unsigned fractional_bits,
                             uint32_t *normalized_out)
{
    uint32_t total;
    size_t i;

    if (cdf == NULL || normalized_out == NULL || bin_count == 0u ||
        fractional_bits > 31u) {
        return false;
    }
    total = cdf[bin_count - 1u];
    if (total == 0u) return false;
    for (i = 1u; i < bin_count; ++i) {
        if (cdf[i] < cdf[i - 1u]) return false;
    }
    for (i = 0u; i < bin_count; ++i) {
        if (!statelis_internal_packet_loss_rate_q(cdf[i], total, fractional_bits,
                                   &normalized_out[i])) {
            return false;
        }
    }
    return true;
}
