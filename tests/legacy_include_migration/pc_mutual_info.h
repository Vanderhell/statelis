#ifndef RM_MUTUAL_INFORMATION_BINARY_Q_EXPERIMENT_H
#define RM_MUTUAL_INFORMATION_BINARY_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
bool pc_mutual_information_binary_q_experiment(const uint32_t joint_q16[4],
                                               uint32_t *mutual_information_q16);
#endif
