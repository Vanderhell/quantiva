# Quantiva API reference

Quantiva exposes 150 callable functions in 148 self-contained public headers. Each declaration below is the installed C API. Fixed-point scales and parameter constraints are documented in adjacent header comments when present. Headers without a descriptive contract remain under review; no guarantees are inferred from names. See `AUDIT.md` for the current review status.

## API index

### `quantiva_aabb3_expand_i32`

Header: [`include/quantiva/aabb3_expand_i32.h`](../include/quantiva/aabb3_expand_i32.h)

```c
quantiva_aabb3_expand_i32(int32_t x0,int32_t y0,int32_t z0, int32_t x1,int32_t y1,int32_t z1,uint32_t amount, int32_t out[6]);
```

Verified contract: expands each axis of a valid closed AABB symmetrically by `amount`. Returns false for a null output, an invalid axis range, or arithmetic overflow, and writes nothing on failure. Direct coverage is recorded in the tests index.

### `quantiva_altitude_pressure_hint_q`

Header: [`include/quantiva/altitude_pressure_hint_q.h`](../include/quantiva/altitude_pressure_hint_q.h)

```c
quantiva_altitude_pressure_hint_q(uint32_t altitude_mm, uint32_t *pressure_pa);
```

Verified contract: accepts altitude in 0..11,000,000 mm. It linearly interpolates the built-in ISA troposphere pressure table at 50,000 mm intervals, using nearest-even integer rounding. Null output or altitude above the documented range returns false without modifying output.

### `quantiva_approx_convexity_check_q`

Header: [`include/quantiva/approx_convexity_check_q.h`](../include/quantiva/approx_convexity_check_q.h)

```c
quantiva_approx_convexity_check_q(const int32_t *values, size_t count);
```

Verified contract: tests discrete convexity by requiring adjacent first differences to be nondecreasing. Count is limited to 65,536; counts below three are convex. A NULL values pointer is accepted only when count is zero. Direct test: `tests/approx_metrics_differential.c` (100,000 fixed-seed cases).

### `quantiva_approx_max_error_q`

Header: [`include/quantiva/approx_max_error_q.h`](../include/quantiva/approx_max_error_q.h)

```c
quantiva_approx_max_error_q(const int32_t *reference, const int32_t *approximation, size_t count, uint32_t *max_error);
```

Verified contract: returns the maximum absolute difference between corresponding raw `int32_t` samples. Requires non-NULL arrays/output and count 1..65,536; output remains unchanged on failure. Direct test: `tests/approx_metrics_differential.c` (100,000 fixed-seed cases; independent widened subtraction).

### `quantiva_approx_merge_error_q`

Header: [`include/quantiva/approx_merge_error_q.h`](../include/quantiva/approx_merge_error_q.h)

```c
quantiva_approx_merge_error_q(const uint16_t *x, const int32_t *y, size_t count, quantiva_approx_merge_error_q_result *result);
```

Verified contract: for strictly increasing `uint16_t` x coordinates and 2..256 paired `int32_t` samples, returns the maximum absolute interior-sample deviation from the endpoint chord as an exact rational `numerator / denominator`, where denominator is `x[last]-x[0]`. Requires non-NULL pointers; failure preserves the result. Direct test: `tests/approx_metrics_differential.c` (100,000 fixed-seed cases, checked against an independent long-double chord calculation).

### `quantiva_approx_relative_error_q`

Header: [`include/quantiva/approx_relative_error_q.h`](../include/quantiva/approx_relative_error_q.h)

```c
quantiva_approx_relative_error_q(const int32_t *reference, const int32_t *approximation, size_t count, quantiva_approx_relative_error_q_result *result);
```

Verified contract: returns the largest absolute relative error among paired samples as a numerator/denominator ratio. Requires count 1..65,536, non-NULL arrays/output and every reference sample nonzero; failure preserves the result. Ties keep the first maximum. Direct test: `tests/approx_metrics_differential.c` (100,000 fixed-seed cases against long-double ratios).

### `quantiva_approx_rms_error_q`

Header: [`include/quantiva/approx_rms_error_q.h`](../include/quantiva/approx_rms_error_q.h)

```c
quantiva_approx_rms_error_q(const int16_t *reference, const int16_t *approximation, size_t count, uint32_t *rms_error);
```

Verified contract: returns the RMS absolute difference in raw `int16_t` codes for count 1..65,536, rounded to nearest integer with ties to even. Requires non-NULL arrays/output; failure leaves the output unchanged. Direct test: `tests/approx_metrics_differential.c` (100,000 fixed-seed cases against long-double square-root reference).

### `quantiva_bezier_eval2_q`

Header: [`include/quantiva/bezier_eval2_q.h`](../include/quantiva/bezier_eval2_q.h)

```c
quantiva_bezier_eval2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t_q0_16,int16_t*out);
```

Verified contract: evaluates the quadratic Bezier polynomial for int16 control points and `t` in Q0.16 `[0,65536]`. Uses widened integer evaluation and one nearest-even rounding to the output code. NULL output or invalid `t` fails without changing output. Direct test: `tests/bezier_eval2_q_test_candidate.c`, deterministic systematic grid and seeded cases against a long-double polynomial reference; the test also checks the convex-hull property.

### `quantiva_bezier_eval3_q`

Header: [`include/quantiva/bezier_eval3_q.h`](../include/quantiva/bezier_eval3_q.h)

```c
quantiva_bezier_eval3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int16_t*out);
```

Verified contract: evaluates the cubic Bezier curve by staged de Casteljau interpolation for int16 controls and Q0.16 `t` in `[0,65536]`; each interpolation rounds nearest-even, so results can differ from a single final rounding of the exact cubic polynomial. NULL output or invalid `t` fails unchanged. Direct test: `tests/bezier_eval3_q_test_candidate.c`, deterministic systematic and seeded cases against an independent long-double polynomial reference with a 3-code test tolerance and convex-hull check.

### `quantiva_bit_autocorr1_q`

Header: [`include/quantiva/bit_autocorr1_q.h`](../include/quantiva/bit_autocorr1_q.h)

```c
quantiva_bit_autocorr1_q(uint32_t word, int32_t *autocorrelation_q16);
```

Verified contract: computes the centered binary autocorrelation of a 32-bit sample sequence at lag 1, scaled to Q16.16 and rounded nearest-even. Constant all-zero/all-one words are rejected because variance is zero; NULL output also fails without writing. `tests/bit_autocorrelation_differential.c` compares against direct centered-sample covariance/energy for all 16-bit low-word values and 100,000 seeded words, plus boundaries. GCC Debug/Release targeted CTest PASS.

### `quantiva_bit_autocorr2_q`

Header: [`include/quantiva/bit_autocorr2_q.h`](../include/quantiva/bit_autocorr2_q.h)

```c
quantiva_bit_autocorr2_q(uint32_t word, int32_t *autocorrelation_q16);
```

Verified contract: computes the centered binary autocorrelation at lag 2 for the 32-bit sequence, scaled to Q16.16 and rounded nearest-even; the denominator is the full-word variance. Constant words and NULL output fail without writing. `tests/bit_autocorrelation_differential.c` uses an independent direct centered-sample reference for all 16-bit low-word values and 100,000 seeded words, plus boundaries. GCC Debug/Release targeted CTest PASS.

### `quantiva_cap_from_charge_time_q`

Header: [`include/quantiva/cap_from_charge_time_q.h`](../include/quantiva/cap_from_charge_time_q.h)

```c
quantiva_cap_from_charge_time_q(uint32_t current_uA, uint32_t elapsed_us, uint32_t delta_voltage_mV, uint64_t *capacitance_nF);
```

Verified contract: estimates capacitance in nF as `current_uA * elapsed_us / delta_voltage_mV`, nearest integer with ties to even. The full uint32 product fits uint64. A zero voltage delta or NULL output fails unchanged. Direct test: `tests/sensor_metric_differential.c`, 100,000 fixed-seed cases plus maximum product and rounding ties.

### `quantiva_cap_proximity_score_q`

Header: [`include/quantiva/cap_proximity_score_q.h`](../include/quantiva/cap_proximity_score_q.h)

```c
quantiva_cap_proximity_score_q(int32_t touch_delta, int32_t detect_threshold, int32_t full_contact_threshold, uint32_t *score_q16_16);
```

Verified contract: clamps touch delta to a Q16.16 score in `[0,65536]` between strictly increasing signed thresholds; interior points are linearly mapped and rounded nearest-even. Invalid thresholds or NULL output fail unchanged. Direct test: `tests/sensor_metric_differential.c`, 100,000 fixed-seed cases plus full `int32_t` threshold span.

### `quantiva_charge_balance_need_q`

Header: [`include/quantiva/charge_balance_need_q.h`](../include/quantiva/charge_balance_need_q.h)

```c
quantiva_charge_balance_need_q(const int32_t *cell_q, size_t count, uint32_t *spread_q);
```

Returns the signed Q-value spread `max(cell_q[0..count-1]) - min(...)` as `uint32_t`; the full `int32_t` range is representable, including `INT32_MIN` through `INT32_MAX`. Requires a non-NULL input array, `count` 2..32 and non-NULL output. Failure leaves output unchanged; the output must not overlap the input array. Direct check: `tests/direct_coverage_gaps.c`.

### `quantiva_chebyshev_eval_q`

Header: [`include/quantiva/chebyshev_eval_q.h`](../include/quantiva/chebyshev_eval_q.h)

```c
quantiva_chebyshev_eval_q(const int16_t *coeff_q15,size_t count,int32_t x_q15,int32_t *out_q15);
```

Evaluates the Chebyshev series `sum(coeff_q15[k] * T_k(x))`, where coefficients and `x_q15` use Q15 scaling and `x_q15` must be in `[-32768,32768]` ([-1,1]). The coefficient count must be 1..16. Clenshaw recurrence intermediates are rounded to nearest-even; the final value is returned as an `int32_t` Q15-scaled result. NULL pointers or invalid ranges fail without changing output. Direct differential test: [`chebyshev_eval_q_test_candidate.c`](../tests/chebyshev_eval_q_test_candidate.c), using an independent `long double` recurrence and deterministic samples.

### `quantiva_compress_savings_q`

Header: [`include/quantiva/compress_savings_q.h`](../include/quantiva/compress_savings_q.h)

```c
quantiva_compress_savings_q(uint32_t original_bytes, uint32_t compressed_bytes, int32_t *savings_q16);
```

Verified contract: returns signed Q16.16 `(original_bytes-compressed_bytes)/original_bytes`, with nearest-even rounding. `original_bytes` must be nonzero; values outside `int32_t` representation are rejected and output is unchanged on failure. Direct test: `tests/sensor_metric_differential.c`, 100,000 fixed-seed cases and representation boundaries.

### `quantiva_constant_accel_predict_q`

Header: [`include/quantiva/constant_accel_predict_q.h`](../include/quantiva/constant_accel_predict_q.h)

```c
quantiva_constant_accel_predict_q(int32_t position_q16_16, int32_t velocity_q16_16_per_s, int32_t acceleration_q16_16_per_s2, uint32_t dt_us, int32_t *predicted_q16_16);
```

Verified contract: predicts Q16.16 position as current position plus separately nearest-even-rounded velocity and half-acceleration displacement terms. `dt_us` must be at most 65,535; result overflow or NULL output fails without changing output. Direct test: `tests/sensor_metric_differential.c`, 100,000 fixed-seed moderate-range cases and boundary/error checks. The time limit bounds each input product; it does not claim model accuracy for a physical system.

### `quantiva_control_output_clamp_i32`

Header: [`include/quantiva/control_output_clamp_i32.h`](../include/quantiva/control_output_clamp_i32.h)

```c
quantiva_control_output_clamp_i32(int32_t value, int32_t lower, int32_t upper, int32_t *output);
```

Clamps `value` to the inclusive interval `[lower, upper]`. The bounds must satisfy `lower <= upper`, and `output` must be non-NULL. Invalid arguments return `false` without changing the output; otherwise the clamped value is written and the function returns `true`. Direct check: `tests/direct_coverage_gaps.c`.

### `quantiva_cpx_add_q`

Header: [`include/quantiva/cpx_add_q.h`](../include/quantiva/cpx_add_q.h)

```c
quantiva_cpx_add_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, quantiva_cpx_q *result);
```

Adds real and imaginary components independently without rescaling. Both operands use the same caller-defined Q scale. NULL pointers or an exact sum outside int32_t fail without changing output. Inputs may alias output.

### `quantiva_cpx_clamp_mag_q`

Header: [`include/quantiva/cpx_clamp_mag_q.h`](../include/quantiva/cpx_clamp_mag_q.h)

```c
quantiva_cpx_clamp_mag_q(const quantiva_cpx_q *input, uint32_t max_magnitude, quantiva_cpx_q *result);
```

