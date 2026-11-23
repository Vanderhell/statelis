#include <stddef.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_js_binary.h"

int main(void)
{
    uint32_t out = 9u;
    uint32_t p;
    assert(pc_js_divergence_binary_q_experiment(32768u,32768u,&out) && out == 0u);
    assert(pc_js_divergence_binary_q_experiment(0u,65536u,&out) && out == 65536u);
    assert(pc_js_divergence_binary_q_experiment(65536u,0u,&out) && out == 65536u);
    assert(pc_js_divergence_binary_q_experiment(0u,0u,&out) && out == 0u);
    assert(pc_js_divergence_binary_q_experiment(65536u,65536u,&out) && out == 0u);
    assert(!pc_js_divergence_binary_q_experiment(65537u,0u,&out) && out == 0u);
    assert(!pc_js_divergence_binary_q_experiment(0u,1u,NULL));
    for (p=0u;p<=1024u;++p) {
        const uint32_t q=(p*251u+17u)%65537u;
        uint32_t reverse;
        assert(pc_js_divergence_binary_q_experiment(p,q,&out));
        assert(out<=65536u);
        assert(pc_js_divergence_binary_q_experiment(q,p,&reverse));
        assert(out==reverse);
    }
    puts("Binary Jensen-Shannon boundaries, symmetry and [0,1] bound: PASS");
    return 0;
}
