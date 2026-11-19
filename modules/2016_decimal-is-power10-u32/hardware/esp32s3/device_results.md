# ESP32-S3 device results

- Board: ESP32-S3 over USB-Serial/JTAG COM36, CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate implementation.
- Three seeded runs of 95,573 uint32 values each (286,719 total), checked against Python finite-set membership for `{10^0,...,10^9}`.
- Each run covers all uint16 values, zero, UINT32_MAX, all ten powers of ten and immediate neighbors, plus 30,000 random full-width values.
- Result: all runs PASS, zero mismatches.
- Mean execution: 0.13603, 0.13565, and 0.13587 microseconds (about 33 cycles); max observed 1,109–1,122 cycles, affected by interrupt timing and not a WCET bound.
- Whole test sketch footprint: 278,383 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including runtime and harness.
- Upload/reset succeeded. The bounded decimal reduction works on target; direct table membership may be simpler in a one-off caller.
