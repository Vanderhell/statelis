#include <statelis/statelis_anomaly_zscore_q.h>

#include <limits.h>
#include <stddef.h>

bool statelis_anomaly_zscore_q(int32_t value, int32_t mean,
                         int32_t standard_deviation,
                         unsigned fractional_bits, int32_t *zscore_q)
{
    int64_t difference;
    uint64_t magnitude;
    uint64_t scaled;
    uint64_t divisor;
    uint64_t quotient;
    uint64_t remainder;
    int32_t result;

    if (zscore_q == NULL || standard_deviation <= 0 || fractional_bits > 31u) {
        return false;
    }

    difference = (int64_t)value - (int64_t)mean;
    magnitude = difference < 0 ? (uint64_t)(-difference) : (uint64_t)difference;
    scaled = magnitude << fractional_bits;
    divisor = (uint32_t)standard_deviation;
    quotient = scaled / divisor;
    remainder = scaled % divisor;

    if (remainder > divisor - remainder ||
        (remainder == divisor - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }

    if (difference < 0) {
        if (quotient > (uint64_t)INT32_MAX + UINT64_C(1)) {
            return false;
        }
        result = quotient == (uint64_t)INT32_MAX + UINT64_C(1)
            ? INT32_MIN : -(int32_t)quotient;
    } else {
        if (quotient > INT32_MAX) {
            return false;
        }
        result = (int32_t)quotient;
    }

    *zscore_q = result;
    return true;
}
