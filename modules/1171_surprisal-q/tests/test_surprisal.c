#include <stddef.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_surprisal.h"
int main(void)
{
    uint32_t out=42u;
    uint32_t p;
    assert(!pc_surprisal_q_experiment(0u,&out)&&out==42u);
    assert(pc_surprisal_q_experiment(1u,&out)&&out==1048576u);
    assert(pc_surprisal_q_experiment(65536u,&out)&&out==0u);
    assert(!pc_surprisal_q_experiment(65537u,&out)&&out==0u);
    assert(!pc_surprisal_q_experiment(1u,NULL));
    for (p=1u;p<=65536u;++p) {
        uint32_t current;
        assert(pc_surprisal_q_experiment(p,&current));
        assert(current<=1048576u);
        if (p>1u) {
            uint32_t previous;
            assert(pc_surprisal_q_experiment(p-1u,&previous));
            assert(current<=previous);
        }
    }
    puts("Surprisal endpoints, invalid inputs, full-domain bound and monotonicity: PASS");
    return 0;
}
