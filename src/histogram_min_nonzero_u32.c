#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool statelis_histogram_min_nonzero_u32_experiment(const uint32_t *bins,
                                             uint32_t bin_count,
                                             uint32_t *minimum_out)
{
    uint32_t minimum=0u;
    bool found=false;
    uint32_t i;
    if ((bins==NULL)||(minimum_out==NULL)||(bin_count==0u)) return false;
    for (i=0u;i<bin_count;++i) {
        if ((bins[i]!=0u)&&(!found||(bins[i]<minimum))) {
            minimum=bins[i];
            found=true;
        }
    }
    if (!found) return false;
    *minimum_out=minimum;
    return true;
}