If the integer norm is within max_magnitude, copies the input; otherwise rescales by max_magnitude / ceil(sqrt(real^2+imag^2)) and truncates components toward zero. NULL pointers fail unchanged; in-place use is supported. Direct test: tests/cpx_clamp_mag_q_differential.c (100,000 fixed-seed cases).

### `quantiva_cpx_conj_q`

Header: [`include/quantiva/cpx_conj_q.h`](../include/quantiva/cpx_conj_q.h)

```c
quantiva_cpx_conj_q(const quantiva_cpx_q *input, quantiva_cpx_q *result);
```

Returns (real, -imag). NULL pointers or imag == INT32_MIN fail because the conjugated component is not representable; output remains unchanged. Exact in-place use is supported.

### `quantiva_cpx_correlate2_q`

Header: [`include/quantiva/cpx_correlate2_q.h`](../include/quantiva/cpx_correlate2_q.h)

```c
quantiva_cpx_correlate2_q(const quantiva_cpx_q a[2], const quantiva_cpx_q b[2], unsigned fractional_bits, quantiva_cpx_q *result);
```

Computes the two-term sum a[k]*conjugate(b[k]) for k=0,1 and rounds each final component once to nearest-even after division by 2^fractional_bits. fractional_bits must be 0..31. Invalid pointers/scale or unrepresentable result fail unchanged; caller supplies two elements per input array.

### `quantiva_cpx_div_q`

Header: [`include/quantiva/cpx_div_q.h`](../include/quantiva/cpx_div_q.h)

```c
quantiva_cpx_div_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, unsigned fractional_bits, quantiva_cpx_q *result);
```

Divides same-scale complex values into the same Q scale with nearest-even rounding. fractional_bits must be 0..31. NULL, invalid scale, zero divisor, or unrepresentable result fails without changing output. Inputs are read before assignment, supporting output aliasing either input.

### `quantiva_cpx_dot_q`

Header: [`include/quantiva/cpx_dot_q.h`](../include/quantiva/cpx_dot_q.h)

```c
quantiva_cpx_dot_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, unsigned fractional_bits, quantiva_cpx_q *result);
```

Computes the Hermitian product conjugate(a)*b, rounding each result component once to nearest-even after division by 2^fractional_bits. fractional_bits must be 0..31. NULL, invalid scale or unrepresentable result fails unchanged.

### `quantiva_cpx_mag2_q`

Header: [`include/quantiva/cpx_mag2_q.h`](../include/quantiva/cpx_mag2_q.h)

```c
quantiva_cpx_mag2_q(const quantiva_cpx_q *value, unsigned fractional_bits, uint32_t *magnitude_squared_q);
```

Returns nearest-even rounding of (real^2+imag^2)/2^fractional_bits in uint32_t. fractional_bits must be 0..31. NULL, invalid scale, or rounded result above UINT32_MAX fails without writing output.

### `quantiva_cpx_mag_q`

Header: [`include/quantiva/cpx_mag_q.h`](../include/quantiva/cpx_mag_q.h)

```c
quantiva_cpx_mag_q(const quantiva_cpx_q *value, uint32_t *magnitude_q);
```

Returns the Euclidean magnitude of the raw components rounded to the nearest integer; an exact half tie cannot occur for integer squared magnitudes. Result is raw component units and fits uint32_t over all int32_t inputs. NULL pointers fail without writing.

### `quantiva_cpx_mul_q`

Header: [`include/quantiva/cpx_mul_q.h`](../include/quantiva/cpx_mul_q.h)

```c
quantiva_cpx_mul_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, unsigned fractional_bits, quantiva_cpx_q *result);
```

Multiplies same-scale complex values and returns the product in that scale. fractional_bits must be 0..31. Each exact component numerator is rounded once to nearest-even after division by 2^fractional_bits. NULL, invalid scale, or int32_t output overflow fails unchanged; output may alias either input.

### `quantiva_cpx_normalize_q`

Header: [`include/quantiva/cpx_normalize_q.h`](../include/quantiva/cpx_normalize_q.h)

```c
quantiva_cpx_normalize_q(const quantiva_cpx_q *input, quantiva_cpx_q *output);
```

Normalizes components into signed Q1.30. A zero vector or NULL pointer fails unchanged. The implementation rescales by the largest magnitude, rounds the integer norm to nearest, and rounds component division to nearest-even. Exact input/output aliasing is supported.

### `quantiva_cpx_peak_power_q`

Header: [`include/quantiva/cpx_peak_power_q.h`](../include/quantiva/cpx_peak_power_q.h)

```c
quantiva_cpx_peak_power_q(const quantiva_cpx_q *samples, size_t count, uint64_t *peak_power);
```

Returns the maximum exact raw real^2+imag^2 power across count samples; uint64_t output has twice the component fractional-bit scale. NULL pointers or zero count fail without changing output. Caller supplies a valid count-element array.

### `quantiva_cpx_power_q`

Header: [`include/quantiva/cpx_power_q.h`](../include/quantiva/cpx_power_q.h)

```c
quantiva_cpx_power_q(const quantiva_cpx_q *base, uint32_t exponent, unsigned fractional_bits, quantiva_cpx_q *result);
```

Computes a nonnegative integer power by exponentiation by squaring; each internal product uses cpx_mul nearest-even rounding. fractional_bits must be 0..31. Exponent zero returns (1<<fractional_bits,0), except Q31 where unity is not representable. Any failure leaves output unchanged.

### `quantiva_cpx_recip_q`

Header: [`include/quantiva/cpx_recip_q.h`](../include/quantiva/cpx_recip_q.h)

```c
quantiva_cpx_recip_q(const quantiva_cpx_q *input, unsigned fractional_bits, quantiva_cpx_q *result);
```

Returns the reciprocal in the input's same Q scale using nearest-even rounding. fractional_bits must be 0..31. NULL, invalid scale, zero input, or unrepresentable output fails unchanged. Exact in-place use is supported.

### `quantiva_cpx_rms_q`

Header: [`include/quantiva/cpx_rms_q.h`](../include/quantiva/cpx_rms_q.h)

```c
quantiva_cpx_rms_q(const quantiva_cpx_q *samples, uint32_t count, uint32_t *rms);
```

Returns nearest-integer rounding of sqrt(sum(real^2+imag^2)/count), in raw component units. NULL pointers or count zero fail without writing. Caller supplies a valid array of count samples.

### `quantiva_cpx_rotate_q`

Header: [`include/quantiva/cpx_rotate_q.h`](../include/quantiva/cpx_rotate_q.h)

```c
quantiva_cpx_rotate_q(const quantiva_cpx_q *input, uint32_t angle_turns_q0_32, quantiva_cpx_q *output);
```

Rotates raw signed components counterclockwise by an unsigned Q0.32 turn angle (modulo 2^32). Uses a fixed 30-iteration integer CORDIC and nearest-even output conversion; this is approximate and no global error bound is claimed here. NULL or an unrepresentable result fails unchanged; exact in-place use is supported.

### `quantiva_cpx_sub_q`

Header: [`include/quantiva/cpx_sub_q.h`](../include/quantiva/cpx_sub_q.h)

```c
quantiva_cpx_sub_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, quantiva_cpx_q *result);
```

Subtracts real and imaginary components independently without rescaling. Same caller-defined Q scale is required. NULL pointers or an exact difference outside int32_t fail unchanged. Inputs may alias output.

### `quantiva_cpx_symbol_slicer_q`

Header: [`include/quantiva/cpx_symbol_slicer_q.h`](../include/quantiva/cpx_symbol_slicer_q.h)

```c
quantiva_cpx_symbol_slicer_q(quantiva_cpx_q sample, const quantiva_cpx_q *constellation, size_t count, size_t *selected_index);
```

Selects the entry with minimum exact squared Euclidean distance; ties select the lowest index. NULL pointers or zero count fail without changing selected_index. Caller owns an array containing count entries.

### `quantiva_cubic_hermite_monotone_q`

Header: [`include/quantiva/cubic_hermite_monotone_q.h`](../include/quantiva/cubic_hermite_monotone_q.h)

```c
quantiva_cubic_hermite_monotone_q(int16_t y0_q15, int16_t y1_q15, int32_t tangent0_q15, int32_t tangent1_q15, uint32_t t_q0_16, int16_t *value_q15);
```

Symmetrically expands a closed 3D integer box by `amount` on all six faces. Each lower coordinate must be no greater than its matching upper coordinate, and every expanded coordinate must fit `int32_t`. A NULL output or invalid box/overflow returns `false` without writing any element; success writes `[x0,y0,z0,x1,y1,z1]`. Direct test: [`aabb3_expand_i32_test_c.c`](../tests/aabb3_expand_i32_test_c.c).

### `quantiva_decimal_is_power10_u32`

Header: [`include/quantiva/decimal_is_power10_u32.h`](../include/quantiva/decimal_is_power10_u32.h)

```c
quantiva_decimal_is_power10_u32(uint32_t value);
```

Returns `true` exactly when `value` is one of 1, 10, 100, …, 1,000,000,000. Zero and all other `uint32_t` values return `false`. Direct test: [`decimal_is_power10_u32_test_c.c`](../tests/decimal_is_power10_u32_test_c.c), with exhaustive 16-bit and seeded full-width cases.

### `quantiva_decimal_next_power10_u32`

Header: [`include/quantiva/decimal_next_power10_u32.h`](../include/quantiva/decimal_next_power10_u32.h)

```c
quantiva_decimal_next_power10_u32(uint32_t value, uint32_t *result);
```

Returns the least power of ten greater than or equal to `value`; zero maps to 1. The largest result is 1,000,000,000. A NULL output or a value above that maximum returns `false` without changing output. Direct test: [`decimal_next_power10_u32_test_c.c`](../tests/decimal_next_power10_u32_test_c.c), including exhaustive 16-bit, seeded full-width and output-preservation cases.

### `quantiva_decimal_prev_power10_u32`

Header: [`include/quantiva/decimal_prev_power10_u32.h`](../include/quantiva/decimal_prev_power10_u32.h)

```c
quantiva_decimal_prev_power10_u32(uint32_t value, uint32_t *result);
```

Returns the greatest power of ten less than or equal to `value`; valid inputs are 1..`UINT32_MAX`, with results in 1..1,000,000,000. Zero or a NULL output returns `false` without changing output. Direct test: [`decimal_prev_power10_u32_test_c.c`](../tests/decimal_prev_power10_u32_test_c.c), including exhaustive 16-bit, seeded full-width and output-preservation cases.

### `quantiva_dewpoint_hint_q`

Header: [`include/quantiva/dewpoint_hint_q.h`](../include/quantiva/dewpoint_hint_q.h)

```c
quantiva_dewpoint_hint_q(uint16_t relative_humidity_bp, int16_t air_temperature_centi_c, int16_t *dewpoint_centi_c);
```

Estimates dew point in centi-degrees Celsius using an integer Buck-style humidity model. Relative humidity must be 1..10,000 basis points and air temperature 0..5,000 centi-degrees C. At 10,000 basis points the result equals the air temperature. Other accepted cases use the library's Q16.16 logarithm approximation and nearest-even intermediate/result rounding; this API does not claim a formal error bound. NULL output or invalid input returns `false` without modifying it. Direct check: `tests/direct_coverage_gaps.c`.

### `quantiva_dice_bits_q`

Header: [`include/quantiva/dice_bits.h`](../include/quantiva/dice_bits.h)

```c
quantiva_dice_bits_q(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *score_q16);
```

