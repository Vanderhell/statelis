# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained.
- Hardware test programs: 49/49 passed.
- Validation application image: 258,752 bytes, including ESP-IDF runtime and validation harness; this is not isolated Statelis library size.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM and stack usage: NOT MEASURED.
- Main-task stack configured at 24,576 bytes; this is not measured consumption or a proven bound.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **12125 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `52` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `statelis_accumulate_minmax_i32` | 6 | 196 | 36 | 938 |
| `statelis_anomaly_count_u32` | 2131079 | 41 | 37 | 1476 |
| `statelis_anomaly_zscore_q` | 16 | 330 | 48 | 2392 |
| `statelis_approx_mean_error_q` | 3 | 690 | 45 | 1978 |
| `statelis_bernoulli_loglik_q` | 178 | 14298 | 45 | 24812 |
| `statelis_binary_entropy_q` | 131080 | 1310 | 36 | 5779 |
| `statelis_circular_weighted_mean_q` | 20013 | 268093 | 41 | 506327 |
| `statelis_classify_argmax_margin_i32` | 7 | 257 | 47 | 1493 |
| `statelis_classify_nearest2_i32` | 16777222 | 439 | 36 | 1911 |
| `statelis_classify_nearest3_i32` | 16777222 | 658 | 38 | 3586 |
| `statelis_cluster_assign_nearest_i32` | 6 | 585 | 44 | 2842 |
| `statelis_cluster_update_center_i32` | 1000012 | 484 | 42 | 2184 |
| `statelis_cross_entropy_q` | 1 | 4880 | 4880 | 4880 |
| `statelis_distance_histogram_l1_u32` | 339814 | 315 | 36 | 2271 |
| `statelis_fault_vote5_bool` | 32 | 54 | 39 | 521 |
| `statelis_fraction_mediant_i32` | 9 | 2094 | 45 | 7474 |
| `statelis_frugal_median_i32_init` | 4 | 80 | 36 | 212 |
| `statelis_frugal_median_i32_step` | 100003 | 52 | 45 | 1432 |
| `statelis_gini_impurity_q` | 2 | 766 | 75 | 1457 |
| `statelis_hist_cdf_normalize_q` | 93497 | 4490 | 41 | 15083 |
| `statelis_hist_contrast_stretch_u8` | 32646 | 4523 | 46 | 8448 |
| `statelis_histogram_merge_u32` | 2 | 488 | 59 | 918 |
| `statelis_histogram_min_nonzero_u32` | 1 | 631 | 631 | 631 |
| `statelis_histogram_mode_u32` | 1 | 800 | 800 | 800 |
| `statelis_histogram_range_u32` | 1 | 943 | 943 | 943 |
| `statelis_histogram_sparsity_q` | 1 | 1529 | 1529 | 1529 |
| `statelis_huber_clip_i32` | 2000089 | 48 | 42 | 1492 |
| `statelis_interval_mean_u32` | 5 | 196 | 41 | 694 |
| `statelis_js_divergence_binary_q` | 1 | 1698 | 1698 | 1698 |
| `statelis_kl_divergence_binary_q` | 1 | 6369 | 6369 | 6369 |
| `statelis_knn_second_index_u32` | 121846 | 117 | 43 | 1560 |
| `statelis_mad3_i32` | 268925 | 429 | 426 | 1904 |
| `statelis_mad5_i32` | 216810 | 562 | 548 | 4122 |
| `statelis_mod_average_u32` | 7 | 100 | 32 | 506 |
| `statelis_mutual_information_binary_q` | 1 | 14672 | 14672 | 14672 |
| `statelis_odds_probability_q` | 165549 | 227 | 35 | 1689 |
| `statelis_predict_median3_i32` | 33854775 | 35 | 35 | 1505 |
| `statelis_probability_bayes_binary_q` | 2666 | 232 | 45 | 1973 |
| `statelis_probability_conditional_q` | 33168 | 235 | 43 | 1708 |
| `statelis_probability_cross_entropy_binary_q` | 84 | 23854 | 45 | 34292 |
| `statelis_probability_entropy_binary_q` | 13 | 25423 | 41 | 32841 |
| `statelis_probability_intersection_q` | 66123 | 60 | 43 | 1497 |
| `statelis_probability_mix_q` | 4916 | 72 | 43 | 1046 |
| `statelis_probability_odds_q` | 65540 | 232 | 36 | 1712 |
| `statelis_probability_union_q` | 66123 | 71 | 42 | 1450 |
| `statelis_queue_age_mean_u32` | 104102 | 325 | 46 | 1838 |
| `statelis_remove_mean_i32` | 2 | 1087 | 44 | 2131 |
| `statelis_score_argmax_i32` | 2 | 548 | 44 | 1052 |
| `statelis_score_argmin_i32` | 2 | 411 | 45 | 778 |
| `statelis_sensor_vote_weighted_i32` | 7 | 382 | 42 | 2310 |
| `statelis_surprisal_q` | 65540 | 674 | 41 | 2873 |
| `statelis_vote_plurality_u32` | 2 | 689 | 49 | 1329 |
| `statelis_weighted_slot_u32` | 7109 | 179 | 50 | 1213 |
