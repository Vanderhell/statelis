#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define RM_GINI_Q_MAX_BINS 64u
#define RM_GINI_Q_ONE 65536u

bool pc_gini_impurity_q_experiment(const uint32_t *probability_q16,
                                  size_t bin_count,
                                  uint32_t *impurity_q16)
{
    uint64_t sum = 0u;
    uint64_t squares = 0u;
    uint64_t numerator;
    uint64_t quotient;
    uint64_t remainder;
    size_t i;

    if ((probability_q16 == NULL) || (impurity_q16 == NULL) ||
        (bin_count == 0u) || (bin_count > RM_GINI_Q_MAX_BINS)) {
        return false;
    }
    for (i = 0u; i < bin_count; ++i) {
        const uint32_t p = probability_q16[i];
        if ((p > RM_GINI_Q_ONE) || (sum > (uint64_t)RM_GINI_Q_ONE - p)) {
            return false;
        }
        sum += p;
        squares += (uint64_t)p * (uint64_t)p;
    }
    if (sum != RM_GINI_Q_ONE) {
        return false;
    }
    numerator = ((uint64_t)RM_GINI_Q_ONE * (uint64_t)RM_GINI_Q_ONE) - squares;
    quotient = numerator / (uint64_t)RM_GINI_Q_ONE;
    remainder = numerator % (uint64_t)RM_GINI_Q_ONE;
    if ((remainder > ((uint64_t)RM_GINI_Q_ONE / 2u)) ||
        ((remainder == ((uint64_t)RM_GINI_Q_ONE / 2u)) && ((quotient & 1u) != 0u))) {
        ++quotient;
    }
    *impurity_q16 = (uint32_t)quotient;
    return true;
}
