#include <statelis/statelis_knn_second_index_u32.h>

bool statelis_knn_second_index_u32(const uint32_t *distances, uint32_t count,
                             uint32_t *second_index)
{
    uint32_t best = 0u;
    uint32_t second = 0u;
    uint32_t i;
    bool have_second = false;

    if (distances == 0 || second_index == 0 || count < 2u) return false;

    for (i = 1u; i < count; ++i) {
        if (distances[i] < distances[best]) {
            second = best;
            best = i;
            have_second = true;
        } else if (!have_second || distances[i] < distances[second]) {
            second = i;
            have_second = true;
        }
    }

    *second_index = second;
    return true;
}
