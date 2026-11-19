# ESP32-S3 device results: `rm_scalar_kalman_gain_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Compared against an independent Python `Fraction` nearest-even oracle for `K=round_even(P/(P+R) * 65536)`.
- Each run tests all 65,536 pairs in `[0,255]^2`, signed/zero/maximum boundaries including `INT32_MAX + INT32_MAX` in the widened denominator, null output, and 50,000 seeded full-width inputs. Invalid calls must preserve the output sentinel.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 115,698 | 0 | 1.22083 us | 4,838 |
| 2 | 115,698 | 0 | 1.21224 us | 6,816 |
| 3 | 115,698 | 0 | 1.23059 us | 4,911 |
| Total | 347,094 | 0 | - | - |

Both-zero denominator, negative variances, and null pointers were rejected; one-sided zero variance returned the correct endpoint gain. Observed cycle maxima include interrupt variation and are not WCET guarantees. Stateless conversion has no long-run drift to test.

## Footprint

Complete Arduino serial harness: 278,535 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only host GCC `-Os` footprint is 192 bytes `.text`, zero `.data`/`.bss`, and an 8-byte static frame; it is not an ESP32-only measurement.

## Embedded usefulness

Category: scalar Kalman estimation / sensor fusion. Useful for producing the prior weight in a scalar `H=1` Kalman update from nonnegative Q16.16 variances, including inputs whose sum exceeds int32. It does not propagate covariance or establish model consistency. Use generic division where domain limits and rounding already fit, or floating point for broader dynamic models when its resource cost is acceptable.
