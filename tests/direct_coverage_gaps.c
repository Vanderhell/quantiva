#include <quantiva/altitude_pressure_hint_q.h>
#include <quantiva/approx_convexity_check_q.h>
#include <quantiva/approx_max_error_q.h>
#include <quantiva/approx_merge_error_q.h>
#include <quantiva/approx_relative_error_q.h>
#include <quantiva/approx_rms_error_q.h>
#include <quantiva/dewpoint_hint_q.h>
#include <quantiva/harvest_storage_margin.h>
#include <quantiva/heat_index_hint_q.h>
#include <quantiva/kalman2_cov_update_q.h>
#include <quantiva/kalman2_gain_vel_q.h>
#include <quantiva/linear_interp_ratio_i32.h>
#include <quantiva/lut_compression_ratio_q.h>
#include <quantiva/lut_quantize_values_i32.h>
#include <quantiva/q_decimal_error.h>
#include <quantiva/q_decimal_places.h>
#include <quantiva/q_convert_sat.h>
#include <quantiva/q_ppm_to_ratio.h>
#include <quantiva/q_ratio_to_ppm.h>
#include <quantiva/range_expand_i32.h>
#include <quantiva/ring_epoch_expand_u32.h>
#include <quantiva/saturating_cast_i64_i32.h>
#include <quantiva/sine_lut_interp_q.h>
#include <quantiva/surprisal_q.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    const int32_t monotone[] = {1, 2, 3};
    const int32_t concave[] = {0, 2, 3};
    const int32_t ref[] = {100, 200};
    const int32_t approx[] = {110, 100};
    const int16_t rms_ref[] = {1, 2};
    const int16_t rms_approx[] = {2, 2};
    const uint16_t x[] = {0, 1, 2};
    const int32_t y[] = {0, 10, 20};
    const int32_t qvalues[] = {0, 50, 100};
    const int32_t sine[] = {0, 100, 0, -100};
    quantiva_approx_merge_error_q_result merge = {9, 9};
    quantiva_approx_relative_error_q_result relative = {9, 9};
    quantiva_kalman2_cov_q prior = {65536, 0, 65536};
    quantiva_kalman2_cov_q posterior = {9, 9, 9};
    quantiva_decimal_error decimal = {9, 9};
    uint16_t codes[3] = {99, 99, 99};
    uint64_t expanded = 99;
    uint32_t value = 99, max_error = 99, rms_error = 99;
    unsigned decimal_places = 99u;
    int32_t signed_value = 99, lo = 99, hi = 99, gain = 99, integer = 99;
    int16_t temperature = 99;
    int64_t margin = 99, ratio = 99, ppm = 99;

    CHECK(quantiva_altitude_pressure_hint_q(0, &value) && value == 101325u);
    CHECK(!quantiva_altitude_pressure_hint_q(11000001u, &value));
    CHECK(quantiva_approx_convexity_check_q(monotone, 3u));
    CHECK(!quantiva_approx_convexity_check_q(concave, 3u));
    CHECK(quantiva_approx_max_error_q(ref, approx, 2u, &max_error) && max_error == 100u);
    CHECK(!quantiva_approx_max_error_q(NULL, approx, 2u, &max_error));
    CHECK(quantiva_approx_merge_error_q(x, y, 3u, &merge));
    CHECK(merge.numerator == 0u && merge.denominator == 2u);
    CHECK(quantiva_approx_relative_error_q(ref, approx, 2u, &relative));
    CHECK((uint64_t)relative.numerator * 2u == (uint64_t)relative.denominator);
    CHECK(quantiva_approx_rms_error_q(rms_ref, rms_approx, 2u, &rms_error) && rms_error == 1u);
    CHECK(quantiva_q_decimal_places(INT64_C(8), 16u, &decimal_places));
    CHECK(decimal_places == 13u);
    CHECK(quantiva_q_decimal_places(-INT64_C(8), 16u, &decimal_places));
    CHECK(decimal_places == 13u);
    CHECK(quantiva_q_decimal_places(INT64_MIN, 16u, &decimal_places));
    CHECK(decimal_places == 0u);
    CHECK(quantiva_dewpoint_hint_q(5000u, 2000, &temperature));
    CHECK(temperature <= 2000 && temperature >= -2000);
    CHECK(quantiva_experiment_harvest_storage_margin_uJ(1000u, 5000u, 3000u,
          100u, 1000u, 1000u, &margin) && margin == INT64_C(7900000));
    CHECK(quantiva_heat_index_hint_q(8000, 5000u, &temperature));
    CHECK(quantiva_kalman2_cov_update_q(&prior, 32768, 0, 65536, &posterior));
    CHECK(posterior.p00_q16_16 >= 0 && posterior.p11_q16_16 >= 0);
    CHECK(quantiva_kalman2_gain_vel_q(65536, 32768, 32768, &gain));
    CHECK(gain == 21845);
    CHECK(quantiva_linear_interp_ratio_i32(-100, 100, 1u, 4u, &signed_value));
    CHECK(signed_value == -50);
    CHECK(quantiva_lut_compression_ratio_q(10u, 2u, 0u, &value) && value == 5u);
    CHECK(quantiva_lut_quantize_values_i32(qvalues, 3u, 0, 100, 3u, codes));
    CHECK(codes[0] == 0u && codes[1] == 1u && codes[2] == 2u);
    CHECK(quantiva_q_decimal_error(65536, 16u, 1, 0u, &decimal));
    CHECK(decimal.numerator == 0 && decimal.denominator == 65536u);
    CHECK(quantiva_q_ppm_to_ratio(INT64_C(1000000), &ratio) && ratio == 1);
    CHECK(quantiva_q_ratio_to_ppm(65536, 16u, &ppm) && ppm == 1000000u);
    CHECK(quantiva_q_convert_sat(98304, 16u, 0u, &integer) && integer == 2);
    CHECK(quantiva_range_expand_i32(10, 20, 3u, &lo, &hi) && lo == 7 && hi == 23);
    CHECK(quantiva_ring_epoch_expand_u32((UINT64_C(1) << 32) + 100u, 110u, &expanded));
    CHECK(expanded == (UINT64_C(1) << 32) + 110u);
    CHECK(quantiva_saturating_cast_i64_i32(INT64_MAX) == INT32_MAX);
    CHECK(quantiva_sine_lut_interp_q(sine, 4u, 0u, &signed_value) && signed_value == 0);
    CHECK(quantiva_surprisal_q(65536u, &value) && value == 0u);
    CHECK(quantiva_surprisal_q_experiment(65536u, &value) && value == 0u);

    /* Failure outputs stay unchanged for the output-bearing API cases. */
    max_error = 123u; CHECK(!quantiva_approx_max_error_q(NULL, approx, 2u, &max_error) && max_error == 123u);
    merge.numerator = 77u; CHECK(!quantiva_approx_merge_error_q(x, y, 1u, &merge) && merge.numerator == 77u);
    relative.numerator = 77u; CHECK(!quantiva_approx_relative_error_q(NULL, approx, 2u, &relative) && relative.numerator == 77u);
    value = 123u; CHECK(!quantiva_lut_compression_ratio_q(1u, 0u, 0u, &value) && value == 123u);
    ratio = 123; CHECK(!quantiva_q_ppm_to_ratio(INT64_C(1000000), NULL) && ratio == 123);
    signed_value = 123; CHECK(!quantiva_sine_lut_interp_q(NULL, 4u, 0u, &signed_value) && signed_value == 123);
    expanded = 123u; CHECK(!quantiva_ring_epoch_expand_u32(0u, UINT32_C(0x80000000), &expanded) && expanded == 123u);
    return 0;
}
