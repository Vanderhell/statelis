#include <statelis/statelis.h>

#include <stdio.h>

#define CHECK(expression) do { \
    if (!(expression)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expression); \
        return 1; \
    } \
} while (0)

static uint32_t median_rng = UINT32_C(0x1204A93D);

static uint32_t next_median_u32(void)
{
    median_rng ^= median_rng << 13;
    median_rng ^= median_rng >> 17;
    median_rng ^= median_rng << 5;
    return median_rng;
}

static int32_t median_signed_from_bits(uint32_t bits)
{
    return bits <= (uint32_t)INT32_MAX
        ? (int32_t)bits
        : (int32_t)((int64_t)bits - INT64_C(4294967296));
}

int main(void)
{
    const int32_t scores[] = { INT32_MIN, 7, INT32_MAX, 7 };
    const uint32_t votes[] = { 9u, 2u, 9u, 2u, 9u };
    const int32_t samples[] = { 1, 2, 4 };
    int64_t centered[3] = { 99, 99, 99 };
    int32_t mean = 99;
    size_t index = 99u;
    uint32_t winner = 99u, value = 99u;
    size_t winner_count = 99u;
    const uint32_t equal_probabilities[] = { 32768u, 32768u };
    const uint32_t independent_joint[] = { 16384u, 16384u, 16384u, 16384u };
    const uint32_t sparse_bins[] = { 1u, 0u, 2u, 0u };
    const uint32_t mode_bins[] = { 0u, 5u, 5u, 1u };
    const uint32_t min_bins[] = { 0u, 5u, 3u, 0u };
    const uint32_t range_bins[] = { 0u, 4u, 0u, 3u, 0u };
    const uint32_t merge_right[] = { 3u, 4u };
    uint32_t merge_left[] = { 1u, 2u };
    uint32_t output[2] = { 77u, 88u };
    statelis_frugal_median_i32_state median_state;

    CHECK(statelis_score_argmax_i32(scores, 4u, &index));
    CHECK(index == 2u);
    index = 99u;
    CHECK(statelis_score_argmin_i32(scores, 4u, &index));
    CHECK(index == 0u);
    CHECK(!statelis_score_argmax_i32(scores, 0u, &index) && index == 0u);
    index = 99u;
    CHECK(!statelis_score_argmin_i32(NULL, 4u, &index) && index == 99u);

    CHECK(statelis_vote_plurality_u32(votes, 5u, &winner, &winner_count));
    CHECK(winner == 9u && winner_count == 3u);
    winner = 99u;
    winner_count = 88u;
    CHECK(!statelis_vote_plurality_u32(votes, 0u, &winner, &winner_count));
    CHECK(winner == 99u && winner_count == 88u);

    CHECK(statelis_remove_mean_i32(samples, 3u, centered, &mean));
    CHECK(mean == 2 && centered[0] == -1 && centered[1] == 0 && centered[2] == 2);
    centered[0] = 99;
    mean = 88;
    CHECK(!statelis_remove_mean_i32(samples, 0u, centered, &mean));
    CHECK(centered[0] == 99 && mean == 88);

    CHECK(statelis_binary_entropy_q(32768u, &value) && value == 65536u);
    value = 91u;
    CHECK(!statelis_binary_entropy_q(65537u, &value) && value == 91u);
    CHECK(statelis_gini_impurity_q(equal_probabilities, 2u, &value));
    CHECK(value == 32768u);
    value = 91u;
    CHECK(!statelis_gini_impurity_q(equal_probabilities, 1u, &value) && value == 91u);

    CHECK(statelis_kl_divergence_binary_q(32768u, 32768u, &value));
    CHECK(value == 0u);
    CHECK(statelis_js_divergence_binary_q(32768u, 32768u, &value));
    CHECK(value == 0u);
    CHECK(statelis_cross_entropy_q(equal_probabilities, equal_probabilities, 2u, &value));
    CHECK(value == 65536u);
    CHECK(statelis_mutual_information_binary_q(independent_joint, &value));
    CHECK(value == 0u);

    CHECK(statelis_histogram_sparsity_q(sparse_bins, 4u, &value));
    CHECK(value == 32768u);
    CHECK(statelis_histogram_mode_u32(mode_bins, 4u, &value));
    CHECK(value == 1u);
    CHECK(statelis_histogram_min_nonzero_u32(min_bins, 4u, &value));
    CHECK(value == 3u);
    CHECK(statelis_histogram_range_u32(range_bins, 5u, &value));
    CHECK(value == 2u);

    CHECK(statelis_histogram_merge_u32(merge_left, merge_right, 2u, merge_left));
    CHECK(merge_left[0] == 4u && merge_left[1] == 6u);
    output[0] = UINT32_MAX;
    output[1] = 88u;
    {
        const uint32_t overflow_left[] = { UINT32_MAX, 1u };
        const uint32_t overflow_right[] = { 1u, 2u };
        CHECK(!statelis_histogram_merge_u32(overflow_left, overflow_right, 2u, output));
        CHECK(output[0] == UINT32_MAX && output[1] == 88u);
    }

    CHECK(statelis_frugal_median_i32_init(&median_state));
    CHECK(!median_state.initialized && median_state.estimate == 0);
    CHECK(statelis_frugal_median_i32_step(&median_state, 10));
    CHECK(median_state.initialized && median_state.estimate == 10);
    CHECK(statelis_frugal_median_i32_step(&median_state, INT32_MAX));
    CHECK(median_state.estimate == 11);
    CHECK(statelis_frugal_median_i32_step(&median_state, INT32_MIN));
    CHECK(median_state.estimate == 10);

    /* Compare a long deterministic state sequence with an independent model. */
    {
        statelis_frugal_median_i32_state actual;
        int32_t expected = 0;
        bool initialized = false;
        uint32_t i;
        CHECK(statelis_frugal_median_i32_init(&actual));
        for (i = 0u; i < 100000u; ++i) {
            const int32_t sample = median_signed_from_bits(next_median_u32());
            if (!initialized) {
                expected = sample;
                initialized = true;
            } else if (sample > expected) {
                ++expected;
            } else if (sample < expected) {
                --expected;
            }
            CHECK(statelis_frugal_median_i32_step(&actual, sample));
            CHECK(actual.initialized == initialized && actual.estimate == expected);
        }
        CHECK(statelis_frugal_median_i32_init(&actual));
        CHECK(!actual.initialized && actual.estimate == 0);
        CHECK(!statelis_frugal_median_i32_init(NULL));
    }

    puts("Statelis candidate API direct coverage PASS");
    return 0;
}
