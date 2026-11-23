# Quantiva API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **157**. Candidate source packages assigned: **144**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_aabb3_expand_i32`

- Header: `include/pc_aabb3_expand_i32.h`
- Declaration: `bool pc_aabb3_expand_i32(int32_t x0,int32_t y0,int32_t z0, int32_t x1,int32_t y1,int32_t z1,uint32_t amount, int32_t out[6]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1909_aabb3-expand-i32_pc_aabb3_expand_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_abs_i64_safe_u64`

- Header: `include/roundmath/pc_abs_i64_safe_u64.h`
- Declaration: `uint64_t pc_abs_i64_safe_u64(int64_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_abs_i64_safe_u64.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_altitude_pressure_hint_q`

- Header: `include/pc_altitude_pressure_hint_q.h`
- Declaration: `bool pc_altitude_pressure_hint_q(uint32_t altitude_mm, uint32_t *pressure_pa);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3784_altitude-pressure-hint-q_pc_altitude_pressure_hint_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_convexity_check_q`

- Header: `include/pc_approx_convexity_check_q.h`
- Declaration: `bool pc_approx_convexity_check_q(const int32_t *values, size_t count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4371_approx-convexity-check-q_pc_approx_convexity_check_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_max_error_q`

- Header: `include/pc_approx_max_error_q.h`
- Declaration: `bool pc_approx_max_error_q(const int32_t *reference, const int32_t *approximation, size_t count, uint32_t *max_error);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4366_approx-max-error-q_pc_approx_max_error_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_merge_error_q`

- Header: `include/pc_approx_merge_error_q.h`
- Declaration: `bool pc_approx_merge_error_q(const uint16_t *x, const int32_t *y, size_t count, pc_approx_merge_error_q_result *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4365_approx-merge-error-q_pc_approx_merge_error_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_relative_error_q`

- Header: `include/pc_approx_relative_error_q.h`
- Declaration: `bool pc_approx_relative_error_q(const int32_t *reference, const int32_t *approximation, size_t count, pc_approx_relative_error_q_result *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4369_approx-relative-error-q_pc_approx_relative_error_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_approx_rms_error_q`

- Header: `include/pc_approx_rms_error_q.h`
- Declaration: `bool pc_approx_rms_error_q(const int16_t *reference, const int16_t *approximation, size_t count, uint32_t *rms_error);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4368_approx-rms-error-q_pc_approx_rms_error_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bezier_eval2_q`

- Header: `include/pc_bezier_eval2_q.h`
- Declaration: `bool pc_bezier_eval2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t_q0_16,int16_t*out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0872_bezier-eval2-q_pc_bezier_eval2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bezier_eval3_q`

- Header: `include/pc_bezier_eval3_q.h`
- Declaration: `bool pc_bezier_eval3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int16_t*out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0873_bezier-eval3-q_pc_bezier_eval3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bit_autocorr1_q`

- Header: `include/pc_bit_autocorr1_q.h`
- Declaration: `bool pc_bit_autocorr1_q(uint32_t word, int32_t *autocorrelation_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2218_bit-autocorr1-q_pc_bit_autocorr1_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bit_autocorr2_q`

- Header: `include/pc_bit_autocorr2_q.h`
- Declaration: `bool pc_bit_autocorr2_q(uint32_t word, int32_t *autocorrelation_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2219_bit-autocorr2-q_pc_bit_autocorr2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bitset_count_ones_u32`

- Header: `include/roundmath/pc_bitset_count_ones_u32.h`
- Declaration: `uint32_t pc_bitset_count_ones_u32(uint32_t word);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_bitset_count_ones_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cap_from_charge_time_q`

- Header: `include/pc_cap_from_charge_time_q.h`
- Declaration: `bool pc_cap_from_charge_time_q(uint32_t current_uA, uint32_t elapsed_us, uint32_t delta_voltage_mV, uint64_t *capacitance_nF);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3842_cap-from-charge-time-q_pc_cap_from_charge_time_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cap_proximity_score_q`

- Header: `include/pc_cap_proximity_score_q.h`
- Declaration: `bool pc_cap_proximity_score_q(int32_t touch_delta, int32_t detect_threshold, int32_t full_contact_threshold, uint32_t *score_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3859_cap-proximity-score-q_pc_cap_proximity_score_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_charge_balance_need_q`

- Header: `include/pc_charge_balance_need_q.h`
- Declaration: `bool pc_charge_balance_need_q(const int32_t *cell_q, size_t count, uint32_t *spread_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4639_charge-balance-need-q_pc_charge_balance_need_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_chebyshev_eval_q`

- Header: `include/pc_chebyshev_eval_q.h`
- Declaration: `bool pc_chebyshev_eval_q(const int16_t *coeff_q15,size_t count,int32_t x_q15,int32_t *out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0887_chebyshev-eval-q_pc_chebyshev_eval_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_compress_savings_q`

- Header: `include/pc_compress_savings_q.h`
- Declaration: `bool pc_compress_savings_q(uint32_t original_bytes, uint32_t compressed_bytes, int32_t *savings_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4782_compress-savings-q_pc_compress_savings_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_constant_accel_predict_q`

- Header: `include/pc_constant_accel_predict_q.h`
- Declaration: `bool pc_constant_accel_predict_q(int32_t position_q16_16, int32_t velocity_q16_16_per_s, int32_t acceleration_q16_16_per_s2, uint32_t dt_us, int32_t *predicted_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1425_constant-accel-predict-q_pc_constant_accel_predict_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_control_output_clamp_i32`

- Header: `include/roundmath/control_output_clamp_i32.h`
- Declaration: `bool pc_control_output_clamp_i32(int32_t value, int32_t lower, int32_t upper, int32_t *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0578_q-clamp-unit_pc_control_output_clamp_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_add_q`

