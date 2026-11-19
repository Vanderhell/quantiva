# ESP32-S3 result: rm_poly_derivative_eval_q

## Status and use

**SPECIALIZED; isolated.** Category: analytic derivative of a caller-owned fixed-point polynomial. Coefficients are ascending signed Q15, count 2..16; t is Q0.16 in [0,1]. Output units are Q15 change per normalized parameter, not physical time.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 95,612 outputs matched an independent Python arbitrary-precision staged-integer oracle across counts 2..16: a full 65,537-point t sweep at count 16, 30,000 seeded full-width arrays, and boundary inputs for every count.
- Exact Python `Fraction` comparison to ideal derivative `sum(i*c[i]*t^(i-1))` measured maximum error 0.500007 Q15 LSB in the device corpus.
- Output always fits int32 over the contract: absolute derivative is bounded by `32768 * sum(i, i=1..15) = 3,932,160`. Null pointers, counts 1/17, and t=65537 were rejected preserving output.
- Strict GCC host suite passed 70,000 reduced cases and 300,000 seeded arrays; reported maximum error 1 LSB. Clang and clang-cl strict source compilation passed.
- ASan/UBSan linking unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- Maximum-count evaluator: 1,161 cycles/call (~4.84 us at 240 MHz), averaged over 10,000 calls with extreme alternating coefficients and varying t. Coefficient setup excluded; loop overhead included.
- Xtensa GCC `-Os`: 434 B `.text`, 8 B literals, 0 B data/BSS; reported stack 48 B.
- Complete Arduino image: 310,512 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial harness.
- Existing host benchmark: 5 million degree-5 calls in 0.165 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware derives normalized velocity or slope for a precomputed polynomial calibration, signal model, or trajectory, and finite differences would require extra evaluations or amplify quantization.

**Not useful when:** only polynomial value is needed, a physical-time derivative is needed without segment-duration scaling, degree is high or changes dynamically, or a fixed derivative formula is simpler. No fitting, physical-unit conversion, or approximation-error certificate is included.

## Alternatives and limitations

Candidate 884 returns polynomial value. Derivative coefficients can be transformed and evaluated by a separate Horner routine, while finite differences suit coarse diagnostics. This function directly owns derivative semantics, has O(n) cost bounded at count 16, and uses staged ties-to-even reductions.
