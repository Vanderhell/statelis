#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAX_BINS 64u
#define Q16_ONE UINT32_C(65536)

bool statelis_histogram_sparsity_q_experiment(const uint32_t *bins,
                                        size_t bin_count,
                                        uint32_t *sparsity_q16)
{
    uint32_t empty=0u;
    uint64_t numerator,quotient,remainder;
    size_t i;
    if ((bins==NULL)||(sparsity_q16==NULL)||(bin_count==0u)||(bin_count>MAX_BINS)) return false;
    for (i=0u;i<bin_count;++i) if (bins[i]==0u) ++empty;
    numerator=(uint64_t)empty*(uint64_t)Q16_ONE;
    quotient=numerator/(uint64_t)bin_count;
    remainder=numerator%(uint64_t)bin_count;
    if ((remainder>(uint64_t)bin_count-remainder)||
        ((remainder==(uint64_t)bin_count-remainder)&&((quotient&1u)!=0u))) ++quotient;
    *sparsity_q16=(uint32_t)quotient;
    return true;
}
