# ESP32-S3 result: rm_newton_interp3_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point Newton-form cubic polynomial evaluation. Evaluates a degree-at-most-three polynomial over normalized t in [0,1] from four precomputed Q15 Newton coefficients.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 device outputs matched an independent Python arbitrary-precision integer oracle for all three staged nearest-even reductions. Set included four dense complete t=0..65536 sweeps and 20,000 seeded full-width coefficient tuples.
- Exact Python `Fraction` evaluation of the ideal cubic measured maximum error 0.994111 Q15 LSB among representable device results.
- 3,022 outputs outside int16 returned false while preserving sentinel 0x1357. Null output and t=65537 were rejected at startup without modifying output.
- Strict GCC C11 suite passed 39,135,393 reduced-grid evaluations (coefficients [-16,16], query steps 2048) and 200,000 seeded full-width cases with ideal error <=2 LSB. Host smoke passed endpoints, overflow preservation, invalid-query and null-output checks. Clang and clang-cl strict source compilation passed.
- ASan/UBSan unavailable: installed MinGW linker cannot find `-lasan` or `-lubsan`. Stateless; long-run state test does not apply.

## Measured target cost

- 255 cycles/call (~1.06 us at 240 MHz) averaged over 10,000 calls with extreme coefficients and a 16-bit query sweep. Includes loop overhead; no per-call allocation.
- Xtensa GCC `-Os`: 336 B `.text`, no literal/data/BSS; static stack reports 32 B for the public frame and 32 B for its helper; conservative call-chain sum 64 B.
- Complete Arduino image: 310,264 B flash; globals 22,184 B; 352,636 B free heap at startup. Runtime and serial test harness are included.
- Existing host benchmark: 5 million calls in 0.076 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** a precomputed cubic curve is evaluated repeatedly in firmware and its Newton coefficients can be prepared once, possibly from nonuniform source nodes.

**Not useful when:** raw uniform samples are available and Lagrange/PCHIP is clearer; monotonicity or boundedness is required; coefficients change every query; or up to 2 Q15 LSB of staged rounding error and int16 overflow rejection are unacceptable. Float or direct polynomial coefficients may be simpler with an FPU.

## Alternatives and limitations

This shares the cubic polynomial family with Lagrange interpolation, while its input contract accepts precomputed Newton coefficients and amortizes basis construction. It does not generate coefficients or map physical coordinates. Three intermediate nearest-even reductions define its output; it is not a single-round ideal rational evaluator. Final int16 overflow is rejected, not saturated.
