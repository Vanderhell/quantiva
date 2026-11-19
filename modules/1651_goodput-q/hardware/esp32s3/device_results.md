# ESP32-S3 device validation

- Primitive/category: `rm_goodput_q`, delivered-payload goodput conversion for network/telemetry throughput. Returns bytes per second in unsigned Q16.16 from payload bytes, elapsed timer ticks, and timer frequency.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload and flash verification succeeded. Firmware 278,611 bytes flash and 21,436 bytes reported globals.
- Test: three deterministic runs × 30,015 cases (90,045 total), zero mismatches against Python exact `Fraction` nearest-even oracle using arbitrary precision. Covered small rates and ties, uint32 extremes, zero elapsed/frequency, result overflow, null output and unchanged sentinel, plus 30,000 seeded full-width triples per run.
- Timing: means 1.77867–1.78525 µs/call; maximum 1,760 cycles (7.33 µs) at 240 MHz. Serial transfer excluded.
- Stability: all sessions completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
