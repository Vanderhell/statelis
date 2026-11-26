#ifndef STATELIS_STATELIS_FRACTION_MEDIANT_I32_H
#define STATELIS_STATELIS_FRACTION_MEDIANT_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool statelis_fraction_mediant_i32(int32_t a_num, int32_t a_den,
                             int32_t b_num, int32_t b_den,
                             int32_t *result_num, int32_t *result_den);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_FRACTION_MEDIANT_I32_H */
