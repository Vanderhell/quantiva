# ESP32-S3 device result: `rm_q_clamp_unit`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: Q-format control/output range clamp
- Contract: for `f` in 0..31, clamp to `[-2^f, min(2^f, INT32_MAX)]`; this preserves the representable Q0.31 asymmetry.
- Implementation under test: compute Q-dependent bounds, then call the existing `rm_control_output_clamp_i32`; no separate candidate production function exists.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled, uploaded, and passed flash hash verification.
- All 224 combinations of 32 fractional widths and seven raw endpoints checked. The lower/upper bounds were also checked directly, including Q0.31 `[-2147483648,2147483647]`.
- 500,000 seeded full-width input/width cases matched the expected bounds; a second 500,000 checks verified idempotence. Invalid generic-clamp bounds and null output were rejected without changing the output.
- Device self-test: zero failures, `elapsed_us=451955` for endpoint, random, and idempotence checks.
- 5,288 serial-query cases (288 endpoint-neighbor cases and 5,000 seeded full-width cases) matched an independent Python integer oracle in 3.505 s.
- Complete test firmware: 329,164 bytes flash accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. The existing generic clamp object is 25 bytes `.text` in this Xtensa build; it does not include the additional sketch-side bounds logic.
- 20,000-call benchmark: bounds-plus-public-clamp composition 77.82 cycles/call; equivalent inline bounds and ternary clamp 62.52 cycles/call. The wrapper/composition was about 24% slower for this single operation.

## Existing host evidence

- Strict GCC composition harness: endpoints for every width, 500,000 seeded full-width values, boundedness and idempotence: PASS.
- Python contract tests: 2 passed, including all-width boundary and 100,000 seeded property checks.

## Embedded suitability

Useful when firmware repeatedly clamps normalized Q control outputs and the asymmetric Q0.31 positive endpoint should be named and handled consistently. If the operation is a single local clamp or sits in a cycle-critical loop, calculating bounds and using inline comparisons is faster on this board. The candidate packages a policy; it does not add a new clamp algorithm. Power and whole-system latency were not measured.
