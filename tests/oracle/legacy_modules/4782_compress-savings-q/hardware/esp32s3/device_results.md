# ESP32-S3 device validation

- Device: ESP32-S3, 240 MHz, COM36; Arduino ESP32 core 3.3.10. Firmware compiled to 278,571 bytes program storage with 21,436 bytes reported globals, uploaded and flash-verified.
- Three deterministic sessions × 50,071 cases = 150,213 scalar calls; every output/status matched an independent Python `Fraction` plus ties-to-even oracle (zero mismatches).
- Coverage per session: 21 directed cases for zero/equal/saving/expansion, exact 100% and uint32 extremes, null output; 50 denominator/tie-oriented cases; 50,000 seeded full-width uint32 pairs. Cases that exceed signed Q16.16 range checked failure and unchanged sentinel.
- Timing at 240 MHz: mixed-case mean 0.97254–0.97416 microseconds/call; worst observed 1,642 cycles (6.84 microseconds). Serial transfer is excluded from the function timer.
- Stability: all 150,213 calls completed over three sessions without reset, timeout, or mismatch.
- This measures the scalar savings metric only; it does not exercise a compression codec or storage medium. Reproduce with `verify_device.py COM36`.
