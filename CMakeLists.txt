cmake_minimum_required(VERSION 3.20)
project(Quantiva VERSION 0.2.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(QUANTIVA_BUILD_TESTS "Build Quantiva unit and oracle tests" OFF)
option(QUANTIVA_BUILD_ARCHIVED_TESTS "Build preserved module oracle tests" ON)
option(QUANTIVA_STRICT_WARNINGS "Enable strict warnings on Quantiva targets" ON)
option(QUANTIVA_BUILD_EXAMPLES "Build Quantiva examples" OFF)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(QUANTIVA_SOURCES
    src/aabb3_expand_i32.c
    src/altitude_pressure_hint_q.c
    src/approx_convexity_check_q.c
    src/approx_max_error_q.c
    src/approx_merge_error_q.c
    src/approx_relative_error_q.c
    src/approx_rms_error_q.c
    src/bezier_eval2_q.c
    src/bezier_eval3_q.c
    src/bit_autocorr1_q.c
    src/bit_autocorr2_q.c
    src/cap_from_charge_time_q.c
    src/cap_proximity_score_q.c
    src/compress_savings_q.c
    src/constant_accel_predict_q.c
    src/control_output_clamp_i32.c
    src/cpx_add_q.c
    src/cpx_clamp_mag_q.c
    src/cpx_conj_q.c
    src/cpx_correlate2_q.c
    src/cpx_div_q.c
    src/cpx_dot_q.c
    src/cpx_mag_q.c
    src/cpx_mag2_q.c
    src/cpx_mul_q.c
    src/cpx_normalize_q.c
    src/cpx_peak_power_q.c
    src/cpx_power_q.c
    src/cpx_recip_q.c
    src/cpx_rms_q.c
    src/cpx_rotate_q.c
    src/cpx_sub_q.c
    src/cpx_symbol_slicer_q.c
    src/cubic_hermite_monotone_q.c
    src/decimal_is_power10_u32.c
    src/decimal_next_power10_u32.c
    src/decimal_prev_power10_u32.c
    src/dewpoint_hint_q.c
    src/dice_bits_q_experiment.c
    src/error_feedback_quantize_i32.c
    src/eth_serialization_delay_q.c
    src/experiment_harvest_storage_margin_uJ.c
    src/experiment_quadrature_nco_q.c
    src/frame_efficiency_q_experiment.c
    src/frugal_quantile_step_i32.c
    src/gate_counter_hz_q.c
    src/geometric_cdf_q.c
    src/geometric_pmf_q.c
    src/goodput_q.c
    src/halflife_from_decay_q.c
    src/heat_index_hint_q.c
    src/charge_balance_need_q.c
    src/chebyshev_eval_q.c
    src/interp_extrapolate_q.c
    src/jaccard_bits_q_experiment.c
    src/kalman2_cov_update_q.c
    src/kalman2_gain_vel_q.c
    src/kalman2_update_vel_q.c
    src/lagrange2_q.c
    src/lagrange3_q.c
    src/linear_interp_ratio_i32.c
    src/lut_compression_ratio_q.c
    src/lut_quantize_values_i32.c
    src/mod_lerp_u32.c
    src/nearest_power_ratio_u32.c
    src/newton_interp2_q.c
    src/newton_interp3_q.c
    src/newton_step_q.c
    src/overlap_coefficient_bits_q_experiment.c
    src/p2_quantile_step_i32.c
    src/poisson_pmf_small_q.c
    src/poly_derivative_eval_q.c
    src/poly_eval2_q.c
    src/poly_eval3_q.c
    src/poly_eval4_q.c
    src/poly_horner_q.c
    src/q_cbrt_q16.c
    src/q_centered_map_experiment.c
    src/q_convert_sat.c
    src/q_db_from_ratio_q16.c
    src/q_decimal_error.c
    src/q_decimal_places.c
    src/q_erf_approx_q16.c
    src/q_expm1_q16.c
    src/q_gaussian_q16.c
    src/q_hard_sigmoid_q16.c
    src/q_headroom_i32_experiment.c
    src/q_hypot2.c
    src/q_inv_sigmoid_q0_16.c
    src/q_log1p_q16.c
    src/q_lorentzian_q16.c
    src/q_norm_linf_i32_experiment.c
    src/q_percent_to_ratio.c
    src/q_permille_to_ratio.c
    src/q_ppm_to_ratio.c
    src/q_ratio_from_db_q16.c
    src/q_ratio_to_ppm.c
    src/q_shift_sat_i32_experiment.c
    src/q_signed_unit_map_experiment.c
    src/q_softplus_q16.c
    src/q_unit_interval_map_experiment.c
    src/q64_reciprocal.c
    src/q64_sqrt.c
    src/quantize_log2_u32.c
    src/quantize_pow2_u32.c
    src/quantize_unsigned_u32.c
    src/queue_age_max_u32.c
    src/queue_headroom_u32.c
    src/quota_remaining_u32.c
    src/range_center_i32.c
    src/range_expand_i32.c
    src/ratio_from_q.c
    src/ratio_to_q.c
    src/rational_eval_q.c
    src/required_accel_q.c
    src/required_velocity_q.c
    src/residual_tolerance_q.c
    src/resistive_temp_comp_q.c
    src/rf_noise_floor_q.c
    src/rf_path_loss_fspl_q.c
    src/ring_epoch_expand_u32.c
    src/root_bisect_step_q.c
    src/root_endpoint_choose_q.c
    src/root_interval_width_q.c
    src/root_newton_bounded_q.c
    src/root_secant_bounded_q.c
    src/root_shaper_q16_experiment.c
    src/runtime_active_ratio_q.c
    src/s_curve_map_q16_experiment.c
    src/saturating_cast_i64_i32.c
    src/scalar_innovation_score_q.c
    src/scalar_kalman_gain_q.c
    src/scalar_outlier_gate_q.c
    src/scalar_update_q.c
    src/secant_step_q.c
    src/sine_lut_interp_q.c
    src/softclip_q_experiment.c
    src/surprisal_q.c
    src/surprisal_q_experiment.c
    src/tau_from_decay_q.c
    src/tick24_expand_u32.c
    src/tick8_expand_u32.c
    src/touch_calibrate3_q.c
    src/touch_velocity_q.c
    src/trajectory_trapezoid_step_q.c
    src/ultimate_gain_q.c
    src/weight_normalize_q.c
    src/write_amplification_q.c
)

add_library(quantiva STATIC ${QUANTIVA_SOURCES})
add_library(Quantiva::Quantiva ALIAS quantiva)
set_target_properties(quantiva PROPERTIES EXPORT_NAME Quantiva)
target_compile_features(quantiva PUBLIC c_std_99)
target_include_directories(quantiva PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

if(QUANTIVA_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(quantiva PRIVATE /W4 /WX)
  else()
    target_compile_options(quantiva PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

install(TARGETS quantiva EXPORT QuantivaTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/quantiva DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT QuantivaTargets FILE QuantivaTargets.cmake NAMESPACE Quantiva::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Quantiva)
configure_package_config_file(cmake/QuantivaConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/QuantivaConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Quantiva)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/QuantivaConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/QuantivaConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/QuantivaConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Quantiva)

if(QUANTIVA_BUILD_EXAMPLES)
  add_executable(quantiva_quick_start examples/quick_start.c)
  target_link_libraries(quantiva_quick_start PRIVATE Quantiva::Quantiva)
  target_compile_features(quantiva_quick_start PRIVATE c_std_99)
  if(QUANTIVA_STRICT_WARNINGS)
    if(MSVC)
      target_compile_options(quantiva_quick_start PRIVATE /W4 /WX)
    else()
      target_compile_options(quantiva_quick_start PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
  endif()
endif()

if(QUANTIVA_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  file(GLOB QUANTIVA_PUBLIC_HEADERS CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/include/quantiva/*.h")
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "")
  foreach(header IN LISTS QUANTIVA_PUBLIC_HEADERS)
    get_filename_component(header_name "${header}" NAME)
    get_filename_component(stem "${header}" NAME_WE)
    set(header_source "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${stem}.c")
    file(WRITE "${header_source}"
         "#include <quantiva/${header_name}>\nint main(void) { return 0; }\n")
    set(header_target "quantiva_header_${stem}")
    add_executable(${header_target} "${header_source}")
    target_link_libraries(${header_target} PRIVATE Quantiva::Quantiva)
    target_compile_features(${header_target} PRIVATE c_std_99)
    add_test(NAME "Quantiva_header_${stem}" COMMAND ${header_target})
    file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp"
         "#include <quantiva/${header_name}>\n")
  endforeach()
  file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp"
       "int main() { return 0; }\n")
  add_executable(quantiva_all_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp")
  target_link_libraries(quantiva_all_headers_cpp PRIVATE Quantiva::Quantiva)
  if(QUANTIVA_STRICT_WARNINGS)
    if(MSVC)
      target_compile_options(quantiva_all_headers_cpp PRIVATE /W4 /WX)
    else()
      target_compile_options(quantiva_all_headers_cpp PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
  endif()
  add_test(NAME Quantiva_all_headers_cpp COMMAND quantiva_all_headers_cpp)

  include(CheckCSourceCompiles)
  check_c_source_compiles("int main(void) { __extension__ typedef unsigned __int128 q_uint128; return (int)(q_uint128)1; }" QUANTIVA_HAVE_INT128)
  file(GLOB QUANTIVA_TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  foreach(test_source IN LISTS QUANTIVA_TEST_SOURCES)
    file(READ "${test_source}" test_contents)
    if(NOT QUANTIVA_HAVE_INT128 AND test_contents MATCHES "__int128|uint128_t")
      message(STATUS "Skipping optional wide integer oracle: ${test_source}")
      continue()
    endif()
    get_filename_component(stem "${test_source}" NAME_WE)
    string(SHA1 test_hash "${test_source}")
    string(SUBSTRING "${test_hash}" 0 12 test_id)
    set(test_target "quantiva_test_${test_id}")
    add_executable(${test_target} "${test_source}")
    target_link_libraries(${test_target} PRIVATE Quantiva::Quantiva)
    if(UNIX)
      target_link_libraries(${test_target} PRIVATE m)
    endif()
    target_compile_features(${test_target} PRIVATE c_std_99)
    if(QUANTIVA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options(${test_target} PRIVATE /W4 /WX /UNDEBUG)
        target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
      else()
        target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
      endif()
    endif()
    add_test(NAME "Quantiva_${stem}_${test_id}" COMMAND ${test_target})
  endforeach()

  if(QUANTIVA_BUILD_ARCHIVED_TESTS)
    set(QUANTIVA_API_DEFINITIONS
      RM_ROOT_BISECT_CONTINUE=QUANTIVA_ROOT_BISECT_CONTINUE
      RM_ROOT_BISECT_GRID_EXHAUSTED=QUANTIVA_ROOT_BISECT_GRID_EXHAUSTED
      RM_ROOT_BISECT_ROOT_FOUND=QUANTIVA_ROOT_BISECT_ROOT_FOUND
      RM_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED=QUANTIVA_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED
      RM_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK=QUANTIVA_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK
      RM_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT=QUANTIVA_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT
      RM_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND=QUANTIVA_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND
      RM_ROOT_SECANT_BOUNDED_Q_GRID_EXHAUSTED=QUANTIVA_ROOT_SECANT_BOUNDED_Q_GRID_EXHAUSTED
      RM_ROOT_SECANT_BOUNDED_Q_MIDPOINT_FALLBACK=QUANTIVA_ROOT_SECANT_BOUNDED_Q_MIDPOINT_FALLBACK
      RM_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI=QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI
      RM_ROOT_SECANT_BOUNDED_Q_ROOT_AT_LO=QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_LO
      RM_ROOT_SECANT_BOUNDED_Q_SECANT_POINT=QUANTIVA_ROOT_SECANT_BOUNDED_Q_SECANT_POINT
      pc_aabb3_expand_i32=quantiva_aabb3_expand_i32
      pc_altitude_pressure_hint_q=quantiva_altitude_pressure_hint_q
      pc_approx_convexity_check_q=quantiva_approx_convexity_check_q
      pc_approx_max_error_q=quantiva_approx_max_error_q
      pc_approx_merge_error_q=quantiva_approx_merge_error_q
      pc_approx_merge_error_q_result=quantiva_approx_merge_error_q_result
      pc_approx_relative_error_q=quantiva_approx_relative_error_q
      pc_approx_relative_error_q_result=quantiva_approx_relative_error_q_result
      pc_approx_rms_error_q=quantiva_approx_rms_error_q
      pc_bezier_eval2_q=quantiva_bezier_eval2_q
      pc_bezier_eval3_q=quantiva_bezier_eval3_q
      pc_bit_autocorr1_q=quantiva_bit_autocorr1_q
      pc_bit_autocorr2_q=quantiva_bit_autocorr2_q
      pc_cap_from_charge_time_q=quantiva_cap_from_charge_time_q
      pc_cap_proximity_score_q=quantiva_cap_proximity_score_q
      pc_charge_balance_need_q=quantiva_charge_balance_need_q
      pc_chebyshev_eval_q=quantiva_chebyshev_eval_q
      pc_compress_savings_q=quantiva_compress_savings_q
      pc_constant_accel_predict_q=quantiva_constant_accel_predict_q
      pc_control_output_clamp_i32=quantiva_control_output_clamp_i32
      pc_cpx_add_q=quantiva_cpx_add_q
      pc_cpx_clamp_mag_q=quantiva_cpx_clamp_mag_q
      pc_cpx_conj_q=quantiva_cpx_conj_q
      pc_cpx_correlate2_q=quantiva_cpx_correlate2_q
      pc_cpx_div_q=quantiva_cpx_div_q
      pc_cpx_dot_q=quantiva_cpx_dot_q
      pc_cpx_mag2_q=quantiva_cpx_mag2_q
      pc_cpx_mag_q=quantiva_cpx_mag_q
      pc_cpx_mul_q=quantiva_cpx_mul_q
      pc_cpx_normalize_q=quantiva_cpx_normalize_q
      pc_cpx_peak_power_q=quantiva_cpx_peak_power_q
      pc_cpx_power_q=quantiva_cpx_power_q
      pc_cpx_recip_q=quantiva_cpx_recip_q
      pc_cpx_rms_q=quantiva_cpx_rms_q
      pc_cpx_rotate_q=quantiva_cpx_rotate_q
      pc_cpx_sub_q=quantiva_cpx_sub_q
      pc_cpx_symbol_slicer_q=quantiva_cpx_symbol_slicer_q
      pc_ctz_u64=quantiva_test_ctz_u64
      pc_cubic_hermite_monotone_q=quantiva_cubic_hermite_monotone_q
      pc_decimal_error=quantiva_decimal_error
      pc_decimal_is_power10_u32=quantiva_decimal_is_power10_u32
      pc_decimal_next_power10_u32=quantiva_decimal_next_power10_u32
      pc_decimal_prev_power10_u32=quantiva_decimal_prev_power10_u32
      pc_dewpoint_hint_q=quantiva_dewpoint_hint_q
      pc_dice_bits_q_experiment=quantiva_dice_bits_q_experiment
      pc_error_feedback_quantize_i32=quantiva_error_feedback_quantize_i32
      pc_eth_serialization_delay_q=quantiva_eth_serialization_delay_q
      pc_experiment_harvest_storage_margin_uJ=quantiva_experiment_harvest_storage_margin_uJ
      pc_experiment_quadrature_nco_q=quantiva_experiment_quadrature_nco_q
      pc_frame_efficiency_q_experiment=quantiva_frame_efficiency_q_experiment
      pc_frugal_quantile_i32_experiment_init=quantiva_frugal_quantile_i32_experiment_init
      pc_frugal_quantile_i32_experiment_state=quantiva_frugal_quantile_i32_experiment_state
      pc_frugal_quantile_i32_experiment_step=quantiva_frugal_quantile_i32_experiment_step
      pc_gate_counter_hz_q=quantiva_gate_counter_hz_q
      pc_geometric_cdf_q=quantiva_geometric_cdf_q
      pc_geometric_pmf_q=quantiva_geometric_pmf_q
      pc_goodput_q=quantiva_goodput_q
      pc_halflife_from_decay_q=quantiva_halflife_from_decay_q
      pc_heat_index_hint_q=quantiva_heat_index_hint_q
      pc_interp_extrapolate_q=quantiva_interp_extrapolate_q
      pc_jaccard_bits_q_experiment=quantiva_jaccard_bits_q_experiment
      pc_kalman2_cov_q=quantiva_kalman2_cov_q
      pc_kalman2_cov_update_q=quantiva_kalman2_cov_update_q
      pc_kalman2_gain_vel_q=quantiva_kalman2_gain_vel_q
      pc_kalman2_update_vel_q=quantiva_kalman2_update_vel_q
      pc_lagrange2_q=quantiva_lagrange2_q
      pc_lagrange3_q=quantiva_lagrange3_q
      pc_linear_interp_ratio_i32=quantiva_linear_interp_ratio_i32
      pc_lut_compression_ratio_q=quantiva_lut_compression_ratio_q
      pc_lut_quantize_values_i32=quantiva_lut_quantize_values_i32
      pc_mod_lerp_u32=quantiva_mod_lerp_u32
      pc_nearest_power_ratio_u32=quantiva_nearest_power_ratio_u32
      pc_newton_interp2_q=quantiva_newton_interp2_q
      pc_newton_interp3_q=quantiva_newton_interp3_q
      pc_newton_step_q=quantiva_newton_step_q
      pc_overlap_coefficient_bits_q_experiment=quantiva_overlap_coefficient_bits_q_experiment
      pc_p2_quantile_i32_experiment_estimate=quantiva_p2_quantile_i32_experiment_estimate
      pc_p2_quantile_i32_experiment_init=quantiva_p2_quantile_i32_experiment_init
      pc_p2_quantile_i32_experiment_state=quantiva_p2_quantile_i32_experiment_state
      pc_p2_quantile_i32_experiment_step=quantiva_p2_quantile_i32_experiment_step
      pc_poisson_pmf_small_q=quantiva_poisson_pmf_small_q
      pc_poly_derivative_eval_q=quantiva_poly_derivative_eval_q
      pc_poly_eval2_q=quantiva_poly_eval2_q
      pc_poly_eval3_q=quantiva_poly_eval3_q
      pc_poly_eval4_q=quantiva_poly_eval4_q
      pc_poly_horner_q=quantiva_poly_horner_q
      pc_q64_reciprocal=quantiva_q64_reciprocal
      pc_q64_sqrt=quantiva_q64_sqrt
      pc_q_cbrt_q16=quantiva_q_cbrt_q16
      pc_q_centered_map_experiment=quantiva_q_centered_map_experiment
      pc_q_convert_sat=quantiva_q_convert_sat
      pc_q_db_from_ratio_q16=quantiva_q_db_from_ratio_q16
      pc_q_decimal_error=quantiva_q_decimal_error
      pc_q_decimal_places=quantiva_q_decimal_places
      pc_q_div_round_even=quantiva_test_q_div_round_even
      pc_q_erf_approx_q16=quantiva_q_erf_approx_q16
      pc_q_expm1_q16=quantiva_q_expm1_q16
      pc_q_gaussian_q16=quantiva_q_gaussian_q16
      pc_q_hard_sigmoid_q16=quantiva_q_hard_sigmoid_q16
      pc_q_headroom_i32_experiment=quantiva_q_headroom_i32_experiment
      pc_q_hypot2=quantiva_q_hypot2
      pc_q_inv_sigmoid_q0_16=quantiva_q_inv_sigmoid_q0_16
      pc_q_log1p_q16=quantiva_q_log1p_q16
      pc_q_lorentzian_q16=quantiva_q_lorentzian_q16
      pc_q_norm_linf_i32_experiment=quantiva_q_norm_linf_i32_experiment
      pc_q_percent_to_ratio=quantiva_q_percent_to_ratio
      pc_q_permille_to_ratio=quantiva_q_permille_to_ratio
      pc_q_ppm_to_ratio=quantiva_q_ppm_to_ratio
      pc_q_ratio_from_db_q16=quantiva_q_ratio_from_db_q16
      pc_q_ratio_to_ppm=quantiva_q_ratio_to_ppm
      pc_q_shift_sat_i32_experiment=quantiva_q_shift_sat_i32_experiment
      pc_q_signed_unit_map_experiment=quantiva_q_signed_unit_map_experiment
      pc_q_softplus_q16=quantiva_q_softplus_q16
      pc_q_unit_interval_map_experiment=quantiva_q_unit_interval_map_experiment
      pc_quantize_log2_u32=quantiva_quantize_log2_u32
      pc_quantize_pow2_u32=quantiva_quantize_pow2_u32
      pc_quantize_unsigned_u32=quantiva_quantize_unsigned_u32
      pc_queue_age_max_u32=quantiva_queue_age_max_u32
      pc_queue_headroom_u32=quantiva_queue_headroom_u32
      pc_quota_remaining_u32=quantiva_quota_remaining_u32
      pc_range_center_i32=quantiva_range_center_i32
      pc_range_expand_i32=quantiva_range_expand_i32
      pc_ratio_from_q=quantiva_ratio_from_q
      pc_ratio_to_q=quantiva_ratio_to_q
      pc_rational_eval_q=quantiva_rational_eval_q
      pc_required_accel_q=quantiva_required_accel_q
      pc_required_velocity_q=quantiva_required_velocity_q
      pc_residual_tolerance_q=quantiva_residual_tolerance_q
      pc_resistive_temp_comp_q=quantiva_resistive_temp_comp_q
      pc_rf_noise_floor_q=quantiva_rf_noise_floor_q
      pc_rf_path_loss_fspl_q=quantiva_rf_path_loss_fspl_q
      pc_ring_epoch_expand_u32=quantiva_ring_epoch_expand_u32
      pc_root_bisect_state_q=quantiva_root_bisect_state_q
      pc_root_bisect_status_q=quantiva_root_bisect_status_q
      pc_root_bisect_step_q=quantiva_root_bisect_step_q
      pc_root_endpoint_choose_q=quantiva_root_endpoint_choose_q
      pc_root_interval_width_q=quantiva_root_interval_width_q
      pc_root_newton_bounded_q=quantiva_root_newton_bounded_q
      pc_root_newton_bounded_q_status=quantiva_root_newton_bounded_q_status
      pc_root_secant_bounded_q=quantiva_root_secant_bounded_q
      pc_root_secant_bounded_q_status=quantiva_root_secant_bounded_q_status
      pc_root_shaper_q16_experiment=quantiva_root_shaper_q16_experiment
      pc_runtime_active_ratio_q=quantiva_runtime_active_ratio_q
      pc_s_curve_map_q16_experiment=quantiva_s_curve_map_q16_experiment
      pc_saturating_cast_i64_i32=quantiva_saturating_cast_i64_i32
      pc_scalar_innovation_score_q=quantiva_scalar_innovation_score_q
      pc_scalar_kalman_gain_q=quantiva_scalar_kalman_gain_q
      pc_scalar_outlier_gate_q=quantiva_scalar_outlier_gate_q
      pc_scalar_update_q=quantiva_scalar_update_q
      pc_secant_step_q=quantiva_secant_step_q
      pc_sine_lut_interp_q=quantiva_sine_lut_interp_q
      pc_softclip_q_experiment=quantiva_softclip_q_experiment
      pc_surprisal_q=quantiva_surprisal_q
      pc_surprisal_q_experiment=quantiva_surprisal_q_experiment
      pc_tau_from_decay_q=quantiva_tau_from_decay_q
      pc_tick24_expand_u32=quantiva_tick24_expand_u32
      pc_tick8_expand_u32=quantiva_tick8_expand_u32
      pc_touch_calibrate3_q=quantiva_touch_calibrate3_q
      pc_touch_calibration_point_q=quantiva_touch_calibration_point_q
      pc_touch_velocity_q=quantiva_touch_velocity_q
      pc_trajectory_trapezoid_step_q=quantiva_trajectory_trapezoid_step_q
      pc_ultimate_gain_q=quantiva_ultimate_gain_q
      pc_weight_normalize_q=quantiva_weight_normalize_q
      pc_write_amplification_q=quantiva_write_amplification_q
    )
    file(GLOB_RECURSE QUANTIVA_ARCHIVED_TESTS CONFIGURE_DEPENDS
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/tests/*.c")
    foreach(test_source IN LISTS QUANTIVA_ARCHIVED_TESTS)
      file(READ "${test_source}" archived_test_contents)
      if(NOT archived_test_contents MATCHES "main[ \t]*[(]")
        file(RELATIVE_PATH helper_rel "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules" "${test_source}")
        string(SHA1 helper_hash "${helper_rel}")
        string(SUBSTRING "${helper_hash}" 0 12 helper_id)
        add_library("quantiva_archived_helper_${helper_id}" OBJECT "${test_source}")
        target_include_directories("quantiva_archived_helper_${helper_id}" BEFORE PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_include_migration"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules")
        target_compile_features("quantiva_archived_helper_${helper_id}" PRIVATE c_std_99)
        if(MSVC)
          target_compile_options("quantiva_archived_helper_${helper_id}" PRIVATE /FI"${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h")
        else()
          target_compile_options("quantiva_archived_helper_${helper_id}" PRIVATE -include "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h")
        endif()
        continue()
      endif()
      if(NOT QUANTIVA_HAVE_INT128 AND archived_test_contents MATCHES "__int128|uint128_t")
        message(STATUS "Skipping optional archived wide integer oracle: ${test_source}")
        continue()
      endif()
      file(RELATIVE_PATH relative_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules" "${test_source}")
      string(SHA1 test_hash "${relative_test}")
      string(SUBSTRING "${test_hash}" 0 12 test_id)
      set(test_target "quantiva_archived_${test_id}")
      add_executable(${test_target} "${test_source}")
      if(relative_test MATCHES "^0591_q-leaky-relu/tests/experiment[.]c$")
        target_sources(${test_target} PRIVATE tests/oracle_support/q_mul_round_even_compat.c)
      endif()
      if(relative_test MATCHES "^0592_q-hard-sigmoid/tests/.*[.]c$")
        target_sources(${test_target} PRIVATE tests/oracle_support/q_div_round_even_compat.c)
      endif()
      if(relative_test MATCHES "^4326_q-decimal-places/tests/.*[.]c$")
        target_sources(${test_target} PRIVATE tests/oracle_support/ctz_u64_compat.c)
      endif()
      target_link_libraries(${test_target} PRIVATE Quantiva::Quantiva)
      if(UNIX)
        target_link_libraries(${test_target} PRIVATE m)
      endif()
      target_include_directories(${test_target} BEFORE PRIVATE
          "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_include_migration"
          "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules")
      target_compile_definitions(${test_target} PRIVATE ${QUANTIVA_API_DEFINITIONS})
      target_compile_features(${test_target} PRIVATE c_std_99)
      if(MSVC)
        target_compile_options(${test_target} PRIVATE /FI"${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h")
      else()
        target_compile_options(${test_target} PRIVATE -include "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h")
      endif()
      if(QUANTIVA_STRICT_WARNINGS)
        if(MSVC)
          target_compile_options(${test_target} PRIVATE /W4 /WX /UNDEBUG)
        target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
        else()
          target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
        endif()
      endif()
      if(QUANTIVA_HAVE_INT128 AND archived_test_contents MATCHES "__int128" AND NOT MSVC)
        # Optional oracle extensions are isolated from strict ISO C99 warnings.
        target_compile_options(${test_target} PRIVATE -Wno-pedantic -Wno-error=pedantic)
      endif()
      add_test(NAME "Quantiva_archived_${test_id}" COMMAND ${test_target})
    endforeach()
  endif()
endif()
