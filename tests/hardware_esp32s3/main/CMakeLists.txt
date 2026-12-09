set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/aabb3_expand_i32_test_c.c"
"${ROOT}/tests/approx_metrics_differential.c"
"${ROOT}/tests/bezier_eval2_q_test_candidate.c"
"${ROOT}/tests/bezier_eval3_q_test_candidate.c"
"${ROOT}/tests/bit_autocorr1_q_differential.c"
"${ROOT}/tests/bit_autocorr2_q_differential.c"
"${ROOT}/tests/bit_autocorrelation_differential.c"
"${ROOT}/tests/cap_from_charge_time_q_sanitizer_smoke.c"
"${ROOT}/tests/cap_proximity_score_q_sanitizer_smoke.c"
"${ROOT}/tests/charge_balance_need_q_sanitizer_smoke.c"
"${ROOT}/tests/chebyshev_eval_q_test_candidate.c"
"${ROOT}/tests/compress_savings_q_sanitizer_smoke.c"
"${ROOT}/tests/constant_accel_predict_q_api_boundaries.c"
"${ROOT}/tests/cpx_add_q_test_cpx_add.c"
"${ROOT}/tests/cpx_clamp_mag_q_differential.c"
"${ROOT}/tests/cpx_conj_q_test_cpx_conj.c"
"${ROOT}/tests/cpx_mag2_q_test_cpx_mag2.c"
"${ROOT}/tests/cpx_mag_q_test_mag.c"
"${ROOT}/tests/cpx_mul_q_test_cpx_mul.c"
"${ROOT}/tests/cpx_normalize_q_test_quat_embedding.c"
"${ROOT}/tests/cpx_peak_power_q_test_peak.c"
"${ROOT}/tests/cpx_recip_q_test_div_composition.c"
"${ROOT}/tests/cpx_rms_q_test_rms.c"
"${ROOT}/tests/cpx_rotate_q_test_rotate.c"
"${ROOT}/tests/cpx_sub_q_test_cpx_sub.c"
"${ROOT}/tests/cpx_symbol_slicer_q_test_slicer.c"
"${ROOT}/tests/cubic_hermite_monotone_q_test_candidate.c"
"${ROOT}/tests/decimal_is_power10_u32_test_c.c"
"${ROOT}/tests/decimal_next_power10_u32_test_c.c"
"${ROOT}/tests/decimal_prev_power10_u32_test_c.c"
"${ROOT}/tests/direct_coverage_gaps.c"
"${ROOT}/tests/error_feedback_quantize_i32_test_basic.c"
"${ROOT}/tests/eth_serialization_delay_q_test_rm_eth_serialization_delay_q.c"
"${ROOT}/tests/extended_api_coverage.c"
"${ROOT}/tests/frame_efficiency_q_test_frame_efficiency_composition.c"
"${ROOT}/tests/gate_counter_hz_q_test_gate_counter_hz_q.c"
"${ROOT}/tests/geometric_cdf_q_experiment.c"
"${ROOT}/tests/geometric_pmf_q_experiment.c"
"${ROOT}/tests/goodput_q_test_goodput.c"
"${ROOT}/tests/halflife_from_decay_q_test_halflife.c"
"${ROOT}/tests/harvest_storage_margin_reference.c"
"${ROOT}/tests/interp_extrapolate_q_test_candidate.c"
"${ROOT}/tests/kalman2_cov_update_reference.c"
"${ROOT}/tests/kalman2_update_vel_q_sanitizer_smoke.c"
"${ROOT}/tests/lagrange2_q_test_candidate.c"
"${ROOT}/tests/lagrange3_q_test_candidate.c"
"${ROOT}/tests/linear_interp_ratio_differential.c"
"${ROOT}/tests/mod_lerp_u32_test_basic.c"
"${ROOT}/tests/nearest_power_ratio_u32_test_basic.c"
"${ROOT}/tests/newton_interp2_q_test_candidate.c"
"${ROOT}/tests/newton_interp3_q_test_candidate.c"
"${ROOT}/tests/newton_step_q_test_candidate.c"
"${ROOT}/tests/poisson_pmf_small_q_experiment.c"
"${ROOT}/tests/poly_derivative_eval_q_test_candidate.c"
"${ROOT}/tests/poly_eval2_q_test_candidate.c"
"${ROOT}/tests/poly_eval3_q_test_candidate.c"
"${ROOT}/tests/poly_eval4_q_test_candidate.c"
"${ROOT}/tests/poly_horner_q_test_candidate.c"
"${ROOT}/tests/q64_reciprocal_test_basic.c"
"${ROOT}/tests/q64_sqrt_test_basic.c"
"${ROOT}/tests/quadrature_nco_q_test_quadrature_nco.c"
"${ROOT}/tests/quantiva_sine_lut_interp_q_differential.c"
"${ROOT}/tests/quantize_log2_u32_test_basic.c"
"${ROOT}/tests/quantize_pow2_u32_test_basic.c"
"${ROOT}/tests/quantize_unsigned_u32_test_basic.c"
"${ROOT}/tests/queue_age_max_u32_test_age.c"
"${ROOT}/tests/queue_headroom_u32_test_headroom.c"
"${ROOT}/tests/quota_remaining_u32_test_basic.c"
"${ROOT}/tests/q_cbrt_experiment.c"
"${ROOT}/tests/q_clamp_unit_differential.c"
"${ROOT}/tests/q_convert_sat_differential.c"
"${ROOT}/tests/q_db_from_ratio_experiment.c"
"${ROOT}/tests/q_decimal_places_differential.c"
"${ROOT}/tests/q_decimal_places_test_invalid.c"
"${ROOT}/tests/q_erf_approx_experiment.c"
"${ROOT}/tests/q_expm1_experiment.c"
"${ROOT}/tests/q_gaussian_experiment.c"
"${ROOT}/tests/q_hard_sigmoid_experiment.c"
"${ROOT}/tests/q_hypot2_differential.c"
"${ROOT}/tests/q_inv_sigmoid_experiment.c"
"${ROOT}/tests/q_leaky_relu_experiment.c"
"${ROOT}/tests/q_log1p_experiment.c"
"${ROOT}/tests/q_lorentzian_experiment.c"
"${ROOT}/tests/q_percent_to_ratio_test_rm_q_percent_to_ratio.c"
"${ROOT}/tests/q_permille_to_ratio_test_rm_q_permille_to_ratio.c"
"${ROOT}/tests/q_ratio_from_db_experiment.c"
"${ROOT}/tests/q_softplus_experiment.c"
"${ROOT}/tests/range_expand_differential.c"
"${ROOT}/tests/rational_eval_q_test_candidate.c"
"${ROOT}/tests/ratio_conversion_differential.c"
"${ROOT}/tests/ratio_from_q_test_basic.c"
"${ROOT}/tests/ratio_to_q_test_basic.c"
"${ROOT}/tests/required_accel_q_api_boundaries.c"
"${ROOT}/tests/required_velocity_q_api_boundaries.c"
"${ROOT}/tests/residual_tolerance_q_test_candidate.c"
"${ROOT}/tests/resistive_temp_comp_q_test_vectors.c"
"${ROOT}/tests/rf_noise_floor_q_contract.c"
"${ROOT}/tests/rf_path_loss_fspl_q_contract.c"
"${ROOT}/tests/root_bisect_step_q_test_bisect_step.c"
"${ROOT}/tests/root_endpoint_choose_q_test_rm_root_endpoint_choose_q.c"
"${ROOT}/tests/root_interval_width_q_test_rm_root_interval_width_q.c"
"${ROOT}/tests/root_newton_bounded_q_test_rm_root_newton_bounded_q.c"
"${ROOT}/tests/root_secant_bounded_q_test_rm_root_secant_bounded_q.c"
"${ROOT}/tests/runtime_active_ratio_q_test_invalid.c"
"${ROOT}/tests/scalar_innovation_score_q_test_score_c.c"
"${ROOT}/tests/scalar_kalman_gain_q_test_kalman_gain.c"
"${ROOT}/tests/scalar_outlier_gate_q_test_gate_c.c"
"${ROOT}/tests/scalar_update_q_test_scalar_update.c"
"${ROOT}/tests/secant_step_q_test_candidate.c"
"${ROOT}/tests/sensor_metric_differential.c"
"${ROOT}/tests/surprisal_q_differential.c"
"${ROOT}/tests/tau_from_decay_q_test_tau_inverse.c"
"${ROOT}/tests/tick24_expand_u32_test_differential.c"
"${ROOT}/tests/tick8_expand_u32_test_differential.c"
"${ROOT}/tests/touch_calibrate3_q_test_implementation.c"
"${ROOT}/tests/touch_velocity_q_test_implementation.c"
"${ROOT}/tests/trajectory_trapezoid_step_q_api.c"
"${ROOT}/tests/ultimate_gain_q_test_ultimate_gain.c"
"${ROOT}/tests/weight_normalize_q_experiment.c"
"${ROOT}/tests/write_amplification_q_test_write_amplification_q.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/aabb3_expand_i32.c"
"${ROOT}/src/altitude_pressure_hint_q.c"
"${ROOT}/src/approx_convexity_check_q.c"
"${ROOT}/src/approx_max_error_q.c"
"${ROOT}/src/approx_merge_error_q.c"
"${ROOT}/src/approx_relative_error_q.c"
"${ROOT}/src/approx_rms_error_q.c"
"${ROOT}/src/bezier_eval2_q.c"
"${ROOT}/src/bezier_eval3_q.c"
"${ROOT}/src/bit_autocorr1_q.c"
"${ROOT}/src/bit_autocorr2_q.c"
"${ROOT}/src/cap_from_charge_time_q.c"
"${ROOT}/src/cap_proximity_score_q.c"
"${ROOT}/src/compress_savings_q.c"
"${ROOT}/src/constant_accel_predict_q.c"
"${ROOT}/src/control_output_clamp_i32.c"
"${ROOT}/src/cpx_add_q.c"
"${ROOT}/src/cpx_clamp_mag_q.c"
"${ROOT}/src/cpx_conj_q.c"
"${ROOT}/src/cpx_correlate2_q.c"
"${ROOT}/src/cpx_div_q.c"
"${ROOT}/src/cpx_dot_q.c"
"${ROOT}/src/cpx_mag_q.c"
"${ROOT}/src/cpx_mag2_q.c"
"${ROOT}/src/cpx_mul_q.c"
"${ROOT}/src/cpx_normalize_q.c"
"${ROOT}/src/cpx_peak_power_q.c"
"${ROOT}/src/cpx_power_q.c"
"${ROOT}/src/cpx_recip_q.c"
"${ROOT}/src/cpx_rms_q.c"
"${ROOT}/src/cpx_rotate_q.c"
"${ROOT}/src/cpx_sub_q.c"
"${ROOT}/src/cpx_symbol_slicer_q.c"
"${ROOT}/src/cubic_hermite_monotone_q.c"
"${ROOT}/src/decimal_is_power10_u32.c"
"${ROOT}/src/decimal_next_power10_u32.c"
"${ROOT}/src/decimal_prev_power10_u32.c"
"${ROOT}/src/dewpoint_hint_q.c"
"${ROOT}/src/dice_bits_q.c"
"${ROOT}/src/error_feedback_quantize_i32.c"
"${ROOT}/src/eth_serialization_delay_q.c"
"${ROOT}/src/frame_efficiency_q.c"
"${ROOT}/src/frugal_quantile_step_i32.c"
"${ROOT}/src/gate_counter_hz_q.c"
"${ROOT}/src/geometric_cdf_q.c"
"${ROOT}/src/geometric_pmf_q.c"
"${ROOT}/src/goodput_q.c"
"${ROOT}/src/halflife_from_decay_q.c"
"${ROOT}/src/harvest_storage_margin_uJ.c"
"${ROOT}/src/heat_index_hint_q.c"
"${ROOT}/src/charge_balance_need_q.c"
"${ROOT}/src/chebyshev_eval_q.c"
"${ROOT}/src/interp_extrapolate_q.c"
"${ROOT}/src/jaccard_bits_q.c"
"${ROOT}/src/kalman2_cov_update_q.c"
"${ROOT}/src/kalman2_gain_vel_q.c"
"${ROOT}/src/kalman2_update_vel_q.c"
"${ROOT}/src/lagrange2_q.c"
"${ROOT}/src/lagrange3_q.c"
"${ROOT}/src/linear_interp_ratio_i32.c"
"${ROOT}/src/lut_compression_ratio_q.c"
"${ROOT}/src/lut_quantize_values_i32.c"
"${ROOT}/src/mod_lerp_u32.c"
"${ROOT}/src/nearest_power_ratio_u32.c"
"${ROOT}/src/newton_interp2_q.c"
"${ROOT}/src/newton_interp3_q.c"
"${ROOT}/src/newton_step_q.c"
"${ROOT}/src/overlap_coefficient_bits_q.c"
"${ROOT}/src/p2_quantile_step_i32.c"
"${ROOT}/src/poisson_pmf_small_q.c"
"${ROOT}/src/poly_derivative_eval_q.c"
"${ROOT}/src/poly_eval2_q.c"
"${ROOT}/src/poly_eval3_q.c"
"${ROOT}/src/poly_eval4_q.c"
"${ROOT}/src/poly_horner_q.c"
"${ROOT}/src/q_cbrt_q16.c"
"${ROOT}/src/q_centered_map.c"
"${ROOT}/src/q_convert_sat.c"
"${ROOT}/src/q_db_from_ratio_q16.c"
"${ROOT}/src/q_decimal_error.c"
"${ROOT}/src/q_decimal_places.c"
"${ROOT}/src/q_erf_approx_q16.c"
"${ROOT}/src/q_expm1_q16.c"
"${ROOT}/src/q_gaussian_q16.c"
"${ROOT}/src/q_hard_sigmoid_q16.c"
"${ROOT}/src/q_headroom_i32.c"
"${ROOT}/src/q_hypot2.c"
"${ROOT}/src/q_inv_sigmoid_q0_16.c"
"${ROOT}/src/q_log1p_q16.c"
"${ROOT}/src/q_lorentzian_q16.c"
"${ROOT}/src/q_norm_linf_i32.c"
"${ROOT}/src/q_percent_to_ratio.c"
"${ROOT}/src/q_permille_to_ratio.c"
"${ROOT}/src/q_ppm_to_ratio.c"
"${ROOT}/src/q_ratio_from_db_q16.c"
"${ROOT}/src/q_ratio_to_ppm.c"
"${ROOT}/src/q_shift_sat_i32.c"
"${ROOT}/src/q_signed_unit_map.c"
"${ROOT}/src/q_softplus_q16.c"
"${ROOT}/src/q_unit_interval_map.c"
"${ROOT}/src/q64_reciprocal.c"
"${ROOT}/src/q64_sqrt.c"
"${ROOT}/src/quadrature_nco_q.c"
"${ROOT}/src/quantize_log2_u32.c"
"${ROOT}/src/quantize_pow2_u32.c"
"${ROOT}/src/quantize_unsigned_u32.c"
"${ROOT}/src/queue_age_max_u32.c"
"${ROOT}/src/queue_headroom_u32.c"
"${ROOT}/src/quota_remaining_u32.c"
"${ROOT}/src/range_center_i32.c"
"${ROOT}/src/range_expand_i32.c"
"${ROOT}/src/ratio_from_q.c"
"${ROOT}/src/ratio_to_q.c"
"${ROOT}/src/rational_eval_q.c"
"${ROOT}/src/required_accel_q.c"
"${ROOT}/src/required_velocity_q.c"
"${ROOT}/src/residual_tolerance_q.c"
"${ROOT}/src/resistive_temp_comp_q.c"
"${ROOT}/src/rf_noise_floor_q.c"
"${ROOT}/src/rf_path_loss_fspl_q.c"
"${ROOT}/src/ring_epoch_expand_u32.c"
"${ROOT}/src/root_bisect_step_q.c"
"${ROOT}/src/root_endpoint_choose_q.c"
"${ROOT}/src/root_interval_width_q.c"
"${ROOT}/src/root_newton_bounded_q.c"
"${ROOT}/src/root_secant_bounded_q.c"
"${ROOT}/src/root_shaper_q16.c"
"${ROOT}/src/runtime_active_ratio_q.c"
"${ROOT}/src/s_curve_map_q16.c"
"${ROOT}/src/saturating_cast_i64_i32.c"
"${ROOT}/src/scalar_innovation_score_q.c"
"${ROOT}/src/scalar_kalman_gain_q.c"
"${ROOT}/src/scalar_outlier_gate_q.c"
"${ROOT}/src/scalar_update_q.c"
"${ROOT}/src/secant_step_q.c"
"${ROOT}/src/sine_lut_interp_q.c"
"${ROOT}/src/softclip_q.c"
"${ROOT}/src/surprisal_q.c"
"${ROOT}/src/tau_from_decay_q.c"
"${ROOT}/src/tick24_expand_u32.c"
"${ROOT}/src/tick8_expand_u32.c"
"${ROOT}/src/touch_calibrate3_q.c"
"${ROOT}/src/touch_velocity_q.c"
"${ROOT}/src/trajectory_trapezoid_step_q.c"
"${ROOT}/src/ultimate_gain_q.c"
"${ROOT}/src/weight_normalize_q.c"
"${ROOT}/src/write_amplification_q.c"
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
set_source_files_properties("${ROOT}/tests/aabb3_expand_i32_test_c.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_0")
set_source_files_properties("${ROOT}/tests/approx_metrics_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_1")
set_source_files_properties("${ROOT}/tests/bezier_eval2_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_2;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/bezier_eval3_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_3;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/bit_autocorr1_q_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_4")
set_source_files_properties("${ROOT}/tests/bit_autocorr2_q_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_5")
set_source_files_properties("${ROOT}/tests/bit_autocorrelation_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_6")
set_source_files_properties("${ROOT}/tests/cap_from_charge_time_q_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_7")
set_source_files_properties("${ROOT}/tests/cap_proximity_score_q_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_8")
set_source_files_properties("${ROOT}/tests/charge_balance_need_q_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_9")
set_source_files_properties("${ROOT}/tests/chebyshev_eval_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_10;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/compress_savings_q_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_11")
set_source_files_properties("${ROOT}/tests/constant_accel_predict_q_api_boundaries.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_12")
set_source_files_properties("${ROOT}/tests/cpx_add_q_test_cpx_add.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_13")
set_source_files_properties("${ROOT}/tests/cpx_clamp_mag_q_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_14")
set_source_files_properties("${ROOT}/tests/cpx_conj_q_test_cpx_conj.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_15")
set_source_files_properties("${ROOT}/tests/cpx_mag2_q_test_cpx_mag2.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_16")
set_source_files_properties("${ROOT}/tests/cpx_mag_q_test_mag.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_17")
set_source_files_properties("${ROOT}/tests/cpx_mul_q_test_cpx_mul.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_18")
set_source_files_properties("${ROOT}/tests/cpx_normalize_q_test_quat_embedding.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_19")
set_source_files_properties("${ROOT}/tests/cpx_peak_power_q_test_peak.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_20")
set_source_files_properties("${ROOT}/tests/cpx_recip_q_test_div_composition.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_21")
set_source_files_properties("${ROOT}/tests/cpx_rms_q_test_rms.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_22")
set_source_files_properties("${ROOT}/tests/cpx_rotate_q_test_rotate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_23")
set_source_files_properties("${ROOT}/tests/cpx_sub_q_test_cpx_sub.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_24")
set_source_files_properties("${ROOT}/tests/cpx_symbol_slicer_q_test_slicer.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_25")
set_source_files_properties("${ROOT}/tests/cubic_hermite_monotone_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_26;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/decimal_is_power10_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_27")
set_source_files_properties("${ROOT}/tests/decimal_next_power10_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_28")
set_source_files_properties("${ROOT}/tests/decimal_prev_power10_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_29")
set_source_files_properties("${ROOT}/tests/direct_coverage_gaps.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_30")
set_source_files_properties("${ROOT}/tests/error_feedback_quantize_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_31")
set_source_files_properties("${ROOT}/tests/eth_serialization_delay_q_test_rm_eth_serialization_delay_q.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_32")
set_source_files_properties("${ROOT}/tests/extended_api_coverage.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_33")
set_source_files_properties("${ROOT}/tests/frame_efficiency_q_test_frame_efficiency_composition.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_34")
set_source_files_properties("${ROOT}/tests/gate_counter_hz_q_test_gate_counter_hz_q.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_35")
set_source_files_properties("${ROOT}/tests/geometric_cdf_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_36;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/geometric_pmf_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_37;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/goodput_q_test_goodput.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_38")
set_source_files_properties("${ROOT}/tests/halflife_from_decay_q_test_halflife.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_39")
set_source_files_properties("${ROOT}/tests/harvest_storage_margin_reference.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_40")
set_source_files_properties("${ROOT}/tests/interp_extrapolate_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_41;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/kalman2_cov_update_reference.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_42")
set_source_files_properties("${ROOT}/tests/kalman2_update_vel_q_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_43")
set_source_files_properties("${ROOT}/tests/lagrange2_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_44;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/lagrange3_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_45;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/linear_interp_ratio_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_46")
set_source_files_properties("${ROOT}/tests/mod_lerp_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_47")
set_source_files_properties("${ROOT}/tests/nearest_power_ratio_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_48")
set_source_files_properties("${ROOT}/tests/newton_interp2_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_49;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/newton_interp3_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_50;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/newton_step_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_51;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/poisson_pmf_small_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_52")
set_source_files_properties("${ROOT}/tests/poly_derivative_eval_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_53;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/poly_eval2_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_54;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/poly_eval3_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_55;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/poly_eval4_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_56;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/poly_horner_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_57;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q64_reciprocal_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_58")
set_source_files_properties("${ROOT}/tests/q64_sqrt_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_59")
set_source_files_properties("${ROOT}/tests/quadrature_nco_q_test_quadrature_nco.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_60")
set_source_files_properties("${ROOT}/tests/quantiva_sine_lut_interp_q_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_61")
set_source_files_properties("${ROOT}/tests/quantize_log2_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_62")
set_source_files_properties("${ROOT}/tests/quantize_pow2_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_63")
set_source_files_properties("${ROOT}/tests/quantize_unsigned_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_64")
set_source_files_properties("${ROOT}/tests/queue_age_max_u32_test_age.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_65")
set_source_files_properties("${ROOT}/tests/queue_headroom_u32_test_headroom.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_66")
set_source_files_properties("${ROOT}/tests/quota_remaining_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_67")
set_source_files_properties("${ROOT}/tests/q_cbrt_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_68;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_clamp_unit_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_69")
set_source_files_properties("${ROOT}/tests/q_convert_sat_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_70")
set_source_files_properties("${ROOT}/tests/q_db_from_ratio_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_71;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_decimal_places_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_72")
set_source_files_properties("${ROOT}/tests/q_decimal_places_test_invalid.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_73")
set_source_files_properties("${ROOT}/tests/q_erf_approx_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_74;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_expm1_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_75;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_gaussian_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_76;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_hard_sigmoid_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_77")
set_source_files_properties("${ROOT}/tests/q_hypot2_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_78")
set_source_files_properties("${ROOT}/tests/q_inv_sigmoid_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_79;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_leaky_relu_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_80")
set_source_files_properties("${ROOT}/tests/q_log1p_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_81;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_lorentzian_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_82;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_percent_to_ratio_test_rm_q_percent_to_ratio.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_83")
set_source_files_properties("${ROOT}/tests/q_permille_to_ratio_test_rm_q_permille_to_ratio.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_84")
set_source_files_properties("${ROOT}/tests/q_ratio_from_db_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_85;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/q_softplus_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_86;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/range_expand_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_87")
set_source_files_properties("${ROOT}/tests/rational_eval_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_88;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/ratio_conversion_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_89")
set_source_files_properties("${ROOT}/tests/ratio_from_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_90")
set_source_files_properties("${ROOT}/tests/ratio_to_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_91")
set_source_files_properties("${ROOT}/tests/required_accel_q_api_boundaries.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_92")
set_source_files_properties("${ROOT}/tests/required_velocity_q_api_boundaries.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_93")
set_source_files_properties("${ROOT}/tests/residual_tolerance_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_94;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/resistive_temp_comp_q_test_vectors.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_95")
set_source_files_properties("${ROOT}/tests/rf_noise_floor_q_contract.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_96")
set_source_files_properties("${ROOT}/tests/rf_path_loss_fspl_q_contract.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_97")
set_source_files_properties("${ROOT}/tests/root_bisect_step_q_test_bisect_step.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_98")
set_source_files_properties("${ROOT}/tests/root_endpoint_choose_q_test_rm_root_endpoint_choose_q.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_99")
set_source_files_properties("${ROOT}/tests/root_interval_width_q_test_rm_root_interval_width_q.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_100")
set_source_files_properties("${ROOT}/tests/root_newton_bounded_q_test_rm_root_newton_bounded_q.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_101")
set_source_files_properties("${ROOT}/tests/root_secant_bounded_q_test_rm_root_secant_bounded_q.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_102")
set_source_files_properties("${ROOT}/tests/runtime_active_ratio_q_test_invalid.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_103")
set_source_files_properties("${ROOT}/tests/scalar_innovation_score_q_test_score_c.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_104")
set_source_files_properties("${ROOT}/tests/scalar_kalman_gain_q_test_kalman_gain.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_105")
set_source_files_properties("${ROOT}/tests/scalar_outlier_gate_q_test_gate_c.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_106")
set_source_files_properties("${ROOT}/tests/scalar_update_q_test_scalar_update.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_107")
set_source_files_properties("${ROOT}/tests/secant_step_q_test_candidate.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_108;QUANTIVA_EMBEDDED_TEST")
set_source_files_properties("${ROOT}/tests/sensor_metric_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_109")
set_source_files_properties("${ROOT}/tests/surprisal_q_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_110")
set_source_files_properties("${ROOT}/tests/tau_from_decay_q_test_tau_inverse.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_111")
set_source_files_properties("${ROOT}/tests/tick24_expand_u32_test_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_112")
set_source_files_properties("${ROOT}/tests/tick8_expand_u32_test_differential.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_113")
set_source_files_properties("${ROOT}/tests/touch_calibrate3_q_test_implementation.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_114")
set_source_files_properties("${ROOT}/tests/touch_velocity_q_test_implementation.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_115")
set_source_files_properties("${ROOT}/tests/trajectory_trapezoid_step_q_api.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_116")
set_source_files_properties("${ROOT}/tests/ultimate_gain_q_test_ultimate_gain.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_117")
set_source_files_properties("${ROOT}/tests/weight_normalize_q_experiment.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_118")
set_source_files_properties("${ROOT}/tests/write_amplification_q_test_write_amplification_q.c" PROPERTIES COMPILE_DEFINITIONS "main=hw_test_119")
