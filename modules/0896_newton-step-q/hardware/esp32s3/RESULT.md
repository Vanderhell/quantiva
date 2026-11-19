# ESP32-S3 result: rm_newton_step_q

## Status and use

**SPECIALIZED; isolated.** Category: one checked fixed-point Newton root-estimation update. Inputs x, f(x), and f'(x) are signed Q16.16; result is nearest-even `x - f/df` in Q16.16.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 100,130 device outputs matched an independent Python exact-integer/rational oracle for final ties-to-even update: 125 directed extrema/tie cases and 100,000 seeded full-width triples.
- 63 cases (zero derivative or updated estimate outside int32) returned false and preserved sentinel. INT32_MIN denominator/numerator, signs, exact/half quotient cases were included.
- Existing strict GCC host suite passed 500,000 seeded full-width cases and zero-derivative preservation. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run state test does not apply.

## Measured target cost

- 253 cycles/call (~1.05 us at 240 MHz), averaged over 10,000 varied residuals with a large nonzero derivative. Includes loop overhead.
- Xtensa GCC `-Os`: 200 B `.text`, no literals/data/BSS; reported stack 64 B.
- Complete Arduino image: 310,116 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial harness.
- Existing host benchmark: 5 million calls in 0.072 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** calibration or control firmware performs one Newton correction from separately computed residual and derivative values, with deterministic division rounding and explicit range failure.

**Not useful when:** derivative approaches zero and step safety needs damping, bracketing or trust-region logic; convergence/iteration limits must be guaranteed; or f/x scales do not match the stated derivative units. Caller owns safeguards and iteration policy.

## Alternatives and limitations

Bisection or safeguarded secant preserve a bracket; damped Newton limits step size. This is only one update, with no convergence guarantee, damping, derivative computation, or unit conversion. Zero derivative and int32 overflow are reported, not saturated.
