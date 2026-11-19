# ESP32-S3 device validation

- Primitive/category: `rm_write_amplification_q`, storage endurance/diagnostics metric. Encodes physical-media writes / host-requested writes in unsigned Q16.16 for a matching epoch.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload and flash verification succeeded. Firmware 278,551 bytes flash, 21,436 bytes reported globals.
- Test: three deterministic runs × 30,016 cases (90,048 total), zero mismatches against Python `Fraction` nearest-even oracle. Covered ratios below/at/above one, half ties, uint32 extremes, zero denominator, output overflow, null output/failure sentinel, and 30,000 seeded full-width pairs per run.
- Timing: mean 0.87303–0.87437 µs/call; maximum 1,339 cycles (5.58 µs) at 240 MHz. Serial transfer excluded.
- Stability: all sessions completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
