#ifndef STATELIS_STATELIS_JS_BINARY_H
#define STATELIS_STATELIS_JS_BINARY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool statelis_js_divergence_binary_q_experiment(uint32_t p_q16,
                                        uint32_t q_q16,
                                        uint32_t *divergence_q16);

#ifdef __cplusplus
}
#endif

#endif /* STATELIS_STATELIS_JS_BINARY_H */
