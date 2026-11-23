# Statelis API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **54**. Candidate source packages assigned: **52**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_accumulate_minmax_i32`

- Header: `include/pc_accumulate_minmax_i32.h`
- Declaration: `bool pc_accumulate_minmax_i32(int32_t sample, pc_accumulate_minmax_i32_state *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0211_accumulate-minmax-i32_pc_accumulate_minmax_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_anomaly_count_u32`

- Header: `include/pc_anomaly_count_u32.h`
- Declaration: `bool pc_anomaly_count_u32(uint32_t *count, bool anomalous);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4558_anomaly-count-u32_pc_anomaly_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_anomaly_zscore_q`

- Header: `include/pc_anomaly_zscore_q.h`
- Declaration: `bool pc_anomaly_zscore_q(int32_t value, int32_t mean, int32_t standard_deviation, unsigned fractional_bits, int32_t *zscore_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4542_anomaly-zscore-q_pc_anomaly_zscore_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_mean_error_q`

- Header: `include/pc_approx_mean_error_q.h`
- Declaration: `bool pc_approx_mean_error_q(const int32_t *reference, const int32_t *approximation, size_t count, pc_approx_mean_error_q_result *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4367_approx-mean-error-q_pc_approx_mean_error_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bernoulli_loglik_q`

- Header: `include/pc_bernoulli_loglik_q.h`
- Declaration: `bool pc_bernoulli_loglik_q(uint32_t probability_q16,uint32_t outcome,int32_t *loglik_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0648_bernoulli-loglik-q_pc_bernoulli_loglik_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_binary_entropy_q_experiment`

- Header: `include/pc_binary_entropy.h`
- Declaration: `bool pc_binary_entropy_q_experiment(uint32_t probability_q16,uint32_t *entropy_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1161_binary-entropy-q_pc_binary_entropy.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_circular_weighted_mean_q`

- Header: `include/pc_circular_weighted_mean_q.h`
- Declaration: `bool pc_circular_weighted_mean_q(const uint32_t *phases_q0_32, const uint16_t *weights, uint8_t count, uint32_t min_resultant_q1_31, pc_circular_weighted_mean_q_result *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1356_circular-weighted-mean-q_pc_circular_weighted_mean_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_classify_argmax_margin_i32`

- Header: `include/pc_classify_argmax_margin_i32.h`
- Declaration: `bool pc_classify_argmax_margin_i32(const int32_t *values, uint8_t count, uint8_t *winner, uint32_t *margin);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4489_classify-argmax-margin-i32_pc_classify_argmax_margin_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_classify_nearest2_i32`

