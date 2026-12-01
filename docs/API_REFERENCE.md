# Statelis API Reference

This reference covers **53 callable functions** declared by the public headers in `include/statelis/`. All exported APIs use the `statelis_` namespace.

For each operation, the reference distinguishes header-stated contracts from behavior verified by source inspection and enabled tests. A `Verified implementation contract` summarizes current source behavior but is not a formal proof of every input path. See the linked test source for exercised cases; test coverage is not a substitute for complete semantic verification.

## `statelis_accumulate_minmax_i32`

- Public header: [`statelis_accumulate_minmax_i32.h`](../include/statelis/statelis_accumulate_minmax_i32.h)
- Implementation unit: [`accumulate_minmax_i32.c`](../src/accumulate_minmax_i32.c)

```c
bool statelis_accumulate_minmax_i32(int32_t sample, statelis_accumulate_minmax_i32_state *state);
```

- On an uninitialized state, stores `sample` as both minimum and maximum and marks the state initialized. Otherwise updates the extrema. Returns false for a null state or an initialized state whose minimum exceeds its maximum; rejected calls preserve the state.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_anomaly_count_u32`

- Public header: [`statelis_anomaly_count_u32.h`](../include/statelis/statelis_anomaly_count_u32.h)
- Implementation unit: [`anomaly_count_u32.c`](../src/anomaly_count_u32.c)

```c
bool statelis_anomaly_count_u32(uint32_t *count, bool anomalous);
```

- Header contract: Count one anomalous sample with saturation. False leaves count unchanged.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_anomaly_zscore_q`

- Public header: [`statelis_anomaly_zscore_q.h`](../include/statelis/statelis_anomaly_zscore_q.h)
- Implementation unit: [`anomaly_zscore_q.c`](../src/anomaly_zscore_q.c)

```c
bool statelis_anomaly_zscore_q(int32_t value, int32_t mean,
                         int32_t standard_deviation,
                         unsigned fractional_bits, int32_t *zscore_q);
```

- Header contract: Compute (value - mean) / standard_deviation as signed QF, nearest-even. Inputs are int32 in common units; standard_deviation must be positive. fractional_bits is 0..31. Failure preserves *zscore_q.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_approx_mean_error_q`

- Public header: [`statelis_approx_mean_error_q.h`](../include/statelis/statelis_approx_mean_error_q.h)
- Implementation unit: [`approx_mean_error_q.c`](../src/approx_mean_error_q.c)

```c
bool statelis_approx_mean_error_q(const int32_t *reference, const int32_t *approximation,
                            size_t count, statelis_approx_mean_error_q_result *result);
```

- Header contract: Exact mean absolute raw-Q error = error_sum/count. Inputs share Q scale; count is 1..65536. Failure preserves result.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_bernoulli_loglik_q`

- Public header: [`statelis_bernoulli_loglik_q.h`](../include/statelis/statelis_bernoulli_loglik_q.h)
- Implementation unit: [`bernoulli_loglik_q.c`](../src/bernoulli_loglik_q.c)

```c
bool statelis_bernoulli_loglik_q(uint32_t probability_q16,uint32_t outcome,int32_t *loglik_q16);
```

- Header contract: Bernoulli log likelihood for outcome 0/1 and Q16.16 p in [0,1].
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_binary_entropy_q`

- Public header: [`statelis_binary_entropy.h`](../include/statelis/statelis_binary_entropy.h)
- Implementation unit: [`binary_entropy_q.c`](../src/binary_entropy_q.c)

```c
bool statelis_binary_entropy_q(uint32_t probability_q16,uint32_t *entropy_q16);
```

- Contract: `probability_q16` is an unsigned Q16.16 value in `[0, 65536]`. Returns binary Shannon entropy `-p*log2(p) - (1-p)*log2(1-p)` in unsigned Q16.16, rounded to the nearest integer code; endpoint terms with zero probability contribute zero. Returns false for a null output or input above 65536 and leaves the output unchanged on failure. The implementation uses a fixed 32-step fractional logarithm approximation.
- Direct test: [`binary_entropy_q_differential.c`](../tests/binary_entropy_q_differential.c) exhausts all 65,537 Q16.16 inputs against a `logl` reference rounded independently to nearest-even, and checks symmetry, monotonicity on `[0, 0.5]`, range and invalid-input output preservation. On GCC 16.1.0 / Windows x64, every rounded result matched the reference; the largest observed absolute error from the unrounded long-double result was 0.499921896 Q16.16 codes at input 5467. This is measured evidence over the full discrete input domain against the host math-library reference, not a proof of a real-number error bound.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_circular_weighted_mean_q`