- Header: `include/pc_cpx_add_q.h`
- Declaration: `bool pc_cpx_add_q(const pc_cpx_q *a, const pc_cpx_q *b, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3281_cpx-add-q_pc_cpx_add_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_clamp_mag_q`

- Header: `include/pc_cpx_clamp_mag_q.h`
- Declaration: `bool pc_cpx_clamp_mag_q(const pc_cpx_q *input, uint32_t max_magnitude, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3298_cpx-clamp-mag-q_pc_cpx_clamp_mag_q.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_conj_q`

- Header: `include/pc_cpx_conj_q.h`
- Declaration: `bool pc_cpx_conj_q(const pc_cpx_q *input, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3284_cpx-conj-q_pc_cpx_conj_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_correlate2_q`

- Header: `include/pc_cpx_correlate2_q.h`
- Declaration: `bool pc_cpx_correlate2_q(const pc_cpx_q a[2], const pc_cpx_q b[2], unsigned fractional_bits, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3304_cpx-correlate2-q_pc_cpx_correlate2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_div_q`

- Header: `include/pc_cpx_div_q.h`
- Declaration: `bool pc_cpx_div_q(const pc_cpx_q *a, const pc_cpx_q *b, unsigned fractional_bits, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3292_cpx-div-q_pc_cpx_div_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_dot_q`

- Header: `include/pc_cpx_dot_q.h`
- Declaration: `bool pc_cpx_dot_q(const pc_cpx_q *a, const pc_cpx_q *b, unsigned fractional_bits, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3291_cpx-dot-q_pc_cpx_dot_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_mag2_q`

- Header: `include/pc_cpx_mag2_q.h`
- Declaration: `bool pc_cpx_mag2_q(const pc_cpx_q *value, unsigned fractional_bits, uint32_t *magnitude_squared_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3285_cpx-mag2-q_pc_cpx_mag2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_mag_q`

- Header: `include/pc_cpx_mag_q.h`
- Declaration: `bool pc_cpx_mag_q(const pc_cpx_q *value, uint32_t *magnitude_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3286_cpx-mag-q_pc_cpx_mag_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_mul_q`

- Header: `include/pc_cpx_mul_q.h`
- Declaration: `bool pc_cpx_mul_q(const pc_cpx_q *a, const pc_cpx_q *b, unsigned fractional_bits, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3283_cpx-mul-q_pc_cpx_mul_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_normalize_q`

- Header: `include/pc_cpx_normalize_q.h`
- Declaration: `bool pc_cpx_normalize_q(const pc_cpx_q *input, pc_cpx_q *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3289_cpx-normalize-q_pc_cpx_normalize_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_peak_power_q`

- Header: `include/pc_cpx_peak_power_q.h`
- Declaration: `bool pc_cpx_peak_power_q(const pc_cpx_q *samples, size_t count, uint64_t *peak_power);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3317_cpx-peak-power-q_pc_cpx_peak_power_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_power_q`

- Header: `include/pc_cpx_power_q.h`
- Declaration: `bool pc_cpx_power_q(const pc_cpx_q *base, uint32_t exponent, unsigned fractional_bits, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3299_cpx-power-q_pc_cpx_power_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_recip_q`

- Header: `include/pc_cpx_recip_q.h`
- Declaration: `bool pc_cpx_recip_q(const pc_cpx_q *input, unsigned fractional_bits, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3293_cpx-recip-q_pc_cpx_recip_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_rms_q`

- Header: `include/pc_cpx_rms_q.h`
- Declaration: `bool pc_cpx_rms_q(const pc_cpx_q *samples, uint32_t count, uint32_t *rms);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3318_cpx-rms-q_pc_cpx_rms_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_rotate_q`

- Header: `include/pc_cpx_rotate_q.h`
- Declaration: `bool pc_cpx_rotate_q(const pc_cpx_q *input, uint32_t angle_turns_q0_32, pc_cpx_q *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3290_cpx-rotate-q_pc_cpx_rotate_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_sub_q`

- Header: `include/pc_cpx_sub_q.h`
- Declaration: `bool pc_cpx_sub_q(const pc_cpx_q *a, const pc_cpx_q *b, pc_cpx_q *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3282_cpx-sub-q_pc_cpx_sub_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cpx_symbol_slicer_q`

- Header: `include/pc_cpx_symbol_slicer_q.h`
- Declaration: `bool pc_cpx_symbol_slicer_q(pc_cpx_q sample, const pc_cpx_q *constellation, size_t count, size_t *selected_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3313_cpx-symbol-slicer-q_pc_cpx_symbol_slicer_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ctz_u64`

- Header: `include/roundmath/pc_ctz_u64.h`
- Declaration: `uint32_t pc_ctz_u64(uint64_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_ctz_u64.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_cubic_hermite_monotone_q`

- Header: `include/pc_cubic_hermite_monotone_q.h`
- Declaration: `bool pc_cubic_hermite_monotone_q(int16_t y0_q15, int16_t y1_q15, int32_t tangent0_q15, int32_t tangent1_q15, uint32_t t_q0_16, int16_t *value_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0866_cubic-hermite-monotone-q_pc_cubic_hermite_monotone_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decimal_is_power10_u32`

- Header: `include/pc_decimal_is_power10_u32.h`
- Declaration: `bool pc_decimal_is_power10_u32(uint32_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2016_decimal-is-power10-u32_pc_decimal_is_power10_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decimal_next_power10_u32`

- Header: `include/pc_decimal_next_power10_u32.h`
- Declaration: `bool pc_decimal_next_power10_u32(uint32_t value, uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2017_decimal-next-power10-u32_pc_decimal_next_power10_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decimal_prev_power10_u32`

