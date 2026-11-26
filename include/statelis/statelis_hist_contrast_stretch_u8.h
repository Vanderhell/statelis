#ifndef STATELIS_STATELIS_HIST_CONTRAST_STRETCH_U8_H
#define STATELIS_STATELIS_HIST_CONTRAST_STRETCH_U8_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

/* Build a linear min/max contrast-stretch LUT from 256 uint32 bins.
 * A one-level histogram returns the identity LUT. Histogram and output must
 * not overlap; failure leaves lut_out unchanged. */
bool statelis_hist_contrast_stretch_u8(const uint32_t histogram[256],
                                uint8_t lut_out[256]);


#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_HIST_CONTRAST_STRETCH_U8_H */
