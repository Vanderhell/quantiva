# ESP32-S3 device results: `rm_scalar_outlier_gate_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python integer oracle checks `innovation^2 <= threshold * (prior_variance + measurement_variance)` exactly. No division or rounding is involved. The test also checks return validity separately from the classification and verifies unchanged Boolean sentinels for invalid/null calls.
- Each run includes the full 135,168 reduced domain (16 x 16 variance pairs, 33 signed innovations, 16 thresholds), directed exact/just-outside boundaries and int32 endpoints, plus 50,000 seeded full-width cases.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 189,675 | 0 | 0.54928 us | 3,338 |
| 2 | 189,675 | 0 | 0.52688 us | 3,629 |
| 3 | 189,675 | 0 | 0.53256 us | 3,236 |
| Total | 569,025 | 0 | - | - |

The maximum signed innovation square and maximum threshold-times-variance products fit the specified uint64 arithmetic and were included in the directed tests. Observed cycle maxima include interrupt variation and are not WCET guarantees. No long-run state applies.

## Footprint

Complete Arduino serial harness: 278,519 bytes flash and 21,436 bytes global RAM, including Arduino and USB runtime. Candidate-only host GCC `-Os` evidence: 196 bytes text, zero data/BSS, and a 16-byte static frame. Not an ESP32 candidate-only measurement.

## Embedded usefulness

Category: scalar Kalman measurement validation / outlier gating. Useful when a sensor-fusion loop needs an exact, inclusive NIS threshold check before updating a unity-observation scalar filter, without a division or floating point. The threshold-to-probability policy and filter update remain caller-owned. Use a probabilistic gate helper if threshold selection should be tied to chi-square confidence, or a multivariate validator for vector observations. This primitive does not determine whether the assumed variances are calibrated.
