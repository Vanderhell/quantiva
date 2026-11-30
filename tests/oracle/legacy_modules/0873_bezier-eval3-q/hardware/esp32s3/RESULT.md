# ESP32-S3 result: rm_bezier_eval3_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point cubic Bezier evaluation. Evaluates one curve segment from four Q15 control points for Q0.16 t in [0,65536].

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- All 282,148 outputs matched an independent Python arbitrary-precision integer oracle for six ties-to-even de Casteljau interpolations. Set included four complete t=0..65536 sweeps and 20,000 seeded full-width controls/fractions.
- Exact Python `Fraction` Bernstein evaluation measured maximum difference of 1.477 Q15 LSB in the tested corpus. Every returned value remained within the control-point convex hull.
- Null output and t=65537 were rejected at startup with output preservation. Valid t and all int16 controls produce bounded output; no overflow rejection is needed.
- Strict GCC host suite passed 1,686,177 reduced exhaustive evaluations and 300,000 seeded full-width cases, checking <=3 LSB ideal error and convex-hull bounds. Clang/clang-cl strict compilation passed.
- ASan/UBSan unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 482 cycles/call (~2.01 us at 240 MHz), averaged over 10,000 calls using extreme controls and a 16-bit query sweep. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 322 B `.text`, 4 B literals, 0 B data/BSS. Stack reports 48 B public frame plus 32 B helper frame; conservative call-chain sum 80 B.
- Complete Arduino image: 310,252 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial harness.
- Existing host benchmark: 5 million calls in 0.160 s with GCC `-O2`; host time is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware needs bounded smooth actuator profiles, geometric paths, or display curves from cubic control points, and the control-hull guarantee matters.

**Not useful when:** control values are data samples expected to lie on the curve (Bezier inner controls are not interpolated), linear interpolation suffices, multiple-segment continuity or derivatives are required, or six lerp stages exceed the cycle budget. FPU polynomial evaluation may be simpler on suitable MCUs.

## Alternatives and limitations

Cubic Lagrange interpolates its sample points and may overshoot; cubic Bezier uses control points and is convex-hull bounded. This is a single-segment evaluator with no derivative, subdivision, or continuity API. Six staged rounds accumulate error relative to the ideal single expression; observed corpus maximum was 1.477 LSB.
