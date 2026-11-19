# ESP32-S3 results: `rm_jaccard_bits_q`

## Device and build

- Target ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Production source and population-count dependency compiled with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa; build, upload, flash verification, and execution passed.
- Harness image: 280,227 bytes flash; globals: 21,492 bytes, including Arduino runtime and USB transport.

## Oracle campaign

Three reset sessions each tested 20,000 pairs at widths 1..32. The vector set includes empty/empty, disjoint and identical endpoints, width masking and seeded full-width pairs. Host Python independently counts masked intersection and union with arbitrary-precision `int.bit_count`; it defines empty/empty as 65536 and otherwise uses exact `Fraction` ties-to-even rounding. All 60,000 device outputs matched. The host campaign separately passed 65,536 exhaustive ordered 8-bit pairs, 1,152 width/endpoint combinations, and 100,000 seeded full-width inputs.

| Reset run | Cases | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 124.85 | 0.520 us | 3,178 |
| 2 | 20,000 | 125.70 | 0.524 us | 3,177 |
| 3 | 20,000 | 123.70 | 0.515 us | 3,084 |
| Total | 60,000 | 124.75 | 0.520 us | 3,178 |

The maximum is not a WCET guarantee and may include interrupts. This primitive is stateless; long-run drift testing does not apply.

## Compiler and cost

Strict GCC candidate test, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa Arduino compile passed. GCC host `-Os` object text is 252 bytes and its stack report is 80 bytes; those are host compiler values, not Xtensa measurements. A host GCC `-O2` benchmark took 0.153 s for 10 million full-width calls. For comparison, the adjacent Hamming similarity primitive measured 92.03 cycles/call on the same MCU; Jaccard costs more because it counts an intersection and a union and divides by union population.

## Embedded fit

Jaccard is suited to sparse capability, event, feature, and diagnostic masks when common zero bits must not raise similarity. Hamming agreement is cheaper and better when every bit position is meaningful, including absence. Raw intersection/union counts are preferable when callers need counts rather than a normalized score. For one local use, direct target popcount plus ratio may reduce code; avoid using this score for ordinal words or fields with different weights.
