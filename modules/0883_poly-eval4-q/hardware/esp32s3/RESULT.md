# ESP32-S3 result: rm_poly_eval4_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point direct-coefficient quartic evaluation over normalized t in [0,1]. Five coefficients are signed Q15; t is Q0.16.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 device outputs matched an independent Python arbitrary-precision staged-integer oracle: four full t=0..65536 sweeps and 20,000 seeded full-width coefficient tuples.
- Exact Python `Fraction` comparison to ideal `c0+c1*t+c2*t²+c3*t³+c4*t⁴` measured maximum deviation 0.500013 Q15 LSB.
- 3,340 results outside int16 returned false and preserved sentinel 0x1357. Null output and t=65537 were rejected preserving output.
- Strict GCC host suite passed 6,311,981 reduced exhaustive coefficient/query cases plus 300,000 seeded full-width cases. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 374 cycles/call (~1.56 us at 240 MHz), averaged over 10,000 calls with extreme coefficients and a 16-bit query sweep. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 376 B `.text`, no literal/data/BSS. Stack reports 32 B public frame and 32 B helper frame; conservative call-chain sum 64 B.
- Complete Arduino image: 310,320 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial test harness.
- Existing host benchmark: 5 million calls in 0.138 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware evaluates a precomputed quartic calibration or approximation on a normalized interval using deterministic integer arithmetic and compact coefficients.

**Not useful when:** degree two or three is enough, monotonic shape constraints are required, approximation error must be certified, coefficients are not precomputed, or float is simpler and faster on the target.

## Alternatives and limitations

This extends the direct polynomial evaluators at #881/#882 to degree four, with more cycles and staged rounding. Newton forms and table interpolation are alternatives. It only supports normalized t in [0,1], int16 coefficients/output, and offers no fitting or approximation-error certificate; overflow is rejected rather than saturated.
