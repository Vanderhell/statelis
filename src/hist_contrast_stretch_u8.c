#include <statelis/statelis_hist_contrast_stretch_u8.h>
#include <stddef.h>

bool statelis_hist_contrast_stretch_u8(const uint32_t histogram[256],
                                uint8_t lut_out[256])
{
    size_t low = 0u, high = 255u, i;
    uint32_t span;

    if (histogram == NULL || lut_out == NULL) return false;
    while (low < 256u && histogram[low] == 0u) ++low;
    if (low == 256u) return false;
    while (histogram[high] == 0u) --high;
    if (low == high) {
        for (i = 0u; i < 256u; ++i) lut_out[i] = (uint8_t)i;
        return true;
    }
    span = (uint32_t)(high - low);
    for (i = 0u; i < 256u; ++i) {
        uint32_t numerator, quotient, remainder;
        if (i <= low) { lut_out[i] = 0u; continue; }
        if (i >= high) { lut_out[i] = UINT8_MAX; continue; }
        numerator = (uint32_t)(i - low) * UINT32_C(255);
        quotient = numerator / span;
        remainder = numerator % span;
        if (remainder > span - remainder ||
            (remainder == span - remainder && (quotient & 1u) != 0u)) {
            ++quotient;
        }
        lut_out[i] = (uint8_t)quotient;
    }
    return true;
}
