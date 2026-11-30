# ESP32-S3 device validation — rm_cap_proximity_score_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated candidate compiled and uploaded successfully. Arduino reported 278,627 bytes program storage and 21,436 bytes global/static RAM; this harness build includes no lookup table or heap use.

The independent Python oracle uses arbitrary-precision integer arithmetic for the clamped mapping, with quotient/remainder nearest-even rounding in the interior. It verifies exact output, invalid threshold ordering, and transactional preservation of sentinel `0x12345678` for null-output requests.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Exhaustive reduced domain: all touch deltas and valid threshold pairs in -20..20 | 33,620 | 0 | 115.89 | 4,156 |
| Seed 0x3859ca9, directed int32 edges + 100,000 seeded full-width triples + null | 100,056 | 0 | 121.18 | 4,084 |
| Total | 133,676 | 0 | — | 4,156 |

All cases matched exactly, including full-span thresholds `INT32_MIN..INT32_MAX`, endpoint clamps, ties, and invalid equal/reversed bounds. At 240 MHz, mean function execution was 0.483 and 0.505 microseconds. Maximum observed cycles are not a WCET guarantee. The standalone microbenchmark notes that this mathematical mapping is also expressible as existing interpolation plus endpoint clamping; the device measurement here is for the specialized entry point.

## Embedded use

Useful when capacitive touch/proximity firmware has calibrated detect and full-contact thresholds and wants a bounded relative-contact Q16.16 level. It does not estimate physical distance, calibrate or adapt baselines, debounce, diagnose sensor faults, or handle nonlinear target geometry. A Boolean touch decision needs only a threshold/hysteresis; when the existing interpolation helper and explicit clamps are already used, this wrapper's sensor-specific contract may not justify extra code.
