# ESP32-S3 device validation

- Primitive/category: `rm_frame_efficiency_q_experiment`, communications payload-efficiency metric. Encodes payload bytes / total frame bytes as unsigned Q0–Q31; useful for link/packet overhead diagnostics and capacity planning.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload, and flash verification succeeded. Firmware 278,527 bytes flash and 21,436 bytes reported globals.
- Test: three deterministic runs × 30,017 cases (90,051 total), zero mismatches against Python `Fraction` nearest-even oracle. Covered zero payload, unity, half ties, Q0/Q31, uint32 extremes, invalid denominator/payload/fraction bits, null output and output preservation, plus 30,000 seeded full-width tuples per run.
- Timing: mean 0.50426–0.50956 µs/call; maximum 1,376 cycles (5.73 µs) at 240 MHz. Serial transfer excluded.
- Stability: all sessions completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
