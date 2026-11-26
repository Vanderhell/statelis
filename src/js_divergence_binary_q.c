#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ONE UINT32_C(65536)
#define Q32_ONE UINT64_C(4294967296)

static uint64_t neg_log2_probability_q32(uint32_t raw, uint32_t scale)
{
    uint32_t v = raw;
    uint32_t exponent = 0u;
    uint32_t fraction = 0u;
    uint64_t z;
    unsigned i;
    while ((v >> 1u) != 0u) {
        v >>= 1u;
        ++exponent;
    }
    z = (uint64_t)raw << (31u - exponent);
    for (i = 0u; i < 32u; ++i) {
        z = (z * z) >> 31u;
        fraction <<= 1u;
        if (z >= Q32_ONE) {
            z >>= 1u;
            fraction |= 1u;
        }
    }
    return ((uint64_t)(scale - exponent) << 32u) - fraction;
}

bool statelis_js_divergence_binary_q_experiment(uint32_t p_q16,
                                         uint32_t q_q16,
                                         uint32_t *divergence_q16)
{
    const uint32_t p[2] = {p_q16, ONE - p_q16};
    const uint32_t q[2] = {q_q16, ONE - q_q16};
    int64_t weighted_q48 = 0;
    uint64_t raw;
    uint64_t quotient;
    uint64_t remainder;
    unsigned i;

    if ((divergence_q16 == NULL) || (p_q16 > ONE) || (q_q16 > ONE)) {
        return false;
    }
    for (i = 0u; i < 2u; ++i) {
        const uint32_t mixture_raw = p[i] + q[i];
        uint64_t neg_log_mixture;
        if (p[i] == q[i]) {
            continue;
        }
        if (mixture_raw == 0u) {
            continue;
        }
        neg_log_mixture = neg_log2_probability_q32(mixture_raw, 17u);
        if (p[i] != 0u) {
            const int64_t log_ratio = (int64_t)neg_log_mixture -
                                      (int64_t)neg_log2_probability_q32(p[i], 16u);
            weighted_q48 += (int64_t)p[i] * log_ratio;
        }
        if (q[i] != 0u) {
            const int64_t log_ratio = (int64_t)neg_log_mixture -
                                      (int64_t)neg_log2_probability_q32(q[i], 16u);
            weighted_q48 += (int64_t)q[i] * log_ratio;
        }
    }
    if (weighted_q48 < 0) {
        weighted_q48 = 0;
    }
    raw = (uint64_t)weighted_q48;
    quotient = raw >> 33u;
    remainder = raw & ((UINT64_C(1) << 33u) - 1u);
    if ((remainder > (UINT64_C(1) << 32u)) ||
        ((remainder == (UINT64_C(1) << 32u)) && ((quotient & 1u) != 0u))) {
        ++quotient;
    }
    *divergence_q16 = (uint32_t)quotient;
    return true;
}
