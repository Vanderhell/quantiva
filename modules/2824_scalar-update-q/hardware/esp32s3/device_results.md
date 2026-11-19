# ESP32-S3 device results: `rm_scalar_update_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python `Fraction` oracle: `prior + round_even(gain * (measurement-prior) / 65536)`. The gain is valid only in raw range [0,65536]; null output and invalid gains must fail without changing the output sentinel.
- Each run covers all 65,537 gain codes with alternating full int32 endpoint residuals, tie/small-delta probes at critical gains, directed signed and invalid boundaries, and 50,000 seeded full-width triples. This explicitly exercises a residual as large as 4,294,967,295.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 116,381 | 0 | 0.26697 us | 4,351 |
| 2 | 116,381 | 0 | 0.26115 us | 4,487 |
| 3 | 116,381 | 0 | 0.26570 us | 4,152 |
| Total | 349,143 | 0 | - | - |

Output matched the exact oracle and invalid calls preserved the sentinel. Cycle maxima include interrupts and are not WCET guarantees. No long-run drift applies to this stateless update.

## Footprint

Complete Arduino serial harness: 278,603 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only host GCC `-Os` footprint: 224 bytes `.text`, zero `.data`/`.bss`, 8-byte static frame. Not an ESP32 candidate-only measurement.

## Embedded usefulness

Category: scalar state estimation / sensor fusion. Useful for a bounded-gain scalar Kalman correction in sensor or ADC firmware where full-range signed measurements require a widened residual and deterministic nearest-even output. It does not calculate covariance or gain, select measurements, or guarantee filter consistency. Use a richer filter when those responsibilities are needed; floating point may be preferable when its cost is acceptable and a wider dynamic model is required.