Treats the low `bit_count` bits of `a` and `b` as sets. Returns their Dice coefficient `2*popcount(a&b)/(popcount(a)+popcount(b))` in unsigned Q16.16 (`65536` is 1.0), rounded to nearest-even. `bit_count` must be 1..32 and `score_q16` must be non-NULL; invalid input returns `false` without writing the output. If both masked sets are empty, the score is defined as 1.0. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_error_feedback_quantize_i32`

Header: [`include/quantiva/error_feedback_quantize_i32.h`](../include/quantiva/error_feedback_quantize_i32.h)

```c
quantiva_error_feedback_quantize_i32(int32_t input, int32_t step, int32_t *residual, int32_t *quantized);
```

Adds the caller's signed residual to `input`, rounds the adjusted value to the nearest multiple of positive `step` with ties-to-even, and returns both that multiple in `quantized` and the new error (`adjusted - quantized`) in `residual`. It rejects nonpositive steps, NULL outputs, or results that cannot be represented by `int32_t`; failure leaves both outputs unchanged. The residual is caller-owned state and should be retained between samples. Direct boundary/state checks: [`error_feedback_quantize_i32_test_basic.c`](../tests/error_feedback_quantize_i32_test_basic.c).

### `quantiva_eth_serialization_delay_q`

Header: [`include/quantiva/eth_serialization_delay_q.h`](../include/quantiva/eth_serialization_delay_q.h)

```c
quantiva_eth_serialization_delay_q(uint32_t serialized_bits, uint32_t link_rate_bps, uint64_t *delay_ns);
```

Converts an already selected serialized bit count to nanoseconds: `serialized_bits * 1,000,000,000 / link_rate_bps`, rounded to nearest with ties to even. Any uint32 bit count is accepted; `link_rate_bps` must be nonzero and output non-NULL. Invalid input returns `false` without changing the output. Queueing, propagation and inter-frame idle time are excluded. Direct tests: `tests/eth_serialization_delay_q_test_rm_eth_serialization_delay_q.c` and `tests/eth_serialization_delay_q_differential_driver.c`.

### `quantiva_harvest_storage_margin_uJ`

Header: [`include/quantiva/harvest_storage_margin.h`](../include/quantiva/harvest_storage_margin.h)

```c
quantiva_harvest_storage_margin_uJ(uint32_t capacitance_mF, uint32_t storage_mV, uint32_t floor_mV, uint32_t load_mW, uint32_t duration_ms, uint32_t efficiency_permille, int64_t *margin_uJ);
```

Verified contract: returns the conservative usable capacitor-energy margin in microjoules: stored energy is floored from `C_mF * (Vstorage_mV^2 - Vfloor_mV^2) / 2000`, while load energy is rounded upward from `load_mW * duration_ms * 1000 / efficiency_permille`. Bounds are capacitance 1..1,000,000 mF, storage voltage 1..100,000 mV, floor below storage, load and duration at most 1,000,000, and efficiency 1..1,000 permille. Invalid inputs or NULL output fail without modifying output. Direct tests: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c) and [`harvest_storage_margin_reference.c`](../tests/harvest_storage_margin_reference.c), which checks 100,000 fixed-seed valid parameter tuples against an independent quotient/remainder reference, maximum valid bounds, invalid boundaries and failure preservation. GCC Debug/Release targeted CTest PASS.

### `quantiva_quadrature_nco_q`

Header: [`include/quantiva/quadrature_nco_q.h`](../include/quantiva/quadrature_nco_q.h)

```c
quantiva_quadrature_nco_q(const int32_t *sine_table, uint32_t count, uint32_t *phase, uint32_t increment, int32_t *i_sample, int32_t *q_sample);
```

Verified contract: reads sine at the caller's Q0.32 turn phase for I and at phase plus one quarter turn modulo 2^32 for Q, then advances the caller-owned phase by `increment` modulo 2^32. It requires a non-NULL table with nonzero count and non-NULL phase/output pointers; writable objects must not overlap. If either lookup fails, outputs and phase remain unchanged. Direct test: [`quadrature_nco_q_test_quadrature_nco.c`](../tests/quadrature_nco_q_test_quadrature_nco.c).

### `quantiva_frame_efficiency_q`

Header: [`include/quantiva/frame_efficiency_q.h`](../include/quantiva/frame_efficiency_q.h)

```c
quantiva_frame_efficiency_q(uint32_t payload_bytes, uint32_t total_bytes, unsigned fractional_bits, uint32_t *efficiency);
```

Computes payload efficiency as `payload_bytes / total_bytes` in unsigned Q format with `fractional_bits` fractional bits, rounded to nearest-even. Requires `total_bytes > 0`, `payload_bytes <= total_bytes`, `fractional_bits <= 31`, and non-NULL output. Invalid input returns `false` without modifying output. Direct checks: `tests/frame_efficiency_q_emit_vectors.c` and `tests/frame_efficiency_q_test_frame_efficiency_composition.c`.

### `quantiva_frugal_quantile_i32_init`

Header: [`include/quantiva/frugal.h`](../include/quantiva/frugal.h)

```c
quantiva_frugal_quantile_i32_init(quantiva_frugal_quantile_i32_state *state, uint16_t p_q16);
```

Initializes a caller-owned frugal quantile estimator. `p_q16` is a Q0.16 probability strictly between 0 and 1, encoded as 1..65535. On success the estimate is reset to zero and the state is marked uninitialized; the first successful step adopts its sample exactly. A NULL state or zero probability returns `false` without modifying state. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_frugal_quantile_i32_step`

Header: [`include/quantiva/frugal.h`](../include/quantiva/frugal.h)

```c
quantiva_frugal_quantile_i32_step(quantiva_frugal_quantile_i32_state *state, int32_t sample, uint16_t random_q16);
```

Updates a caller-owned frugal quantile estimate from one signed 32-bit sample. The first call initializes the estimate to the sample and does not use `random_q16`; later calls move the estimate by one raw integer code toward a sample with probability `p` for upward movement and `1-p` for downward movement, using the supplied 16-bit random value. The state must have been initialized with a nonzero `p_q16`; NULL or zero-probability state returns `false` without modifying it. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_gate_counter_hz_q`

Header: [`include/quantiva/gate_counter_hz_q.h`](../include/quantiva/gate_counter_hz_q.h)

```c
quantiva_gate_counter_hz_q(uint32_t cycles, uint32_t timer_hz, uint32_t gate_ticks, uint32_t *frequency_q16);
```

Verified contract: computes `cycles * timer_hz / gate_ticks` as unsigned Q16.16 Hz, rounded nearest-even. `gate_ticks` must be nonzero; NULL output or a result not representable in `uint32_t` fails without modifying output. Direct test: [`gate_counter_hz_q_test_gate_counter_hz_q.c`](../tests/gate_counter_hz_q_test_gate_counter_hz_q.c).

### `quantiva_geometric_cdf_q`

Header: [`include/quantiva/geometric_cdf_q.h`](../include/quantiva/geometric_cdf_q.h)

```c
quantiva_geometric_cdf_q(uint32_t probability_q16,uint32_t failures,uint32_t *cdf_q16);
```

Verified contract: computes the Q16.16 geometric CDF `1 - (1-p)^(failures+1)`, where `probability_q16` is in [0,65536] and `failures` is any `uint32_t`. The fixed-point exponentiation rounds each Q32.32 product to nearest-even, then rounds the result to Q16.16. NULL output or probability above 65536 fails without modifying output. Direct test: [`geometric_cdf_q_experiment.c`](../tests/geometric_cdf_q_experiment.c). Approximation error is input-dependent; no global bound is claimed.

### `quantiva_geometric_pmf_q`

Header: [`include/quantiva/geometric_pmf_q.h`](../include/quantiva/geometric_pmf_q.h)

```c
quantiva_geometric_pmf_q(uint32_t probability_q16,uint32_t failures,uint32_t *mass_q16);
```

Verified contract: computes the Q16.16 geometric probability mass `p * (1-p)^failures`, where `probability_q16` is in [0,65536] and `failures` is any `uint32_t`. The fixed-point exponentiation rounds each Q32.32 product to nearest-even, followed by nearest-even conversion to Q16.16. NULL output or probability above 65536 fails without modifying output. Direct test: [`geometric_pmf_q_experiment.c`](../tests/geometric_pmf_q_experiment.c). Approximation error is input-dependent; no global bound is claimed.

### `quantiva_goodput_q`

Header: [`include/quantiva/goodput_q.h`](../include/quantiva/goodput_q.h)

```c
quantiva_goodput_q(uint32_t payload_bytes, uint32_t elapsed_ticks, uint32_t timer_hz, uint32_t *goodput_q16);
```

Computes payload throughput in unsigned Q16.16 units per second as `payload_bytes * timer_hz / elapsed_ticks`, rounded to nearest-even. `elapsed_ticks` and `timer_hz` must be nonzero and output non-NULL. A result above `UINT32_MAX` is rejected; all failures preserve output. Direct test: [`goodput_q_test_goodput.c`](../tests/goodput_q_test_goodput.c).

### `quantiva_halflife_from_decay_q`

Header: [`include/quantiva/halflife_from_decay_q.h`](../include/quantiva/halflife_from_decay_q.h)

```c
quantiva_halflife_from_decay_q(uint32_t retention_q16, uint32_t *half_life_steps);
```

Verified contract: inverts Q0.16 retention in [32768,65535] to the nearest-even integer half-life in update steps, using `half_life = ln(0.5) / ln(retention / 65536)`. Unity and values outside the domain, or a NULL output pointer, fail without modifying output. The implementation uses a fixed-point logarithm approximation; no global approximation bound is claimed. Direct test: [`halflife_from_decay_q_test_halflife.c`](../tests/halflife_from_decay_q_test_halflife.c).

### `quantiva_heat_index_hint_q`

Header: [`include/quantiva/heat_index_hint_q.h`](../include/quantiva/heat_index_hint_q.h)

```c
quantiva_heat_index_hint_q(int16_t air_temperature_centi_f, uint16_t relative_humidity_bp, int16_t *heat_index_centi_f);
```

Verified contract: estimates heat index using the documented National Weather Service calculation. Temperature input/output are centi-degrees Fahrenheit, accepted temperature is 40..112 °F, and relative humidity is 0..10,000 basis points. The implementation uses fixed-point intermediates and nearest-even rounding, applies the low-heat preliminary estimate or the Rothfusz regression with the documented humidity adjustments, and returns false for invalid input or NULL output without writing. Direct test: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c); this test reference does not establish a global approximation-error bound.

### `quantiva_interp_extrapolate_q`

Header: [`include/quantiva/interp_extrapolate_q.h`](../include/quantiva/interp_extrapolate_q.h)

```c
quantiva_interp_extrapolate_q(int16_t y0_q15,int16_t y1_q15,int32_t t_q16,int32_t*out_q15);
```

Verified contract: evaluates `y0 + (y1-y0)*t/65536` for Q1.15 `int16_t` endpoints and signed Q16.16 parameter `t`. Values outside [0,1] extrapolate. The result is rounded to nearest-even and returned in `int32_t` so extrapolated values may exceed the endpoint type's range. NULL output or a result outside `int32_t` fails without modifying output. Direct test: [`interp_extrapolate_q_test_candidate.c`](../tests/interp_extrapolate_q_test_candidate.c).

### `quantiva_jaccard_bits_q`

Header: [`include/quantiva/jaccard_bits.h`](../include/quantiva/jaccard_bits.h)

```c
quantiva_jaccard_bits_q(uint32_t a, uint32_t b, unsigned bit_count, uint32_t *score_q16);
```

Computes the Jaccard similarity `popcount(a&b)/popcount(a|b)` over the low `bit_count` bits and returns it in unsigned Q16.16 (`65536` is 1.0), rounded to nearest-even. `bit_count` must be 1..32 and `score_q16` must be non-NULL; invalid input returns `false` without writing the output. Two empty masked sets have similarity 1.0. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_kalman2_cov_update_q`

Header: [`include/quantiva/kalman2_cov_update_q.h`](../include/quantiva/kalman2_cov_update_q.h)

```c
quantiva_kalman2_cov_update_q(const quantiva_kalman2_cov_q *prior, int32_t gain_pos_q16_16, int32_t gain_vel_q16_16, int32_t measurement_variance_q16_16, quantiva_kalman2_cov_q *posterior);
```

Verified contract: applies the Joseph covariance update for scalar position observation H=[1,0] to a caller-supplied symmetric Q16.16 covariance. The prior must be positive semidefinite, position gain must be 0..65536, and measurement variance must be nonnegative. It rounds each fixed-point multiplication to nearest-even and rejects intermediate/final overflow or a non-PSD result. NULL pointers or any rejection preserve the posterior output. Direct tests: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c) and [`kalman2_cov_update_reference.c`](../tests/kalman2_cov_update_reference.c), which covers 100,000 fixed-seed PSD covariance tuples against an independent long-double Joseph-form reference (maximum permitted staged-rounding difference: 4 Q16.16 codes), aliasing, invalid inputs, and failure preservation. GCC and MSVC Debug/Release targeted CTest PASS.

### `quantiva_kalman2_gain_vel_q`

Header: [`include/quantiva/kalman2_gain_vel_q.h`](../include/quantiva/kalman2_gain_vel_q.h)

```c
quantiva_kalman2_gain_vel_q(int32_t p00_q16_16, int32_t p01_q16_16, int32_t measurement_variance_q16_16, int32_t *gain_vel_q16_16);
```

