# ESP32-S3 device results: `rm_scalar_innovation_score_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python `Fraction` nearest-even oracle for raw Q16.16 `round_even((measurement-prediction)^2 / (P+R))`, returned as uint64. Null output, negative variances, and zero total variance must fail without changing a 64-bit sentinel.
- Each run includes all 132,096 reduced combinations (32 x 32 variance pairs by 129 signed innovations), directed extreme input/variance and output-width cases, plus 50,000 seeded full-width tuples.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 183,904 | 0 | 1.05759 us | 5,011 |
| 2 | 183,904 | 0 | 1.05478 us | 4,863 |
| 3 | 183,904 | 0 | 1.05778 us | 4,865 |
| Total | 551,712 | 0 | - | - |

All scores and invalid-call sentinels matched. The full-span innovation squared remains representable in uint64. Observed maxima include interrupts and are not WCET guarantees. This stateless function has no long-run accumulation to test.

## Footprint

Complete Arduino serial harness: 278,619 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only host GCC `-Os` evidence is 208 bytes text, zero data/BSS, and an 8-byte static frame; this is not ESP32 candidate-only cost.

## Embedded usefulness

Category: scalar Kalman diagnostics / innovation consistency scoring. Useful when firmware needs a continuous NIS score for telemetry or caller-defined policies and wants exact deterministic integer arithmetic. A rounded score can lose threshold boundary information; use the exact cross-product gate in candidate 2836 when the decision itself must be exact. This function does not choose chi-square confidence thresholds, calibrate variances, or handle vector observations.
