# ESP32-S3 device validation: `rm_q64_reciprocal`

## Device and build

- ESP32-S3 v0.2 over USB Serial/JTAG, 240 MHz, Arduino ESP32 core 3.3.10.
- Isolated C99 implementation; firmware image 278,823 bytes and global RAM 21,436 bytes.

## Tests and measurements

Three runs each checked 85,615 `(raw, fractional_bits, output-is-null)` cases (256,845 total): exhaustive signed raw values -512..512 across every valid F 0..63 (65,600 cases/run), directed zero/sign/int64/invalid-F boundaries and 20,000 deterministic full-width raw/F/null tuples per run. Python arbitrary-precision division of `2^(2F)` by `abs(raw)`, exact nearest-even rounding, sign application and int64 range checks formed the independent oracle. All results matched, including `INT64_MIN` and overflow rejection with unchanged output.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 85,615 | 0 | 5,492.89 | 12,833 |
| 2 | 85,615 | 0 | 5,500.34 | 12,864 |
| 3 | 85,615 | 0 | 5,499.46 | 12,881 |

Mean cost was about 22.9 microseconds at 240 MHz; observed maxima were 53.5–53.7 microseconds and are not WCET bounds. The implementation performs a fixed 128-step binary division for each valid input.

## Use and category

Category: fixed-point reciprocal / DSP. Computes same-scale signed Q reciprocal without floating point and with exact ties-to-even rounding. Useful only where integer-only deterministic behavior and the Q64 range are required; its 128 iterations are costly, so a narrower Q format, hardware/software floating point, or a bounded-domain approximation may be preferable.
