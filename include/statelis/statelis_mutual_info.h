#ifndef STATELIS_STATELIS_MUTUAL_INFO_H
#define STATELIS_STATELIS_MUTUAL_INFO_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool statelis_mutual_information_binary_q_experiment(const uint32_t joint_q16[4],
                                               uint32_t *mutual_information_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_MUTUAL_INFO_H */
