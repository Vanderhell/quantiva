# ESP32-S3 device result: `rm_q_softplus_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: fixed-point activation / embedded inference and signal processing
- Contract: Q16.16 approximation of `ln(1+exp(x))` on raw input `[-524288,524288]` (real `[-8,8]`), with stable positive/negative identities and at most one output raw code error.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz with single-precision FPU; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Checked a 4,097-point grid spanning the full raw domain at 256-code intervals, nine endpoint/near-zero values, 50,000 seeded full-width in-domain inputs, and 2,048 symmetric input pairs. All matched `log1pf(expf(...))` within one code, remained monotone, and obeyed the softplus identity `softplus(x)-softplus(-x)=x` within one raw code.
- Inputs immediately outside both endpoints and null output were rejected with caller-output preservation.
- Device checks reported zero failures in `elapsed_us=3642631`.
- 5,013 serial requests (13 special values and 5,000 seeded values) matched an independent stable Python `log1p/exp` oracle within one output code; invalid endpoints were rejected. Oracle runtime: 2.893 s.
- Test firmware: 331,548 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Isolated implementation object: 617 bytes `.text` in this Xtensa build.
- 100-call benchmark: integer routine 14,539.81 cycles/call; stable `log1pf`/`expf` path 552.17 cycles/call. The FPU path was about 26 times faster on this board.

## Host evidence

- Added strict GCC C11 harness: all 1,048,577 raw-domain inputs plus 1,000,000 seeded points compared with independent long-double stable `log1pl`/`expl`, monotonicity, and invalid-output atomicity: PASS.
- Python contract tests: 2 passed; research record reports an additional 10,000 seeded libm comparisons.
- Research record reports Clang-cl implementation compilation PASS; configured sanitizer runtimes unavailable.

## Embedded suitability

May fit no-FPU fixed-point inference that needs a smooth nonnegative activation on exactly `[-8,8]` and accepts the measured approximation error. The operation is computationally expensive and has a 617-byte code object. On this ESP32-S3 the FPU path was about 26 times faster; prefer an available math library or a narrower application-specific approximation when speed matters. Power and whole-application latency were not measured.
