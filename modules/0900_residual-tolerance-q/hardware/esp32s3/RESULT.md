# ESP32-S3 verification: `rm_residual_tolerance_q`

## Disposition and category

**SPECIALIZED; isolated.** Category: fixed-point residual threshold predicate. Inputs are one signed Q15-scale residual held in `int32_t` and an unsigned tolerance expressed in the same raw scale.

## Board and differential test

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware flashed to COM36 and flash hash verified.
- 250,111 device cases were checked against Python's arbitrary-precision integer predicate `abs(residual) <= tolerance`: 99 directed combinations around signed extrema and threshold edges, 12 explicit zero and `INT32_MIN/MAX` boundaries, and 250,000 seeded full-width residual/tolerance pairs.
- All device outputs matched exactly; zero mismatches. Startup assertions passed for `INT32_MIN` immediately below and at its magnitude threshold, `INT32_MAX`, zero tolerance, and zero residual.
- Existing strict GCC host suite passed 8,388,608 reduced-grid comparisons, 500,000 seeded full-width pairs, and explicit `INT32_MIN` threshold checks. Strict Xtensa GCC, Clang, and clang-cl source compiles passed.
- ASan and UBSan were attempted but unavailable: the installed MinGW linker cannot find `-lasan` and `-lubsan`.
- Stateless; long-run accumulation testing does not apply.

## Measured cost

- Device harness measured 37 cycles per call, about 0.154 microseconds at 240 MHz. This includes the loop and volatile input loads; each call evaluates the predicate.
- Xtensa GCC 14.2.0 at `-Os`: 19 bytes `.text`, zero `.data`/`.bss`, 32 bytes reported static stack.
- Complete Arduino test firmware used 309,868 bytes flash and 22,184 bytes globals; startup free heap was 352,636 bytes. These whole-image figures include the Arduino runtime and serial harness.
- A separate host benchmark is not meaningful for this small predicate; target timing and object footprint are reported instead.

## Embedded usefulness

**Useful when:** a control loop needs an explicit, overflow-safe deadband check for ADC/calibration residuals, sensor diagnostics, or fixed-point convergence criteria. It handles the most negative signed residual without relying on `abs(INT32_MIN)`.

**Not useful when:** a value is already unsigned, the residual is guaranteed to fit in a narrower signed type and a local comparison is clearer, or a complete interval/range-distance result is required. For a pair of original measurements, `rm_range_distance_i32` can provide a reusable distance value that callers may compare against several thresholds.

## Limitations and rationale

No rounding, state, allocation, table, or persistent memory. Residual and tolerance must use the same raw scale. The predicate is only a threshold decision; it does not calculate a residual, track convergence, or imply a solver has converged. Keep SPECIALIZED because it gives a compact, safe full-width contract for a common but narrow decision in fixed-point firmware.
