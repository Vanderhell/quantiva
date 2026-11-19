# ESP32-S3 device validation

- Device: ESP32-S3, 240 MHz, COM36; firmware built with Arduino ESP32 core 3.3.10, `PSRAM=opi` (8 MiB OPI PSRAM enabled).
- Firmware binary size: 284,080 bytes; upload and flash verification succeeded.
- Runs: 3 independent deterministic seeds; 98 cases per run (294 total), all passed with 0 mismatches against Python `Fraction` oracle.
- Coverage per run: lengths 1, 2, 3, 7, 64, 256, 1,024, 4,096; proportional and signed boundary cases; 80 seeded random arrays up to 4,096; one 65,536-element pair in PSRAM; null pointers, zero denominator, empty input, and count 65,537 rejection.
- Full-width case covered `INT32_MIN`, `INT32_MAX`, differences through `UINT32_MAX`, and denominators through 2^31. Invalid calls returned failure sentinel without being accepted as valid.
- Timing at 240 MHz (device cycle counter): mean across all case executions was 456.60, 447.32, and 472.19 microseconds per case; worst observed case was 4,544,575 cycles = 18.94 ms. The worst case is consistent with scanning the 65,536-element buffers; ordinary short blocks are much faster. These figures include the firmware call timing only, not serial transfer.
- Stability: three complete serial sessions and 294 oracle comparisons completed without reset, timeout, PSRAM allocation failure, or mismatch.
- Firmware and deterministic host verifier are in this directory. This verifies the isolated candidate implementation on the MCU; it does not establish application-level calibration suitability for a specific sensor.
