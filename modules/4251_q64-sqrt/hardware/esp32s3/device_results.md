# ESP32-S3 device validation: `rm_q64_sqrt`

## Device and build

- ESP32-S3 v0.2 over USB Serial/JTAG, 240 MHz, Arduino ESP32 core 3.3.10.
- Isolated C99 implementation; firmware image 278,851 bytes and global RAM 21,436 bytes.

## Tests and measurements

Three runs each checked 87,850 `(raw, fractional_bits, output-is-null)` cases (263,550 total): exhaustive raw values 0..1,023 across every valid fractional-bit count 0..63 (65,536 cases/run), selected raw edges across every byte-valued F, negative and invalid-F inputs, null output, and 20,000 deterministic full-width signed inputs per run. Python arbitrary-precision `math.isqrt(raw << F)` and exact remainder rounding independently formed the oracle. All results matched, including the maximum 126-bit mathematical radicand at `(INT64_MAX, 63)` and transactional invalid-input behavior.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 87,850 | 0 | 4,859.01 | 12,279 |
| 2 | 87,850 | 0 | 4,858.46 | 12,549 |
| 3 | 87,850 | 0 | 4,857.95 | 12,618 |

Mean cost was about 20.24 microseconds at 240 MHz; maximum observed samples were 51.2–52.6 microseconds and are not WCET bounds. The implementation performs 63 digit iterations for every valid input, so cost is fixed and materially higher than simple integer helpers.

## Use and category

Category: fixed-point square root / DSP. Computes a same-scale signed Q value without floating point or 128-bit compiler extensions. It is useful when deterministic integer-only Q math is needed and this measured cost is acceptable. Keep the helper SPECIALIZED and isolated where a hardware/software floating-point `sqrt`, narrower format, or application-specific lookup/refinement is cheaper or clearer.
