# ESP32-S3 device results: `rm_kalman2_gain_vel_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python `Fraction` nearest-even oracle for `Kvel = round_even(65536 * P01 / (P00 + R))`. The frame carries fields in `(P00, R, P01, null-mode)` order; the harness maps these into the API's `(P00, P01, R)` parameter order.
- Each run includes all 66,560 reduced tuples (`P00,R` in `[0,31]`, signed `P01` in `[-32,32]`), signed/zero/max and null-output boundaries, plus 50,000 seeded full-width tuples. Failed calls must preserve the output sentinel.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 117,584 | 0 | 0.97711 us | 4,937 |
| 2 | 117,584 | 0 | 0.99210 us | 4,558 |
| 3 | 117,584 | 0 | 0.97522 us | 4,512 |
| Total | 352,752 | 0 | - | - |

Zero denominator, out-of-range quotient and null output decisions matched the oracle; output storage was unchanged on failure. This API does not receive `P11`, so it cannot validate covariance PSD. Cycle maxima include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,647 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only GCC `-Os` object: 224 bytes text, zero writable data/BSS, 8-byte static frame. This is not candidate-only ESP32 cost.

## Embedded usefulness

Category: two-state Kalman gain / sensor fusion. Useful to compute the signed velocity component for a scalar position observation while retaining the full `P00+R` sum beyond int32. It does not validate the full covariance because `P11` is absent. Use a complete gain/covariance routine when consistency validation is required, or generic division where the narrower denominator contract is sufficient.
