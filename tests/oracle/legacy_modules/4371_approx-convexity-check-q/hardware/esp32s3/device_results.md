# ESP32-S3 device validation

- Device: ESP32-S3, 240 MHz, COM36; Arduino ESP32 core 3.3.10, OPI PSRAM enabled. The 65,536-element input buffer was allocated from external PSRAM.
- Firmware compilation succeeded: 283,705 bytes program storage, 21,916 bytes static/dynamic globals reported by Arduino CLI; upload and flash verification succeeded.
- Three independent deterministic runs, 58 cases each (174 total), all passed with zero mismatches against an independent Python integer second-difference oracle.
- Coverage per run: empty/null, singleton, two-point, flat, increasing/decreasing slopes, convex/nonconvex counterexamples, `INT32_MIN`/`INT32_MAX` differences, a late failure, seeded random full-width and generated convex arrays up to 4,096, plus maximum 65,536-element flat, linear, quadratic, and late-failure arrays. Also checked null with nonzero count and count 65,537 rejection.
- Timing at 240 MHz: mean across case calls was 553.65, 549.37, and 533.23 microseconds; worst observed call 1,737,927 cycles (7.25 ms), from a full-length scan. This excludes host serial transfer.
- Stability: all three serial sessions completed without reset, timeout, PSRAM allocation failure, or oracle mismatch.
- Reproduction: `verify_device.py COM36`; firmware source is `esp32s3.ino`.
