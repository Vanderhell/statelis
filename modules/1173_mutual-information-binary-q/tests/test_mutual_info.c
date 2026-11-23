#include <stddef.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_mutual_info.h"
int main(void)
{
    const uint32_t independent[]={16384u,16384u,16384u,16384u};
    const uint32_t correlated[]={32768u,0u,0u,32768u};
    const uint32_t anticorrelated[]={0u,32768u,32768u,0u};
    const uint32_t constant[]={65536u,0u,0u,0u};
    const uint32_t badsum[]={1u,1u,1u,1u};
    const uint32_t badrange[]={65537u,0u,0u,0u};
    uint32_t out=77u;
    assert(pc_mutual_information_binary_q_experiment(independent,&out)&&out==0u);
    assert(pc_mutual_information_binary_q_experiment(correlated,&out)&&out==65536u);
    assert(pc_mutual_information_binary_q_experiment(anticorrelated,&out)&&out==65536u);
    assert(pc_mutual_information_binary_q_experiment(constant,&out)&&out==0u);
    assert(!pc_mutual_information_binary_q_experiment(badsum,&out)&&out==0u);
    assert(!pc_mutual_information_binary_q_experiment(badrange,&out)&&out==0u);
    assert(!pc_mutual_information_binary_q_experiment(NULL,&out)&&out==0u);
    assert(!pc_mutual_information_binary_q_experiment(independent,NULL));
    puts("Binary mutual information independence, dependence, bounds and invalid tests: PASS");
    return 0;
}
