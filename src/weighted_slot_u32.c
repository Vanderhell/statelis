#include <statelis/statelis_weighted_slot_u32.h>
#include <stddef.h>
bool statelis_weighted_slot_u32(const uint32_t *weights, size_t count,
                          uint32_t ticket, uint32_t *slot)
{
    uint64_t sum = 0u;
    size_t i;
    uint32_t selected = 0u;
    bool found = false;
    if (weights == NULL || slot == NULL || count == 0u ||
        count > (size_t)UINT32_MAX) return false;
    for (i = 0u; i < count; ++i) {
        uint64_t next = sum + weights[i];
        if (next > UINT32_MAX) return false;
        if (!found && (uint64_t)ticket >= sum && (uint64_t)ticket < next) {
            selected = (uint32_t)i;
            found = true;
        }
        sum = next;
    }
    if (sum == 0u || (uint64_t)ticket >= sum || !found) return false;
    *slot = selected;
    return true;
}
