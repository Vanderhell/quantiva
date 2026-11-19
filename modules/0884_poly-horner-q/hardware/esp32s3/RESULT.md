# ESP32-S3 result: rm_poly_horner_q

## Status and use

**SPECIALIZED; isolated.** Category: bounded-degree fixed-point polynomial evaluation. Accepts caller-owned ascending Q15 coefficients, count 1..16 (degree 0..15), and normalized Q0.16 t in [0,1].

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 95,617 outputs matched an independent Python arbitrary-precision staged-integer oracle across all supported counts: a full 65,537-point t sweep at count 16, 30,000 seeded variable-degree full-width arrays, and boundary cases for every count.
- Exact Python `Fraction` comparison to the ideal polynomial measured a maximum deviation of 0.500008 Q15 LSB in this device corpus.
- 4,827 out-of-int16 staged results returned false and preserved sentinel 0x1357. Count 0/17, invalid t, null coefficient pointer, and null output were rejected.
- Existing strict GCC host test passed 120,000 reduced polynomial cases and 300,000 seeded arrays. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- Maximum-count evaluator: 1,165 cycles/call (~4.85 us at 240 MHz), averaged over 10,000 calls with full-width alternating coefficients and varying t. Coefficient setup was outside the timed section; loop overhead remains included.
- Xtensa GCC `-Os`: 422 B `.text`, 8 B literals, 0 B data/BSS; reported stack 32 B.
- Complete Arduino image: 310,496 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial test harness.
- Existing host benchmark: 5 million degree-5 calls in 0.205 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware evaluates small caller-owned calibration or approximation arrays with varying degree up to 15 and wants a single bounded, allocation-free routine.

**Not useful when:** degree is known and a fixed-degree routine is smaller or faster, coefficient count is high, error bounds need certification, float is more practical, or coefficients are not already prepared. Staged error accumulates with degree and output overflow is rejected.

## Alternatives and limitations

Fixed-degree #881–883 functions can be cheaper for known degrees. This evaluator accepts ascending Q15 coefficients, uses up to 15 Horner multiply/reductions, and only supports normalized t in [0,1]. It provides no fitting or approximation-error guarantee; the coefficient array remains caller-owned.
