#ifndef STATELIS_STATELIS_CLASSIFY_NEAREST3_I32_H
#define STATELIS_STATELIS_CLASSIFY_NEAREST3_I32_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

/* Select the nearest of three signed scalar centers; ties choose the lowest
 * input index. False on null output and preserve *class_index on failure. */
bool statelis_classify_nearest3_i32(int32_t sample, int32_t center0,
                              int32_t center1, int32_t center2,
                              uint8_t *class_index);


#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_CLASSIFY_NEAREST3_I32_H */