- Header: `include/pc_classify_nearest2_i32.h`
- Declaration: `bool pc_classify_nearest2_i32(int32_t sample, int32_t center0, int32_t center1, uint8_t *class_index);`
- Header description: Select the closer of two signed scalar centers by absolute int32 distance. Return index 0 or 1; exact-distance ties select center0. False on null output and preserve *class_index on failure.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4481_classify-nearest2-i32_pc_classify_nearest2_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_classify_nearest3_i32`

- Header: `include/pc_classify_nearest3_i32.h`
- Declaration: `bool pc_classify_nearest3_i32(int32_t sample, int32_t center0, int32_t center1, int32_t center2, uint8_t *class_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4482_classify-nearest3-i32_pc_classify_nearest3_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cluster_assign_nearest_i32`

- Header: `include/pc_cluster_assign_nearest_i32.h`
- Declaration: `bool pc_cluster_assign_nearest_i32(const int32_t *centers, uint8_t count, int32_t sample, uint8_t *center_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4501_cluster-assign-nearest-i32_pc_cluster_assign_nearest_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cluster_update_center_i32`

- Header: `include/pc_cluster_update_center_i32.h`
- Declaration: `bool pc_cluster_update_center_i32(int32_t sample, int64_t *sum, uint32_t *count, int32_t *center);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4502_cluster-update-center-i32_pc_cluster_update_center_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cross_entropy_q_experiment`

- Header: `include/pc_cross_entropy.h`
- Declaration: `bool pc_cross_entropy_q_experiment(const uint32_t *target_q16, const uint32_t *model_q16, size_t bin_count, uint32_t *cross_entropy_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1170_cross-entropy-q_pc_cross_entropy.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_distance_histogram_l1_u32`

- Header: `include/pc_distance_histogram_l1_u32.h`
- Declaration: `bool pc_distance_histogram_l1_u32(const uint32_t *a, const uint32_t *b, size_t bin_count, uint64_t *distance_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1936_distance-histogram-l1-u32_pc_distance_histogram_l1_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fault_vote5_bool`

- Header: `include/pc_fault_vote5_bool.h`
- Declaration: `bool pc_fault_vote5_bool(bool a,bool b,bool c,bool d,bool e);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0920_fault-vote5-bool_pc_fault_vote5_bool.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fraction_mediant_i32`

- Header: `include/pc_fraction_mediant_i32.h`
- Declaration: `bool pc_fraction_mediant_i32(int32_t a_num, int32_t a_den, int32_t b_num, int32_t b_den, int32_t *result_num, int32_t *result_den);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0028_fraction-mediant-i32_pc_fraction_mediant_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_frugal_median_i32_experiment_init`

- Header: `include/pc_median.h`
- Declaration: `bool pc_frugal_median_i32_experiment_init(pc_frugal_median_i32_experiment_state *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1204_frugal-median-step-i32_pc_median.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_frugal_median_i32_experiment_step`

- Header: `include/pc_median.h`
- Declaration: `bool pc_frugal_median_i32_experiment_step(pc_frugal_median_i32_experiment_state *state, int32_t sample);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1204_frugal-median-step-i32_pc_median.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_gini_impurity_q_experiment`

- Header: `include/pc_gini_impurity.h`
- Declaration: `bool pc_gini_impurity_q_experiment(const uint32_t *probability_q16, size_t bin_count, uint32_t *impurity_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1166_gini-impurity-q_pc_gini_impurity.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hist_cdf_normalize_q`

- Header: `include/pc_hist_cdf_normalize_q.h`
- Declaration: `bool pc_hist_cdf_normalize_q(const uint32_t *cdf, size_t bin_count, unsigned fractional_bits, uint32_t *normalized_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4442_hist-cdf-normalize-q_pc_hist_cdf_normalize_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hist_contrast_stretch_u8`

- Header: `include/pc_hist_contrast_stretch_u8.h`
- Declaration: `bool pc_hist_contrast_stretch_u8(const uint32_t histogram[256], uint8_t lut_out[256]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4444_hist-contrast-stretch-u8_pc_hist_contrast_stretch_u8.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_histogram_merge_u32_experiment`

- Header: `include/pc_merge.h`
- Declaration: `bool pc_histogram_merge_u32_experiment(const uint32_t *left, const uint32_t *right, size_t bin_count, uint32_t *merged_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1193_histogram-merge-u32_pc_merge.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_histogram_min_nonzero_u32_experiment`

- Header: `include/pc_min_nonzero.h`
- Declaration: `bool pc_histogram_min_nonzero_u32_experiment(const uint32_t *bins, uint32_t bin_count, uint32_t *minimum_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1186_histogram-min-nonzero-u32_pc_min_nonzero.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_histogram_mode_u32_experiment`

- Header: `include/pc_histogram_mode.h`
- Declaration: `bool pc_histogram_mode_u32_experiment(const uint32_t *bins, uint32_t bin_count, uint32_t *mode_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1185_histogram-mode-u32_pc_histogram_mode.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_histogram_range_u32_experiment`

- Header: `include/pc_range.h`
- Declaration: `bool pc_histogram_range_u32_experiment(const uint32_t *bins, uint32_t bin_count, uint32_t *range_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1192_histogram-range-u32_pc_range.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_histogram_sparsity_q_experiment`

- Header: `include/pc_histogram_sparsity.h`
- Declaration: `bool pc_histogram_sparsity_q_experiment(const uint32_t *bins, size_t bin_count, uint32_t *sparsity_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1180_histogram-sparsity-q_pc_histogram_sparsity.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_huber_clip_i32`

- Header: `include/pc_huber_clip_i32.h`
- Declaration: `bool pc_huber_clip_i32(int32_t residual, uint32_t threshold, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0241_huber-clip-i32_pc_huber_clip_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_interval_mean_u32`

- Header: `include/pc_interval_mean_u32.h`
- Declaration: `bool pc_interval_mean_u32(const uint32_t *intervals, uint32_t count, uint32_t *mean);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1241_interval-mean-u32_pc_interval_mean_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_js_divergence_binary_q_experiment`

- Header: `include/pc_js_binary.h`
- Declaration: `bool pc_js_divergence_binary_q_experiment(uint32_t p_q16, uint32_t q_q16, uint32_t *divergence_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1169_js-divergence-binary-q_pc_js_binary.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_kl_divergence_binary_q_experiment`

- Header: `include/pc_kl_binary.h`
- Declaration: `bool pc_kl_divergence_binary_q_experiment(uint32_t p_q16, uint32_t q_q16, uint32_t *divergence_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1168_kl-divergence-binary-q_pc_kl_binary.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_knn_second_index_u32`

- Header: `include/pc_knn_second_index_u32.h`
- Declaration: `bool pc_knn_second_index_u32(const uint32_t *distances, uint32_t count, uint32_t *second_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4535_knn-second-index-u32_pc_knn_second_index_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mad3_i32`

- Header: `include/mad3_i32.h`
- Declaration: `bool pc_mad3_i32(int32_t a, int32_t b, int32_t c, uint32_t *mad);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1813_mad3-i32_pc_mad3_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mad5_i32`

- Header: `include/mad5_i32.h`
- Declaration: `bool pc_mad5_i32(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, uint32_t *mad);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1814_mad5-i32_pc_mad5_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mod_average_u32`

- Header: `include/pc_mod_average_u32.h`
- Declaration: `uint32_t pc_mod_average_u32(uint32_t a, uint32_t b);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0046_mod-average-u32_pc_mod_average_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mutual_information_binary_q_experiment`

- Header: `include/pc_mutual_info.h`
- Declaration: `bool pc_mutual_information_binary_q_experiment(const uint32_t joint_q16[4], uint32_t *mutual_information_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1173_mutual-information-binary-q_pc_mutual_info.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_odds_probability_q`

- Header: `include/pc_odds_probability_q.h`
- Declaration: `bool pc_odds_probability_q(uint32_t odds_q16,uint32_t *probability_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0647_odds-probability-q_pc_odds_probability_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_packet_loss_rate_q`

- Header: `include/roundmath/pc_packet_loss_rate_q.h`
- Declaration: `bool pc_packet_loss_rate_q(uint32_t lost_packets, uint32_t sent_packets, unsigned fractional_bits, uint32_t *rate_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4442_hist-cdf-normalize-q_pc_hist_cdf_normalize_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_predict_median3_i32`

- Header: `include/pc_predict_median3_i32.h`
- Declaration: `int32_t pc_predict_median3_i32(int32_t x0, int32_t x1, int32_t x2);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0948_predict-median3-i32_pc_predict_median3_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_bayes_binary_q`

- Header: `include/pc_probability_bayes_binary_q.h`
- Declaration: `bool pc_probability_bayes_binary_q(uint32_t prior_q16, uint32_t likelihood_true_q16, uint32_t likelihood_false_q16, uint32_t observed, uint32_t *posterior_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0658_probability-bayes-binary-q_pc_probability_bayes_binary_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_conditional_q`

- Header: `include/pc_probability_conditional_q.h`
- Declaration: `bool pc_probability_conditional_q(uint32_t joint_q16,uint32_t condition_q16,uint32_t *conditional_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0645_probability-conditional-q_pc_probability_conditional_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_cross_entropy_binary_q`

- Header: `include/pc_probability_cross_entropy_binary_q.h`
- Declaration: `bool pc_probability_cross_entropy_binary_q(uint32_t target_q16,uint32_t prediction_q16,uint32_t *cross_entropy_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0660_probability-cross-entropy-binary-q_pc_probability_cross_entropy_binary_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_entropy_binary_q`

- Header: `include/pc_probability_entropy_binary_q.h`
- Declaration: `bool pc_probability_entropy_binary_q(uint32_t probability_q16,uint32_t *entropy_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0659_probability-entropy-binary-q_pc_probability_entropy_binary_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_intersection_q`

- Header: `include/pc_probability_intersection_q.h`
- Declaration: `bool pc_probability_intersection_q(uint32_t p_q16,uint32_t q_q16,uint32_t *intersection_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0644_probability-intersection-q_pc_probability_intersection_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_mix_q`

- Header: `include/pc_probability_mix_q.h`
- Declaration: `bool pc_probability_mix_q(uint32_t p_q16,uint32_t q_q16,uint32_t alpha_q16,uint32_t *mixed_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0657_probability-mix-q_pc_probability_mix_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_odds_q`

- Header: `include/pc_probability_odds_q.h`
- Declaration: `bool pc_probability_odds_q(uint32_t probability_q16,uint32_t *odds_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0646_probability-odds-q_pc_probability_odds_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_probability_union_q`

- Header: `include/pc_probability_union_q.h`
- Declaration: `bool pc_probability_union_q(uint32_t p_q16,uint32_t q_q16,uint32_t *union_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0643_probability-union-q_pc_probability_union_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_queue_age_mean_u32`

- Header: `include/pc_queue_age_mean_u32.h`
- Declaration: `bool pc_queue_age_mean_u32(uint32_t now, const uint32_t *enqueue_ticks, size_t count, uint32_t *mean_age);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1751_queue-age-mean-u32_pc_queue_age_mean_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_remove_mean_i32_experiment`

- Header: `include/pc_remove_mean_i32.h`
- Declaration: `bool pc_remove_mean_i32_experiment(const int32_t *input, uint32_t count, int64_t *output, int32_t *mean_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1047_remove-mean-i32_pc_remove_mean_i32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_score_argmax_i32_experiment`

- Header: `include/pc_score_argmax.h`
- Declaration: `bool pc_score_argmax_i32_experiment(const int32_t *scores,size_t count,size_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0986_score-argmax-i32_pc_score_argmax.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_score_argmin_i32_experiment`

- Header: `include/pc_score_argmin.h`
- Declaration: `bool pc_score_argmin_i32_experiment(const int32_t *scores,size_t count,size_t *index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0987_score-argmin-i32_pc_score_argmin.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sensor_vote_weighted_i32`

- Header: `include/pc_sensor_vote_weighted_i32.h`
- Declaration: `bool pc_sensor_vote_weighted_i32(int32_t v0, uint32_t w0, int32_t v1, uint32_t w1, int32_t v2, uint32_t w2, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0265_sensor-vote-weighted-i32_pc_sensor_vote_weighted_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_surprisal_q_experiment`

- Header: `include/pc_surprisal.h`
- Declaration: `bool pc_surprisal_q_experiment(uint32_t probability_q16,uint32_t *surprisal_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1171_surprisal-q_pc_surprisal.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vote_plurality_u32_experiment`

- Header: `include/pc_plurality.h`
- Declaration: `bool pc_vote_plurality_u32_experiment(const uint32_t *votes,size_t count,uint32_t *winner,size_t *winner_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0991_vote-plurality-u32_pc_plurality.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_weighted_slot_u32`

- Header: `include/pc_weighted_slot_u32.h`
- Declaration: `bool pc_weighted_slot_u32(const uint32_t *weights, size_t count, uint32_t ticket, uint32_t *slot);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0178_weighted-slot-u32_pc_weighted_slot_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_hist_cdf_u32` — `include/roundmath/pc_hist_cdf_u32.h`; no definition found under this project's `src/`.

- `pc_nearest_sorted_i32` — `include/roundmath/pc_nearest_sorted_i32.h`; no definition found under this project's `src/`.
