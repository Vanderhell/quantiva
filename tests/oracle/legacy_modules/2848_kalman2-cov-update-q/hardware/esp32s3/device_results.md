# ESP32-S3 device results: `rm_kalman2_cov_update_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The sketch compiles the candidate together with the project's actual `src/q_mul_round_even.c`. The independent Python oracle uses arbitrary-precision `Fraction` nearest-even rounding at every specified Q16.16 stage, and checks input/output PSD constraints, range failures, invalid pointers, and transactional behavior. Input/output covariance aliasing is explicitly exercised.
- Each run covers 55,300 reduced exhaustive cases, 50,000 seeded full-width PSD covariances/gains/noise tuples, and explicit invalid PSD/gain/noise cases. Seeded cases also exercise alias, null prior/output, invalid gains and negative variance.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 105,306 | 0 | 4.98317 us | 6,784 |
| 2 | 105,306 | 0 | 5.00745 us | 7,001 |
| 3 | 105,306 | 0 | 4.97242 us | 7,870 |
| Total | 315,918 | 0 | - | - |

Both successful covariance tuples and failed-call storage matched the staged Fraction oracle, including aliased in-place updates. Observed maxima include interrupts and are not WCET guarantees. The transform is stateless, so a long-run drift trial does not apply.

## Footprint

Complete Arduino serial harness plus the candidate and shared Q multiply dependency: 279,203 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only host object was measured separately as 788 bytes text, with a further 224 bytes for the shared Q multiply helper and a 176-byte candidate frame. ESP32 figures are not candidate-only.

## Embedded usefulness

Category: two-state Kalman covariance update / sensor fusion. Useful for fixed-point `[position, velocity]` estimators with a scalar position measurement when the Joseph form, PSD validation, and transactional output are required. It is expensive for a small MCU (about 5 us observed here, with eleven rounded multiplications and multiple checks). Use a simpler update only when its covariance guarantees and rounding contract are acceptable; use float/matrix libraries when available and broader models are needed. The candidate remains specialized.
