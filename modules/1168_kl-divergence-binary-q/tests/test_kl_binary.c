#include <stddef.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_kl_binary.h"

int main(void)
{
    uint32_t a, b;
    uint32_t p;
    uint32_t out = 77u;
    assert(pc_kl_divergence_binary_q_experiment(32768u, 32768u, &out) && out == 0u);
    assert(pc_kl_divergence_binary_q_experiment(65536u, 32768u, &out) && out == 65536u);
    assert(pc_kl_divergence_binary_q_experiment(65536u, 1u, &out) && out == 1048576u);
    assert(!pc_kl_divergence_binary_q_experiment(32768u, 65536u, &out) && out == 1048576u);
    assert(!pc_kl_divergence_binary_q_experiment(1u, 0u, &out) && out == 1048576u);
    assert(!pc_kl_divergence_binary_q_experiment(65535u, 65536u, &out) && out == 1048576u);
    assert(!pc_kl_divergence_binary_q_experiment(65537u, 1u, &out) && out == 1048576u);
    assert(!pc_kl_divergence_binary_q_experiment(1u, 1u, NULL));
    assert(pc_kl_divergence_binary_q_experiment(0u, 0u, &out) && out == 0u);
    assert(pc_kl_divergence_binary_q_experiment(65536u, 65536u, &out) && out == 0u);
    for (p = 0u; p <= 1024u; ++p) {
        const uint32_t q = (p * 251u + 17u) % 65537u;
        const bool finite_a = pc_kl_divergence_binary_q_experiment(p, q, &a);
        const bool finite_b = pc_kl_divergence_binary_q_experiment(65536u-p, 65536u-q, &b);
        assert(finite_a == finite_b);
        if (finite_a) assert(a == b);
    }
    puts("Binary KL boundaries, support singularities and invalid arguments: PASS");
    return 0;
}
