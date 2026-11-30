# ESP32-S3 result: rm_poly_eval2_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point quadratic evaluation in direct monomial coefficient form. Coefficients are Q15; normalized unsigned t is Q0.16 in [0,1].

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 device outputs matched an independent arbitrary-precision Python integer oracle for the exact single-round ties-to-even polynomial. This comprised four complete t=0..65536 sweeps and 20,000 seeded full-width coefficient triples.
- 2,939 rounded results outside int16 returned false and preserved sentinel 0x1357. Null output and t=65537 were rejected at startup.
- Strict GCC host suite passed 140,882,625 reduced exhaustive cases and 400,000 seeded full-width cases, checking exact output or failure/preserved output. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 94 cycles/call (~0.39 us at 240 MHz), averaged over 10,000 calls with extreme coefficients and a 16-bit parameter sweep. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 218 B `.text`, 0 B literals/data/BSS; reported stack 32 B.
- Complete Arduino image: 310,132 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial test harness.
- Existing host benchmark: 5 million calls in 0.031 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware evaluates a fitted quadratic repeatedly over a normalized calibration or approximation interval, with deterministic integer-only semantics and explicit overflow rejection.

**Not useful when:** raw interpolation knots are available and Lagrange/PCHIP expresses the problem better, t can leave [0,1], float hardware or local Horner code is simpler, or the caller needs coefficient fitting or an approximation error bound.

## Alternatives and limitations

This accepts direct monomial coefficients and performs one exact final rounding. Newton form is algebraically transformable but has a different coefficient contract and staged rounding. Only degree two and normalized t in [0,1] are supported; output overflow is rejected rather than saturated.
