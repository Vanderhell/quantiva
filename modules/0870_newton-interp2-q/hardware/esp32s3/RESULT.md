# ESP32-S3 result: rm_newton_interp2_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point Newton-form polynomial evaluation. Evaluates a degree-at-most-two Newton polynomial over the normalized interval [0,1] from three precomputed Q15 coefficients.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 device outputs matched an independent Python arbitrary-precision integer oracle for the two staged nearest-even reductions. Test set: four dense complete t=0..65536 sweeps and 20,000 seeded full-width coefficient triples.
- Exact Python `Fraction` evaluation of the ideal polynomial showed maximum error 4,294,475,785 / 4,294,967,296 Q15 LSB (about 0.999886 LSB) in representable target cases.
- 2,668 staged results outside int16 returned false and preserved sentinel 0x1357. Null output and t=65537 were rejected without modifying output.
- Existing strict GCC host suite passed 139,534,785 reduced-grid evaluations (coefficients [-64,64], all query steps of 1024) plus 250,000 seeded full-width triples. Host smoke passed endpoint, invalid-query, null-output, and overflow-preservation checks. Clang and clang-cl strict compilation passed.
- ASan/UBSan linking unavailable because installed MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run state test does not apply.

## Measured target cost

- 159 cycles/call average (~0.66 us at 240 MHz), measured over 10,000 calls with extreme coefficients and a 16-bit query sweep. Includes loop overhead; no per-call allocation.
- Xtensa GCC `-Os`: 400 B `.text`, 8 B literal data, no `.data` or `.bss`; reported stack 32 B.
- Complete Arduino image: 310,320 B flash; globals 22,184 B; 352,636 B free heap at startup. These totals include runtime and serial harness.
- Existing host benchmark: 5 million calls in 0.045 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware already stores Newton divided-difference coefficients and evaluates many query points on a normalized segment; coefficients can be prepared once, including from nonuniform source nodes, outside this evaluator.

**Not useful when:** inputs are raw uniformly spaced samples (Lagrange table evaluators are more direct), coefficient generation is needed each call, monotone bounded output is required, or a one-LSB staged error and possible int16 rejection near limits are unacceptable. Float or explicit precomputed polynomial coefficients can be simpler on an FPU-equipped target.

## Alternatives and limitations

This is algebraically the same quadratic polynomial family as Lagrange interpolation, but takes precomputed Newton coefficients rather than uniform samples. It omits coefficient generation and physical-coordinate normalization. Results are the documented staged fixed-point evaluation, not one final rounding of the ideal rational expression; output overflow is rejected, not saturated.
