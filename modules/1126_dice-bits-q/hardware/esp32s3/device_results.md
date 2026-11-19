# ESP32-S3 results: isolated `rm_dice_bits_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG, CPU set to 240 MHz.
- The isolated candidate implementation in `implementation/dice_bits.c` was included directly in the test sketch. Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa compile, upload, flash verification, and run passed.
- Harness image: 280,219 bytes flash; globals: 21,492 bytes, including Arduino runtime and USB transport.

## Oracle campaign

Three reset sessions each tested 20,000 `(a,b,width)` triples with widths 1..32, including empty/empty, disjoint and identical endpoints, high-bit masking, and seeded full-width pairs. The independent Python oracle uses `int.bit_count` and exact `Fraction` ties-to-even rounding for `2*intersection/(count(A)+count(B))`; empty/empty maps to 65536. All 60,000 device outputs matched. Host tests additionally exhaust all 65,536 ordered 8-bit pairs and check 100,000 reproducible seeded full-width pairs. Exact Dice/Jaccard rational identity was confirmed for all 65,536 8-bit pairs.

| Reset run | Cases | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 155.07 | 0.646 us | 3,095 |
| 2 | 20,000 | 155.74 | 0.649 us | 3,091 |
| 3 | 20,000 | 156.43 | 0.652 us | 3,885 |
| Total | 60,000 | 155.75 | 0.649 us | 3,885 |

The outlier is not WCET and may include interrupt effects. No long-run drift test applies to the stateless function.

## Compiler and cost

Strict GCC candidate tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa build/upload passed. GCC host `-Os` object text is 324 bytes; host stack report is 48 bytes for the function plus 8 bytes for its private helper. These are not Xtensa stack figures. Host GCC `-O2` measured 10 million calls in 0.186 s. On the same MCU, Dice was slower than Jaccard (155.75 vs 124.75 cycles/call) because this implementation uses two population counts and a denominator division.

## Embedded fit and disposition

This specialized score is useful when an external protocol or model prescribes Sørensen–Dice calibration for sparse feature masks or binary diagnostic signatures. Jaccard preserves the exact ranking and `D=2J/(1+J)`; therefore Dice adds no ordering information and is not broadly useful when score thresholds can be transformed. Keep it isolated for interoperability, rather than adding another general public API. For one local use, direct set counts may also reduce code; floating point is reasonable when already used and Q0.16 is unnecessary.
