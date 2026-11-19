# ESP32-S3 result: rm_rational_eval_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point rational transfer or calibration function, as a ratio of two caller-owned Q15 polynomials. Each array has 1..8 ascending coefficients; x is Q1.15 in [-1,1].

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 161,080 device outputs matched an independent Python arbitrary-precision model of staged Horner polynomial evaluation and signed nearest-even division. The set included dense full-domain sweeps around a denominator pole and a well-conditioned denominator, plus 30,000 seeded numerator/denominator arrays.
- Seven cases had a staged denominator of zero; all were rejected preserving sentinel. A further 8,322 outputs were rejected for int16 quotient overflow, also preserving output. Invalid counts/domain and null pointers were rejected.
- Exact Python `Fraction` comparison to the ideal rational function measured maximum deviation 1.474730 Q15 LSB among representable results in the device set.
- Existing strict GCC host suite passed 400,000 seeded well-conditioned and full-width numerator cases. Clang and clang-cl strict source compilation passed.
- ASan/UBSan unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 4,396 cycles/call (~18.32 us at 240 MHz) with two 8-coefficient arrays, averaged over 10,000 calls while varying x. Includes loop overhead; coefficient setup excluded.
- Xtensa GCC `-Os`: 386 B `.text`, no literals/data/BSS. Stack frames: 48 B public + 32 B polynomial helper + 48 B division helper; conservative nested call-chain sum 128 B.
- Complete Arduino image: 310,776 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial harness.
- Existing host benchmark: 5 million degree-3 numerator/denominator calls in 0.217 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware uses a precomputed low-degree rational calibration, transfer function, or model and can establish a pole-free safe domain for its sensor or control range.

**Not useful when:** denominator may approach zero without a distance/error policy, polynomial Horner is sufficient, fitting or physical-domain metadata is needed, or the ~18 us worst-count cost exceeds the loop budget. Near poles, quantization can cause large output changes; callers must bound the domain.

## Alternatives and limitations

Monomial Horner handles polynomial values but not denominator/pole semantics. Pade-style coefficient generation can produce a rational model but does not replace this evaluator's staged contract. Degree is capped at seven for each polynomial, output is int16, and there is no pole-distance, fitting, or approximation-error certificate.