Verified contract: computes the signed Q16.16 velocity cross-gain `P01/(P00+R)`, using the full widened sum and nearest-even rounding. `P00` and measurement variance `R` must be nonnegative with positive sum; NULL output or an unrepresentable result fails without modifying output. Direct test: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_kalman2_update_vel_q`

Header: [`include/quantiva/kalman2_update_vel_q.h`](../include/quantiva/kalman2_update_vel_q.h)

```c
quantiva_kalman2_update_vel_q(int32_t velocity_pred_q16_16, int32_t position_pred_q16_16, int32_t position_meas_q16_16, int32_t velocity_gain_q16_16, int32_t *velocity_next_q16_16);
```

Verified contract: applies the signed Q16.16 cross-gain correction `velocity_pred + gain_vel*(position_meas-position_pred)` with nearest-even division by 65536. Any `int32_t` input gain is accepted; NULL output or a final result outside `int32_t` fails without modifying output. Direct test: [`kalman2_update_vel_q_sanitizer_smoke.c`](../tests/kalman2_update_vel_q_sanitizer_smoke.c).

### `quantiva_lagrange2_q`

Header: [`include/quantiva/lagrange2_q.h`](../include/quantiva/lagrange2_q.h)

```c
quantiva_lagrange2_q(int16_t y_minus1_q15,int16_t y0_q15,int16_t y1_q15, uint32_t t_q0_16,int16_t *out_q15);
```

Verified contract: evaluates the quadratic Lagrange interpolant through samples at t=-1, 0, and 1, using Q1.15 `int16_t` samples and Q0.16 `t` in [0,1]. It evaluates the exact widened polynomial and rounds once to nearest-even Q1.15. NULL output or invalid `t` fails; an unrepresentable result also fails without modifying output. Direct test: [`lagrange2_q_test_candidate.c`](../tests/lagrange2_q_test_candidate.c), using a long-double polynomial reference, systematic grid and seeded cases.

### `quantiva_lagrange3_q`

Header: [`include/quantiva/lagrange3_q.h`](../include/quantiva/lagrange3_q.h)

```c
quantiva_lagrange3_q(int16_t ym1_q15,int16_t y0_q15,int16_t y1_q15, int16_t y2_q15,uint32_t t_q0_16,int16_t *out_q15);
```

Verified contract: evaluates the cubic Lagrange interpolant through sample nodes -1, 0, 1, and 2, using Q1.15 `int16_t` samples and Q0.16 `t` in [0,1]. Fixed-point Horner stages use nearest-even rounding, so the result follows staged evaluation rather than one exact-polynomial rounding. NULL output or invalid `t` fails; an unrepresentable result fails without modifying output. Direct test: [`lagrange3_q_test_candidate.c`](../tests/lagrange3_q_test_candidate.c), compared with a long-double Lagrange reference over systematic and seeded cases.

### `quantiva_linear_interp_ratio_i32`

Header: [`include/quantiva/linear_interp_ratio_i32.h`](../include/quantiva/linear_interp_ratio_i32.h)

```c
quantiva_linear_interp_ratio_i32(int32_t a, int32_t b, uint32_t numerator, uint32_t denominator, int32_t *result);
```

Verified contract: linearly interpolates from signed `a` to `b` at the rational fraction `numerator/denominator`, requiring a nonzero denominator and `numerator <= denominator`. The exact widened interpolation is rounded to nearest-even; the result remains between the endpoints. NULL output or invalid fraction parameters fail without modifying output. Direct tests: [`linear_interp_ratio_differential.c`](../tests/linear_interp_ratio_differential.c) and [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_lut_compression_ratio_q`

Header: [`include/quantiva/lut_compression_ratio_q.h`](../include/quantiva/lut_compression_ratio_q.h)

```c
quantiva_lut_compression_ratio_q(uint32_t original_bytes, uint32_t compressed_bytes, unsigned fractional_bits, uint32_t *ratio_q);
```

Verified contract: computes `original_bytes / compressed_bytes` in unsigned Q format with `fractional_bits` 0..31, rounding nearest-even. A zero compressed size, invalid fractional-bit count, NULL output, or rounded result above `UINT32_MAX` fails without modifying output. Direct test: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_lut_quantize_values_i32`

Header: [`include/quantiva/lut_quantize_values_i32.h`](../include/quantiva/lut_quantize_values_i32.h)

```c
quantiva_lut_quantize_values_i32(const int32_t *input, size_t count, int32_t lower, int32_t upper, uint32_t levels, uint16_t *output);
```

Verified contract: maps each input in the inclusive range `[lower, upper]` to the nearest-even code in `[0, levels-1]`, where `lower < upper` and `2 <= levels <= 65536`. Inputs outside the range reject the whole call; the implementation validates every input before writing any output. For nonzero count, both arrays must be non-NULL and disjoint. With count zero, NULL arrays are allowed. Direct test: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_mod_lerp_u32`

Header: [`include/quantiva/mod_lerp_u32.h`](../include/quantiva/mod_lerp_u32.h)

```c
quantiva_mod_lerp_u32(uint32_t from, uint32_t to, uint64_t fraction_q32, uint32_t *value);
```

Interpolates along the forward modulo-2^32 distance from `from` to `to` using a Q0.32 fraction in 0..2^32, inclusive. The result is `from + floor((to-from mod 2^32)*fraction/2^32)` modulo 2^32; the endpoint fraction 2^32 returns `to`. A NULL output or fraction above 2^32 returns `false` without changing output. Direct test: [`mod_lerp_u32_test_basic.c`](../tests/mod_lerp_u32_test_basic.c), including wraparound and failure cases.

### `quantiva_nearest_power_ratio_u32`

Header: [`include/quantiva/nearest_power_ratio_u32.h`](../include/quantiva/nearest_power_ratio_u32.h)

```c
quantiva_nearest_power_ratio_u32(uint32_t numerator, uint32_t denominator, int8_t *exponent);
```

Returns the integer exponent `e` whose power of two is nearest to the positive ratio `numerator/denominator`, comparing against the geometric boundaries between adjacent powers. Exact geometric ties select the lower exponent. Both operands must be nonzero and `exponent` must be non-NULL; invalid input returns `false` without changing output. For uint32 operands, the result lies in -32..32. Direct test: [`nearest_power_ratio_u32_test_basic.c`](../tests/nearest_power_ratio_u32_test_basic.c), with boundary ratios and output-preservation checks.

### `quantiva_newton_interp2_q`

Header: [`include/quantiva/newton_interp2_q.h`](../include/quantiva/newton_interp2_q.h)

```c
quantiva_newton_interp2_q(int16_t c0_q15,int16_t c1_q15,int16_t c2_q15, uint32_t t_q0_16,int16_t *out_q15);
```

Verified contract: evaluates the quadratic Newton-basis polynomial `c0 + c1*t + c2*t*(t-1)` using Q1.15 `int16_t` coefficients and Q0.16 `t` in [0,1]. Horner stages round nearest-even; intermediate rounding is part of the fixed-point semantics. NULL output, invalid `t`, or an out-of-range final `int16_t` result fails without modifying output. Direct test: [`newton_interp2_q_test_candidate.c`](../tests/newton_interp2_q_test_candidate.c), checked against an independent long-double formula.

### `quantiva_newton_interp3_q`

Header: [`include/quantiva/newton_interp3_q.h`](../include/quantiva/newton_interp3_q.h)

```c
quantiva_newton_interp3_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,uint32_t t,int16_t*out);
```

Verified contract: evaluates `c0 + c1*t + c2*t*(t-1) + c3*t*(t-1)*(t-2)` in Newton form, with Q1.15 `int16_t` coefficients and Q0.16 `t` in [0,1]. Horner stages use nearest-even rounding. NULL output or invalid `t` fails; a final result outside `int16_t` fails without modifying output. Direct test: [`newton_interp3_q_test_candidate.c`](../tests/newton_interp3_q_test_candidate.c), using a long-double Newton-polynomial reference and deterministic systematic/seeded cases.

### `quantiva_newton_step_q`

Header: [`include/quantiva/newton_step_q.h`](../include/quantiva/newton_step_q.h)

```c
quantiva_newton_step_q(int32_t x_q16,int32_t fx_q16,int32_t dfx_q16,int32_t*out_x_q16);
```

Computes the unbounded Q16.16 Newton proposal `x - round_even(f*65536/df)`. A zero derivative, NULL output, or result outside int32_t fails without writing output. Inputs and output share the Q16.16 coordinate/residual convention specified by the caller. Direct test: `tests/newton_step_q_test_candidate.c`.

### `quantiva_overlap_coefficient_bits_q`

Header: [`include/quantiva/overlap_bits.h`](../include/quantiva/overlap_bits.h)

```c
quantiva_overlap_coefficient_bits_q(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *score_q16);
```

Computes the overlap coefficient `popcount(a&b)/min(popcount(a),popcount(b))` over the low `bit_count` bits and returns unsigned Q16.16, rounded to nearest-even. `bit_count` must be 1..32 and `score_q16` must be non-NULL; invalid input returns `false` without writing the output. If both masked sets are empty the result is 1.0; if exactly one is empty it is 0. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_p2_quantile_i32_estimate`

Header: [`include/quantiva/p2.h`](../include/quantiva/p2.h)

```c
quantiva_p2_quantile_i32_estimate( const quantiva_p2_quantile_i32_state *state, double *estimate_out);
```

Returns the current P² estimator's central marker as a `double` in the same numeric units as the `int32_t` samples. The state must have received at least five samples and `estimate_out` must be non-NULL. Before initialization or before five samples, it returns `false` without changing the output. The estimate is an online approximation, not an exact quantile for the full input history. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_p2_quantile_i32_init`

Header: [`include/quantiva/p2.h`](../include/quantiva/p2.h)

```c
quantiva_p2_quantile_i32_init(quantiva_p2_quantile_i32_state *state, uint32_t p_q16);
```

Initializes a caller-owned P² quantile estimator. `p_q16` encodes a probability strictly between 0 and 1 in Q0.16 and must be 1..65535. A NULL state or out-of-range probability returns `false` without modifying the state. The implementation also returns `false` on platforms whose C `double` format does not provide binary radix and at least 53 bits of precision. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_p2_quantile_i32_step`

Header: [`include/quantiva/p2.h`](../include/quantiva/p2.h)

```c
quantiva_p2_quantile_i32_step(quantiva_p2_quantile_i32_state *state, int32_t sample);
```

Adds one `int32_t` sample to the caller-owned P² estimator. It accepts the full `int32_t` sample range. It rejects a NULL state, a probability outside 1..65535, `init_count > 5`, or a count at least `2^53-1` before modifying the state. The first five samples are sorted exactly to seed the marker positions; subsequent estimates use the P² parabolic update with a linear fallback. This is a streaming approximation, not an exact quantile guarantee. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_poisson_pmf_small_q`

Header: [`include/quantiva/poisson_pmf_small_q.h`](../include/quantiva/poisson_pmf_small_q.h)

```c
quantiva_poisson_pmf_small_q(uint32_t lambda_q16,uint32_t k,uint32_t *mass_q16);
```

Verified contract: computes the Poisson probability mass `exp(-lambda)*lambda^k/k!` for Q16.16 lambda in [0,1] and integer `k` in 0..16, returning Q16.16. Fixed-point exponential/multiplication intermediates and the final Q16.16 conversion round nearest-even. NULL output or an invalid lambda/k fails without modifying output. Direct test: [`poisson_pmf_small_q_experiment.c`](../tests/poisson_pmf_small_q_experiment.c) checks a coarse lambda/k grid, the exact lambda-zero cases and invalid-output preservation; it does not establish a global approximation-error bound.

### `quantiva_poly_derivative_eval_q`

Header: [`include/quantiva/poly_derivative_eval_q.h`](../include/quantiva/poly_derivative_eval_q.h)

```c
quantiva_poly_derivative_eval_q(const int16_t *coeff_q15,size_t count,uint32_t t_q0_16,int32_t*out_q15);
```

Verified contract: evaluates the derivative of an ascending-power polynomial with Q1.15 `int16_t` coefficients at Q0.16 `t` in [0,65536], returning the raw result in `int32_t` Q1.15 units. Coefficient count must be 2..16. Horner stages use nearest-even rounding; NULL pointers, invalid count or `t`, and an unrepresentable result fail without modifying output. Direct test: [`poly_derivative_eval_q_test_candidate.c`](../tests/poly_derivative_eval_q_test_candidate.c).

### `quantiva_poly_eval2_q`

Header: [`include/quantiva/poly_eval2_q.h`](../include/quantiva/poly_eval2_q.h)

```c
quantiva_poly_eval2_q(int16_t c0_q15,int16_t c1_q15,int16_t c2_q15, uint32_t t_q0_16,int16_t*out_q15);
```

Verified contract: evaluates `c0 + c1*t + c2*t^2` with Q1.15 `int16_t` coefficients and Q0.16 `t` in [0,65536]. It forms the exact widened rational polynomial and rounds once to nearest-even Q1.15 output. NULL output or invalid `t` fails; a rounded result outside `int16_t` also fails, preserving output. Direct test: [`poly_eval2_q_test_candidate.c`](../tests/poly_eval2_q_test_candidate.c).

### `quantiva_poly_eval3_q`

Header: [`include/quantiva/poly_eval3_q.h`](../include/quantiva/poly_eval3_q.h)

```c
quantiva_poly_eval3_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,uint32_t t,int16_t*out);
```

