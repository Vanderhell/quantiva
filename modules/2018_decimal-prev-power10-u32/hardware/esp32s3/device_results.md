# ESP32-S3 device results

- Board: ESP32-S3 via USB-Serial/JTAG COM36 at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate implementation.
- Three seeded runs of 95,569 input/null-output cases each (286,707 total), checked against Python arbitrary-precision fixed-list floor selection.
- Each run exhaustively covers uint16 values and all decimal powers and neighbors, plus 30,000 random uint32 values; zero and null-output failures are included.
- Result: all final runs PASS, zero mismatches; output sentinel preserved for zero-input failures with valid storage. The first verifier draft mixed bare boundary values with `(value, null_flag)` records and failed before transmitting; corrected before the reported runs.
- Mean execution: 0.29667, 0.29655, and 0.29659 microseconds (about 71 cycles); maximum observed 1,177–1,178 cycles, likely interrupt variation and not a WCET bound.
- Whole sketch footprint: 278,407 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including runtime/harness.
- Upload and reset succeeded. This confirms target behavior; a ten-entry fixed table can be simpler and marginally faster for one-off use.
