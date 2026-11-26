#ifndef RM_CLASSIFY_NEAREST2_I32_H
#define RM_CLASSIFY_NEAREST2_I32_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Select the closer of two signed scalar centers by absolute int32 distance.
 * Return index 0 or 1; exact-distance ties select center0. False on null
 * output and preserve *class_index on failure.
 */
bool pc_classify_nearest2_i32(int32_t sample, int32_t center0,
                              int32_t center1, uint8_t *class_index);

#endif
