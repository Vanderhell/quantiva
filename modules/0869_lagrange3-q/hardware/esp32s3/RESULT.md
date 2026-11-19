# ESP32-S3 result: rm_lagrange3_q

## Status and use

**SPECIALIZED; isolated.** Category: fixed-point cubic interpolation on a uniform grid. Evaluates the unique degree-at-most-three polynomial through samples at normalized nodes -1, 0, 1, 2, only for queries in [0,1] between the interior samples.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 282,148 device responses matched an independent Python arbitrary-precision integer model of the documented staged ties-to-even Horner evaluation. This comprised four complete t=0..65536 sweeps and 20,000 seeded full-width sample tuples.
- An independent exact `Fraction` evaluation of the ideal cubic found a maximum deviation of 1/2 Q15 LSB across the tested valid outputs.
- 206 out-of-int16 results returned false and preserved sentinel 0x1357. Null output and t=65537 were rejected at startup without modifying output.
- Existing strict GCC host suite passed the reduced exhaustive grid and 300,000 seeded full-width cases (ideal rational error <=1 LSB). Host smoke passed endpoint, overflow preservation, invalid-query and null-output checks. Clang and clang-cl strict source compilation passed.
- ASan/UBSan link unavailable: installed MinGW has no `-lasan` or `-lubsan` libraries. Stateless function; long-run state test does not apply.

## Measured target cost

- 1,440 cycles/call average (~6.00 us at 240 MHz), 10,000 calls with a fixed full-width extreme sample tuple and a 16-bit query sweep. Includes loop overhead; no per-call allocation.
- Xtensa GCC `-Os`: 514 B `.text`, 4 B `.literal`, 0 B `.data`/`.bss`; static stack estimate 64 B for `rm_lagrange3_q` (48 B for helper `div_even`).
- Complete Arduino image: 310,460 B flash; globals 22,184 B; 352,636 B free heap at startup. These include runtime and serial test harness.
- Existing host benchmark: 5 million calls in 0.153 s with GCC `-O2`; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** smooth uniformly sampled calibration or sensor data benefits from a local cubic fit, adjacent samples are available, and small interpolation overshoot is acceptable.

**Not useful when:** monotonicity or boundedness is required, sample spacing is nonuniform, a linear or shape-preserving PCHIP interpolator suffices, or the roughly 1.4k-cycle cost is too high for the control-loop budget. Float can be clearer on targets with an FPU and adequate budget; precomputed coefficients may suit repeatedly evaluated curves.

## Alternatives and limits

Linear interpolation is cheaper and bounded between endpoints. `rm_pchip_segment_q` is preferable when shape preservation matters. The function assumes equally spaced nodes and its query is restricted to the inner segment; extrapolation is rejected. The exact staged fixed-point evaluation rounds Horner stages, rather than performing a single final rational rounding; observed ideal-polynomial error was at most half an LSB in the target corpus. The cubic can overshoot and report output overflow.