- Public header: [`statelis_circular_weighted_mean_q.h`](../include/statelis/statelis_circular_weighted_mean_q.h)
- Implementation unit: [`circular_weighted_mean_q.c`](../src/circular_weighted_mean_q.c)

```c
bool statelis_circular_weighted_mean_q(const uint32_t *phases_q0_32,
                                const uint16_t *weights,
                                uint8_t count,
                                uint32_t min_resultant_q1_31,
                                statelis_circular_weighted_mean_q_result *result);
```

- Header contract: Weighted vector mean of Q0.32 turn phases. Weights are uint16_t and may be zero; at least one must be positive. Reject resultant magnitudes less than or equal to min_resultant_q1_31. False preserves result.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_classify_argmax_margin_i32`

- Public header: [`statelis_classify_argmax_margin_i32.h`](../include/statelis/statelis_classify_argmax_margin_i32.h)
- Implementation unit: [`classify_argmax_margin_i32.c`](../src/classify_argmax_margin_i32.c)

```c
bool statelis_classify_argmax_margin_i32(const int32_t *values, uint8_t count,
                                   uint8_t *winner, uint32_t *margin);
```

- Header contract: For 2..8 signed scores, return the first maximum's index and the unsigned gap to the second-highest score (ties included). Outputs must be distinct and must not overlap values. Invalid arguments preserve both outputs.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_classify_nearest2_i32`

- Public header: [`statelis_classify_nearest2_i32.h`](../include/statelis/statelis_classify_nearest2_i32.h)
- Implementation unit: [`classify_nearest2_i32.c`](../src/classify_nearest2_i32.c)

```c
bool statelis_classify_nearest2_i32(int32_t sample, int32_t center0,
                              int32_t center1, uint8_t *class_index);
```

- Header contract: Select the closer of two signed scalar centers by absolute int32 distance. Return index 0 or 1; exact-distance ties select center0. False on null output and preserve *class_index on failure.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_classify_nearest3_i32`

- Public header: [`statelis_classify_nearest3_i32.h`](../include/statelis/statelis_classify_nearest3_i32.h)
- Implementation unit: [`classify_nearest3_i32.c`](../src/classify_nearest3_i32.c)

```c
bool statelis_classify_nearest3_i32(int32_t sample, int32_t center0,
                              int32_t center1, int32_t center2,
                              uint8_t *class_index);
```

- Header contract: Select the nearest of three signed scalar centers; ties choose the lowest input index. False on null output and preserve *class_index on failure.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_cluster_assign_nearest_i32`

- Public header: [`statelis_cluster_assign_nearest_i32.h`](../include/statelis/statelis_cluster_assign_nearest_i32.h)
- Implementation unit: [`cluster_assign_nearest_i32.c`](../src/cluster_assign_nearest_i32.c)

```c
bool statelis_cluster_assign_nearest_i32(const int32_t *centers, uint8_t count,
                                   int32_t sample, uint8_t *center_index);
```

- Header contract: Assign scalar sample to nearest center. Centers are an unsorted array of 1..8 int32 values; ties select lowest input index. Failure preserves index.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_cluster_update_center_i32`

- Public header: [`statelis_cluster_update_center_i32.h`](../include/statelis/statelis_cluster_update_center_i32.h)
- Implementation unit: [`cluster_update_center_i32.c`](../src/cluster_update_center_i32.c)

```c
bool statelis_cluster_update_center_i32(int32_t sample, int64_t *sum,
                                  uint32_t *count, int32_t *center);
```

- Header contract: Add one int32 observation to caller-owned exact cluster sum/count and return the nearest-even integer mean. Initialize sum=count=0. On failure, all state/output is preserved. count may grow through UINT32_MAX. Pointers\n * must refer to disjoint caller-owned objects.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_cross_entropy_q`

- Public header: [`statelis_cross_entropy.h`](../include/statelis/statelis_cross_entropy.h)
- Implementation unit: [`cross_entropy_q.c`](../src/cross_entropy_q.c)

```c
bool statelis_cross_entropy_q(const uint32_t *target_q16,
                                   const uint32_t *model_q16,
                                   size_t bin_count,
                                   uint32_t *cross_entropy_q16);
```

