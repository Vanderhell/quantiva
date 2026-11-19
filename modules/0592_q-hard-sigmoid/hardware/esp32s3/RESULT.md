# ESP32-S3 device result: `rm_q_hard_sigmoid_q16`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: fixed-point neural activation / lightweight inference
- Contract: `clamp(round_even(x/6)+32768,0,65536)` for signed Q16.16 raw input; every int32 input is valid, output is raw Q16.16 in `[0,1]`.
- Implementation: candidate wrapper composes `rm_q_div_round_even(x,6,0)` inside the linear region and saturates outside.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- Exhaustively tested all 393,217 values from `-196608` through `196608`, including every division-by-six midpoint, threshold boundaries, and monotonicity; checked 250,000 seeded full-width int32 values.
- Null output, `INT32_MIN`, `INT32_MAX`, and both saturation endpoints were checked.
- Device checks: zero failures, `elapsed_us=671675`.
- 5,015 serial inputs (15 boundary/tie/extreme values plus 5,000 seeded full-width inputs) matched an independent Python integer quotient/remainder ties-even oracle exactly in 2.288 s.
- Test firmware: 329,016 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Xtensa object sizes: wrapper 83 bytes `.text`; shared division helper 227 bytes.
- 10,000-call benchmark: public wrapper/helper composition 316.66 cycles/call; equivalent local constant-divisor implementation 59.36 cycles/call. The wrapper path was about 5.3 times slower on this build due to helper-call and generic division overhead; inlining or constant specialization removes much of that cost.

## Host evidence

- Added strict GCC C11 exact-integer harness: entire 393,217-point linear region, 1,000,000 seeded full-width inputs, monotonicity, and endpoint checks: PASS.
- Python contract tests: 2 passed, including exhaustive int16 and 10,000 seeded inputs.
- Existing research record reports Clang-cl composition compile PASS; sanitizer runtimes unavailable.

## Embedded suitability

Useful when a named hard-sigmoid contract is reused across fixed-point inference code and matching ties-even semantics matter. For a single hot call site, inline the constant divisor and clamp; this board measured a substantial wrapper overhead. A platform's native or library activation may be simpler if its rounding matches. Power and application-level latency were not measured.
