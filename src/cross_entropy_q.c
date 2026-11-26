#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ONE UINT32_C(65536)
#define MAX_BINS 64u
#define Q32_ONE UINT64_C(4294967296)

static uint64_t neg_log2_probability_q32(uint32_t raw)
{
    uint32_t v = raw, exponent = 0u, fraction = 0u;
    uint64_t z;
    unsigned i;
    while ((v >> 1u) != 0u) { v >>= 1u; ++exponent; }
    z = (uint64_t)raw << (31u - exponent);
    for (i = 0u; i < 32u; ++i) {
        z = (z*z) >> 31u;
        fraction <<= 1u;
        if (z >= Q32_ONE) { z >>= 1u; fraction |= 1u; }
    }
    return ((uint64_t)(16u-exponent) << 32u) - fraction;
}

bool statelis_cross_entropy_q_experiment(const uint32_t *target_q16,
                                   const uint32_t *model_q16,
                                   size_t bin_count,
                                   uint32_t *cross_entropy_q16)
{
    uint64_t target_sum=0u, model_sum=0u;
    uint64_t weighted_q48=0u, quotient, remainder;
    size_t i;
    if ((target_q16==NULL)||(model_q16==NULL)||(cross_entropy_q16==NULL)||
        (bin_count==0u)||(bin_count>MAX_BINS)) return false;
    for (i=0u;i<bin_count;++i) {
        const uint32_t p=target_q16[i], q=model_q16[i];
        if ((p>ONE)||(target_sum>(uint64_t)ONE-p)||
            (q>ONE)||(model_sum>(uint64_t)ONE-q)) return false;
        target_sum+=p; model_sum+=q;
    }
    if ((target_sum!=ONE)||(model_sum!=ONE)) return false;
    for (i=0u;i<bin_count;++i) {
        const uint32_t p=target_q16[i], q=model_q16[i];
        if (p==0u) continue;
        if (q==0u) return false;
        weighted_q48+=(uint64_t)p*neg_log2_probability_q32(q);
    }
    quotient=weighted_q48 >> 32u;
    remainder=weighted_q48 & UINT64_C(0xffffffff);
    if ((remainder>UINT64_C(0x80000000))||
        ((remainder==UINT64_C(0x80000000))&&((quotient&1u)!=0u))) ++quotient;
    *cross_entropy_q16=(uint32_t)quotient;
    return true;
}