- Verified implementation contract: Inputs are target and model probability histograms in Q16.16, each with 1..64 bins, each entry in [0, 65536], and each histogram summing exactly to 65536. Computes sum(target[i] * -log2(model[i])) in Q16.16 with nearest-even final rounding. A positive target paired with a zero model probability is rejected; zero-target bins are skipped. Null pointers, invalid counts, out-of-range values, non-normalized histograms, and zero model support return false without writing the output. The logarithm is a fixed 32-step binary approximation; no global real-number error bound has been established.
- Direct test: [`test_cross_entropy.c`](../tests/oracle/legacy_modules/1170_cross-entropy-q/tests/test_cross_entropy.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_distance_histogram_l1_u32`

- Public header: [`statelis_distance_histogram_l1_u32.h`](../include/statelis/statelis_distance_histogram_l1_u32.h)
- Implementation unit: [`distance_histogram_l1_u32.c`](../src/distance_histogram_l1_u32.c)

```c
bool statelis_distance_histogram_l1_u32(const uint32_t *a, const uint32_t *b,
                                  size_t bin_count, uint64_t *distance_out);
```

- Header contract: Exact raw-count L1 distance between same-bin-domain histograms. A null input is allowed only for zero bins. Failure leaves *distance_out unchanged.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_fault_vote5_bool`

- Public header: [`statelis_fault_vote5_bool.h`](../include/statelis/statelis_fault_vote5_bool.h)
- Implementation unit: [`fault_vote5_bool.c`](../src/fault_vote5_bool.c)

```c
bool statelis_fault_vote5_bool(bool a,bool b,bool c,bool d,bool e);
```

- Returns true when at least three of the five Boolean inputs are true. Inputs are passed by value; there is no invalid value or failure path.
- Direct test: [`fault_vote5_bool_test_candidate.c`](../tests/fault_vote5_bool_test_candidate.c) exhausts all 32 input combinations.

## `statelis_fraction_mediant_i32`

- Public header: [`statelis_fraction_mediant_i32.h`](../include/statelis/statelis_fraction_mediant_i32.h)
- Implementation unit: [`fraction_mediant_i32.c`](../src/fraction_mediant_i32.c)

```c
bool statelis_fraction_mediant_i32(int32_t a_num, int32_t a_den,
                             int32_t b_num, int32_t b_den,
                             int32_t *result_num, int32_t *result_den);
```

- For rational inputs with nonzero denominators, normalizes denominator signs, reduces the inputs, forms the mediant `(a_num + b_num)/(a_den + b_den)`, then reduces the result. Returns false for zero denominators, null or identical output pointers, or a result that cannot fit the int32 outputs; outputs are unchanged on failure. The resulting denominator is positive.
- Direct test: [`fraction_mediant_i32_test_basic.c`](../tests/fraction_mediant_i32_test_basic.c) covers reduction, negative denominators, zero numerator, `INT32_MIN`/`INT32_MAX`, an unrepresentable positive denominator, null/identical outputs and preservation of both outputs on failure.

## `statelis_frugal_median_i32_init`

- Public header: [`statelis_median.h`](../include/statelis/statelis_median.h)
- Implementation unit: [`frugal_median_step_i32.c`](../src/frugal_median_step_i32.c)

```c
bool statelis_frugal_median_i32_init(statelis_frugal_median_i32_state *state);
```

- Verified implementation contract: Initializes caller-owned estimator state to estimate 0 and initialized=false. A null state returns false and is not modified; otherwise returns true.
- Direct test: [`test_median.c`](../tests/oracle/legacy_modules/1204_frugal-median-step-i32/tests/test_median.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_frugal_median_i32_step`

- Public header: [`statelis_median.h`](../include/statelis/statelis_median.h)
- Implementation unit: [`frugal_median_step_i32.c`](../src/frugal_median_step_i32.c)

```c
bool statelis_frugal_median_i32_step(statelis_frugal_median_i32_state *state,
                                          int32_t sample);
```

- Verified implementation contract: Consumes one signed sample. The first call sets estimate to that sample and marks the state initialized; later calls move estimate by exactly one toward the sample, or leave it unchanged when equal. State is caller-owned and no allocation occurs. A null state returns false without modification. This is a one-step frugal estimator, not an exact median of stored samples.
- Direct test: [`test_median.c`](../tests/oracle/legacy_modules/1204_frugal-median-step-i32/tests/test_median.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_gini_impurity_q`

- Public header: [`statelis_gini_impurity.h`](../include/statelis/statelis_gini_impurity.h)
- Implementation unit: [`gini_impurity_q.c`](../src/gini_impurity_q.c)

```c
bool statelis_gini_impurity_q(const uint32_t *probability_q16,
                                  size_t bin_count,
                                  uint32_t *impurity_q16);
```

- Verified implementation contract: Accepts 1..64 unsigned Q16.16 probabilities, each in [0, 65536], whose exact sum is 65536. Returns Gini impurity 1 - sum(p[i]^2) in Q16.16, rounded to nearest-even. Invalid pointers, count, entries, or total return false and preserve the output. The result is bounded by the Q16.16 unit interval.
- Direct test: [`test_gini_impurity.c`](../tests/oracle/legacy_modules/1166_gini-impurity-q/tests/test_gini_impurity.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_hist_cdf_normalize_q`

- Public header: [`statelis_hist_cdf_normalize_q.h`](../include/statelis/statelis_hist_cdf_normalize_q.h)
- Implementation unit: [`hist_cdf_normalize_q.c`](../src/hist_cdf_normalize_q.c)

```c
bool statelis_hist_cdf_normalize_q(const uint32_t *cdf, size_t bin_count,
                             unsigned fractional_bits,
                             uint32_t *normalized_out);
```

- Header contract: Normalize a raw cumulative histogram into unsigned Qf in [0, 1]. `f` is fractional_bits (0..31). The last CDF entry is the nonzero total. Output may exactly alias input or be disjoint; partial overlap is unsupported. Failure leaves output unchanged.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_hist_contrast_stretch_u8`

- Public header: [`statelis_hist_contrast_stretch_u8.h`](../include/statelis/statelis_hist_contrast_stretch_u8.h)
- Implementation unit: [`hist_contrast_stretch_u8.c`](../src/hist_contrast_stretch_u8.c)

```c
bool statelis_hist_contrast_stretch_u8(const uint32_t histogram[256],
                                uint8_t lut_out[256]);
```

- Header contract: Build a linear min/max contrast-stretch LUT from 256 uint32 bins. A one-level histogram returns the identity LUT. Histogram and output must not overlap; failure leaves lut_out unchanged.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_histogram_merge_u32`

- Public header: [`statelis_merge.h`](../include/statelis/statelis_merge.h)
- Implementation unit: [`histogram_merge_u32.c`](../src/histogram_merge_u32.c)

```c
bool statelis_histogram_merge_u32(const uint32_t *left,
                                       const uint32_t *right,
                                       size_t bin_count,
                                       uint32_t *merged_out);
```

- Header contract: Input/output ranges must be disjoint or exactly identical.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_histogram_min_nonzero_u32`

- Public header: [`statelis_min_nonzero.h`](../include/statelis/statelis_min_nonzero.h)
- Implementation unit: [`histogram_min_nonzero_u32.c`](../src/histogram_min_nonzero_u32.c)

```c
bool statelis_histogram_min_nonzero_u32(const uint32_t *bins,
                                             uint32_t bin_count,
                                             uint32_t *minimum_out);
```

- Verified implementation contract: Scans a nonempty uint32 histogram and returns the smallest nonzero bin count. Returns false for null pointers, zero bins, or an all-zero histogram; the output is unchanged on failure. Runtime is linear in bin_count and the input is read-only.
- Direct test: [`test_min_nonzero.c`](../tests/oracle/legacy_modules/1186_histogram-min-nonzero-u32/tests/test_min_nonzero.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_histogram_mode_u32`

- Public header: [`statelis_histogram_mode.h`](../include/statelis/statelis_histogram_mode.h)
- Implementation unit: [`histogram_mode_u32.c`](../src/histogram_mode_u32.c)

```c
bool statelis_histogram_mode_u32(const uint32_t *bins,
                                      uint32_t bin_count,
                                      uint32_t *mode_index);
```

- Verified implementation contract: Returns the index of the first bin having the greatest count in a nonempty uint32 histogram. An all-zero histogram has no mode under this API and returns false. Null pointers or zero bins also return false; the output is preserved on failure. Runtime is linear in bin_count.
- Direct test: [`test_mode.c`](../tests/oracle/legacy_modules/1185_histogram-mode-u32/tests/test_mode.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_histogram_range_u32`

- Public header: [`statelis_range.h`](../include/statelis/statelis_range.h)
- Implementation unit: [`histogram_range_u32.c`](../src/histogram_range_u32.c)

```c
bool statelis_histogram_range_u32(const uint32_t *bins,
                                       uint32_t bin_count,
                                       uint32_t *range_out);
```

- Verified implementation contract: For a histogram with at least one nonzero bin, returns the difference between the last and first occupied bin indices (the span in index units, not the number of occupied bins). Null pointers, zero bins, or an all-zero histogram return false and preserve the output. Runtime is linear in bin_count.
- Direct test: [`test_range.c`](../tests/oracle/legacy_modules/1192_histogram-range-u32/tests/test_range.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_histogram_sparsity_q`

- Public header: [`statelis_histogram_sparsity.h`](../include/statelis/statelis_histogram_sparsity.h)
- Implementation unit: [`histogram_sparsity_q.c`](../src/histogram_sparsity_q.c)

```c
bool statelis_histogram_sparsity_q(const uint32_t *bins,
                                        size_t bin_count,
                                        uint32_t *sparsity_q16);
```

- Verified implementation contract: For 1..64 bins, returns the fraction of zero-count bins as unsigned Q16.16, rounded to nearest-even. Bin magnitudes are otherwise unrestricted uint32 values. Null pointers or an invalid bin count return false without modifying the output.
- Direct test: [`test_sparsity.c`](../tests/oracle/legacy_modules/1180_histogram-sparsity-q/tests/test_sparsity.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_huber_clip_i32`

- Public header: [`statelis_huber_clip_i32.h`](../include/statelis/statelis_huber_clip_i32.h)
- Implementation unit: [`huber_clip_i32.c`](../src/huber_clip_i32.c)

```c
bool statelis_huber_clip_i32(int32_t residual, uint32_t threshold, int32_t *out);
```

- Header contract: Clips a signed residual to [-threshold,+threshold]; threshold is inclusive.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_interval_mean_u32`

- Public header: [`statelis_interval_mean_u32.h`](../include/statelis/statelis_interval_mean_u32.h)
- Implementation unit: [`interval_mean_u32.c`](../src/interval_mean_u32.c)

```c
bool statelis_interval_mean_u32(const uint32_t *intervals, uint32_t count,
                          uint32_t *mean);
```

- Computes the arithmetic mean of `count` unsigned intervals using a uint64 accumulator and integer division; fractional parts are discarded (floor). Requires nonnull array and output pointers and `count > 0`. Invalid parameters return false without modifying the output. For uint32 inputs and a uint32 count, the complete sum fits uint64.
- Direct test: [`interval_mean_u32_contract.c`](../tests/interval_mean_u32_contract.c) covers truncation, large sums, zero count, null inputs/outputs and failure preservation.

## `statelis_js_divergence_binary_q`

- Public header: [`statelis_js_binary.h`](../include/statelis/statelis_js_binary.h)
- Implementation unit: [`js_divergence_binary_q.c`](../src/js_divergence_binary_q.c)

```c
bool statelis_js_divergence_binary_q(uint32_t p_q16,
                                        uint32_t q_q16,
                                        uint32_t *divergence_q16);
```

- Verified implementation contract: Computes binary Jensen-Shannon divergence between two Bernoulli distributions whose probabilities are Q16.16 values in [0, 65536]. The result is returned in Q16.16 with nearest-even final rounding. Invalid probabilities or null output return false without modifying the output. Logarithms use a fixed 32-step binary approximation; small negative approximation residue is clamped to zero. No global approximation-error bound has been established.
- Direct test: [`test_js_binary.c`](../tests/oracle/legacy_modules/1169_js-divergence-binary-q/tests/test_js_binary.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_kl_divergence_binary_q`

- Public header: [`statelis_kl_binary.h`](../include/statelis/statelis_kl_binary.h)
- Implementation unit: [`kl_divergence_binary_q.c`](../src/kl_divergence_binary_q.c)

```c
bool statelis_kl_divergence_binary_q(uint32_t p_q16,
                                         uint32_t q_q16,
                                         uint32_t *divergence_q16);
```

- Verified implementation contract: Computes KL divergence D(p || q) for Bernoulli probabilities in unsigned Q16.16. Inputs must be in [0, 65536]; a positive p mass where q has zero mass is rejected. Returns the result in Q16.16 with nearest-even final rounding; a small negative approximation residue is clamped to zero. Invalid inputs or null output return false and preserve the output. Logarithms use a fixed 32-step approximation; no global real-number error bound has been established.
- Direct test: [`test_kl_binary.c`](../tests/oracle/legacy_modules/1168_kl-divergence-binary-q/tests/test_kl_binary.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_knn_second_index_u32`

- Public header: [`statelis_knn_second_index_u32.h`](../include/statelis/statelis_knn_second_index_u32.h)
- Implementation unit: [`knn_second_index_u32.c`](../src/knn_second_index_u32.c)

```c
bool statelis_knn_second_index_u32(const uint32_t *distances, uint32_t count,
                             uint32_t *second_index);
```

- Header contract: Return the second-nearest item index by ascending (distance,index) order. Equal distances are distinct items and ties keep the lower input index first. Requires 2..UINT32_MAX distances, a non-null output disjoint from distances. Invalid input returns false and leaves *second_index unchanged.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_mad3_i32`

- Public header: [`statelis_mad3_i32.h`](../include/statelis/statelis_mad3_i32.h)
- Implementation unit: [`mad3_i32.c`](../src/mad3_i32.c)

```c
bool statelis_mad3_i32(int32_t a, int32_t b, int32_t c, uint32_t *mad);
```

- Header contract: Raw median(|sample - median(sample)|) for exactly three samples.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_mad5_i32`

- Public header: [`statelis_mad5_i32.h`](../include/statelis/statelis_mad5_i32.h)
- Implementation unit: [`mad5_i32.c`](../src/mad5_i32.c)

```c
bool statelis_mad5_i32(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e,
                 uint32_t *mad);
```

- Header contract: Raw median(|sample - median(sample)|) for exactly five samples.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_mod_average_u32`

- Public header: [`statelis_mod_average_u32.h`](../include/statelis/statelis_mod_average_u32.h)
- Implementation unit: [`mod_average_u32.c`](../src/mod_average_u32.c)

```c
uint32_t statelis_mod_average_u32(uint32_t a, uint32_t b);
```

- Returns `floor((a + b)/2)` for uint32 inputs without overflowing the intermediate sum. When the exact mean is halfway between integers, the lower integer is returned. There is no failure path.
- Direct test: [`mod_average_u32_test_basic.c`](../tests/mod_average_u32_test_basic.c) checks odd/even sums and uint32 boundary values.

## `statelis_mutual_information_binary_q`

- Public header: [`statelis_mutual_info.h`](../include/statelis/statelis_mutual_info.h)
- Implementation unit: [`mutual_information_binary_q.c`](../src/mutual_information_binary_q.c)

```c
bool statelis_mutual_information_binary_q(const uint32_t joint_q16[4],
                                               uint32_t *mutual_information_q16);
```

- Verified implementation contract: Accepts a four-entry Q16.16 joint distribution in row-major order [x0y0, x0y1, x1y0, x1y1], with each entry in [0, 65536] and total exactly 65536. Returns I(X;Y)=H(X)+H(Y)-H(X,Y) in Q16.16 with nearest-even final rounding; approximation residue below zero is clamped to zero and the result is capped at one bit. Invalid pointers, entries, or total return false and preserve the output. The logarithm uses a fixed 32-step approximation; no global error bound has been established.
- Direct test: [`test_mutual_info.c`](../tests/oracle/legacy_modules/1173_mutual-information-binary-q/tests/test_mutual_info.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_odds_probability_q`

- Public header: [`statelis_odds_probability_q.h`](../include/statelis/statelis_odds_probability_q.h)
- Implementation unit: [`odds_probability_q.c`](../src/odds_probability_q.c)

```c
bool statelis_odds_probability_q(uint32_t odds_q16,uint32_t *probability_q16);
```

- Header contract: Convert unsigned Q16.16 odds to probability odds/(1+odds), nearest-even.
- Direct test: [`odds_probability_q.c`](../tests/odds_probability_q.c) checks boundary values, every odds value from 0 through 65,535, 100,000 fixed-seed full-width values, null output rejection, and the Q16.16 result range. Its independent reference binary-searches the rounded result and compares exact integer distances; it does not duplicate production division.

## `statelis_predict_median3_i32`

- Public header: [`statelis_predict_median3_i32.h`](../include/statelis/statelis_predict_median3_i32.h)
- Implementation unit: [`predict_median3_i32.c`](../src/predict_median3_i32.c)

```c
int32_t statelis_predict_median3_i32(int32_t x0, int32_t x1, int32_t x2);
```

- Returns the median of the three int32 inputs, including repeated values. The implementation uses comparisons and swaps only, so the complete signed input domain is supported without arithmetic overflow; there is no failure path.
- Direct test: [`predict_median3_i32_test_median3.c`](../tests/predict_median3_i32_test_median3.c) exhausts the small signed domain and tests all triples from a set containing `INT32_MIN` and `INT32_MAX`; permutation invariance is checked.

## `statelis_probability_bayes_binary_q`

- Public header: [`statelis_probability_bayes_binary_q.h`](../include/statelis/statelis_probability_bayes_binary_q.h)
- Implementation unit: [`probability_bayes_binary_q.c`](../src/probability_bayes_binary_q.c)

```c
bool statelis_probability_bayes_binary_q(uint32_t prior_q16, uint32_t likelihood_true_q16, uint32_t likelihood_false_q16, uint32_t observed, uint32_t *posterior_q16);
```

- Header contract: Bayesian posterior for binary evidence. All probabilities are Q16.16 [0,1].
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_probability_conditional_q`

- Public header: [`statelis_probability_conditional_q.h`](../include/statelis/statelis_probability_conditional_q.h)
- Implementation unit: [`probability_conditional_q.c`](../src/probability_conditional_q.c)

```c
bool statelis_probability_conditional_q(uint32_t joint_q16,uint32_t condition_q16,uint32_t *conditional_q16);
```

- Header contract: Compute P(A|B)=P(A intersect B)/P(B), Q16.16 nearest-even.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_probability_cross_entropy_binary_q`

- Public header: [`statelis_probability_cross_entropy_binary_q.h`](../include/statelis/statelis_probability_cross_entropy_binary_q.h)
- Implementation unit: [`probability_cross_entropy_binary_q.c`](../src/probability_cross_entropy_binary_q.c)

```c
bool statelis_probability_cross_entropy_binary_q(uint32_t target_q16,uint32_t prediction_q16,uint32_t *cross_entropy_q16);
```

- Header contract: Cross entropy H(target,prediction) in Q16.16 nats.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_probability_entropy_binary_q`

- Public header: [`statelis_probability_entropy_binary_q.h`](../include/statelis/statelis_probability_entropy_binary_q.h)
- Implementation unit: [`probability_entropy_binary_q.c`](../src/probability_entropy_binary_q.c)

```c
bool statelis_probability_entropy_binary_q(uint32_t probability_q16,uint32_t *entropy_q16);
```

- Header contract: Binary Shannon entropy in Q16.16 nats for probability Q16.16 p.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_probability_intersection_q`

- Public header: [`statelis_probability_intersection_q.h`](../include/statelis/statelis_probability_intersection_q.h)
- Implementation unit: [`probability_intersection_q.c`](../src/probability_intersection_q.c)

```c
bool statelis_probability_intersection_q(uint32_t p_q16,uint32_t q_q16,uint32_t *intersection_q16);
```

- Header contract: Q16.16 intersection of independent events: product, nearest-even rounding.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_probability_mix_q`

- Public header: [`statelis_probability_mix_q.h`](../include/statelis/statelis_probability_mix_q.h)
- Implementation unit: [`probability_mix_q.c`](../src/probability_mix_q.c)

```c
bool statelis_probability_mix_q(uint32_t p_q16,uint32_t q_q16,uint32_t alpha_q16,uint32_t *mixed_q16);
```

- Header contract: Convex mix: alpha*p + (1-alpha)*q, all Q16.16 probabilities.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_probability_odds_q`

- Public header: [`statelis_probability_odds_q.h`](../include/statelis/statelis_probability_odds_q.h)
- Implementation unit: [`probability_odds_q.c`](../src/probability_odds_q.c)

```c
bool statelis_probability_odds_q(uint32_t probability_q16,uint32_t *odds_q16);
```

- Header contract: Convert Q16.16 probability p<1 to odds p/(1-p), nearest-even Q16.16.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_probability_union_q`

- Public header: [`statelis_probability_union_q.h`](../include/statelis/statelis_probability_union_q.h)
- Implementation unit: [`probability_union_q.c`](../src/probability_union_q.c)

```c
bool statelis_probability_union_q(uint32_t p_q16,uint32_t q_q16,uint32_t *union_q16);
```

- Header contract: Q16.16 probability of union of independent events; nearest-even rounding.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_queue_age_mean_u32`

- Public header: [`statelis_queue_age_mean_u32.h`](../include/statelis/statelis_queue_age_mean_u32.h)
- Implementation unit: [`queue_age_mean_u32.c`](../src/queue_age_mean_u32.c)

```c
bool statelis_queue_age_mean_u32(uint32_t now, const uint32_t *enqueue_ticks,
                           size_t count, uint32_t *mean_age);
```

- Header contract: Return nearest-even integer mean modular age. Require 1<=count<=UINT32_MAX and every age <2^31; failure preserves *mean_age.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_remove_mean_i32`

- Public header: [`statelis_remove_mean_i32.h`](../include/statelis/statelis_remove_mean_i32.h)
- Implementation unit: [`remove_mean_i32.c`](../src/remove_mean_i32.c)

```c
bool statelis_remove_mean_i32(const int32_t *input, uint32_t count,
                                   int64_t *output, int32_t *mean_out);
```

- Header contract: Mean is nearest-even; outputs are exact sample-minus-rounded-mean in int64.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_score_argmax_i32`

- Public header: [`statelis_score_argmax.h`](../include/statelis/statelis_score_argmax.h)
- Implementation unit: [`score_argmax_i32.c`](../src/score_argmax_i32.c)

```c
bool statelis_score_argmax_i32(const int32_t *scores,size_t count,size_t *index);
```

- Verified implementation contract: Returns the index of the first maximum in a nonempty int32 score array. Requires a nonnull array and output pointer and count greater than zero. Returns false on invalid parameters and leaves the output unchanged; ties select the earliest index.
- Direct test: [`test_score_argmax.c`](../tests/oracle/legacy_modules/0986_score-argmax-i32/tests/test_score_argmax.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_score_argmin_i32`

- Public header: [`statelis_score_argmin.h`](../include/statelis/statelis_score_argmin.h)
- Implementation unit: [`score_argmin_i32.c`](../src/score_argmin_i32.c)

```c
bool statelis_score_argmin_i32(const int32_t *scores,size_t count,size_t *index);
```

- Verified implementation contract: Returns the index of the first minimum in a nonempty int32 score array. Requires a nonnull array and output pointer and count greater than zero. Returns false on invalid parameters and leaves the output unchanged; ties select the earliest index.
- Direct test: [`test_score_argmin.c`](../tests/oracle/legacy_modules/0987_score-argmin-i32/tests/test_score_argmin.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_sensor_vote_weighted_i32`

- Public header: [`statelis_sensor_vote_weighted_i32.h`](../include/statelis/statelis_sensor_vote_weighted_i32.h)
- Implementation unit: [`sensor_vote_weighted_i32.c`](../src/sensor_vote_weighted_i32.c)

```c
bool statelis_sensor_vote_weighted_i32(int32_t v0, uint32_t w0, int32_t v1, uint32_t w1,
                                 int32_t v2, uint32_t w2, int32_t *out);
```

- Header contract: Three categorical sensors; succeed only when one code has > half total weight.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## `statelis_surprisal_q`

- Public header: [`statelis_surprisal.h`](../include/statelis/statelis_surprisal.h)
- Implementation unit: [`surprisal_q.c`](../src/surprisal_q.c)

```c
bool statelis_surprisal_q(uint32_t probability_q16,uint32_t *surprisal_q16);
```

- `probability_q16` is a Q16.16 probability in `[1, 65536]`; zero and values above one are rejected. On success, `surprisal_q16` is `-log2(probability)` in Q16.16, rounded to nearest integer code; the output is unchanged on failure. The implementation uses a fixed 32-step fractional logarithm approximation. Direct test: `tests/surprisal_q_differential.c`, exhaustive over all 65,536 valid integer inputs against an independent `logl` reference and checking monotonicity and invalid-input output preservation; observed error is at most one Q16.16 output code on this tested domain.
- Direct test: `tests/surprisal_q_differential.c`.

## `statelis_vote_plurality_u32`

- Public header: [`statelis_plurality.h`](../include/statelis/statelis_plurality.h)
- Implementation unit: [`vote_plurality_u32.c`](../src/vote_plurality_u32.c)

```c
bool statelis_vote_plurality_u32(const uint32_t *votes,size_t count,uint32_t *winner,size_t *winner_count);
```

- Verified implementation contract: Returns the uint32 value occurring most often in a nonempty vote array and its occurrence count. Ties are resolved in favor of the earliest distinct value encountered. Null array/output pointers and zero count return false without writing outputs. The implementation compares each input against the full array and therefore has quadratic time complexity; it allocates no memory.
- Direct test: [`test_plurality.c`](../tests/oracle/legacy_modules/0991_vote-plurality-u32/tests/test_plurality.c), enabled in CTest.
- Current direct test: [`direct_candidate_api_coverage.c`](../tests/direct_candidate_api_coverage.c).

## `statelis_weighted_slot_u32`

- Public header: [`statelis_weighted_slot_u32.h`](../include/statelis/statelis_weighted_slot_u32.h)
- Implementation unit: [`weighted_slot_u32.c`](../src/weighted_slot_u32.c)

```c
bool statelis_weighted_slot_u32(const uint32_t *weights, size_t count,
                          uint32_t ticket, uint32_t *slot);
```

- Header contract: Select slot by ticket in [0,sum(weights)); reject zero/overflowing totals.
- Direct test: present in the enabled root or preserved module test suite (verified inventory: 53/53 public functions).

## Non-public declarations and helpers

Two dependency declarations in preserved test snapshots have no implementation in this library. The cumulative-distribution normalizer also uses a private packet-loss calculation helper. These are excluded from the public function count and are not installed as public headers.
