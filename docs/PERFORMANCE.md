# Performance and memory measurements

## ESP32-S3 validation build ? 2026-12-08

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured. The validation main-task stack was configured to 24,576 bytes; this is a configuration value, not measured consumption or a proven stack bound.

No library-only timing or footprint guarantee is inferred from this validation firmware.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). The recorded profile runs applied `-finstrument-functions` to library translation units. The hardware project now exposes this as an opt-in mode (`-D HW_PROFILE_MODE=ON`); normal hardware test builds do not compile profiler hooks or skip profile-only cases. Values are observed cycles per call (mean, minimum and maximum) for calls reached by the profile test set. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The table merges the original broad profile with a targeted follow-up for the three previously unreached APIs. The follow-up invoked each missing API 64 times with deterministic representative inputs and skipped the correctness suite to keep profiling bounded. All 150 public APIs now have a traced call; full correctness tests remain in the regular hardware suite.

The uninstrumented validation link map attributes **58033 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `144` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `quantiva_aabb3_expand_i32` | 110127 | 375 | 39 | 4695 |
| `quantiva_altitude_pressure_hint_q` | 2 | 1795 | 40 | 3551 |
| `quantiva_approx_convexity_check_q` | 100005 | 78 | 39 | 1505 |
| `quantiva_approx_max_error_q` | 100005 | 159 | 45 | 1665 |
| `quantiva_approx_merge_error_q` | 100003 | 1095 | 93 | 3571 |
| `quantiva_approx_relative_error_q` | 100003 | 197 | 46 | 1674 |
| `quantiva_approx_rms_error_q` | 100003 | 1169 | 44 | 4705 |
| `quantiva_bezier_eval2_q` | 3127 | 296 | 35 | 2308 |
| `quantiva_bezier_eval3_q` | 2380 | 2605 | 1084 | 14784 |
| `quantiva_bit_autocorr1_q` | 1231084 | 705 | 433 | 2499 |
| `quantiva_bit_autocorr2_q` | 1231084 | 760 | 482 | 2747 |
| `quantiva_cap_from_charge_time_q` | 100007 | 233 | 39 | 1675 |
| `quantiva_cap_proximity_score_q` | 100007 | 114 | 41 | 1625 |
| `quantiva_charge_balance_need_q` | 2 | 448 | 46 | 851 |
| `quantiva_chebyshev_eval_q` | 1134 | 1418 | 438 | 6722 |
| `quantiva_compress_savings_q` | 100011 | 260 | 45 | 2027 |
| `quantiva_constant_accel_predict_q` | 100010 | 850 | 38 | 4480 |
| `quantiva_control_output_clamp_i32` | 1000224 | 42 | 42 | 1511 |
| `quantiva_cpx_add_q` | 1002405 | 69 | 46 | 1543 |
| `quantiva_cpx_clamp_mag_q` | 200178 | 980 | 39 | 4394 |
| `quantiva_cpx_conj_q` | 1000053 | 52 | 43 | 1488 |
| `quantiva_cpx_correlate2_q` | 64 | 6921 | 6659 | 23138 |
| `quantiva_cpx_div_q` | 2 | 7768 | 3744 | 11793 |
| `quantiva_cpx_dot_q` | 64 | 1938 | 1778 | 11813 |
| `quantiva_cpx_mag2_q` | 1000201 | 292 | 46 | 1766 |
| `quantiva_cpx_mag_q` | 1000052 | 1282 | 40 | 3272 |
| `quantiva_cpx_mul_q` | 1009609 | 988 | 42 | 3927 |
| `quantiva_cpx_normalize_q` | 100053 | 2684 | 42 | 10663 |
| `quantiva_cpx_peak_power_q` | 5 | 279 | 41 | 1180 |
| `quantiva_cpx_power_q` | 64 | 2564 | 2422 | 11458 |
| `quantiva_cpx_recip_q` | 2 | 4409 | 2503 | 6316 |
| `quantiva_cpx_rms_q` | 9 | 3649 | 43 | 10047 |
| `quantiva_cpx_rotate_q` | 100445 | 14331 | 44 | 25263 |
| `quantiva_cpx_sub_q` | 1002405 | 70 | 48 | 1544 |
| `quantiva_cpx_symbol_slicer_q` | 6 | 2166 | 43 | 8935 |
| `quantiva_cubic_hermite_monotone_q` | 11032 | 3146 | 38 | 18619 |
| `quantiva_decimal_is_power10_u32` | 1065567 | 50 | 40 | 1518 |
| `quantiva_decimal_next_power10_u32` | 1065566 | 64 | 37 | 1504 |
| `quantiva_decimal_prev_power10_u32` | 1065566 | 89 | 40 | 1527 |
| `quantiva_dewpoint_hint_q` | 1 | 13915 | 13915 | 13915 |
| `quantiva_dice_bits_q` | 100001 | 951 | 328 | 3257 |
| `quantiva_error_feedback_quantize_i32` | 7 | 490 | 49 | 2426 |
| `quantiva_eth_serialization_delay_q` | 1262407 | 262 | 40 | 1802 |
| `quantiva_frame_efficiency_q` | 1142537 | 233 | 43 | 1725 |
| `quantiva_frugal_quantile_i32_init` | 1 | 500 | 500 | 500 |
| `quantiva_frugal_quantile_i32_step` | 100001 | 57 | 55 | 1433 |
| `quantiva_gate_counter_hz_q` | 31757 | 391 | 45 | 1840 |
| `quantiva_geometric_cdf_q` | 566 | 1972 | 40 | 7301 |
| `quantiva_geometric_pmf_q` | 292 | 2001 | 41 | 13806 |
| `quantiva_goodput_q` | 8 | 479 | 46 | 2080 |
| `quantiva_halflife_from_decay_q` | 9 | 8297 | 42 | 14954 |
| `quantiva_harvest_storage_margin_uJ` | 100008 | 508 | 47 | 2658 |
| `quantiva_heat_index_hint_q` | 1 | 37519 | 37519 | 37519 |
| `quantiva_interp_extrapolate_q` | 1830 | 92 | 37 | 1869 |
| `quantiva_jaccard_bits_q` | 100001 | 492 | 268 | 2737 |
| `quantiva_kalman2_cov_update_q` | 100010 | 6601 | 44 | 25239 |
| `quantiva_kalman2_gain_vel_q` | 1 | 1801 | 1801 | 1801 |
| `quantiva_kalman2_update_vel_q` | 3 | 955 | 38 | 2267 |
| `quantiva_lagrange2_q` | 5461 | 340 | 41 | 2876 |
| `quantiva_lagrange3_q` | 11378 | 1284 | 914 | 10951 |
| `quantiva_linear_interp_ratio_i32` | 200401 | 247 | 39 | 2431 |
| `quantiva_lut_compression_ratio_q` | 2 | 841 | 46 | 1636 |
| `quantiva_lut_quantize_values_i32` | 1 | 2951 | 2951 | 2951 |
| `quantiva_mod_lerp_u32` | 7 | 105 | 36 | 473 |
| `quantiva_nearest_power_ratio_u32` | 8 | 1213 | 44 | 5337 |
| `quantiva_newton_interp2_q` | 1461 | 537 | 40 | 4302 |
| `quantiva_newton_interp3_q` | 2378 | 787 | 771 | 6956 |
| `quantiva_newton_step_q` | 1002 | 481 | 441 | 2241 |
| `quantiva_overlap_coefficient_bits_q` | 100001 | 701 | 574 | 3185 |
| `quantiva_p2_quantile_i32_estimate` | 100002 | 59 | 57 | 1435 |
| `quantiva_p2_quantile_i32_init` | 2 | 580 | 124 | 1037 |
| `quantiva_p2_quantile_i32_step` | 100005 | 3316 | 104 | 12639 |
| `quantiva_poisson_pmf_small_q` | 4389 | 20189 | 41 | 26589 |
| `quantiva_poly_derivative_eval_q` | 1701 | 1612 | 251 | 3946 |
| `quantiva_poly_eval2_q` | 3127 | 291 | 285 | 2363 |
| `quantiva_poly_eval3_q` | 2380 | 956 | 946 | 5884 |
| `quantiva_poly_eval4_q` | 3189 | 1208 | 1045 | 7866 |
| `quantiva_poly_horner_q` | 1602 | 1682 | 211 | 4021 |
| `quantiva_q64_reciprocal` | 12 | 2559 | 54 | 6679 |
| `quantiva_q64_sqrt` | 11 | 9565 | 44 | 20214 |
| `quantiva_q_cbrt_q16` | 345 | 503 | 489 | 2820 |
| `quantiva_q_centered_map` | 100001 | 141 | 57 | 1715 |
| `quantiva_q_convert_sat` | 2665763 | 277 | 44 | 3662 |
| `quantiva_q_db_from_ratio_q16` | 147 | 15711 | 43 | 23567 |
| `quantiva_q_decimal_error` | 1 | 1791 | 1791 | 1791 |
| `quantiva_q_decimal_places` | 100649 | 271 | 37 | 2381 |
| `quantiva_q_erf_approx_q16` | 10 | 6633 | 42 | 15727 |
| `quantiva_q_expm1_q16` | 200 | 6630 | 45 | 11613 |
| `quantiva_q_gaussian_q16` | 231 | 7261 | 47 | 14420 |
| `quantiva_q_hard_sigmoid_q16` | 1065555 | 64 | 37 | 2514 |
| `quantiva_q_headroom_i32` | 100010 | 94 | 50 | 1707 |
| `quantiva_q_hypot2` | 100014 | 1100 | 44 | 3336 |
| `quantiva_q_inv_sigmoid_q0_16` | 249 | 16244 | 45 | 26533 |
| `quantiva_q_log1p_q16` | 200 | 15417 | 46 | 22863 |
| `quantiva_q_lorentzian_q16` | 231 | 742 | 44 | 3989 |
| `quantiva_q_norm_linf_i32` | 4 | 181 | 42 | 592 |
| `quantiva_q_percent_to_ratio` | 40004 | 96 | 37 | 2214 |
| `quantiva_q_permille_to_ratio` | 200004 | 213 | 37 | 1671 |
| `quantiva_q_ppm_to_ratio` | 100017 | 338 | 36 | 1908 |
| `quantiva_q_ratio_from_db_q16` | 209 | 7384 | 40 | 19873 |
| `quantiva_q_ratio_to_ppm` | 100227 | 96 | 36 | 1768 |
| `quantiva_q_shift_sat_i32` | 100369 | 60 | 37 | 1556 |
| `quantiva_q_signed_unit_map` | 100001 | 118 | 48 | 1700 |
| `quantiva_q_softplus_q16` | 231 | 22433 | 45 | 38164 |
| `quantiva_q_unit_interval_map` | 100001 | 136 | 47 | 1689 |
| `quantiva_quadrature_nco_q` | 1000000 | 623 | 621 | 4322 |
| `quantiva_quantize_log2_u32` | 9 | 218 | 43 | 841 |
| `quantiva_quantize_pow2_u32` | 8 | 200 | 44 | 1157 |
| `quantiva_quantize_unsigned_u32` | 7 | 177 | 43 | 839 |
| `quantiva_queue_age_max_u32` | 165541 | 88 | 46 | 1507 |
| `quantiva_queue_headroom_u32` | 32900 | 46 | 41 | 1516 |
| `quantiva_quota_remaining_u32` | 6 | 87 | 35 | 324 |
| `quantiva_range_center_i32` | 46 | 68 | 52 | 763 |
| `quantiva_range_expand_i32` | 257371 | 59 | 45 | 1482 |
| `quantiva_ratio_from_q` | 8 | 200 | 43 | 869 |
| `quantiva_ratio_to_q` | 8 | 318 | 46 | 1397 |
| `quantiva_rational_eval_q` | 2001 | 3157 | 1282 | 9021 |
| `quantiva_required_accel_q` | 5 | 1049 | 421 | 2059 |
| `quantiva_required_velocity_q` | 4 | 2652 | 38 | 6901 |
| `quantiva_residual_tolerance_q` | 1580 | 35 | 35 | 185 |
| `quantiva_resistive_temp_comp_q` | 4 | 714 | 55 | 1988 |
| `quantiva_rf_noise_floor_q` | 4104 | 17429 | 44 | 27838 |
| `quantiva_rf_path_loss_fspl_q` | 8198 | 16338 | 41 | 27714 |
| `quantiva_ring_epoch_expand_u32` | 2 | 440 | 40 | 841 |
| `quantiva_root_bisect_step_q` | 29 | 888 | 44 | 5243 |
| `quantiva_root_endpoint_choose_q` | 39309 | 61 | 48 | 1446 |
| `quantiva_root_interval_width_q` | 32902 | 40 | 37 | 1474 |
| `quantiva_root_newton_bounded_q` | 14 | 668 | 44 | 5403 |
| `quantiva_root_secant_bounded_q` | 14 | 597 | 46 | 5366 |
| `quantiva_root_shaper_q16` | 100001 | 607 | 572 | 1989 |
| `quantiva_runtime_active_ratio_q` | 9 | 447 | 51 | 1520 |
| `quantiva_s_curve_map_q16` | 100001 | 63 | 63 | 1442 |
| `quantiva_saturating_cast_i64_i32` | 1374422 | 39 | 37 | 1524 |
| `quantiva_scalar_innovation_score_q` | 10 | 301 | 42 | 1558 |
| `quantiva_scalar_kalman_gain_q` | 7 | 390 | 42 | 1420 |
| `quantiva_scalar_outlier_gate_q` | 12 | 147 | 44 | 1097 |
| `quantiva_scalar_update_q` | 9 | 227 | 43 | 1481 |
| `quantiva_secant_step_q` | 1002 | 313 | 283 | 1931 |
| `quantiva_sine_lut_interp_q` | 2100019 | 87 | 41 | 2138 |
| `quantiva_softclip_q` | 100002 | 259 | 41 | 1826 |
| `quantiva_surprisal_q` | 65542 | 674 | 41 | 2742 |
| `quantiva_tau_from_decay_q` | 5 | 3549 | 43 | 17553 |
| `quantiva_tick24_expand_u32` | 17777307 | 59 | 43 | 1530 |
| `quantiva_tick8_expand_u32` | 1003073 | 52 | 37 | 1540 |
| `quantiva_touch_calibrate3_q` | 100010 | 4735 | 44 | 19758 |
| `quantiva_touch_velocity_q` | 104169 | 1300 | 50 | 5911 |
| `quantiva_trajectory_trapezoid_step_q` | 4 | 750 | 43 | 2621 |
| `quantiva_ultimate_gain_q` | 9 | 343 | 49 | 1493 |
| `quantiva_weight_normalize_q` | 9 | 640 | 44 | 3200 |
| `quantiva_write_amplification_q` | 9 | 318 | 43 | 1407 |
