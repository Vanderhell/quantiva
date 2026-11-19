# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2, 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; Arduino CLI compile and flash upload passed.
- Arduino reports 278,783 B program storage and 21,436 B global RAM; esptool verified the flashed image.

## Differential runs

Both axes and the status result were compared to an independent exact Python `Fraction` rate calculation with signed nearest/ties-to-even rounding and uint32 modular elapsed time.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3577c0de` | 24,174 | 0 | 351.54 | 4,306 |
| `0x3577c0df` | 24,174 | 0 | 353.06 | 4,374 |
| `0x3577c0e0` | 24,174 | 0 | 357.48 | 4,402 |

Total: 72,522 calls with zero mismatches. Every run contains 4,160 exhaustive delta/elapsed pairs, signed positive/negative half ties, zero elapsed, uint32 timestamp wrap, endpoint deltas, invalid/null/aliased outputs with transactional sentinel checks, and 20,000 seeded full-width coordinate/time cases. Mean cost was 1.46–1.49 us per two-axis estimate at 240 MHz. Maximum cycle samples may include interrupt effects and are not WCET guarantees. The function is stateless, so long-run drift testing does not apply.

## Embedded use and conclusion

The device confirms correct scaling, wrap-aware elapsed time, failure atomicity, and overflow checks for touch gesture velocity. It is a bounded, division-based secant estimate suitable for low-rate swipe/gesture processing. As documented for the candidate, short intervals amplify touch noise; filter positions or require a minimum sample interval when the application needs a stable gesture estimate. It remains `SPECIALIZED` and isolated.
