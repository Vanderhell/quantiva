# ESP32-S3 result: rm_interp_extrapolate_q

## Status and use

**SPECIALIZED; isolated.** Category: checked linear interpolation and extrapolation. Evaluates the line through two int16 Q15 endpoints for any signed int32 Q16.16 parameter.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- All 36,424 device outputs matched an independent exact Python integer oracle for final-result nearest-even rounding. Inputs include four dense parameter sweeps over [-2,2] at 1/1024 spacing, all combinations of INT32 parameter endpoints with extreme int16 endpoint pairs, and 20,000 seeded full-width tuples.
- The complete contract domain cannot overflow int32: maximum and minimum occur at endpoint combinations and t=INT32_MIN, yielding exactly INT32_MAX and INT32_MIN. Device startup and host tests assert both exact extrema. The source range guard remains defensive; no overflow reject occurred.
- Null output is rejected. Existing strict GCC host suite passed its reduced sweeps, explicit negative half-tie regression, parameter extrema, and 400,000 seeded full-width cases. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 84 cycles/call (~0.35 us at 240 MHz), averaged over 10,000 calls with extreme endpoints and a varying signed parameter. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 194 B `.text`, 0 B literals/data/BSS; reported stack 32 B.
- Complete Arduino image: 310,180 B flash; globals 22,184 B; 352,636 B free heap at startup. Runtime and serial test harness are included.
- Existing host benchmark: 5 million calls in 0.045 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware needs one exact line contract that permits limited extrapolation, for calibration compensation, endpoint prediction, or parameterized motion, while making ties-to-even deterministic.

**Not useful when:** extrapolation is unsafe without a caller-enforced distance limit, an in-range-only bounded interpolator is sufficient, physical units or a predictive nonlinear model are needed, or float is clearer on the target.

## Alternatives and limitations

Candidate 861's bounded ratio interpolation rejects out-of-range parameters. This primitive intentionally accepts the entire signed Q16.16 domain; callers must constrain t to a physically safe region. It is a linear extension, not a prediction model. Rounding applies to the complete result, which matters for negative half ties.
