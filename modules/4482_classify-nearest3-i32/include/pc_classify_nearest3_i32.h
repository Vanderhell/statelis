#ifndef RM_CLASSIFY_NEAREST3_I32_H
#define RM_CLASSIFY_NEAREST3_I32_H

#include <stdbool.h>
#include <stdint.h>

/* Select the nearest of three signed scalar centers; ties choose the lowest
 * input index. False on null output and preserve *class_index on failure. */
bool pc_classify_nearest3_i32(int32_t sample, int32_t center0,
                              int32_t center1, int32_t center2,
                              uint8_t *class_index);

#endif