Verified contract: evaluates the cubic polynomial `c0 + c1*t + c2*t^2 + c3*t^3` with raw Q1.15 coefficients and Q0.16 `t` in [0,65536]. Horner evaluation rounds to nearest-even at each multiply stage and once for the final Q1.15 result; this is a staged fixed-point evaluation, not one exact-polynomial rounding. NULL output, invalid `t`, or final `int16_t` overflow fails without modifying output. Direct test: [`poly_eval3_q_test_candidate.c`](../tests/poly_eval3_q_test_candidate.c).

### `quantiva_poly_eval4_q`

Header: [`include/quantiva/poly_eval4_q.h`](../include/quantiva/poly_eval4_q.h)

```c
quantiva_poly_eval4_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,int16_t c4,uint32_t t,int16_t*out);
```

Verified contract: evaluates the quartic polynomial `c0 + c1*t + c2*t^2 + c3*t^3 + c4*t^4` with raw Q1.15 coefficients and Q0.16 `t` in [0,65536]. Horner stages and the final Q1.15 conversion round to nearest-even; intermediate rounding is part of the result semantics. NULL output, invalid `t`, or final `int16_t` overflow fails without modifying output. Direct test: [`poly_eval4_q_test_candidate.c`](../tests/poly_eval4_q_test_candidate.c).

### `quantiva_poly_horner_q`

Header: [`include/quantiva/poly_horner_q.h`](../include/quantiva/poly_horner_q.h)

```c
quantiva_poly_horner_q(const int16_t *coeff_q15,size_t count,uint32_t t_q0_16,int16_t*out_q15);
```

Verified contract: evaluates an ascending-power polynomial of 1..16 raw Q1.15 `int16_t` coefficients at Q0.16 `t` in [0,65536], using Horner's method. Each multiply stage and final conversion rounds to nearest-even; the output must fit `int16_t`. NULL pointers, invalid count or `t`, and result overflow fail without modifying output. Direct test: [`poly_horner_q_test_candidate.c`](../tests/poly_horner_q_test_candidate.c).

### `quantiva_q64_reciprocal`

Header: [`include/quantiva/q64_reciprocal.h`](../include/quantiva/q64_reciprocal.h)

```c
quantiva_q64_reciprocal(int64_t raw, unsigned fractional_bits, int64_t *result);
```

Verified contract: for signed raw Q format with `fractional_bits` F in 0..63, returns the nearest-even integer representation of `2^(2F) / raw`, equivalent to the reciprocal at the same scale. Zero input, NULL output, invalid F, or an unrepresentable signed result fails without modifying output. The implementation uses a fixed 128-iteration binary division and does not require a wider integer type. Direct test: [`q64_reciprocal_test_basic.c`](../tests/q64_reciprocal_test_basic.c).

### `quantiva_q64_sqrt`

Header: [`include/quantiva/q64_sqrt.h`](../include/quantiva/q64_sqrt.h)

```c
quantiva_q64_sqrt(int64_t raw, unsigned fractional_bits, int64_t *result);
```

Verified contract: for nonnegative signed raw Q format with F in 0..63, returns the nearest integer to `sqrt(raw * 2^F)`, the square root in the same scale. Negative input, NULL output, invalid F, or a rounded result above `INT64_MAX` fails without modifying output. The restoring square-root implementation has a fixed 63-iteration loop and uses no wider integer type. Direct test: [`q64_sqrt_test_basic.c`](../tests/q64_sqrt_test_basic.c).

### `quantiva_q_cbrt_q16`

Header: [`include/quantiva/q_cbrt_q16.h`](../include/quantiva/q_cbrt_q16.h)

```c
quantiva_q_cbrt_q16(int32_t x);
```

Verified contract: computes the signed cube root of an `int32_t` Q16.16 input and returns Q16.16, rounded to the nearest integer code with ties to even. Every `int32_t` input is valid; the function has no failure path or output pointer. It uses a bounded integer search and exact integer rounding comparison. Direct test: [`q_cbrt_experiment.c`](../tests/q_cbrt_experiment.c) checks all int16 inputs, boundary values and one million seeded int32 inputs against long-double `cbrtl`, plus odd symmetry; GCC 16.1.0 Debug passed.

### `quantiva_q_centered_map`

Header: [`include/quantiva/centered_map.h`](../include/quantiva/centered_map.h)

```c
quantiva_q_centered_map(int32_t value,int32_t center,uint32_t radius,int32_t *q1_15);
```

Maps an integer interval centered on `center` to signed Q1.15 raw output. `radius` must be nonzero; values at or below `center-radius` map to -32768 and values at or above `center+radius` map to +32768. Interior values are scaled linearly and rounded to nearest-even. A NULL output or zero radius returns `false` without modifying output. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_q_convert_sat`

Header: [`include/quantiva/q_convert_sat.h`](../include/quantiva/q_convert_sat.h)

```c
quantiva_q_convert_sat(int32_t raw,unsigned source_frac_bits,unsigned dest_frac_bits,int32_t *converted);
```

Verified contract: converts an `int32_t` raw fixed-point value from `source_frac_bits` to `dest_frac_bits`, each restricted to 0..31. Downscaling rounds to nearest-even; upscaling saturates to the `int32_t` range. NULL output or an invalid fractional-bit count returns false without modifying output. Direct tests: [`q_convert_sat_differential.c`](../tests/q_convert_sat_differential.c) and [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_q_db_from_ratio_q16`

Header: [`include/quantiva/q_db_from_ratio_q16.h`](../include/quantiva/q_db_from_ratio_q16.h)

```c
quantiva_q_db_from_ratio_q16(int32_t ratio, int32_t *db);
```

Verified contract: converts a positive Q16.16 amplitude ratio to Q16.16 decibels using `20*log10(ratio)`, rounded to nearest-even. Zero/negative ratios and a NULL output pointer fail without modifying output. The implementation uses a fixed-point logarithm series. Direct test: [`q_db_from_ratio_experiment.c`](../tests/q_db_from_ratio_experiment.c), which checks a systematic low-ratio grid, boundaries and one million seeded values against long-double `log10`; its acceptance tolerance is one output code, not a proven global bound.

### `quantiva_q_decimal_error`

Header: [`include/quantiva/q_decimal_error.h`](../include/quantiva/q_decimal_error.h)

```c
quantiva_q_decimal_error(int32_t q_raw, unsigned f, int32_t coefficient, unsigned p, quantiva_decimal_error *out);
```

Returns the exact, unreduced rational error `q_raw / 2^f - coefficient / 10^p` as a signed numerator over an unsigned denominator. Requires `f <= 31`, `p <= 9` and non-NULL output. The fraction is exact; it is not reduced to lowest terms. Direct check: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_q_decimal_places`

Header: [`include/quantiva/q_decimal_places.h`](../include/quantiva/q_decimal_places.h)

```c
quantiva_q_decimal_places(int64_t raw, unsigned fractional_bits, unsigned *places);
```

Returns the minimum number of decimal fractional digits needed to represent `raw / 2^fractional_bits` exactly. `fractional_bits` must be 0..63; zero raw or zero fractional bits yields zero places. Handles `INT64_MIN` without signed negation overflow. NULL output or an invalid bit count returns `false` without changing output. Direct tests: [`q_decimal_places_differential.c`](../tests/q_decimal_places_differential.c) and [`q_decimal_places_test_invalid.c`](../tests/q_decimal_places_test_invalid.c).

### `quantiva_q_erf_approx_q16`

Header: [`include/quantiva/q_erf_approx_q16.h`](../include/quantiva/q_erf_approx_q16.h)

```c
quantiva_q_erf_approx_q16(int32_t x, int32_t *out);
```

Verified contract: approximates the error function `erf(x)` for Q16.16 x in [-1,1], returning Q16.16. NULL output or out-of-range input fails without modifying output. The public header specifies a maximum error of one output LSB. Direct test: [`q_erf_approx_experiment.c`](../tests/q_erf_approx_experiment.c) checks all 131,073 input codes plus one million seeded cases against long-double `erfl`; GCC 16.1.0 Debug measured a maximum difference of 1 code and verified monotonicity.

### `quantiva_q_expm1_q16`

Header: [`include/quantiva/q_expm1_q16.h`](../include/quantiva/q_expm1_q16.h)

```c
quantiva_q_expm1_q16(int32_t x, int32_t *out);
```

Verified contract: approximates `exp(x)-1` for Q16.16 input x in [-1,0.5], returning Q16.16 with nearest-even final rounding. NULL output or input outside that interval fails without modifying output. Direct test: [`q_expm1_experiment.c`](../tests/q_expm1_experiment.c) checks all 98,305 input codes and one million seeded cases against long-double `expm1l`; GCC 16.1.0 Debug measured a maximum difference of 1 output code. This is finite-domain host evidence, not a cross-architecture proof.

### `quantiva_q_gaussian_q16`

Header: [`include/quantiva/q_gaussian_q16.h`](../include/quantiva/q_gaussian_q16.h)

```c
quantiva_q_gaussian_q16(int32_t z, int32_t *density);
```

Verified contract: computes the standard normal density `exp(-z^2/2)/sqrt(2*pi)` for Q16.16 z in [-4,4], returning Q16.16. NULL output or out-of-range input fails without modifying output. The public header specifies an error of at most one output LSB. Direct test: [`q_gaussian_experiment.c`](../tests/q_gaussian_experiment.c) checks all 524,289 input codes plus one million seeded cases against long-double math; GCC 16.1.0 Debug measured a maximum difference of 1 code and verified monotonicity on either side of zero.

### `quantiva_q_hard_sigmoid_q16`

Header: [`include/quantiva/q_hard_sigmoid_q16.h`](../include/quantiva/q_hard_sigmoid_q16.h)

```c
quantiva_q_hard_sigmoid_q16(int32_t x, int32_t *out);
```

Verified contract: computes `clamp(round_even(x/6) + 0.5, 0, 1)` in Q16.16, where x is also Q16.16. Inputs at or below -3 return zero; inputs at or above 3 return 65536. All `int32_t` inputs are accepted; only a NULL output pointer fails, without modifying output. Direct test: [`q_hard_sigmoid_experiment.c`](../tests/q_hard_sigmoid_experiment.c) covers thresholds, all int16 inputs and one million seeded full-width values against an integer reference; GCC 16.1.0 Debug passed.

### `quantiva_q_headroom_i32`

Header: [`include/quantiva/q_headroom.h`](../include/quantiva/q_headroom.h)

```c
quantiva_q_headroom_i32(int32_t value);
```

Returns the number of safe left-shift positions available before the signed value's magnitude reaches the sign-specific representable limit. Zero reports 31 positions; `INT32_MIN` reports zero. The result is a count in 0..31, and the function accepts every `int32_t` value. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_q_hypot2`

Header: [`include/quantiva/q_hypot2.h`](../include/quantiva/q_hypot2.h)

```c
quantiva_q_hypot2(int32_t x, int32_t y, int32_t *out);
```

The inputs are signed Q16.16 Cartesian components. The function returns the rounded Euclidean norm in the same raw scale; rounding is to nearest integer (exact half ties are impossible for an integer sum of squares). It returns `false` for a null output or when the rounded result exceeds `INT32_MAX`, preserving the output on failure. Inputs span the full `int32_t` range. Direct test: `tests/q_hypot2_differential.c`, including sign/limit cases and 100,000 fixed-seed comparisons against an independent restoring-square-root oracle.

### `quantiva_q_inv_sigmoid_q0_16`

Header: [`include/quantiva/q_inv_sigmoid_q0_16.h`](../include/quantiva/q_inv_sigmoid_q0_16.h)

```c
quantiva_q_inv_sigmoid_q0_16(uint16_t p, int32_t *logit);
```

Verified contract: maps Q0.16 probabilities 1..65535 to the Q16.16 logit `ln(p/(65536-p))`, rounded to nearest-even. Zero probability and NULL output fail without modifying output. The public header specifies a maximum error of one output LSB. Direct test: [`q_inv_sigmoid_experiment.c`](../tests/q_inv_sigmoid_experiment.c) checks every valid probability code and one million seeded inputs against long-double `logl`, and verifies complementary-probability antisymmetry; GCC 16.1.0 Debug passed.

### `quantiva_q_log1p_q16`

Header: [`include/quantiva/q_log1p_q16.h`](../include/quantiva/q_log1p_q16.h)

```c
quantiva_q_log1p_q16(int32_t x, int32_t *out);
```

Verified contract: approximates `ln(1+x)` for Q16.16 x in [-0.5,1], returning Q16.16 with nearest-even rounding. NULL output or out-of-range input fails without modifying output. The public header specifies at most one output LSB of error. Direct test: [`q_log1p_experiment.c`](../tests/q_log1p_experiment.c) checks all 98,305 input codes and one million seeded cases against long-double `log1pl`; GCC 16.1.0 Debug measured a maximum difference of 1 code and verified monotonicity.

