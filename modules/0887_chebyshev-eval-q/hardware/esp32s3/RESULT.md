# ESP32-S3 result: rm_chebyshev_eval_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point Chebyshev-series evaluation using Clenshaw recurrence. Coefficients are ascending Q15, count 1..16; x is signed Q1.15 in [-1,1].

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- All 95,617 device outputs matched an independent Python arbitrary-precision integer model of the staged Clenshaw reductions across counts 1..16: full x=-32768..32768 sweep at count 16, 30,000 seeded arrays and boundary cases for every count.
- Exact Fraction forward Chebyshev recurrence measured maximum difference of 1/2 Q15 LSB from the ideal series in the tested corpus.
- Count 0/17, x=32769, null coefficients and null output were rejected preserving output. Valid results fit int32; basis terms obey |Tₖ(x)|<=1 on the supported domain.
- Strict GCC host test passed 80,000 reduced cases and 300,000 seeded full-width cases. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- Maximum-count evaluator: 5,750 cycles/call (~23.96 us at 240 MHz), averaged over 10,000 calls with alternating extreme coefficients and varying x. Coefficient setup excluded; loop overhead included.
- Xtensa GCC `-Os`: 344 B `.text`, 8 B literals, 0 B data/BSS. Stack reports 48 B public frame plus 48 B helper frame; conservative call-chain sum 96 B.
- Complete Arduino image: 310,464 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial test harness.
- Existing host benchmark: 5 million degree-5 calls in 0.215 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** a fitted Chebyshev approximation is reused for calibration or signal evaluation, where basis conditioning and a compact coefficient series matter more than raw cycle count.

**Not useful when:** coefficients are ordinary monomial values (Horner is clearer), x leaves [-1,1], degree is known and a fixed formula is cheaper, a lookup table is faster, or the ~24 us maximum-degree cost exceeds the control-loop budget. No fitting or approximation-error certificate is supplied.

## Alternatives and limitations

`rm_poly_horner_q` evaluates monomial coefficients and is not interchangeable without coefficient conversion and rounding changes. Clenshaw is O(count), capped at 16 terms, stateless, and uses staged ties-to-even reductions; physical-domain mapping remains caller-owned.
