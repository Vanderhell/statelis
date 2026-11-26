#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool statelis_histogram_mode_u32_experiment(const uint32_t *bins,
                                      uint32_t bin_count,
                                      uint32_t *mode_index)
{
    uint32_t maximum=0u, selected=0u, i;
    if ((bins==NULL)||(mode_index==NULL)||(bin_count==0u)) return false;
    for (i=0u;i<bin_count;++i) {
        if (bins[i]>maximum) { maximum=bins[i]; selected=i; }
    }
    if (maximum==0u) return false;
    *mode_index=selected;
    return true;
}