### `quantiva_q_lorentzian_q16`

Header: [`include/quantiva/q_lorentzian_q16.h`](../include/quantiva/q_lorentzian_q16.h)

```c
quantiva_q_lorentzian_q16(int32_t z, int32_t *density);
```

Verified contract: computes the standard Cauchy density `1/(pi*(1+z^2))` for Q16.16 z in [-4,4], returning Q16.16. NULL output or out-of-range input fails without modifying output. Direct test: [`q_lorentzian_experiment.c`](../tests/q_lorentzian_experiment.c) checks all 524,289 input codes plus one million seeded cases against an independent long-double formula; GCC 16.1.0 Debug measured a maximum difference of 1 output code and verified monotonicity away from zero.

### `quantiva_q_norm_linf_i32`

Header: [`include/quantiva/norm_linf.h`](../include/quantiva/norm_linf.h)

```c
quantiva_q_norm_linf_i32(const int32_t *values,size_t count,uint32_t *norm);
```

Computes the L-infinity norm, `max(abs(values[i]))`, using unsigned magnitudes so `INT32_MIN` is representable as `2147483648`. `values` and `norm` must be non-NULL and `count` must be nonzero; failure returns `false` without changing `*norm`. The caller owns a readable array of at least `count` elements. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_q_percent_to_ratio`

Header: [`include/quantiva/q_percent_to_ratio.h`](../include/quantiva/q_percent_to_ratio.h)

```c
quantiva_q_percent_to_ratio(int64_t percent_raw, int64_t *ratio_raw);
```

Converts a signed integer percentage to an integer ratio by dividing by 100 and rounding to nearest-even. For example, 125% becomes ratio 1 and -250% becomes -2. The full `int64_t` input domain is accepted; `ratio_raw` must be non-NULL. A NULL output returns `false` without writing it. Direct test: [`q_percent_to_ratio_test_rm_q_percent_to_ratio.c`](../tests/q_percent_to_ratio_test_rm_q_percent_to_ratio.c), including signed extrema and half-way cases.

### `quantiva_q_permille_to_ratio`

Header: [`include/quantiva/q_permille_to_ratio.h`](../include/quantiva/q_permille_to_ratio.h)

```c
quantiva_q_permille_to_ratio(int64_t permille_raw, int64_t *ratio_raw);
```

Converts a signed integer permille value to an integer ratio by dividing by 1,000 and rounding to nearest-even. The full `int64_t` input domain is accepted; `ratio_raw` must be non-NULL. A NULL output returns `false` without writing it. Direct test: [`q_permille_to_ratio_test_rm_q_permille_to_ratio.c`](../tests/q_permille_to_ratio_test_rm_q_permille_to_ratio.c), including signed extrema and half-way cases.

### `quantiva_q_ppm_to_ratio`

Header: [`include/quantiva/q_ppm_to_ratio.h`](../include/quantiva/q_ppm_to_ratio.h)

```c
quantiva_q_ppm_to_ratio(int64_t ppm_raw, int64_t *ratio_raw);
```

Converts signed integer parts-per-million to an integer ratio by dividing by 1,000,000 and rounding to nearest-even. The full `int64_t` input domain is accepted; `ratio_raw` must be non-NULL. A NULL output returns `false` without writing it. Direct tests: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c) and [`ratio_conversion_differential.c`](../tests/ratio_conversion_differential.c); the latter covers signed boundaries, tie cases and 100,000 fixed-seed full-width inputs against an independent quotient/remainder oracle.

### `quantiva_q_ratio_from_db_q16`

Header: [`include/quantiva/q_ratio_from_db_q16.h`](../include/quantiva/q_ratio_from_db_q16.h)

```c
quantiva_q_ratio_from_db_q16(int32_t db, int32_t *ratio);
```

Verified contract: converts Q16.16 decibels to a positive Q16.16 amplitude ratio using `10^(dB/20)`. Values at or below -7,000,000 raw dB codes return zero; values above 6,553,600 fail, as do results above `INT32_MAX`. The implementation uses fixed-point logarithm/exponential approximations. The direct test [`q_ratio_from_db_experiment.c`](../tests/q_ratio_from_db_experiment.c) checks every integer raw dB input from -7,000,000 through 6,553,600 and one million seeded values against long-double `pow`; it passed with GCC 16.1.0 Debug, with an observed maximum difference of 2 output codes. This measurement is specific to that test/reference environment.

### `quantiva_q_ratio_to_ppm`

Header: [`include/quantiva/q_ratio_to_ppm.h`](../include/quantiva/q_ratio_to_ppm.h)

```c
quantiva_q_ratio_to_ppm(int32_t ratio_raw, unsigned fractional_bits, int64_t *ppm);
```

Converts a signed Q-format ratio `ratio_raw / 2^fractional_bits` to integer parts-per-million, rounded to nearest-even. `fractional_bits` must be 0..31 and `ppm` must be non-NULL; invalid input returns `false` without changing output. The full `int32_t` ratio domain is accepted. Direct tests: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c) and [`ratio_conversion_differential.c`](../tests/ratio_conversion_differential.c); the latter checks all fractional-bit counts, signed boundary values, invalid input preservation and 100,000 fixed-seed cases against an independent quotient/remainder oracle.

### `quantiva_q_shift_sat_i32`

Header: [`include/quantiva/q_shift_sat.h`](../include/quantiva/q_shift_sat.h)

```c
quantiva_q_shift_sat_i32(int32_t value,unsigned shift);
```

Multiplies an `int32_t` value by `2^shift` with saturation to `INT32_MIN` or `INT32_MAX`. Zero remains zero for every shift. A nonzero value with `shift >= 31` saturates by sign; smaller shifts are computed without signed overflow. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_q_signed_unit_map`

Header: [`include/quantiva/signed_unit_map.h`](../include/quantiva/signed_unit_map.h)

```c
quantiva_q_signed_unit_map(int32_t value,int32_t input_min,int32_t input_max,int32_t *q1_15);
```

Maps the inclusive integer interval `[input_min,input_max]` to signed Q1.15 raw output `[-32768,+32768]`, clamping values outside the interval and rounding interior values to nearest-even. Requires `input_min < input_max` and a non-NULL output pointer. Invalid input returns `false` without modifying output. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_q_softplus_q16`

Header: [`include/quantiva/q_softplus_q16.h`](../include/quantiva/q_softplus_q16.h)

```c
quantiva_q_softplus_q16(int32_t x, int32_t *out);
```

Verified contract: approximates the Q16.16 softplus `ln(1+exp(x))` for x in [-8,8], returning Q16.16. NULL output or out-of-range input fails without modifying output. The public header specifies at most one output LSB of error. Direct test: [`q_softplus_experiment.c`](../tests/q_softplus_experiment.c) checks every input code in the range and one million seeded cases against long-double `log1p`/`exp`; GCC 16.1.0 Debug measured a maximum difference of 1 code and verified monotonicity.

### `quantiva_q_unit_interval_map`

Header: [`include/quantiva/unit_map.h`](../include/quantiva/unit_map.h)

```c
quantiva_q_unit_interval_map(int32_t value,int32_t input_min,int32_t input_max,uint32_t *q0_16);
```

Maps the inclusive integer interval `[input_min,input_max]` to unsigned Q0.16 `[0,65536]`, clamping values outside the interval and rounding interior values to nearest-even. Requires `input_min < input_max` and a non-NULL output pointer. Invalid input returns `false` without modifying output. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_quantize_log2_u32`

Header: [`include/quantiva/quantize_log2_u32.h`](../include/quantiva/quantize_log2_u32.h)

```c
quantiva_quantize_log2_u32(uint32_t value, uint32_t *quantized);
```

Selects the power of two nearest to a positive `value` by logarithmic distance, choosing the lower power at the exact geometric-mean boundary. Values that would select `2^32` are rejected because that result is not representable in `uint32_t`. Zero or NULL output fails without changing output. Direct test: [`quantize_log2_u32_test_basic.c`](../tests/quantize_log2_u32_test_basic.c).

### `quantiva_quantize_pow2_u32`

Header: [`include/quantiva/quantize_pow2_u32.h`](../include/quantiva/quantize_pow2_u32.h)

```c
quantiva_quantize_pow2_u32(uint32_t value, unsigned shift, uint32_t *quantized);
```

Rounds an unsigned value to the nearest multiple of `2^shift`, ties to even. Valid shifts are 0..31; if the rounded multiple exceeds `UINT32_MAX`, the call fails unchanged. A NULL output or invalid shift also fails unchanged. Direct test: [`quantize_pow2_u32_test_basic.c`](../tests/quantize_pow2_u32_test_basic.c).

### `quantiva_quantize_unsigned_u32`

Header: [`include/quantiva/quantize_unsigned_u32.h`](../include/quantiva/quantize_unsigned_u32.h)

```c
quantiva_quantize_unsigned_u32(uint32_t value, uint32_t step, uint32_t *quantized);
```

Rounds `value` to the nearest nonnegative multiple of positive `step`, with exact halfway cases rounded to an even multiple index. If the rounded result exceeds `UINT32_MAX`, the call fails and preserves output. A zero step or NULL output also fails unchanged. Direct test: [`quantize_unsigned_u32_test_basic.c`](../tests/quantize_unsigned_u32_test_basic.c).

### `quantiva_queue_age_max_u32`

Header: [`include/quantiva/queue_age_max_u32.h`](../include/quantiva/queue_age_max_u32.h)

```c
quantiva_queue_age_max_u32(uint32_t now, const uint32_t *enqueue_ticks, size_t count, uint32_t *max_age);
```

Returns the maximum modulo-2^32 age `now - enqueue_ticks[i]` from a nonempty timestamp array. Every age must be strictly less than `2^31` ticks, so the timestamp snapshot is unambiguous only within that half-range. NULL pointers, zero count or any out-of-range age fail without changing output. Direct test: [`queue_age_max_u32_test_age.c`](../tests/queue_age_max_u32_test_age.c).

### `quantiva_queue_headroom_u32`

Header: [`include/quantiva/queue_headroom_u32.h`](../include/quantiva/queue_headroom_u32.h)

```c
quantiva_queue_headroom_u32(uint32_t capacity, uint32_t used, uint32_t *headroom);
```

Returns `capacity - used` when `capacity > 0` and `used <= capacity`. A NULL output or invalid values return `false` without modifying output. Direct test: [`queue_headroom_u32_test_headroom.c`](../tests/queue_headroom_u32_test_headroom.c).

### `quantiva_quota_remaining_u32`

Header: [`include/quantiva/quota_remaining_u32.h`](../include/quantiva/quota_remaining_u32.h)

```c
quantiva_quota_remaining_u32(uint32_t quota, uint32_t consumed, uint32_t *remaining);
```

Verified contract: returns `max(quota - consumed, 0)` for unsigned counts. A NULL output pointer returns false; otherwise the operation succeeds for all `uint32_t` inputs. Direct test: [`quota_remaining_u32_test_basic.c`](../tests/quota_remaining_u32_test_basic.c).

### `quantiva_range_center_i32`

Header: [`include/quantiva/range_center_i32.h`](../include/quantiva/range_center_i32.h)

```c
quantiva_range_center_i32(int32_t lower, int32_t upper, int32_t *center);
```

Verified contract: returns the integer midpoint of an inclusive signed range as `lower + (upper - lower) / 2`, with odd widths biased toward the lower endpoint. It accepts the full `int32_t` domain by widening the difference to `int64_t`. NULL output or `lower > upper` returns false without modifying output. Direct test: [`root_bisect_step_q_test_bisect_step.c`](../tests/root_bisect_step_q_test_bisect_step.c).

### `quantiva_range_expand_i32`

Header: [`include/quantiva/range_expand_i32.h`](../include/quantiva/range_expand_i32.h)

```c
quantiva_range_expand_i32(int32_t lower, int32_t upper, uint32_t amount, int32_t *expanded_lower, int32_t *expanded_upper);
```

