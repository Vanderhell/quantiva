# ESP32-S3 device validation

- Primitive/category: `rm_constant_accel_predict_q`, fixed-point kinematic prediction for short-step sensor tracking/control. Adds separately nearest-even-rounded velocity and half-acceleration terms to a Q16.16 position.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10. Compilation, upload, and flash verification succeeded; 278,763 bytes program flash and 21,436 bytes reported globals.
- Test: three deterministic runs × 20,016 cases (60,048 total), zero mismatches against exact Python `Fraction` nearest-even terms plus output-range checks. Covered dt 0, 1, 65,535 and rejected 65,536/UINT32_MAX; signed half cases, acceleration/velocity/position extrema, overflow atomicity, null output, and 20,000 seeded full-width inputs per run.
- Timing: means 2.19213–2.19586 µs/call; maximum observed 3,296 cycles (13.73 µs) at 240 MHz. Serial transfer excluded.
- Stability: all sessions completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
