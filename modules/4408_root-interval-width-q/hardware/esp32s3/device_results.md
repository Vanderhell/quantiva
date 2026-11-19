# ESP32-S3 device results

- Primitive: `rm_root_interval_width_q` (SPECIALIZED), exact uint32 raw-coordinate width for ordered signed int32 Q endpoints.
- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Firmware flash 278,423 bytes; globals 21,436 bytes.
- Three runs of 11,081 endpoint pairs each (33,243 total) matched the independent widened-subtraction oracle. All pairs from nine signed boundary values were tested, plus 30,000 seeded ordered and unordered full-int32 pairs. Invalid reversed ranges preserved the uint32 sentinel; full INT32_MIN to INT32_MAX returned UINT32_MAX.
- Mean latency was 0.0180, 0.0179, and 0.0183 us/call. Maximum observed was 72, 10, and 1,046 cycles; outliers reflect interrupts/measurement noise, not WCET.
- Compile, upload/hash verification, and device comparisons passed. The result is a raw-coordinate width; physical units require applying the caller's Q scale.
