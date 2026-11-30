# ESP32-S3 result: rm_poly_eval3_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point direct-coefficient cubic evaluation on normalized t in [0,1]. Coefficients are signed Q15; t is Q0.16.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 outputs matched an independent Python arbitrary-precision integer model of every staged nearest-even Horner reduction. Corpus: four full t=0..65536 sweeps and 20,000 seeded full-width coefficient tuples.
- Exact Python `Fraction` comparison to ideal `c0+c1*t+c2*t²+c3*t³` measured maximum error 0.500008 Q15 LSB in the device corpus.
- 3,202 staged results outside int16 returned false and preserved sentinel 0x1357. Null output and t=65537 were rejected preserving output.
- Strict GCC host test passed reduced exhaustive coefficients [-12,12] with t increments 1024 plus 350,000 seeded full-width cases. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 301 cycles/call (~1.25 us at 240 MHz), averaged over 10,000 calls with extreme coefficients and a 16-bit t sweep. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 334 B `.text`, no literals/data/BSS. Stack reports 32 B public frame and 32 B helper frame; conservative call-chain sum 64 B.
- Complete Arduino image: 310,260 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial harness.
- Existing host benchmark: 5 million calls in 0.110 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** calibration or signal-approximation firmware repeatedly evaluates a precomputed cubic over a bounded normalized interval and wants deterministic integer-only coefficients.

**Not useful when:** monotonic bounded shape is required (use PCHIP or Bezier), coefficients are not precomputed, float is simpler, or multiple wide multiplies exceed the cycle budget. No fitting or approximation-error guarantee is provided.

## Alternatives and limitations

Direct monomial coefficients differ from Newton coefficients and their staged evaluation; conversions can exceed int16 range and alter rounding. This evaluator accepts only degree three on t in [0,1], returns int16, and rejects staged overflow rather than saturating.
