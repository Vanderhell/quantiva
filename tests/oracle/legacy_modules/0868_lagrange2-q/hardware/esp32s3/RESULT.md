# ESP32-S3 result: rm_lagrange2_q

## Status and purpose

**SPECIALIZED**; isolated experiment. Evaluates the degree-at-most-two Lagrange polynomial through three equally spaced Q15 samples over the center-to-right interval.

**Category:** local quadratic interpolation / uniform-grid signal reconstruction.

## Contract exercised

Samples `ym,y0,yp` sit at normalized x=-1,0,+1; query `t` in [0,65536] maps to x=t/65536. Return nearest-even of `ym*x*(x-1)/2 + y0*(1-x²) + yp*x*(x+1)/2` if the rounded result fits int16. Otherwise return false and preserve output. Null output or out-of-range fraction also fails. This polynomial can overshoot the sample range.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; firmware compiled, flashed, and verified.
- **282,148** device outputs matched an independent Python `Fraction` Lagrange-basis oracle, including four dense full sweeps from `t=0` through `65536` and 20,000 seeded full-width triples/fractions.
- **131,313** cases produced rounded values outside int16; device returned failure and preserved sentinel. Dense sweeps included triples intentionally causing substantial overshoot, plus ordinary curvature and constant samples.
- Startup rejected `t=65537` and null output; strict host smoke covered endpoints and overflow rejection.
- Strict GCC host suite passed **9,199,872** reduced-domain exact comparisons and **250,000** seeded full-width cases, checking overflow/output preservation. ASan/UBSan unavailable because MinGW runtime libraries are absent.
- Stateless; long-run state testing does not apply.

## Measured cost

- ESP32-S3 averaged **148 cycles/call** (~0.62 µs at 240 MHz) over 10,000 calls with full-width samples and varying fractions.
- Xtensa GCC `-Os`: `.text` **324 B**, literal data **8 B**, `.data`/`.bss` **0 B**, reported stack **32 B**. No heap or mutable state.
- Complete Arduino image: **310,264 B** flash; globals **22,184 B**; **352,636 B** free heap at startup. Totals include Arduino runtime and serial harness.
- Existing host benchmark: 5M calls in 0.036 s on Windows x64 GCC `-O2`; host timing is not an MCU prediction.

## Embedded usefulness

**Useful when:** a uniformly sampled signal needs a local second-order estimate and overshoot is acceptable, with explicit handling for results outside int16 range.

**Not useful when:** monotonicity, boundedness, or safety limits matter; sample spacing is nonuniform; linear interpolation is sufficient; or overflow rejection is too common. The dense extreme sweeps showed substantial rejection, so callers must treat `false` as a normal possible outcome. PCHIP is safer for shape-preserving calibration; floating point may be clearer where available.

## Alternatives, redundancy and limitations

Linear interpolation is bounded and simpler. PCHIP uses neighboring samples to preserve shape, while this unconstrained quadratic can overshoot. This experiment is limited to equally spaced samples and a single center-to-right interval; it does not accept node coordinates or extrapolate outside the chosen query interval.
