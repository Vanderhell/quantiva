# ESP32-S3 device results: `rm_kalman2_update_vel_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Compared with Python arbitrary-precision `Fraction`: `v_next = v_pred + round_even(Kv * (z-x_pred) / 65536)`. The signed gain is unrestricted over int32; invalid null pointers and out-of-range results must preserve the sentinel.
- Each run covers 3,773 small-domain combinations, directed full-width state/position/gain and half-tie cases, 50,000 seeded full-width tuples, and a 100,000-step deterministic state trajectory. The host constructs each trajectory input from the prior exact oracle output, and checks every board result.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 156,797 | 0 | 0.34942 us | 3,653 |
| 2 | 156,797 | 0 | 0.35625 us | 4,490 |
| 3 | 156,797 | 0 | 0.35042 us | 3,680 |
| Total | 470,391 | 0 | - | - |

All trajectory transitions, exact endpoint/overflow decisions, and output sentinels matched. Cycle maxima include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,563 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only GCC `-Os` object footprint is 208 bytes text with an 8-byte static frame according to the experiment evidence; this is not candidate-only ESP32 cost.

## Embedded usefulness

Category: two-state Kalman velocity correction / sensor fusion. Useful when an int32 Q16.16 position innovation updates velocity through a signed cross-state gain, including cases where the subtraction requires 33 bits. It does not calculate covariance or gain. Use a general scalar update for same-state correction, or floating point/richer state representation when one Q16.16 scale cannot represent the system adequately.