Verified contract: expands a valid inclusive signed range by `amount` on each side. It accepts the full `uint32_t` amount but returns false if either expanded endpoint is outside `int32_t`. Both output pointers must be non-NULL and distinct; invalid bounds or overflow fail without writing either output. Direct tests: [`range_expand_differential.c`](../tests/range_expand_differential.c) and [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_ratio_from_q`

Header: [`include/quantiva/ratio_from_q.h`](../include/quantiva/ratio_from_q.h)

```c
quantiva_ratio_from_q(uint32_t q_value, unsigned fractional_bits, uint32_t *numerator, uint64_t *denominator);
```

Converts the unsigned fixed-point value `q_value / 2^fractional_bits` to an exact numerator/denominator pair, reducing common powers of two. `fractional_bits` must be 0..32; zero maps to `0/1`. Both output pointers must be non-NULL and distinct. Invalid arguments fail without writing either output. Direct test: [`ratio_from_q_test_basic.c`](../tests/ratio_from_q_test_basic.c).

### `quantiva_ratio_to_q`

Header: [`include/quantiva/ratio_to_q.h`](../include/quantiva/ratio_to_q.h)

```c
quantiva_ratio_to_q(uint32_t numerator, uint32_t denominator, unsigned fractional_bits, uint32_t *q_value);
```

Converts the unsigned rational `numerator / denominator` to an unsigned fixed-point value with `fractional_bits` 0..32, rounding to nearest-even. A zero denominator, NULL output, invalid precision or result above `UINT32_MAX` returns `false` without changing output. Direct test: [`ratio_to_q_test_basic.c`](../tests/ratio_to_q_test_basic.c).

### `quantiva_rational_eval_q`

Header: [`include/quantiva/rational_eval_q.h`](../include/quantiva/rational_eval_q.h)

```c
quantiva_rational_eval_q(const int16_t *num,size_t num_count,const int16_t *den,size_t den_count,int32_t x_q15,int16_t *out_q15);
```

Verified contract: evaluates ascending-power numerator and denominator polynomials, each with 1..8 Q1.15 coefficients, at Q1.15 x in [-1,1], then returns their ratio in Q1.15. Horner stages and final ratio use nearest-even rounding. A zero evaluated denominator, NULL pointers, invalid counts/x, or an out-of-range result fails without modifying output. Direct test: [`rational_eval_q_test_candidate.c`](../tests/rational_eval_q_test_candidate.c).

### `quantiva_required_accel_q`

Header: [`include/quantiva/required_accel_q.h`](../include/quantiva/required_accel_q.h)

```c
quantiva_required_accel_q(int32_t initial_velocity_q16_16_per_s, int32_t target_velocity_q16_16_per_s, int32_t displacement_q16_16, int32_t *acceleration_q16_16_per_s2);
```

Solves `a = (vf² - vi²) / (2·dx)` for Q16.16 velocity and signed displacement inputs, returning Q16.16 acceleration rounded to nearest-even. Zero displacement, NULL output or a result outside `int32_t` fails without changing output. Direct tests: [`required_accel_q_api_boundaries.c`](../tests/required_accel_q_api_boundaries.c) and [`required_accel_q_driver.c`](../tests/required_accel_q_driver.c).

### `quantiva_required_velocity_q`

Header: [`include/quantiva/required_velocity_q.h`](../include/quantiva/required_velocity_q.h)

```c
quantiva_required_velocity_q(int32_t initial_velocity_q16_16, int32_t acceleration_q16_16_per_s2, int32_t displacement_q16_16, int32_t *speed_q16_16);
```

Computes the nonnegative Q16.16 speed magnitude `sqrt(v0² + 2·a·dx)` using signed Q16.16 velocity, acceleration and displacement inputs. A negative radicand, checked intermediate overflow, NULL output or rounded result above `INT32_MAX` fails without changing output. The integer square root is rounded to the nearest integer raw code. Direct tests: [`required_velocity_q_api_boundaries.c`](../tests/required_velocity_q_api_boundaries.c) and [`required_velocity_q_driver.c`](../tests/required_velocity_q_driver.c).

### `quantiva_residual_tolerance_q`

Header: [`include/quantiva/residual_tolerance_q.h`](../include/quantiva/residual_tolerance_q.h)

```c
quantiva_residual_tolerance_q(int32_t residual_q15,uint32_t tolerance_q15);
```

Verified contract: returns whether the absolute signed Q15 residual is less than or equal to the unsigned Q15 tolerance. It widens before taking the magnitude, so `INT32_MIN` is handled without signed overflow. All parameter values are valid; the function has no failure path. Direct test: [`residual_tolerance_q_test_candidate.c`](../tests/residual_tolerance_q_test_candidate.c).

### `quantiva_resistive_temp_comp_q`

Header: [`include/quantiva/resistive_temp_comp_q.h`](../include/quantiva/resistive_temp_comp_q.h)

```c
quantiva_resistive_temp_comp_q(uint32_t measured_ohm, int32_t delta_temp_centi_c, int32_t tcr_ppm_per_c, uint32_t *reference_ohm);
```

Verified contract: corrects a whole-ohm measured resistance to the reference temperature with the first-order TCR model `Rref = Rmeasured / (1 + TCR_ppm_per_C * delta_temp_centi_C / 100,000,000)`, rounded nearest-even. Temperature delta is measured minus reference; TCR and delta may be signed. A nonpositive correction factor, result above `UINT32_MAX`, or NULL output fails without modifying output. Direct test: [`resistive_temp_comp_q_test_vectors.c`](../tests/resistive_temp_comp_q_test_vectors.c).

### `quantiva_rf_noise_floor_q`

Header: [`include/quantiva/rf_noise_floor_q.h`](../include/quantiva/rf_noise_floor_q.h)

```c
quantiva_rf_noise_floor_q(uint32_t bandwidth_hz, int32_t noise_figure_db_q16, int32_t *noise_floor_dbm_q16);
```

Verified contract: estimates the 290 K receiver thermal noise floor `10*log10(k*T*B/1mW) + NF` in signed Q16.16 dBm. Bandwidth must be positive; noise figure is Q16.16 dB in [0,50]. NULL output or invalid inputs fail without modifying output. The public header specifies a maximum difference of two Q16.16 codes from the ideal nearest-even result. Direct test: [`rf_noise_floor_q_contract.c`](../tests/rf_noise_floor_q_contract.c), which checks boundaries, monotonicity and failure preservation; it does not independently measure the stated accuracy bound.

### `quantiva_rf_path_loss_fspl_q`

Header: [`include/quantiva/rf_path_loss_fspl_q.h`](../include/quantiva/rf_path_loss_fspl_q.h)

```c
quantiva_rf_path_loss_fspl_q(uint32_t distance_m, uint32_t frequency_hz, int32_t *loss_db_q16);
```

Verified contract: computes free-space path loss using the ITU-R P.525 model for positive distance in metres and frequency in hertz, returning signed Q16.16 dB with nearest-even rounding. NULL output or either zero input fails without modifying output. The public header specifies an error bound of two raw Q16.16 codes over the uint32 input domain. Direct test: [`rf_path_loss_fspl_q_contract.c`](../tests/rf_path_loss_fspl_q_contract.c), which checks valid boundaries and monotonicity but does not independently measure the full-domain error bound.

### `quantiva_ring_epoch_expand_u32`

Header: [`include/quantiva/ring_epoch_expand_u32.h`](../include/quantiva/ring_epoch_expand_u32.h)

```c
quantiva_ring_epoch_expand_u32(uint64_t reference, uint32_t raw, uint64_t *expanded);
```

Verified contract: expands a raw 32-bit counter to the nearest representable `uint64_t` epoch relative to `reference`. The true separation must be strictly less than 2^31 ticks; the exact antipode and uint64 endpoint overflow/underflow fail without modifying output. Direct test: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_root_bisect_step_q`

Header: [`include/quantiva/root_bisect_step_q.h`](../include/quantiva/root_bisect_step_q.h)

```c
quantiva_root_bisect_step_q(const quantiva_root_bisect_state_q *current, int32_t f_mid_q, quantiva_root_bisect_state_q *next, quantiva_root_bisect_status_q *status);
```

Consumes the residual at the lower integer midpoint of an ordered bracket. The bracket must have a strict endpoint sign change unless an endpoint is already a root; caller must ensure continuity and consistent Q scales. Returns the updated bracket and CONTINUE, ROOT_FOUND, or GRID_EXHAUSTED status. Invalid input fails with both outputs unchanged. Direct test: `tests/root_bisect_step_q_test_bisect_step.c`.

### `quantiva_root_endpoint_choose_q`

Header: [`include/quantiva/root_endpoint_choose_q.h`](../include/quantiva/root_endpoint_choose_q.h)

```c
quantiva_root_endpoint_choose_q(int32_t lo_q, int32_t hi_q, int32_t f_lo_q, int32_t f_hi_q, int32_t *chosen_q);
```

Chooses the endpoint with smaller absolute residual, requiring `lo < hi` and either a zero endpoint residual or a strict sign change. Ties choose `lo`. NULL output or invalid bracket fails unchanged, including safe handling of `INT32_MIN` residuals. Direct test: `tests/root_endpoint_choose_q_test_rm_root_endpoint_choose_q.c`.

### `quantiva_root_interval_width_q`

Header: [`include/quantiva/root_interval_width_q.h`](../include/quantiva/root_interval_width_q.h)

```c
quantiva_root_interval_width_q(int32_t lo_q, int32_t hi_q, uint32_t *width_q);
```

Returns the exact unsigned raw-coordinate width `hi-lo` for ordered signed endpoints, including the full `INT32_MIN..INT32_MAX` span. Reversed endpoints or NULL output fail without modifying output. Direct test: `tests/root_interval_width_q_test_rm_root_interval_width_q.c`.

### `quantiva_root_newton_bounded_q`

Header: [`include/quantiva/root_newton_bounded_q.h`](../include/quantiva/root_newton_bounded_q.h)

```c
quantiva_root_newton_bounded_q(int32_t lo_q, int32_t hi_q, int32_t x_q, int32_t f_q, int32_t derivative_q, uint8_t q_bits, int32_t *next_q, quantiva_root_newton_bounded_q_status *status);
```

Proposes a Newton step constrained to the open interval `(lo,hi)`. `x` must lie within the inclusive bracket; `q_bits` is 0..31. A zero residual reports ROOT_FOUND at `x`; zero derivative for nonzero residual is invalid. Out-of-bracket or unchanged Newton proposals use a midpoint fallback, with explicit GRID_EXHAUSTED status when no interior integer exists. Invalid input preserves both outputs. Direct test: `tests/root_newton_bounded_q_test_rm_root_newton_bounded_q.c`.

### `quantiva_root_secant_bounded_q`

Header: [`include/quantiva/root_secant_bounded_q.h`](../include/quantiva/root_secant_bounded_q.h)

```c
quantiva_root_secant_bounded_q(int32_t lo_q, int32_t hi_q, int32_t f_lo_q, int32_t f_hi_q, int32_t *x_next_q, quantiva_root_secant_bounded_q_status *status);
```

Proposes a secant coordinate inside an ordered bracket. For nonzero endpoint residuals they must have opposite signs; an endpoint zero is returned with its corresponding status. A rounded secant endpoint falls back to midpoint, and adjacent integer endpoints report GRID_EXHAUSTED. Invalid input preserves both outputs. Direct test: `tests/root_secant_bounded_q_test_rm_root_secant_bounded_q.c`.

### `quantiva_root_shaper_q16`

Header: [`include/quantiva/root_shaper_q.h`](../include/quantiva/root_shaper_q.h)

```c
quantiva_root_shaper_q16(uint32_t input_q16,uint32_t *out_q16);
```

Computes the square root of an unsigned Q0.16 input and returns the result in Q0.16, rounded to the nearest representable output code. Valid input is 0..65536. A NULL output pointer or an input above 1.0 returns `false` without modifying output. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_runtime_active_ratio_q`

Header: [`include/quantiva/runtime_active_ratio_q.h`](../include/quantiva/runtime_active_ratio_q.h)

```c
quantiva_runtime_active_ratio_q(uint64_t active_ticks, uint64_t total_ticks, uint32_t *ratio_q16);
```

Verified contract: computes `active_ticks / total_ticks` as unsigned Q16.16 in [0,65536], rounded nearest-even. Requires `total_ticks > 0`, `active_ticks <= total_ticks`, and non-NULL output; invalid inputs fail without modifying output. The implementation uses a separate overflow-safe path when multiplying the numerator by 65536 would overflow `uint64_t`. Direct test: [`runtime_active_ratio_q_test_invalid.c`](../tests/runtime_active_ratio_q_test_invalid.c).

### `quantiva_s_curve_map_q16`

Header: [`include/quantiva/s_curve_map_q.h`](../include/quantiva/s_curve_map_q.h)

```c
quantiva_s_curve_map_q16(uint32_t input_q16, uint32_t *out_q16);
```

Evaluates the cubic smoothstep `3x^2-2x^3` for unsigned Q0.16 input `x` in 0..65536 and returns unsigned Q0.16 output. The final fixed-point conversion uses nearest-even rounding. A NULL output or input above 1.0 returns `false` without modifying output. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_saturating_cast_i64_i32`

Header: [`include/quantiva/saturating_cast_i64_i32.h`](../include/quantiva/saturating_cast_i64_i32.h)

```c
quantiva_saturating_cast_i64_i32(int64_t value);
```

Verified contract: clamps an `int64_t` value below `INT32_MIN` to `INT32_MIN`, above `INT32_MAX` to `INT32_MAX`, and otherwise returns the exact `int32_t` value. The function has no failure condition or output pointer. Direct test: [`direct_coverage_gaps.c`](../tests/direct_coverage_gaps.c).

### `quantiva_scalar_innovation_score_q`

Header: [`include/quantiva/scalar_innovation_score_q.h`](../include/quantiva/scalar_innovation_score_q.h)

```c
quantiva_scalar_innovation_score_q(int32_t predicted_q16_16, int32_t measurement_q16_16, int32_t prior_variance_q16_16, int32_t measurement_variance_q16_16, uint64_t *nis_q16_16);
```

Verified contract: computes the scalar normalized innovation squared, `(measurement-predicted)^2 / (prior_variance + measurement_variance)`, from Q16.16 inputs and returns the rounded Q16.16 score in `uint64_t`. Both variances must be nonnegative and their sum nonzero. NULL output or invalid variances fail without modifying output. Direct test: [`scalar_innovation_score_q_test_score_c.c`](../tests/scalar_innovation_score_q_test_score_c.c).

### `quantiva_scalar_kalman_gain_q`

Header: [`include/quantiva/scalar_kalman_gain_q.h`](../include/quantiva/scalar_kalman_gain_q.h)

```c
quantiva_scalar_kalman_gain_q(int32_t prior_variance_q16_16, int32_t measurement_variance_q16_16, int32_t *gain_q16_16);
```

Verified contract: computes scalar Q16.16 Kalman gain `P/(P+R)` with nearest-even rounding. Prior and measurement variances must be nonnegative and their sum nonzero. NULL output or invalid variances fails without modifying output. Direct test: [`scalar_kalman_gain_q_test_kalman_gain.c`](../tests/scalar_kalman_gain_q_test_kalman_gain.c).

### `quantiva_scalar_outlier_gate_q`

Header: [`include/quantiva/scalar_outlier_gate_q.h`](../include/quantiva/scalar_outlier_gate_q.h)

```c
quantiva_scalar_outlier_gate_q(int32_t predicted_q16_16, int32_t measurement_q16_16, int32_t prior_variance_q16_16, int32_t measurement_variance_q16_16, int32_t nis_threshold_q16_16, bool *accepted);
```

Verified contract: accepts a scalar measurement when its normalized innovation squared is at or below the supplied Q16.16 threshold. Predicted value, measurement, variances, and threshold are Q16.16; both variances must be nonnegative with positive sum, and threshold must be nonnegative. NULL output or invalid inputs fail without changing `accepted`. Direct test: [`scalar_outlier_gate_q_test_gate_c.c`](../tests/scalar_outlier_gate_q_test_gate_c.c).

### `quantiva_scalar_update_q`

Header: [`include/quantiva/scalar_update_q.h`](../include/quantiva/scalar_update_q.h)

```c
quantiva_scalar_update_q(int32_t prior_q16_16, int32_t measurement_q16_16, int32_t gain_q16_16, int32_t *updated_q16_16);
```

Verified contract: updates a Q16.16 prior toward a Q16.16 measurement by the Q16.16 gain: `prior + gain*(measurement-prior)`. Gain must be in [0,65536]; the product is rounded nearest-even and the final value must fit `int32_t`. NULL output, invalid gain or overflow fails without modifying output. Direct test: [`scalar_update_q_test_scalar_update.c`](../tests/scalar_update_q_test_scalar_update.c).

### `quantiva_secant_step_q`

Header: [`include/quantiva/secant_step_q.h`](../include/quantiva/secant_step_q.h)

```c
quantiva_secant_step_q(int16_t x0_q15,int16_t f0_q15,int16_t x1_q15,int16_t f1_q15,int32_t*out_x_q15);
```

Computes an unbounded secant coordinate from Q15 inputs using nearest-even rounding; the returned coordinate is stored in int32_t because extrapolation can exceed the int16_t input range. Equal residuals, NULL output, or an unrepresentable result fails without modifying output. Direct test: `tests/secant_step_q_test_candidate.c`.

### `quantiva_sine_lut_interp_q`

Header: [`include/quantiva/sine_lut_interp_q.h`](../include/quantiva/sine_lut_interp_q.h)

```c
quantiva_sine_lut_interp_q(const int32_t *table,uint32_t count,uint32_t phase_q0_32,int32_t *value);
```

Contract: uniformly sample the periodic table at Q0.32 phase, wrap the final sample to the first, round nearest/ties-to-even; zero count and NULL pointers fail without writing output.

Direct test: `tests/direct_coverage_gaps.c`, `tests/quantiva_sine_lut_interp_q_differential.c`

### `quantiva_softclip_q`

Header: [`include/quantiva/softclip_q.h`](../include/quantiva/softclip_q.h)

```c
quantiva_softclip_q(int32_t raw,unsigned frac_bits,int32_t *out);
```

Verified contract: computes the rational softsign `x/(1+|x|)` in a caller-selected fixed-point format with `frac_bits` 1..30, rounding to nearest-even. Every `int32_t` raw input is accepted; NULL output or invalid fractional-bit count fails without modifying output. Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

Direct test: [`extended_api_coverage.c`](../tests/extended_api_coverage.c).

### `quantiva_surprisal_q`

Header: [`include/quantiva/surprisal_q.h`](../include/quantiva/surprisal_q.h)

```c
quantiva_surprisal_q(uint32_t probability_q16, uint32_t *surprisal_q16);
```

Verified contract: `probability_q16` is a Q16.16 probability in 1..65536. The result is `-log2(probability_q16 / 65536)` in Q16.16, rounded to nearest with ties-to-even. A NULL output, zero probability, or value above 65536 returns false without changing the output. The implementation uses a fixed 32-step fractional logarithm approximation. `tests/surprisal_q_differential.c` exhaustively checks all 65,536 valid inputs against independent long-double `logl`, monotonicity, and invalid-output preservation; the observed maximum difference is one output code versus that floating reference, not a formal exact-error bound.

### `quantiva_tau_from_decay_q`

Header: [`include/quantiva/tau_from_decay_q.h`](../include/quantiva/tau_from_decay_q.h)

```c
quantiva_tau_from_decay_q(uint32_t retention_q16, uint32_t *tau_steps);
```

Verified contract: accepts Q0.16 retention values 24109..65535, corresponding to the documented inverse-decay domain. It returns an integer step count for `tau = -1 / ln(retention / 65536)`, rounded to nearest-even. NULL output or out-of-range retention fails without changing the output. The implementation uses a fixed 47-bit logarithm approximation and special cases the two top-end values; no global approximation bound is claimed. Direct test: [`tau_from_decay_q_test_tau_inverse.c`](../tests/tau_from_decay_q_test_tau_inverse.c).

### `quantiva_tick24_expand_u32`

Header: [`include/quantiva/tick24_expand_u32.h`](../include/quantiva/tick24_expand_u32.h)

```c
quantiva_tick24_expand_u32(uint32_t reference, uint32_t raw24, uint32_t *expanded);
```

Verified contract: expands the low 24 bits of a reference and `raw24` to the nearest representable `uint32_t` epoch. The true separation must be strictly less than 2^23 ticks; the exact antipode, raw values above `0xFFFFFF`, and additions/subtractions outside the uint32 range fail without modifying output. Direct test: [`tick24_expand_u32_test_differential.c`](../tests/tick24_expand_u32_test_differential.c).

### `quantiva_tick8_expand_u32`

Header: [`include/quantiva/tick8_expand_u32.h`](../include/quantiva/tick8_expand_u32.h)

```c
quantiva_tick8_expand_u32(uint32_t reference, uint8_t raw, uint32_t *expanded);
```

Verified contract: expands an 8-bit wrapping tick to the nearest representable `uint32_t` epoch. The true separation must be strictly less than 128 ticks; the antipode and uint32 endpoint overflow/underflow fail without modifying output. Direct test: [`tick8_expand_u32_test_differential.c`](../tests/tick8_expand_u32_test_differential.c).

### `quantiva_touch_calibrate3_q`

Header: [`include/quantiva/touch_calibrate3_q.h`](../include/quantiva/touch_calibrate3_q.h)

```c
quantiva_touch_calibrate3_q(const quantiva_touch_calibration_point_q calibration[3], int16_t raw_x, int16_t raw_y, int32_t *screen_x_q16_16, int32_t *screen_y_q16_16);
```

Verified contract: computes the exact affine map defined by three paired raw/screen calibration points, returning signed Q16.16 screen coordinates with one nearest-even rounding per axis. The raw points must be non-collinear; queries outside the calibration triangle are extrapolated. NULL pointers, aliased output pointers, a singular raw triangle, or an unrepresentable result fail without modifying either output. Direct test: [`touch_calibrate3_q_test_implementation.c`](../tests/touch_calibrate3_q_test_implementation.c).

### `quantiva_touch_velocity_q`

Header: [`include/quantiva/touch_velocity_q.h`](../include/quantiva/touch_velocity_q.h)

```c
quantiva_touch_velocity_q(int32_t start_x_q16_16, int32_t start_y_q16_16, int32_t current_x_q16_16, int32_t current_y_q16_16, uint32_t start_time_us, uint32_t now_us, int32_t *velocity_x_q16_16_per_s, int32_t *velocity_y_q16_16_per_s);
```

Verified contract: computes each Q16.16 coordinate velocity per second as `(current - start) * 1,000,000 / elapsed_us`, rounded to nearest-even. Elapsed time is modulo 2^32 and the actual interval must be less than one full wrap; zero elapsed is invalid. NULL or identical output pointers, or either result outside `int32_t`, fail and preserve both outputs. Direct test: [`touch_velocity_q_test_implementation.c`](../tests/touch_velocity_q_test_implementation.c).

### `quantiva_trajectory_trapezoid_step_q`

Header: [`include/quantiva/trajectory_trapezoid_step_q.h`](../include/quantiva/trajectory_trapezoid_step_q.h)

```c
quantiva_trajectory_trapezoid_step_q(int32_t position_q16, int32_t velocity_start_q16_per_s, int32_t velocity_end_q16_per_s, uint32_t dt_us, int32_t *position_out_q16);
```

Verified contract: integrates one Q16.16 position step using the trapezoidal displacement `(v_start + v_end) * dt_us / 2,000,000`, where velocities are Q16.16 units per second and `dt_us` is 0..65535. The displacement is rounded to nearest-even before adding to position. NULL output, an invalid duration, or an out-of-range final position fails without modifying output. Direct tests: [`trajectory_trapezoid_step_q_driver.c`](../tests/trajectory_trapezoid_step_q_driver.c) and [`trajectory_trapezoid_step_q_api.c`](../tests/trajectory_trapezoid_step_q_api.c).

### `quantiva_ultimate_gain_q`

Header: [`include/quantiva/ultimate_gain_q.h`](../include/quantiva/ultimate_gain_q.h)

```c
quantiva_ultimate_gain_q(int32_t relay_amplitude_q16_16, int32_t process_amplitude_q16_16, int32_t *gain_q16_16);
```

Verified contract: estimates the relay ultimate gain as `4 * relay_amplitude / (pi * process_amplitude)` for positive Q16.16 amplitudes, returning Q16.16. It uses the fixed Q30 approximation of `4/pi` and rounds the integer quotient to nearest-even. NULL output, nonpositive amplitudes, or a result above `INT32_MAX` fails without modifying output. The approximation constant is finite precision; no universal error bound is claimed. Direct test: [`ultimate_gain_q_test_ultimate_gain.c`](../tests/ultimate_gain_q_test_ultimate_gain.c).

### `quantiva_weight_normalize_q`

Header: [`include/quantiva/weight_normalize_q.h`](../include/quantiva/weight_normalize_q.h)

```c
quantiva_weight_normalize_q(const uint32_t *weights,size_t count,uint32_t *normalized);
```

Verified contract: normalizes 1..32 unsigned weights to Q16.16 values whose integer sum is exactly 65536. The sum of input weights must be nonzero. It uses floor shares then distributes remaining codes by descending fractional remainder; equal remainders favor the lower input index. Zero individual weights are allowed. Exact input/output aliasing is supported; partial overlap is unsupported. Invalid pointers/count or all-zero weights fail before writing. Direct test: [`weight_normalize_q_experiment.c`](../tests/weight_normalize_q_experiment.c).

### `quantiva_write_amplification_q`

Header: [`include/quantiva/write_amplification_q.h`](../include/quantiva/write_amplification_q.h)

```c
quantiva_write_amplification_q(uint32_t physical_bytes, uint32_t host_bytes, uint32_t *waf_q16);
```

Verified contract: computes `physical_bytes / host_bytes` as unsigned Q16.16, rounded to nearest-even. A zero host count or NULL output fails; a mathematically rounded result above `UINT32_MAX` is rejected. Failure leaves output unchanged. Direct test: [`write_amplification_q_test_write_amplification_q.c`](../tests/write_amplification_q_test_write_amplification_q.c).
