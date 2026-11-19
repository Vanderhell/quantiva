# ESP32-S3 verification: `rm_secant_step_q`

## Disposition and category

**SPECIALIZED; isolated.** Category: fixed-point root finding, one secant iteration. The routine estimates a root update from two Q15 coordinate/residual samples and does not calculate a derivative.

## Board and differential test

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware flashed to COM36 and the flash hash was verified.
- 114,650 device requests were compared with an independent Python `Fraction` oracle that computes the mathematical update and performs final-result ties-to-even rounding. Inputs comprise all 14,641 combinations of the selected 11-value boundary set for each of four fields, nine directed sign/extreme cases, and 100,000 seeded full-width Q15 tuples.
- All 113,316 nonparallel requests matched exactly. The 1,334 equal-residual requests returned failure and preserved the output sentinel. No mismatches.
- The startup check also exercised a null output pointer, equal residuals, and an extreme valid secant step. All checks passed.
- The existing strict GCC C11 host test passed 500,000 seeded full-width cases and its parallel-residual check. Strict Clang and clang-cl C11 source compiles passed. Xtensa GCC `-Os -Wconversion -Werror` source compile passed.
- ASan and UBSan were attempted, but the installed MinGW toolchain cannot link `-lasan` or `-lubsan`; sanitizer status is **UNAVAILABLE**.
- This is stateless; a long-run accumulated-state test does not apply.

## Measured cost

- Device harness measured 292 cycles per call, approximately 1.22 microseconds at 240 MHz. The 10,000-call timing loop used valid nonparallel secant inputs on every iteration and includes loop and volatile-input overhead.
- Xtensa GCC 14.2.0 at `-Os`: 250 bytes `.text`, no `.data` or `.bss`, and 48 bytes reported static stack.
- Complete Arduino test image: 310,212 bytes flash, 22,184 bytes globals; startup free heap was 352,636 bytes. These whole-image figures include the Arduino runtime and serial harness.
- Host GCC `-O2`: five million calls took 0.074 seconds on this Windows host; this is host-only timing.

## Embedded usefulness

**Useful when:** calibration or a control loop has two residual samples and needs one deterministic, derivative-free root correction using integer arithmetic. The caller retains the sample history and can decide whether to accept the proposed step.

**Not useful when:** convergence must be guaranteed, a bracket must be preserved, samples are nearly parallel, the step needs damping, or the coordinate/residual scales do not match. Bisection or safeguarded secant is safer when convergence and bounded progress matter; Newton is a better fit when a reliable derivative already exists.

## Limitations and rationale

The function is stateless, performs no allocation, and uses a 64-bit product/division. Equal residuals and null output are rejected without writing an output. It does not damp or bound a step by a caller's bracket and offers no convergence guarantee. Keep it SPECIALIZED for embedded calibration and root-estimation code that can enforce those safeguards.
