# ESP32-S3 device validation — rm_altitude_pressure_hint_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated 221-node table implementation was compiled and uploaded. Arduino reports 279,499 bytes program storage and 21,436 bytes global/static RAM; the immutable pressure table occupies 884 bytes. The independent Python Decimal oracle evaluates the forward ISA relation at 50-digit precision and compares output to the rounded reference. Valid results were allowed at most 4.2 Pa error; invalid/out-of-domain/null calls had to preserve the sentinel.

## Differential test

| Run | Cases | Mismatches | Maximum absolute error | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|---:|
| Every whole meter 0..11,000 m, every table-node neighbor, 25,000 seeded millimeter values, invalid/null | 36,665 | 0 | 1.29883 Pa | 306.69 | 4,883 |
| Seed 0x3784c0df, directed boundaries + 25,000 seeded millimeter values + invalid/null | 25,012 | 0 | 1.27457 Pa | 305.01 | 4,600 |
| Seed 0x3784c0e0, directed boundaries + 25,000 seeded millimeter values + invalid/null | 25,012 | 0 | 1.26906 Pa | 304.44 | 4,850 |
| Total | 86,689 | 0 | 1.29883 Pa | — | 4,883 |

The run covers all 11,001 whole-meter elevations and the adjacent millimeter codes around all 221 table nodes. The maximum observed reference error was 1.29883 Pa, below the candidate's 4.2 Pa bound. Mean execution was about 1.27–1.28 microseconds at 240 MHz. The maximum observed cycles is not a WCET guarantee.

## Embedded use

Useful for barometer test fixtures, sensor simulation, and environmental models that need a fixed ISA pressure estimate for known altitude without runtime `pow`. It is allocation-free O(1), but costs 884 bytes of table ROM and models standard-atmosphere pressure rather than local weather or observed sensor pressure. Use actual calibration/local pressure models when those assumptions do not fit; above 11 km, this implementation rejects rather than extrapolates. A target with an FPU and configurable model may prefer a formula to avoid the table.
