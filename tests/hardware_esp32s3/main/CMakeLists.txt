set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/accumulate_minmax_i32_test.c"
"${ROOT}/tests/anomaly_count_u32_test_anomaly_count.c"
"${ROOT}/tests/anomaly_zscore_q_differential_driver.c"
"${ROOT}/tests/anomaly_zscore_q_test_api.c"
"${ROOT}/tests/bernoulli_loglik_q_experiment.c"
"${ROOT}/tests/binary_entropy_q_differential.c"
"${ROOT}/tests/circular_weighted_mean_q_driver.c"
"${ROOT}/tests/circular_weighted_mean_q_test_properties.c"
"${ROOT}/tests/classify_argmax_margin_i32_margin_cli.c"
"${ROOT}/tests/classify_argmax_margin_i32_test_api_contract.c"
"${ROOT}/tests/classify_nearest2_i32_nearest2_cli.c"
"${ROOT}/tests/classify_nearest2_i32_test_api_contract.c"
"${ROOT}/tests/classify_nearest2_i32_test_existing_composition.c"
"${ROOT}/tests/classify_nearest3_i32_nearest3_cli.c"
"${ROOT}/tests/classify_nearest3_i32_test_api_contract.c"
"${ROOT}/tests/classify_nearest3_i32_test_existing_composition.c"
"${ROOT}/tests/cluster_assign_nearest_i32_cluster_cli.c"
"${ROOT}/tests/cluster_assign_nearest_i32_test_api_contract.c"
"${ROOT}/tests/cluster_update_center_i32_longrun.c"
"${ROOT}/tests/cluster_update_center_i32_rounded_recurrence_witness.c"
"${ROOT}/tests/cluster_update_center_i32_test_api_contract.c"
"${ROOT}/tests/cluster_update_center_i32_update_cli.c"
"${ROOT}/tests/direct_candidate_api_coverage.c"
"${ROOT}/tests/direct_coverage_gaps.c"
"${ROOT}/tests/distance_histogram_l1_u32_test_c.c"
"${ROOT}/tests/fault_vote5_bool_test_candidate.c"
"${ROOT}/tests/fraction_mediant_i32_test_basic.c"
"${ROOT}/tests/hist_cdf_normalize_q_test_cdf_normalize.c"
"${ROOT}/tests/hist_contrast_stretch_u8_test_contrast.c"
"${ROOT}/tests/huber_clip_i32_test_huber_clip.c"
"${ROOT}/tests/interval_mean_u32_contract.c"
"${ROOT}/tests/knn_second_index_u32_test_api.c"
"${ROOT}/tests/mad3_i32_test_mad3.c"
"${ROOT}/tests/mad5_i32_test_mad5.c"
"${ROOT}/tests/mod_average_u32_test_basic.c"
"${ROOT}/tests/odds_probability_q_experiment.c"
"${ROOT}/tests/predict_median3_i32_test_median3.c"
"${ROOT}/tests/probability_bayes_binary_q_experiment.c"
"${ROOT}/tests/probability_conditional_q_experiment.c"
"${ROOT}/tests/probability_cross_entropy_binary_q_experiment.c"
"${ROOT}/tests/probability_entropy_binary_q_experiment.c"
"${ROOT}/tests/probability_intersection_q_experiment.c"
"${ROOT}/tests/probability_mix_q_experiment.c"
"${ROOT}/tests/probability_odds_q_experiment.c"
"${ROOT}/tests/probability_union_q_experiment.c"
"${ROOT}/tests/queue_age_mean_u32_test_mean.c"
"${ROOT}/tests/sensor_vote_weighted_i32_test_basic.c"
"${ROOT}/tests/surprisal_q_differential.c"
"${ROOT}/tests/weighted_slot_u32_test_exhaustive.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/accumulate_minmax_i32.c"
"${ROOT}/src/anomaly_count_u32.c"
"${ROOT}/src/anomaly_zscore_q.c"
"${ROOT}/src/approx_mean_error_q.c"
"${ROOT}/src/bernoulli_loglik_q.c"
"${ROOT}/src/binary_entropy_q.c"
"${ROOT}/src/circular_weighted_mean_q.c"
"${ROOT}/src/classify_argmax_margin_i32.c"
"${ROOT}/src/classify_nearest2_i32.c"
"${ROOT}/src/classify_nearest3_i32.c"
"${ROOT}/src/cluster_assign_nearest_i32.c"
"${ROOT}/src/cluster_update_center_i32.c"
"${ROOT}/src/cross_entropy_q.c"
"${ROOT}/src/distance_histogram_l1_u32.c"
"${ROOT}/src/fault_vote5_bool.c"
"${ROOT}/src/fraction_mediant_i32.c"
"${ROOT}/src/frugal_median_step_i32.c"
"${ROOT}/src/gini_impurity_q.c"
"${ROOT}/src/hist_cdf_normalize_q.c"
"${ROOT}/src/hist_contrast_stretch_u8.c"
"${ROOT}/src/histogram_merge_u32.c"
"${ROOT}/src/histogram_min_nonzero_u32.c"
"${ROOT}/src/histogram_mode_u32.c"
"${ROOT}/src/histogram_range_u32.c"
"${ROOT}/src/histogram_sparsity_q.c"
"${ROOT}/src/huber_clip_i32.c"
"${ROOT}/src/interval_mean_u32.c"
"${ROOT}/src/js_divergence_binary_q.c"
"${ROOT}/src/kl_divergence_binary_q.c"
"${ROOT}/src/knn_second_index_u32.c"
"${ROOT}/src/mad3_i32.c"
"${ROOT}/src/mad5_i32.c"
"${ROOT}/src/mod_average_u32.c"
"${ROOT}/src/mutual_information_binary_q.c"
"${ROOT}/src/odds_probability_q.c"
"${ROOT}/src/predict_median3_i32.c"
"${ROOT}/src/probability_bayes_binary_q.c"
"${ROOT}/src/probability_conditional_q.c"
"${ROOT}/src/probability_cross_entropy_binary_q.c"
"${ROOT}/src/probability_entropy_binary_q.c"
"${ROOT}/src/probability_intersection_q.c"
"${ROOT}/src/probability_mix_q.c"
"${ROOT}/src/probability_odds_q.c"
"${ROOT}/src/probability_union_q.c"
"${ROOT}/src/queue_age_mean_u32.c"
"${ROOT}/src/remove_mean_i32.c"
"${ROOT}/src/score_argmax_i32.c"
"${ROOT}/src/score_argmin_i32.c"
"${ROOT}/src/sensor_vote_weighted_i32.c"
"${ROOT}/src/surprisal_q.c"
"${ROOT}/src/vote_plurality_u32.c"
"${ROOT}/src/weighted_slot_u32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/accumulate_minmax_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/anomaly_count_u32_test_anomaly_count.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/anomaly_zscore_q_differential_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/anomaly_zscore_q_test_api.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/bernoulli_loglik_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/binary_entropy_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/circular_weighted_mean_q_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/circular_weighted_mean_q_test_properties.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/classify_argmax_margin_i32_margin_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/classify_argmax_margin_i32_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/classify_nearest2_i32_nearest2_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/classify_nearest2_i32_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/classify_nearest2_i32_test_existing_composition.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/classify_nearest3_i32_nearest3_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/classify_nearest3_i32_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/classify_nearest3_i32_test_existing_composition.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/cluster_assign_nearest_i32_cluster_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/cluster_assign_nearest_i32_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/cluster_update_center_i32_longrun.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/cluster_update_center_i32_rounded_recurrence_witness.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/cluster_update_center_i32_test_api_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/cluster_update_center_i32_update_cli.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/direct_candidate_api_coverage.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/direct_coverage_gaps.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/distance_histogram_l1_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
set_source_files_properties("${ROOT}/tests/fault_vote5_bool_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_25)
set_source_files_properties("${ROOT}/tests/fraction_mediant_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_26)
set_source_files_properties("${ROOT}/tests/hist_cdf_normalize_q_test_cdf_normalize.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_27)
set_source_files_properties("${ROOT}/tests/hist_contrast_stretch_u8_test_contrast.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_28)
set_source_files_properties("${ROOT}/tests/huber_clip_i32_test_huber_clip.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_29)
set_source_files_properties("${ROOT}/tests/interval_mean_u32_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_30)
set_source_files_properties("${ROOT}/tests/knn_second_index_u32_test_api.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_31)
set_source_files_properties("${ROOT}/tests/mad3_i32_test_mad3.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_32)
set_source_files_properties("${ROOT}/tests/mad5_i32_test_mad5.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_33)
set_source_files_properties("${ROOT}/tests/mod_average_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_34)
set_source_files_properties("${ROOT}/tests/odds_probability_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_35)
set_source_files_properties("${ROOT}/tests/predict_median3_i32_test_median3.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_36)
set_source_files_properties("${ROOT}/tests/probability_bayes_binary_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_37)
set_source_files_properties("${ROOT}/tests/probability_conditional_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_38)
set_source_files_properties("${ROOT}/tests/probability_cross_entropy_binary_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_39)
set_source_files_properties("${ROOT}/tests/probability_entropy_binary_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_40)
set_source_files_properties("${ROOT}/tests/probability_intersection_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_41)
set_source_files_properties("${ROOT}/tests/probability_mix_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_42)
set_source_files_properties("${ROOT}/tests/probability_odds_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_43)
set_source_files_properties("${ROOT}/tests/probability_union_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_44)
set_source_files_properties("${ROOT}/tests/queue_age_mean_u32_test_mean.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_45)
set_source_files_properties("${ROOT}/tests/sensor_vote_weighted_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_46)
set_source_files_properties("${ROOT}/tests/surprisal_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_47)
set_source_files_properties("${ROOT}/tests/weighted_slot_u32_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_48)
