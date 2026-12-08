cmake_minimum_required(VERSION 3.20)
project(Quantiva VERSION 0.2.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(QUANTIVA_BUILD_TESTS "Build Quantiva unit and oracle tests" OFF)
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
    src/dice_bits_q.c
    src/error_feedback_quantize_i32.c
    src/eth_serialization_delay_q.c
    src/harvest_storage_margin_uJ.c
    src/quadrature_nco_q.c
    src/frame_efficiency_q.c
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
    src/jaccard_bits_q.c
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
    src/overlap_coefficient_bits_q.c
    src/p2_quantile_step_i32.c
    src/poisson_pmf_small_q.c
    src/poly_derivative_eval_q.c
    src/poly_eval2_q.c
    src/poly_eval3_q.c
    src/poly_eval4_q.c
    src/poly_horner_q.c
    src/q_cbrt_q16.c
    src/q_centered_map.c
    src/q_convert_sat.c
    src/q_db_from_ratio_q16.c
    src/q_decimal_error.c
    src/q_decimal_places.c
    src/q_erf_approx_q16.c
    src/q_expm1_q16.c
    src/q_gaussian_q16.c
    src/q_hard_sigmoid_q16.c
    src/q_headroom_i32.c
    src/q_hypot2.c
    src/q_inv_sigmoid_q0_16.c
    src/q_log1p_q16.c
    src/q_lorentzian_q16.c
    src/q_norm_linf_i32.c
    src/q_percent_to_ratio.c
    src/q_permille_to_ratio.c
    src/q_ppm_to_ratio.c
    src/q_ratio_from_db_q16.c
    src/q_ratio_to_ppm.c
    src/q_shift_sat_i32.c
    src/q_signed_unit_map.c
    src/q_softplus_q16.c
    src/q_unit_interval_map.c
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
    src/root_shaper_q16.c
    src/runtime_active_ratio_q.c
    src/s_curve_map_q16.c
    src/saturating_cast_i64_i32.c
    src/scalar_innovation_score_q.c
    src/scalar_kalman_gain_q.c
    src/scalar_outlier_gate_q.c
    src/scalar_update_q.c
    src/secant_step_q.c
    src/sine_lut_interp_q.c
    src/softclip_q.c
    src/surprisal_q.c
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

endif()
