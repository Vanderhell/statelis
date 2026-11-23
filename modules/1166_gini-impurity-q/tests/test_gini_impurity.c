#include <stddef.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_gini_impurity.h"

int main(void)
{
    const uint32_t pure[] = {65536u};
    const uint32_t balanced[] = {32768u, 32768u};
    const uint32_t uniform4[] = {16384u, 16384u, 16384u, 16384u};
    const uint32_t badsum[] = {100u, 200u};
    const uint32_t badrange[] = {65537u};
    uint32_t out = 99u;
    assert(pc_gini_impurity_q_experiment(pure, 1u, &out) && out == 0u);
    assert(pc_gini_impurity_q_experiment(balanced, 2u, &out) && out == 32768u);
    assert(pc_gini_impurity_q_experiment(uniform4, 4u, &out) && out == 49152u);
    assert(!pc_gini_impurity_q_experiment(badsum, 2u, &out) && out == 49152u);
    assert(!pc_gini_impurity_q_experiment(badrange, 1u, &out) && out == 49152u);
    assert(!pc_gini_impurity_q_experiment(pure, 0u, &out) && out == 49152u);
    assert(!pc_gini_impurity_q_experiment(pure, 1u, NULL));
    assert(!pc_gini_impurity_q_experiment(NULL, 1u, &out));
    puts("Gini Q16 boundary and invalid-input tests: PASS");
    return 0;
}