- Header: `include/pc_decimal_prev_power10_u32.h`
- Declaration: `bool pc_decimal_prev_power10_u32(uint32_t value, uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2018_decimal-prev-power10-u32_pc_decimal_prev_power10_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_dewpoint_hint_q`

- Header: `include/pc_dewpoint_hint_q.h`
- Declaration: `bool pc_dewpoint_hint_q(uint16_t relative_humidity_bp, int16_t air_temperature_centi_c, int16_t *dewpoint_centi_c);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3787_dewpoint-hint-q_pc_dewpoint_hint_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_dice_bits_q_experiment`

- Header: `include/pc_dice_bits.h`
- Declaration: `bool pc_dice_bits_q_experiment(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *score_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1126_dice-bits-q_pc_dice_bits.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_error_feedback_quantize_i32`

- Header: `include/pc_error_feedback_quantize_i32.h`
- Declaration: `bool pc_error_feedback_quantize_i32(int32_t input, int32_t step, int32_t *residual, int32_t *quantized);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0072_error-feedback-quantize-i32_pc_error_feedback_quantize_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_eth_serialization_delay_q`

- Header: `include/pc_eth_serialization_delay_q.h`
- Declaration: `bool pc_eth_serialization_delay_q(uint32_t serialized_bits, uint32_t link_rate_bps, uint64_t *delay_ns);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4077_eth-serialization-delay-q_pc_eth_serialization_delay_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_harvest_storage_margin_uJ`

- Header: `include/pc_harvest_storage_margin.h`
- Declaration: `bool pc_experiment_harvest_storage_margin_uJ(uint32_t capacitance_mF, uint32_t storage_mV, uint32_t floor_mV, uint32_t load_mW, uint32_t duration_ms, uint32_t efficiency_permille, int64_t *margin_uJ);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4674_harvest-storage-margin-q_pc_harvest_storage_margin.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_quadrature_nco_q`

- Header: `include/pc_quadrature_nco_q.h`
- Declaration: `bool pc_experiment_quadrature_nco_q(const int32_t *sine_table, uint32_t count, uint32_t *phase, uint32_t increment, int32_t *i_sample, int32_t *q_sample);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0470_quadrature-nco-q_pc_quadrature_nco_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_frame_efficiency_q_experiment`

- Header: `include/frame_efficiency_q.h`
- Declaration: `bool pc_frame_efficiency_q_experiment(uint32_t payload_bytes, uint32_t total_bytes, unsigned fractional_bits, uint32_t *efficiency);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1624_frame-efficiency-q_pc_frame_efficiency_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_frugal_quantile_i32_experiment_init`

- Header: `include/pc_frugal.h`
- Declaration: `bool pc_frugal_quantile_i32_experiment_init(pc_frugal_quantile_i32_experiment_state *state, uint16_t p_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1203_frugal-quantile-step-i32_pc_frugal.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_frugal_quantile_i32_experiment_step`

- Header: `include/pc_frugal.h`
- Declaration: `bool pc_frugal_quantile_i32_experiment_step(pc_frugal_quantile_i32_experiment_state *state, int32_t sample, uint16_t random_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1203_frugal-quantile-step-i32_pc_frugal.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_gate_counter_hz_q`

