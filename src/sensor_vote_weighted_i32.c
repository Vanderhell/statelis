#include <statelis/statelis_sensor_vote_weighted_i32.h>
bool statelis_sensor_vote_weighted_i32(int32_t v0, uint32_t w0, int32_t v1, uint32_t w1,
                                 int32_t v2, uint32_t w2, int32_t *out)
{
    uint64_t total, score0, score1, score2;
    int32_t winner;
    if (out == 0) return false;
    total = (uint64_t)w0 + (uint64_t)w1 + (uint64_t)w2;
    if (total == 0u) return false;
    score0 = w0;
    if (v1 == v0) score0 += w1;
    if (v2 == v0) score0 += w2;
    if (score0 * 2u > total) { winner = v0; *out = winner; return true; }
    score1 = v1 == v0 ? 0u : w1;
    if (v2 == v1) score1 += w2;
    if (score1 * 2u > total) { winner = v1; *out = winner; return true; }
    score2 = (v2 == v0 || v2 == v1) ? 0u : w2;
    if (score2 * 2u > total) { winner = v2; *out = winner; return true; }
    return false;
}
