# ESP32-S3 device results

- Board: ESP32-S3 on USB-Serial/JTAG COM36, CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate implementation.
- Three seeded runs of 30,033 input/null-output cases each (90,099 total), checked against Python arbitrary-precision enumeration of representable powers of ten.
- Coverage includes zero, exact powers and immediate neighbors, 1,000,000,001 and UINT32_MAX overflow, 30,000 random uint32 values per run, and null output.
- Result: all final runs PASS; zero mismatches; failure sentinel stayed unchanged for overflow with valid output storage. The first verifier draft mixed bare values with `(value, null_flag)` records and failed before transmitting any cases; this input-generation error was corrected before all reported runs.
- Mean execution: 0.39106, 0.39020, and 0.39274 microseconds (about 94 cycles); maximum observed 1,173 cycles, likely interrupt timing; not a WCET bound.
- Whole test sketch: 278,395 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including runtime/harness.
- Upload and target reset succeeded. It is a small bounded helper for decimal metadata, with a narrow use case.
