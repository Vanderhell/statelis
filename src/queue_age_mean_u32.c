#include <statelis/statelis_queue_age_mean_u32.h>

#include <stddef.h>

bool statelis_queue_age_mean_u32(uint32_t now, const uint32_t *enqueue_ticks,
                           size_t count, uint32_t *mean_age)
{
    uint64_t sum = 0u;
    uint64_t quotient;
    uint64_t remainder;
    if (enqueue_ticks == NULL || count == 0u || count > UINT32_MAX ||
        mean_age == NULL) return false;
    for (size_t i = 0u; i < count; ++i) {
        const uint32_t age = now - enqueue_ticks[i];
        if (age >= UINT32_C(0x80000000)) return false;
        sum += age;
    }
    quotient = sum / (uint64_t)count;
    remainder = sum % (uint64_t)count;
    if (remainder * 2u > count ||
        (remainder * 2u == count && (quotient & 1u) != 0u)) ++quotient;
    *mean_age = (uint32_t)quotient;
    return true;
}