- Header: `include/pc_gate_counter_hz_q.h`
- Declaration: `bool pc_gate_counter_hz_q(uint32_t cycles, uint32_t timer_hz, uint32_t gate_ticks, uint32_t *frequency_q16);`
- Header description: Measure cycles counted during gate_ticks ticks of timer_hz reference. Return cycles*timer_hz/gate_ticks as unsigned Q16.16 Hz, nearest ties to even. Zero gate or null output fails. Unrepresentable results fail. All failures leave *frequency_q16 unchanged.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1302_gate-counter-hz-q_pc_gate_counter_hz_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_geometric_cdf_q`

- Header: `include/pc_geometric_cdf_q.h`
- Declaration: `bool pc_geometric_cdf_q(uint32_t probability_q16,uint32_t failures,uint32_t *cdf_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0652_geometric-cdf-q_pc_geometric_cdf_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_geometric_pmf_q`

- Header: `include/pc_geometric_pmf_q.h`
- Declaration: `bool pc_geometric_pmf_q(uint32_t probability_q16,uint32_t failures,uint32_t *mass_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0651_geometric-pmf-q_pc_geometric_pmf_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_goodput_q`

- Header: `include/pc_goodput_q.h`
- Declaration: `bool pc_goodput_q(uint32_t payload_bytes, uint32_t elapsed_ticks, uint32_t timer_hz, uint32_t *goodput_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1651_goodput-q_pc_goodput_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_halflife_from_decay_q`

- Header: `include/pc_halflife_from_decay_q.h`
- Declaration: `bool pc_halflife_from_decay_q(uint32_t retention_q16, uint32_t *half_life_steps);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4582_halflife-from-decay-q_pc_halflife_from_decay_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_heat_index_hint_q`

- Header: `include/pc_heat_index_hint_q.h`
- Declaration: `bool pc_heat_index_hint_q(int16_t air_temperature_centi_f, uint16_t relative_humidity_bp, int16_t *heat_index_centi_f);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3788_heat-index-hint-q_pc_heat_index_hint_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_interp_extrapolate_q`

- Header: `include/pc_interp_extrapolate_q.h`
- Declaration: `bool pc_interp_extrapolate_q(int16_t y0_q15,int16_t y1_q15,int32_t t_q16,int32_t*out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0880_interp-extrapolate-q_pc_interp_extrapolate_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_jaccard_bits_q_experiment`

- Header: `include/pc_jaccard_bits.h`
- Declaration: `bool pc_jaccard_bits_q_experiment(uint32_t a, uint32_t b, unsigned bit_count, uint32_t *score_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1125_jaccard-bits-q_pc_jaccard_bits.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_kalman2_cov_update_q`

- Header: `include/pc_kalman2_cov_update_q.h`
- Declaration: `bool pc_kalman2_cov_update_q(const pc_kalman2_cov_q *prior, int32_t gain_pos_q16_16, int32_t gain_vel_q16_16, int32_t measurement_variance_q16_16, pc_kalman2_cov_q *posterior);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2848_kalman2-cov-update-q_pc_kalman2_cov_update_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_kalman2_gain_vel_q`

- Header: `include/pc_kalman2_gain_vel_q.h`
- Declaration: `bool pc_kalman2_gain_vel_q(int32_t p00_q16_16, int32_t p01_q16_16, int32_t measurement_variance_q16_16, int32_t *gain_vel_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2850_kalman2-gain-vel-q_pc_kalman2_gain_vel_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_kalman2_update_vel_q`

- Header: `include/pc_kalman2_update_vel_q.h`
- Declaration: `bool pc_kalman2_update_vel_q(int32_t velocity_pred_q16_16, int32_t position_pred_q16_16, int32_t position_meas_q16_16, int32_t velocity_gain_q16_16, int32_t *velocity_next_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2846_kalman2-update-vel-q_pc_kalman2_update_vel_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lagrange2_q`

- Header: `include/pc_lagrange2_q.h`
- Declaration: `bool pc_lagrange2_q(int16_t y_minus1_q15,int16_t y0_q15,int16_t y1_q15, uint32_t t_q0_16,int16_t *out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0868_lagrange2-q_pc_lagrange2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lagrange3_q`

- Header: `include/pc_lagrange3_q.h`
- Declaration: `bool pc_lagrange3_q(int16_t ym1_q15,int16_t y0_q15,int16_t y1_q15, int16_t y2_q15,uint32_t t_q0_16,int16_t *out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0869_lagrange3-q_pc_lagrange3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_linear_interp_ratio_i32`

- Header: `include/roundmath/pc_linear_interp_ratio_i32.h`
- Declaration: `bool pc_linear_interp_ratio_i32(int32_t a, int32_t b, uint32_t numerator, uint32_t denominator, int32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4402_root-secant-bounded-q_pc_root_secant_bounded_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lut_compression_ratio_q`

- Header: `include/pc_lut_compression_ratio_q.h`
- Declaration: `bool pc_lut_compression_ratio_q(uint32_t original_bytes, uint32_t compressed_bytes, unsigned fractional_bits, uint32_t *ratio_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4357_lut-compression-ratio-q_pc_lut_compression_ratio_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lut_quantize_values_i32`

- Header: `include/pc_lut_quantize_values_i32.h`
- Declaration: `bool pc_lut_quantize_values_i32(const int32_t *input, size_t count, int32_t lower, int32_t upper, uint32_t levels, uint16_t *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4353_lut-quantize-values-i32_pc_lut_quantize_values_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mod_lerp_u32`

- Header: `include/pc_mod_lerp_u32.h`
- Declaration: `bool pc_mod_lerp_u32(uint32_t from, uint32_t to, uint64_t fraction_q32, uint32_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0047_mod-lerp-u32_pc_mod_lerp_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_nearest_power_ratio_u32`

- Header: `include/pc_nearest_power_ratio_u32.h`
- Declaration: `bool pc_nearest_power_ratio_u32(uint32_t numerator, uint32_t denominator, int8_t *exponent);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0077_nearest-power-ratio-u32_pc_nearest_power_ratio_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_newton_interp2_q`

- Header: `include/pc_newton_interp2_q.h`
- Declaration: `bool pc_newton_interp2_q(int16_t c0_q15,int16_t c1_q15,int16_t c2_q15, uint32_t t_q0_16,int16_t *out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0870_newton-interp2-q_pc_newton_interp2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_newton_interp3_q`

- Header: `include/pc_newton_interp3_q.h`
- Declaration: `bool pc_newton_interp3_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,uint32_t t,int16_t*out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0871_newton-interp3-q_pc_newton_interp3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_newton_step_q`

- Header: `include/pc_newton_step_q.h`
- Declaration: `bool pc_newton_step_q(int32_t x_q16,int32_t fx_q16,int32_t dfx_q16,int32_t*out_x_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0896_newton-step-q_pc_newton_step_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_overlap_coefficient_bits_q_experiment`

- Header: `include/pc_overlap_bits.h`
- Declaration: `bool pc_overlap_coefficient_bits_q_experiment(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *score_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1127_overlap-coefficient-bits-q_pc_overlap_bits.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_p2_quantile_i32_experiment_estimate`

- Header: `include/pc_p2.h`
- Declaration: `bool pc_p2_quantile_i32_experiment_estimate( const pc_p2_quantile_i32_experiment_state *state, double *estimate_out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1201_p2-quantile-step-i32_pc_p2.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_p2_quantile_i32_experiment_init`

- Header: `include/pc_p2.h`
- Declaration: `bool pc_p2_quantile_i32_experiment_init(pc_p2_quantile_i32_experiment_state *state, uint32_t p_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1201_p2-quantile-step-i32_pc_p2.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_p2_quantile_i32_experiment_step`

- Header: `include/pc_p2.h`
- Declaration: `bool pc_p2_quantile_i32_experiment_step(pc_p2_quantile_i32_experiment_state *state, int32_t sample);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1201_p2-quantile-step-i32_pc_p2.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_poisson_pmf_small_q`

- Header: `include/pc_poisson_pmf_small_q.h`
- Declaration: `bool pc_poisson_pmf_small_q(uint32_t lambda_q16,uint32_t k,uint32_t *mass_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0653_poisson-pmf-small-q_pc_poisson_pmf_small_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_poly_derivative_eval_q`

- Header: `include/pc_poly_derivative_eval_q.h`
- Declaration: `bool pc_poly_derivative_eval_q(const int16_t *coeff_q15,size_t count,uint32_t t_q0_16,int32_t*out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0885_poly-derivative-eval-q_pc_poly_derivative_eval_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_poly_eval2_q`

- Header: `include/pc_poly_eval2_q.h`
- Declaration: `bool pc_poly_eval2_q(int16_t c0_q15,int16_t c1_q15,int16_t c2_q15, uint32_t t_q0_16,int16_t*out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0881_poly-eval2-q_pc_poly_eval2_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_poly_eval3_q`

- Header: `include/pc_poly_eval3_q.h`
- Declaration: `bool pc_poly_eval3_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,uint32_t t,int16_t*out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0882_poly-eval3-q_pc_poly_eval3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_poly_eval4_q`

- Header: `include/pc_poly_eval4_q.h`
- Declaration: `bool pc_poly_eval4_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,int16_t c4,uint32_t t,int16_t*out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0883_poly-eval4-q_pc_poly_eval4_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_poly_horner_q`

- Header: `include/pc_poly_horner_q.h`
- Declaration: `bool pc_poly_horner_q(const int16_t *coeff_q15,size_t count,uint32_t t_q0_16,int16_t*out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0884_poly-horner-q_pc_poly_horner_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q64_reciprocal`

- Header: `include/pc_q64_reciprocal.h`
- Declaration: `bool pc_q64_reciprocal(int64_t raw, unsigned fractional_bits, int64_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4252_q64-reciprocal_pc_q64_reciprocal.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q64_sqrt`

- Header: `include/pc_q64_sqrt.h`
- Declaration: `bool pc_q64_sqrt(int64_t raw, unsigned fractional_bits, int64_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4251_q64-sqrt_pc_q64_sqrt.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_cbrt_q16`

- Header: `include/pc_q_cbrt_q16.h`
- Declaration: `int32_t pc_q_cbrt_q16(int32_t x);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0583_q-cbrt_pc_q_cbrt_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_centered_map_experiment`

- Header: `include/pc_centered_map.h`
- Declaration: `bool pc_q_centered_map_experiment(int32_t value,int32_t center,uint32_t radius,int32_t *q1_15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1018_q-centered-map_pc_centered_map.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_convert_sat`

- Header: `include/pc_q_convert_sat.h`
- Declaration: `bool pc_q_convert_sat(int32_t raw,unsigned source_frac_bits,unsigned dest_frac_bits,int32_t *converted);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0569_q-convert-sat_pc_q_convert_sat.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_db_from_ratio_q16`

- Header: `include/pc_q_db_from_ratio_q16.h`
- Declaration: `bool pc_q_db_from_ratio_q16(int32_t ratio, int32_t *db);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0595_q-db-from-ratio_pc_q_db_from_ratio_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_decimal_error`

- Header: `include/pc_q_decimal_error.h`
- Declaration: `bool pc_q_decimal_error(int32_t q_raw, unsigned f, int32_t coefficient, unsigned p, pc_decimal_error *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4339_q-decimal-error_pc_q_decimal_error.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_decimal_places`

- Header: `include/pc_q_decimal_places.h`
- Declaration: `bool pc_q_decimal_places(int64_t raw, unsigned fractional_bits, unsigned *places);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4326_q-decimal-places_pc_q_decimal_places.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_div_round_even`

- Header: `include/roundmath/q_div_round_even.h`
- Declaration: `bool pc_q_div_round_even(int32_t a, int32_t b, unsigned fractional_bits, int32_t *quotient);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_div_round_even.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_erf_approx_q16`

- Header: `include/pc_q_erf_approx_q16.h`
- Declaration: `bool pc_q_erf_approx_q16(int32_t x, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0586_q-erf-approx_pc_q_erf_approx_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_expm1_q16`

- Header: `include/pc_q_expm1_q16.h`
- Declaration: `bool pc_q_expm1_q16(int32_t x, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0581_q-expm1_pc_q_expm1_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_gaussian_q16`

- Header: `include/pc_q_gaussian_q16.h`
- Declaration: `bool pc_q_gaussian_q16(int32_t z, int32_t *density);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0587_q-gaussian_pc_q_gaussian_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_hard_sigmoid_q16`

- Header: `include/pc_q_hard_sigmoid_q16.h`
- Declaration: `bool pc_q_hard_sigmoid_q16(int32_t x, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0592_q-hard-sigmoid_pc_q_hard_sigmoid_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_headroom_i32_experiment`

- Header: `include/pc_q_headroom.h`
- Declaration: `uint8_t pc_q_headroom_i32_experiment(int32_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1009_q-headroom_pc_q_headroom.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_hypot2`

- Header: `include/roundmath/q_hypot2.h`
- Declaration: `bool pc_q_hypot2(int32_t x, int32_t y, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_hypot2.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_inv_sigmoid_q0_16`

- Header: `include/pc_q_inv_sigmoid_q0_16.h`
- Declaration: `bool pc_q_inv_sigmoid_q0_16(uint16_t p, int32_t *logit);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0594_q-inv-sigmoid_pc_q_inv_sigmoid_q0_16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_log1p_q16`

- Header: `include/pc_q_log1p_q16.h`
- Declaration: `bool pc_q_log1p_q16(int32_t x, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0582_q-log1p_pc_q_log1p_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_lorentzian_q16`

- Header: `include/pc_q_lorentzian_q16.h`
- Declaration: `bool pc_q_lorentzian_q16(int32_t z, int32_t *density);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0588_q-lorentzian_pc_q_lorentzian_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_mul_round_even`

- Header: `include/roundmath/q_mul_round_even.h`
- Declaration: `bool pc_q_mul_round_even(int32_t a, int32_t b, unsigned fractional_bits, int32_t *product);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_mul_round_even.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_norm_linf_i32_experiment`

- Header: `include/pc_norm_linf.h`
- Declaration: `bool pc_q_norm_linf_i32_experiment(const int32_t *values,size_t count,uint32_t *norm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1014_q-norm-linf_pc_norm_linf.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_percent_to_ratio`

- Header: `include/pc_q_percent_to_ratio.h`
- Declaration: `bool pc_q_percent_to_ratio(int64_t percent_raw, int64_t *ratio_raw);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4331_q-percent-to-ratio_pc_q_percent_to_ratio.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_permille_to_ratio`

- Header: `include/pc_q_permille_to_ratio.h`
- Declaration: `bool pc_q_permille_to_ratio(int64_t permille_raw, int64_t *ratio_raw);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4333_q-permille-to-ratio_pc_q_permille_to_ratio.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_ppm_to_ratio`

- Header: `include/pc_q_ppm_to_ratio.h`
- Declaration: `bool pc_q_ppm_to_ratio(int64_t ppm_raw, int64_t *ratio_raw);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4335_q-ppm-to-ratio_pc_q_ppm_to_ratio.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_ratio_from_db_q16`

- Header: `include/pc_q_ratio_from_db_q16.h`
- Declaration: `bool pc_q_ratio_from_db_q16(int32_t db, int32_t *ratio);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0596_q-ratio-from-db_pc_q_ratio_from_db_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_ratio_to_ppm`

- Header: `include/pc_q_ratio_to_ppm.h`
- Declaration: `bool pc_q_ratio_to_ppm(int32_t ratio_raw, unsigned fractional_bits, int64_t *ppm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4336_q-ratio-to-ppm_pc_q_ratio_to_ppm.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_shift_sat_i32_experiment`

- Header: `include/pc_q_shift_sat.h`
- Declaration: `int32_t pc_q_shift_sat_i32_experiment(int32_t value,unsigned shift);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1008_q-shift-sat_pc_q_shift_sat.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_signed_unit_map_experiment`

- Header: `include/pc_signed_unit_map.h`
- Declaration: `bool pc_q_signed_unit_map_experiment(int32_t value,int32_t input_min,int32_t input_max,int32_t *q1_15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1017_q-signed-unit-map_pc_signed_unit_map.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_softplus_q16`

- Header: `include/pc_q_softplus_q16.h`
- Declaration: `bool pc_q_softplus_q16(int32_t x, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0589_q-softplus_pc_q_softplus_q16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_to_i32_round`

- Header: `include/roundmath/q_to_i32_round.h`
- Declaration: `bool pc_q_to_i32_round(int32_t raw, unsigned fractional_bits, int32_t *integer);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_q_to_i32_round.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_q_unit_interval_map_experiment`

- Header: `include/pc_unit_map.h`
- Declaration: `bool pc_q_unit_interval_map_experiment(int32_t value,int32_t input_min,int32_t input_max,uint32_t *q0_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1016_q-unit-interval-map_pc_unit_map.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quantize_log2_u32`

- Header: `include/pc_quantize_log2_u32.h`
- Declaration: `bool pc_quantize_log2_u32(uint32_t value, uint32_t *quantized);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0069_quantize-log2-u32_pc_quantize_log2_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quantize_pow2_u32`

- Header: `include/pc_quantize_pow2_u32.h`
- Declaration: `bool pc_quantize_pow2_u32(uint32_t value, unsigned shift, uint32_t *quantized);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0068_quantize-pow2-u32_pc_quantize_pow2_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quantize_unsigned_u32`

- Header: `include/pc_quantize_unsigned_u32.h`
- Declaration: `bool pc_quantize_unsigned_u32(uint32_t value, uint32_t step, uint32_t *quantized);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0067_quantize-unsigned-u32_pc_quantize_unsigned_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_queue_age_max_u32`

- Header: `include/pc_queue_age_max_u32.h`
- Declaration: `bool pc_queue_age_max_u32(uint32_t now, const uint32_t *enqueue_ticks, size_t count, uint32_t *max_age);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1750_queue-age-max-u32_pc_queue_age_max_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_queue_headroom_u32`

- Header: `include/pc_queue_headroom_u32.h`
- Declaration: `bool pc_queue_headroom_u32(uint32_t capacity, uint32_t used, uint32_t *headroom);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1743_queue-headroom-u32_pc_queue_headroom_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_quota_remaining_u32`

- Header: `include/pc_quota_remaining_u32.h`
- Declaration: `bool pc_quota_remaining_u32(uint32_t quota, uint32_t consumed, uint32_t *remaining);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0744_quota-remaining-u32_pc_quota_remaining_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_range_center_i32`

- Header: `include/roundmath/range_center_i32.h`
- Declaration: `bool pc_range_center_i32(int32_t lower, int32_t upper, int32_t *center);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4402_root-secant-bounded-q_pc_root_secant_bounded_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_range_expand_i32`

- Header: `include/roundmath/range_expand_i32.h`
- Declaration: `bool pc_range_expand_i32(int32_t lower, int32_t upper, uint32_t amount, int32_t *expanded_lower, int32_t *expanded_upper);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_range_expand_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ratio_from_q`

- Header: `include/pc_ratio_from_q.h`
- Declaration: `bool pc_ratio_from_q(uint32_t q_value, unsigned fractional_bits, uint32_t *numerator, uint64_t *denominator);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0040_ratio-from-q_pc_ratio_from_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ratio_to_q`

- Header: `include/pc_ratio_to_q.h`
- Declaration: `bool pc_ratio_to_q(uint32_t numerator, uint32_t denominator, unsigned fractional_bits, uint32_t *q_value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0039_ratio-to-q_pc_ratio_to_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rational_eval_q`

- Header: `include/pc_rational_eval_q.h`
- Declaration: `bool pc_rational_eval_q(const int16_t *num,size_t num_count,const int16_t *den,size_t den_count,int32_t x_q15,int16_t *out_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0889_rational-eval-q_pc_rational_eval_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_required_accel_q`

- Header: `include/pc_required_accel_q.h`
- Declaration: `bool pc_required_accel_q(int32_t initial_velocity_q16_16_per_s, int32_t target_velocity_q16_16_per_s, int32_t displacement_q16_16, int32_t *acceleration_q16_16_per_s2);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1429_required-accel-q_pc_required_accel_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_required_velocity_q`

- Header: `include/pc_required_velocity_q.h`
- Declaration: `bool pc_required_velocity_q(int32_t initial_velocity_q16_16, int32_t acceleration_q16_16_per_s2, int32_t displacement_q16_16, int32_t *speed_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1430_required-velocity-q_pc_required_velocity_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_residual_tolerance_q`

- Header: `include/pc_residual_tolerance_q.h`
- Declaration: `bool pc_residual_tolerance_q(int32_t residual_q15,uint32_t tolerance_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0900_residual-tolerance-q_pc_residual_tolerance_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_resistive_temp_comp_q`

- Header: `include/pc_resistive_temp_comp_q.h`
- Declaration: `bool pc_resistive_temp_comp_q(uint32_t measured_ohm, int32_t delta_temp_centi_c, int32_t tcr_ppm_per_c, uint32_t *reference_ohm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3829_resistive-temp-comp-q_pc_resistive_temp_comp_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rf_noise_floor_q`

- Header: `include/pc_rf_noise_floor_q.h`
- Declaration: `bool pc_rf_noise_floor_q(uint32_t bandwidth_hz, int32_t noise_figure_db_q16, int32_t *noise_floor_dbm_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3206_rf-noise-floor-q_pc_rf_noise_floor_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rf_path_loss_fspl_q`

- Header: `include/pc_rf_path_loss_fspl_q.h`
- Declaration: `bool pc_rf_path_loss_fspl_q(uint32_t distance_m, uint32_t frequency_hz, int32_t *loss_db_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3203_rf-path-loss-fspl-q_pc_rf_path_loss_fspl_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ring_epoch_expand_u32`

- Header: `include/pc_ring_epoch_expand_u32.h`
- Declaration: `bool pc_ring_epoch_expand_u32(uint64_t reference, uint32_t raw, uint64_t *expanded);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0700_ring-epoch-expand-u32_pc_ring_epoch_expand_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_root_bisect_step_q`

- Header: `include/pc_root_bisect_step_q.h`
- Declaration: `bool pc_root_bisect_step_q(const pc_root_bisect_state_q *current, int32_t f_mid_q, pc_root_bisect_state_q *next, pc_root_bisect_status_q *status);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4401_root-bisect-step-q_pc_root_bisect_step_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_root_endpoint_choose_q`

- Header: `include/pc_root_endpoint_choose_q.h`
- Declaration: `bool pc_root_endpoint_choose_q(int32_t lo_q, int32_t hi_q, int32_t f_lo_q, int32_t f_hi_q, int32_t *chosen_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4417_root-endpoint-choose-q_pc_root_endpoint_choose_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_root_interval_width_q`

- Header: `include/pc_root_interval_width_q.h`
- Declaration: `bool pc_root_interval_width_q(int32_t lo_q, int32_t hi_q, uint32_t *width_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4408_root-interval-width-q_pc_root_interval_width_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_root_newton_bounded_q`

- Header: `include/pc_root_newton_bounded_q.h`
- Declaration: `int pc_root_newton_bounded_q(int32_t lo_q, int32_t hi_q, int32_t x_q, int32_t f_q, int32_t derivative_q, uint8_t q_bits, int32_t *next_q, pc_root_newton_bounded_q_status *status);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4403_root-newton-bounded-q_pc_root_newton_bounded_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_root_secant_bounded_q`

- Header: `include/pc_root_secant_bounded_q.h`
- Declaration: `int pc_root_secant_bounded_q(int32_t lo_q, int32_t hi_q, int32_t f_lo_q, int32_t f_hi_q, int32_t *x_next_q, pc_root_secant_bounded_q_status *status);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4402_root-secant-bounded-q_pc_root_secant_bounded_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_root_shaper_q16_experiment`

- Header: `include/pc_root_shaper_q.h`
- Declaration: `bool pc_root_shaper_q16_experiment(uint32_t input_q16,uint32_t *out_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1097_root-shaper-q_pc_root_shaper_q.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_runtime_active_ratio_q`

- Header: `include/pc_runtime_active_ratio_q.h`
- Declaration: `bool pc_runtime_active_ratio_q(uint64_t active_ticks, uint64_t total_ticks, uint32_t *ratio_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4307_runtime-active-ratio-q_pc_runtime_active_ratio_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_s_curve_map_q16_experiment`

- Header: `include/pc_s_curve_map_q.h`
- Declaration: `bool pc_s_curve_map_q16_experiment(uint32_t input_q16, uint32_t *out_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1093_s-curve-map-q_pc_s_curve_map_q.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_saturating_cast_i64_i32`

- Header: `include/roundmath/saturating_cast_i64_i32.h`
- Declaration: `int32_t pc_saturating_cast_i64_i32(int64_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_saturating_cast_i64_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_scalar_innovation_score_q`

- Header: `include/pc_scalar_innovation_score_q.h`
- Declaration: `bool pc_scalar_innovation_score_q(int32_t predicted_q16_16, int32_t measurement_q16_16, int32_t prior_variance_q16_16, int32_t measurement_variance_q16_16, uint64_t *nis_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2840_scalar-innovation-score-q_pc_scalar_innovation_score_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_scalar_kalman_gain_q`

- Header: `include/pc_scalar_kalman_gain_q.h`
- Declaration: `bool pc_scalar_kalman_gain_q(int32_t prior_variance_q16_16, int32_t measurement_variance_q16_16, int32_t *gain_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2827_scalar-kalman-gain-q_pc_scalar_kalman_gain_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_scalar_outlier_gate_q`

- Header: `include/pc_scalar_outlier_gate_q.h`
- Declaration: `bool pc_scalar_outlier_gate_q(int32_t predicted_q16_16, int32_t measurement_q16_16, int32_t prior_variance_q16_16, int32_t measurement_variance_q16_16, int32_t nis_threshold_q16_16,`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2836_scalar-outlier-gate-q_pc_scalar_outlier_gate_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_scalar_update_q`

- Header: `include/pc_scalar_update_q.h`
- Declaration: `bool pc_scalar_update_q(int32_t prior_q16_16, int32_t measurement_q16_16, int32_t gain_q16_16, int32_t *updated_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2824_scalar-update-q_pc_scalar_update_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_secant_step_q`

- Header: `include/pc_secant_step_q.h`
- Declaration: `bool pc_secant_step_q(int16_t x0_q15,int16_t f0_q15,int16_t x1_q15,int16_t f1_q15,int32_t*out_x_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0897_secant-step-q_pc_secant_step_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sine_lut_interp_q`

- Header: `include/roundmath/sine_lut_interp_q.h`
- Declaration: `bool pc_sine_lut_interp_q(const int32_t *table,uint32_t count,uint32_t phase_q0_32,int32_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_sine_lut_interp_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_softclip_q_experiment`

- Header: `include/pc_softclip_q.h`
- Declaration: `bool pc_softclip_q_experiment(int32_t raw,unsigned frac_bits,int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1081_softclip-q_pc_softclip_q.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_surprisal_q`

- Header: `include/roundmath/pc_surprisal_q.h`
- Declaration: `bool pc_surprisal_q(uint32_t probability_q16, uint32_t *surprisal_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3787_dewpoint-hint-q_pc_dewpoint_hint_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_surprisal_q_experiment`

- Header: `include/roundmath/pc_surprisal_q.h`
- Declaration: `bool pc_surprisal_q_experiment(uint32_t probability_q16, uint32_t *surprisal_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/support_pc_surprisal.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_tau_from_decay_q`

- Header: `include/pc_tau_from_decay_q.h`
- Declaration: `bool pc_tau_from_decay_q(uint32_t retention_q16, uint32_t *tau_steps);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4584_tau-from-decay-q_pc_tau_from_decay_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_tick24_expand_u32`

- Header: `include/pc_tick24_expand_u32.h`
- Declaration: `bool pc_tick24_expand_u32(uint32_t reference, uint32_t raw24, uint32_t *expanded);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2343_tick24-expand-u32_pc_tick24_expand_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_tick8_expand_u32`

- Header: `include/pc_tick8_expand_u32.h`
- Declaration: `bool pc_tick8_expand_u32(uint32_t reference, uint8_t raw, uint32_t *expanded);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2342_tick8-expand-u32_pc_tick8_expand_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_touch_calibrate3_q`

- Header: `include/pc_touch_calibrate3_q.h`
- Declaration: `bool pc_touch_calibrate3_q(const pc_touch_calibration_point_q calibration[3], int16_t raw_x, int16_t raw_y, int32_t *screen_x_q16_16, int32_t *screen_y_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3568_touch-calibrate3-q_pc_touch_calibrate3_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_touch_velocity_q`

- Header: `include/pc_touch_velocity_q.h`
- Declaration: `bool pc_touch_velocity_q(int32_t start_x_q16_16, int32_t start_y_q16_16, int32_t current_x_q16_16, int32_t current_y_q16_16, uint32_t start_time_us, uint32_t now_us, int32_t *velocity_x_q16_16_per_s, int32_t *velocity_y_q16_16_per_s);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3577_touch-velocity-q_pc_touch_velocity_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_trajectory_trapezoid_step_q`

- Header: `include/pc_trajectory_trapezoid_step_q.h`
- Declaration: `bool pc_trajectory_trapezoid_step_q(int32_t position_q16, int32_t velocity_start_q16_per_s, int32_t velocity_end_q16_per_s, uint32_t dt_us, int32_t *position_out_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1442_trajectory-trapezoid-step-q_pc_trajectory_trapezoid_step_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ultimate_gain_q`

- Header: `include/pc_ultimate_gain_q.h`
- Declaration: `bool pc_ultimate_gain_q(int32_t relay_amplitude_q16_16, int32_t process_amplitude_q16_16, int32_t *gain_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2808_ultimate-gain-q_pc_ultimate_gain_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_weight_normalize_q`

- Header: `include/pc_weight_normalize_q.h`
- Declaration: `bool pc_weight_normalize_q(const uint32_t *weights,size_t count,uint32_t *normalized);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0655_weight-normalize-q_pc_weight_normalize_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_write_amplification_q`

- Header: `include/pc_write_amplification_q.h`
- Declaration: `bool pc_write_amplification_q(uint32_t physical_bytes, uint32_t host_bytes, uint32_t *waf_q16);`
- Header description: Encode physical_bytes / host_bytes as unsigned Q16.16, nearest-even. Zero host_bytes or an unrepresentable result fails without changing *waf_q16.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1668_write-amplification-q_pc_write_amplification_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_quat_normalize_q` — `include/roundmath/quat_normalize_q.h`; no definition found under this project's `src/`.
