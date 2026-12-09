#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
int hw_test_25(void);
static int invoke_25(void) { return hw_test_25(); }
int hw_test_26(void);
static int invoke_26(void) { return hw_test_26(); }
int hw_test_27(void);
static int invoke_27(void) { return hw_test_27(); }
int hw_test_28(void);
static int invoke_28(void) { return hw_test_28(); }
int hw_test_29(void);
static int invoke_29(void) { return hw_test_29(); }
int hw_test_30(void);
static int invoke_30(void) { return hw_test_30(); }
int hw_test_31(void);
static int invoke_31(void) { return hw_test_31(); }
int hw_test_32(void);
static int invoke_32(void) { return hw_test_32(); }
int hw_test_33(void);
static int invoke_33(void) { return hw_test_33(); }
int hw_test_34(void);
static int invoke_34(void) { return hw_test_34(); }
int hw_test_35(void);
static int invoke_35(void) { return hw_test_35(); }
int hw_test_36(void);
static int invoke_36(void) { return hw_test_36(); }
int hw_test_37(void);
static int invoke_37(void) { return hw_test_37(); }
int hw_test_38(void);
static int invoke_38(void) { return hw_test_38(); }
int hw_test_39(void);
static int invoke_39(void) { return hw_test_39(); }
int hw_test_40(void);
static int invoke_40(void) { return hw_test_40(); }
int hw_test_41(void);
static int invoke_41(void) { return hw_test_41(); }
int hw_test_42(void);
static int invoke_42(void) { return hw_test_42(); }
int hw_test_43(void);
static int invoke_43(void) { return hw_test_43(); }
int hw_test_44(void);
static int invoke_44(void) { return hw_test_44(); }
int hw_test_45(void);
static int invoke_45(void) { return hw_test_45(); }
int hw_test_46(void);
static int invoke_46(void) { return hw_test_46(); }
int hw_test_47(void);
static int invoke_47(void) { return hw_test_47(); }
int hw_test_48(void);
static int invoke_48(void) { return hw_test_48(); }
static const hw_test_case tests[] = {
  { "accumulate_minmax_i32_test", invoke_0 },
  { "anomaly_count_u32_test_anomaly_count", invoke_1 },
  { "anomaly_zscore_q_differential_driver", invoke_2 },
  { "anomaly_zscore_q_test_api", invoke_3 },
  { "bernoulli_loglik_q_experiment", invoke_4 },
  { "binary_entropy_q_differential", invoke_5 },
  { "circular_weighted_mean_q_driver", invoke_6 },
  { "circular_weighted_mean_q_test_properties", invoke_7 },
  { "classify_argmax_margin_i32_margin_cli", invoke_8 },
  { "classify_argmax_margin_i32_test_api_contract", invoke_9 },
  { "classify_nearest2_i32_nearest2_cli", invoke_10 },
  { "classify_nearest2_i32_test_api_contract", invoke_11 },
  { "classify_nearest2_i32_test_existing_composition", invoke_12 },
  { "classify_nearest3_i32_nearest3_cli", invoke_13 },
  { "classify_nearest3_i32_test_api_contract", invoke_14 },
  { "classify_nearest3_i32_test_existing_composition", invoke_15 },
  { "cluster_assign_nearest_i32_cluster_cli", invoke_16 },
  { "cluster_assign_nearest_i32_test_api_contract", invoke_17 },
  { "cluster_update_center_i32_longrun", invoke_18 },
  { "cluster_update_center_i32_rounded_recurrence_witness", invoke_19 },
  { "cluster_update_center_i32_test_api_contract", invoke_20 },
  { "cluster_update_center_i32_update_cli", invoke_21 },
  { "direct_candidate_api_coverage", invoke_22 },
  { "direct_coverage_gaps", invoke_23 },
  { "distance_histogram_l1_u32_test_c", invoke_24 },
  { "fault_vote5_bool_test_candidate", invoke_25 },
  { "fraction_mediant_i32_test_basic", invoke_26 },
  { "hist_cdf_normalize_q_test_cdf_normalize", invoke_27 },
  { "hist_contrast_stretch_u8_test_contrast", invoke_28 },
  { "huber_clip_i32_test_huber_clip", invoke_29 },
  { "interval_mean_u32_contract", invoke_30 },
  { "knn_second_index_u32_test_api", invoke_31 },
  { "mad3_i32_test_mad3", invoke_32 },
  { "mad5_i32_test_mad5", invoke_33 },
  { "mod_average_u32_test_basic", invoke_34 },
  { "odds_probability_q_experiment", invoke_35 },
  { "predict_median3_i32_test_median3", invoke_36 },
  { "probability_bayes_binary_q_experiment", invoke_37 },
  { "probability_conditional_q_experiment", invoke_38 },
  { "probability_cross_entropy_binary_q_experiment", invoke_39 },
  { "probability_entropy_binary_q_experiment", invoke_40 },
  { "probability_intersection_q_experiment", invoke_41 },
  { "probability_mix_q_experiment", invoke_42 },
  { "probability_odds_q_experiment", invoke_43 },
  { "probability_union_q_experiment", invoke_44 },
  { "queue_age_mean_u32_test_mean", invoke_45 },
  { "sensor_vote_weighted_i32_test_basic", invoke_46 },
  { "surprisal_q_differential", invoke_47 },
  { "weighted_slot_u32_test_exhaustive", invoke_48 },
};
void app_main(void) {
  unsigned passed=0u, first_failed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name); }
    else { if(first_failed==0u) first_failed=i+1u; printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc); }
  }
  if (passed==total) printf("STATELIS_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("STATELIS_HW_FAIL|passed=%u/%u|first_failed=%u\n",passed,total,first_failed);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
