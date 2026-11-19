# ESP32-S3 result: rm_bezier_eval2_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point quadratic Bezier evaluation. Computes a single segment from three Q15 control points over Q0.16 t in [0,1]; the middle control point is not generally interpolated.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- All 282,148 device outputs matched an independent exact Python `Fraction` Bernstein-form oracle rounded ties-to-even: four dense t=0..65536 sweeps and 20,000 seeded full-width control triples.
- Every result remained within the min/max control-point convex hull. Null output and t=65537 were rejected at startup with output preservation.
- Strict GCC C11 host suite passed 2,520,369 exhaustive reduced-domain evaluations plus 300,000 seeded full-width cases, checking exact output and convex-hull bounds. Strict host smoke passed.
- Clang and clang-cl strict source compilation passed. ASan/UBSan unavailable because MinGW lacks `-lasan` and `-lubsan`. Stateless; long-run test does not apply.

## Measured target cost

- 101 cycles/call (~0.42 us at 240 MHz), averaged over 10,000 calls using extreme controls and a 16-bit query sweep. Includes loop overhead; no allocation.
- Xtensa GCC `-Os`: 228 B `.text`, no literals, `.data`, or `.bss`; reported stack 32 B.
- Complete Arduino image: 310,140 B flash; globals 22,184 B; 352,636 B free heap at startup. Includes runtime and serial test harness.
- Existing host benchmark: 5 million calls in 0.031 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware needs deterministic, bounded quadratic motion profiles, geometric paths, or UI/control curves from three control points, without floating point.

**Not useful when:** the three values are interpolation samples (the control point is not on the curve), linear interpolation suffices, segment continuity/derivatives require a broader curve system, or cycles are too constrained. An FPU-based expression may be simpler where available.

## Alternatives and limitations

Lagrange interpolation takes sample values and passes through each; Bezier evaluation takes control points and guarantees convex-hull bounds. This primitive handles one segment only and provides no derivative, subdivision, or multi-segment continuity API. It uses one wide weighted sum and a single nearest-even division by 2^32.
