#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
#ifdef HW_PROFILE_MODE
#include "quantiva/cpx_correlate2_q.h"
#include "quantiva/cpx_dot_q.h"
#include "quantiva/cpx_power_q.h"
#endif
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
int hw_test_49(void);
static int invoke_49(void) { return hw_test_49(); }
int hw_test_50(void);
static int invoke_50(void) { return hw_test_50(); }
int hw_test_51(void);
static int invoke_51(void) { return hw_test_51(); }
int hw_test_52(void);
static int invoke_52(void) { return hw_test_52(); }
int hw_test_53(void);
static int invoke_53(void) { return hw_test_53(); }
int hw_test_54(void);
static int invoke_54(void) { return hw_test_54(); }
int hw_test_55(void);
static int invoke_55(void) { return hw_test_55(); }
int hw_test_56(void);
static int invoke_56(void) { return hw_test_56(); }
int hw_test_57(void);
static int invoke_57(void) { return hw_test_57(); }
int hw_test_58(void);
static int invoke_58(void) { return hw_test_58(); }
int hw_test_59(void);
static int invoke_59(void) { return hw_test_59(); }
int hw_test_60(void);
static int invoke_60(void) { return hw_test_60(); }
int hw_test_61(void);
static int invoke_61(void) { return hw_test_61(); }
int hw_test_62(void);
static int invoke_62(void) { return hw_test_62(); }
int hw_test_63(void);
static int invoke_63(void) { return hw_test_63(); }
int hw_test_64(void);
static int invoke_64(void) { return hw_test_64(); }
int hw_test_65(void);
static int invoke_65(void) { return hw_test_65(); }
int hw_test_66(void);
static int invoke_66(void) { return hw_test_66(); }
int hw_test_67(void);
static int invoke_67(void) { return hw_test_67(); }
int hw_test_68(void);
static int invoke_68(void) { return hw_test_68(); }
int hw_test_69(void);
static int invoke_69(void) { return hw_test_69(); }
int hw_test_70(void);
static int invoke_70(void) { return hw_test_70(); }
int hw_test_71(void);
static int invoke_71(void) { return hw_test_71(); }
int hw_test_72(void);
static int invoke_72(void) { return hw_test_72(); }
int hw_test_73(void);
static int invoke_73(void) { return hw_test_73(); }
int hw_test_74(void);
static int invoke_74(void) { return hw_test_74(); }
int hw_test_75(void);
static int invoke_75(void) { return hw_test_75(); }
int hw_test_76(void);
static int invoke_76(void) { return hw_test_76(); }
int hw_test_77(void);
static int invoke_77(void) { return hw_test_77(); }
int hw_test_78(void);
static int invoke_78(void) { return hw_test_78(); }
int hw_test_79(void);
static int invoke_79(void) { return hw_test_79(); }
int hw_test_80(void);
static int invoke_80(void) { return hw_test_80(); }
int hw_test_81(void);
static int invoke_81(void) { return hw_test_81(); }
int hw_test_82(void);
static int invoke_82(void) { return hw_test_82(); }
int hw_test_83(void);
static int invoke_83(void) { return hw_test_83(); }
int hw_test_84(void);
static int invoke_84(void) { return hw_test_84(); }
int hw_test_85(void);
static int invoke_85(void) { return hw_test_85(); }
int hw_test_86(void);
static int invoke_86(void) { return hw_test_86(); }
int hw_test_87(void);
static int invoke_87(void) { return hw_test_87(); }
int hw_test_88(void);
static int invoke_88(void) { return hw_test_88(); }
int hw_test_89(void);
static int invoke_89(void) { return hw_test_89(); }
int hw_test_90(void);
static int invoke_90(void) { return hw_test_90(); }
int hw_test_91(void);
static int invoke_91(void) { return hw_test_91(); }
int hw_test_92(void);
static int invoke_92(void) { return hw_test_92(); }
int hw_test_93(void);
static int invoke_93(void) { return hw_test_93(); }
int hw_test_94(void);
static int invoke_94(void) { return hw_test_94(); }
int hw_test_95(void);
static int invoke_95(void) { return hw_test_95(); }
int hw_test_96(void);
static int invoke_96(void) { return hw_test_96(); }
int hw_test_97(void);
static int invoke_97(void) { return hw_test_97(); }
int hw_test_98(void);
static int invoke_98(void) { return hw_test_98(); }
int hw_test_99(void);
static int invoke_99(void) { return hw_test_99(); }
int hw_test_100(void);
static int invoke_100(void) { return hw_test_100(); }
int hw_test_101(void);
static int invoke_101(void) { return hw_test_101(); }
int hw_test_102(void);
static int invoke_102(void) { return hw_test_102(); }
int hw_test_103(void);
static int invoke_103(void) { return hw_test_103(); }
int hw_test_104(void);
static int invoke_104(void) { return hw_test_104(); }
int hw_test_105(void);
static int invoke_105(void) { return hw_test_105(); }
int hw_test_106(void);
static int invoke_106(void) { return hw_test_106(); }
int hw_test_107(void);
static int invoke_107(void) { return hw_test_107(); }
int hw_test_108(void);
static int invoke_108(void) { return hw_test_108(); }
int hw_test_109(void);
static int invoke_109(void) { return hw_test_109(); }
int hw_test_110(void);
static int invoke_110(void) { return hw_test_110(); }
int hw_test_111(void);
static int invoke_111(void) { return hw_test_111(); }
int hw_test_112(void);
static int invoke_112(void) { return hw_test_112(); }
int hw_test_113(void);
static int invoke_113(void) { return hw_test_113(); }
int hw_test_114(void);
static int invoke_114(void) { return hw_test_114(); }
int hw_test_115(void);
static int invoke_115(void) { return hw_test_115(); }
int hw_test_116(void);
static int invoke_116(void) { return hw_test_116(); }
int hw_test_117(void);
static int invoke_117(void) { return hw_test_117(); }
int hw_test_118(void);
static int invoke_118(void) { return hw_test_118(); }
int hw_test_119(void);
static int invoke_119(void) { return hw_test_119(); }
static const hw_test_case tests[] = {
  { "aabb3_expand_i32_test_c", invoke_0 },
  { "approx_metrics_differential", invoke_1 },
  { "bezier_eval2_q_test_candidate", invoke_2 },
  { "bezier_eval3_q_test_candidate", invoke_3 },
  { "bit_autocorr1_q_differential", invoke_4 },
  { "bit_autocorr2_q_differential", invoke_5 },
  { "bit_autocorrelation_differential", invoke_6 },
  { "cap_from_charge_time_q_sanitizer_smoke", invoke_7 },
  { "cap_proximity_score_q_sanitizer_smoke", invoke_8 },
  { "charge_balance_need_q_sanitizer_smoke", invoke_9 },
  { "chebyshev_eval_q_test_candidate", invoke_10 },
  { "compress_savings_q_sanitizer_smoke", invoke_11 },
  { "constant_accel_predict_q_api_boundaries", invoke_12 },
  { "cpx_add_q_test_cpx_add", invoke_13 },
  { "cpx_clamp_mag_q_differential", invoke_14 },
  { "cpx_conj_q_test_cpx_conj", invoke_15 },
  { "cpx_mag2_q_test_cpx_mag2", invoke_16 },
  { "cpx_mag_q_test_mag", invoke_17 },
  { "cpx_mul_q_test_cpx_mul", invoke_18 },
  { "cpx_normalize_q_test_quat_embedding", invoke_19 },
  { "cpx_peak_power_q_test_peak", invoke_20 },
  { "cpx_recip_q_test_div_composition", invoke_21 },
  { "cpx_rms_q_test_rms", invoke_22 },
  { "cpx_rotate_q_test_rotate", invoke_23 },
  { "cpx_sub_q_test_cpx_sub", invoke_24 },
  { "cpx_symbol_slicer_q_test_slicer", invoke_25 },
  { "cubic_hermite_monotone_q_test_candidate", invoke_26 },
  { "decimal_is_power10_u32_test_c", invoke_27 },
  { "decimal_next_power10_u32_test_c", invoke_28 },
  { "decimal_prev_power10_u32_test_c", invoke_29 },
  { "direct_coverage_gaps", invoke_30 },
  { "error_feedback_quantize_i32_test_basic", invoke_31 },
  { "eth_serialization_delay_q_test_rm_eth_serialization_delay_q", invoke_32 },
  { "extended_api_coverage", invoke_33 },
  { "frame_efficiency_q_test_frame_efficiency_composition", invoke_34 },
  { "gate_counter_hz_q_test_gate_counter_hz_q", invoke_35 },
  { "geometric_cdf_q_experiment", invoke_36 },
  { "geometric_pmf_q_experiment", invoke_37 },
  { "goodput_q_test_goodput", invoke_38 },
  { "halflife_from_decay_q_test_halflife", invoke_39 },
  { "harvest_storage_margin_reference", invoke_40 },
  { "interp_extrapolate_q_test_candidate", invoke_41 },
  { "kalman2_cov_update_reference", invoke_42 },
  { "kalman2_update_vel_q_sanitizer_smoke", invoke_43 },
  { "lagrange2_q_test_candidate", invoke_44 },
  { "lagrange3_q_test_candidate", invoke_45 },
  { "linear_interp_ratio_differential", invoke_46 },
  { "mod_lerp_u32_test_basic", invoke_47 },
  { "nearest_power_ratio_u32_test_basic", invoke_48 },
  { "newton_interp2_q_test_candidate", invoke_49 },
  { "newton_interp3_q_test_candidate", invoke_50 },
  { "newton_step_q_test_candidate", invoke_51 },
  { "poisson_pmf_small_q_experiment", invoke_52 },
  { "poly_derivative_eval_q_test_candidate", invoke_53 },
  { "poly_eval2_q_test_candidate", invoke_54 },
  { "poly_eval3_q_test_candidate", invoke_55 },
  { "poly_eval4_q_test_candidate", invoke_56 },
  { "poly_horner_q_test_candidate", invoke_57 },
  { "q64_reciprocal_test_basic", invoke_58 },
  { "q64_sqrt_test_basic", invoke_59 },
  { "quadrature_nco_q_test_quadrature_nco", invoke_60 },
  { "quantiva_sine_lut_interp_q_differential", invoke_61 },
  { "quantize_log2_u32_test_basic", invoke_62 },
  { "quantize_pow2_u32_test_basic", invoke_63 },
  { "quantize_unsigned_u32_test_basic", invoke_64 },
  { "queue_age_max_u32_test_age", invoke_65 },
  { "queue_headroom_u32_test_headroom", invoke_66 },
  { "quota_remaining_u32_test_basic", invoke_67 },
  { "q_cbrt_experiment", invoke_68 },
  { "q_clamp_unit_differential", invoke_69 },
  { "q_convert_sat_differential", invoke_70 },
  { "q_db_from_ratio_experiment", invoke_71 },
  { "q_decimal_places_differential", invoke_72 },
  { "q_decimal_places_test_invalid", invoke_73 },
  { "q_erf_approx_experiment", invoke_74 },
  { "q_expm1_experiment", invoke_75 },
  { "q_gaussian_experiment", invoke_76 },
  { "q_hard_sigmoid_experiment", invoke_77 },
  { "q_hypot2_differential", invoke_78 },
  { "q_inv_sigmoid_experiment", invoke_79 },
  { "q_leaky_relu_experiment", invoke_80 },
  { "q_log1p_experiment", invoke_81 },
  { "q_lorentzian_experiment", invoke_82 },
  { "q_percent_to_ratio_test_rm_q_percent_to_ratio", invoke_83 },
  { "q_permille_to_ratio_test_rm_q_permille_to_ratio", invoke_84 },
  { "q_ratio_from_db_experiment", invoke_85 },
  { "q_softplus_experiment", invoke_86 },
  { "range_expand_differential", invoke_87 },
  { "rational_eval_q_test_candidate", invoke_88 },
  { "ratio_conversion_differential", invoke_89 },
  { "ratio_from_q_test_basic", invoke_90 },
  { "ratio_to_q_test_basic", invoke_91 },
  { "required_accel_q_api_boundaries", invoke_92 },
  { "required_velocity_q_api_boundaries", invoke_93 },
  { "residual_tolerance_q_test_candidate", invoke_94 },
  { "resistive_temp_comp_q_test_vectors", invoke_95 },
  { "rf_noise_floor_q_contract", invoke_96 },
  { "rf_path_loss_fspl_q_contract", invoke_97 },
  { "root_bisect_step_q_test_bisect_step", invoke_98 },
  { "root_endpoint_choose_q_test_rm_root_endpoint_choose_q", invoke_99 },
  { "root_interval_width_q_test_rm_root_interval_width_q", invoke_100 },
  { "root_newton_bounded_q_test_rm_root_newton_bounded_q", invoke_101 },
  { "root_secant_bounded_q_test_rm_root_secant_bounded_q", invoke_102 },
  { "runtime_active_ratio_q_test_invalid", invoke_103 },
  { "scalar_innovation_score_q_test_score_c", invoke_104 },
  { "scalar_kalman_gain_q_test_kalman_gain", invoke_105 },
  { "scalar_outlier_gate_q_test_gate_c", invoke_106 },
  { "scalar_update_q_test_scalar_update", invoke_107 },
  { "secant_step_q_test_candidate", invoke_108 },
  { "sensor_metric_differential", invoke_109 },
  { "surprisal_q_differential", invoke_110 },
  { "tau_from_decay_q_test_tau_inverse", invoke_111 },
  { "tick24_expand_u32_test_differential", invoke_112 },
  { "tick8_expand_u32_test_differential", invoke_113 },
  { "touch_calibrate3_q_test_implementation", invoke_114 },
  { "touch_velocity_q_test_implementation", invoke_115 },
  { "trajectory_trapezoid_step_q_api", invoke_116 },
  { "ultimate_gain_q_test_ultimate_gain", invoke_117 },
  { "weight_normalize_q_experiment", invoke_118 },
  { "write_amplification_q_test_write_amplification_q", invoke_119 },
};
void app_main(void) {
  unsigned passed=0u;
  unsigned skipped=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for(unsigned i=0u;i<total;++i){
#ifdef HW_PROFILE_MODE
    ++skipped;
    continue;
#endif
    const int rc=tests[i].run();
    if(rc==0){++passed;printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name);}
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
#ifdef HW_PROFILE_MODE
  {
    const quantiva_cpx_q a={INT32_C(8192),INT32_C(16384)};
    const quantiva_cpx_q b={INT32_C(-4096),INT32_C(12288)};
    const quantiva_cpx_q pair_a[2]={{INT32_C(8192),INT32_C(16384)},{INT32_C(-5000),INT32_C(3000)}};
    const quantiva_cpx_q pair_b[2]={{INT32_C(-4096),INT32_C(12288)},{INT32_C(7000),INT32_C(-2000)}};
    quantiva_cpx_q result={0,0};
    volatile uint32_t sink=0u;
    for(unsigned i=0u;i<64u;++i){
      (void)quantiva_cpx_dot_q(&a,&b,15u,&result); sink^=(uint32_t)result.real^(uint32_t)result.imag;
      (void)quantiva_cpx_correlate2_q(pair_a,pair_b,15u,&result); sink^=(uint32_t)result.real^(uint32_t)result.imag;
      (void)quantiva_cpx_power_q(&a,3u,15u,&result); sink^=(uint32_t)result.real^(uint32_t)result.imag;
    }
    (void)sink;
  }
#endif
#ifdef HW_PROFILE_MODE
  printf("QUANTIVA_PROFILE_CALLS_DONE|skipped_correctness=%u/%u\n",skipped,total);
#else
  if(passed==total) printf("QUANTIVA_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("QUANTIVA_HW_FAIL|passed=%u/%u\n",passed,total);
#endif
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
