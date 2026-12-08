# Performance and memory measurements

## ESP32-S3 validation build ? 2026-12-08

- Target: ESP32-S3, 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained with `-UNDEBUG`.
- Validation workload: 120 test programs, all completed successfully (`QUANTIVA_HW_ALL_PASS`, 120/120).
- Validation application image: 394,832 bytes (`HwValidation.bin`). This is the complete ESP-IDF application and test harness, not an isolated Quantiva library measurement.
- Per-function cycle counts: NOT MEASURED.
- Isolated library flash contribution: NOT MEASURED.
- Isolated static RAM contribution: NOT MEASURED.
- Stack high-water measurement: NOT MEASURED. The validation main-task stack was configured to 24,576 bytes; this is a configuration value, not measured consumption or a proven stack bound.

No library-only timing or footprint guarantee is inferred from this validation firmware.
