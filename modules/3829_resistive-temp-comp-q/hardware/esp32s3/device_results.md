# ESP32-S3 device validation — rm_resistive_temp_comp_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated C implementation compiled and uploaded successfully. Arduino reported 278,671 bytes program storage and 21,436 bytes global/static RAM. The primitive uses no heap or lookup table.

The device verifier uses a separate Python arbitrary-precision integer oracle for `F = 100,000,000 + delta_temp_centi_c * tcr_ppm_per_c`, followed by exact rational division and quotient/remainder nearest-even rounding. It compares status, uint32 output, and preservation of sentinel `0x12345678` on failure/null output.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Exhaustive reduced grid: 201 TCR values × 101 temperature deltas × 6 resistance values | 121,806 | 0 | 281.35 | 4,851 |
| Seed 0x3829c0df, directed factor/rounding/overflow cases + 50,000 seeded typical-range tuples | 50,013 | 0 | 197.79 | 4,608 |
| Seed 0x3829f00d, directed int32/uint32 extremes + 50,000 seeded full-width tuples | 50,013 | 0 | 108.28 | 4,616 |
| Total | 221,832 | 0 | — | 4,851 |

All cases matched the exact oracle, including negative/zero correction factors, nearest-even ties, maximum resistance, output overflow, and full-width signed products. Mean timings at 240 MHz were 1.172 microseconds on the reduced exhaustive grid and 0.824/0.451 microseconds on the seeded campaigns. Maximum observed cycles are not a WCET guarantee.

## Embedded use

Useful for shunt, bridge, or precision-resistor firmware that has a validated first-order signed TCR and needs to normalize a measured resistance to a reference temperature with deterministic integer arithmetic. It remains specialized to the datasheet-supported linear range: it does not model RTD nonlinearity, self-heating, ADC error, or lead resistance. Use Callendar–Van Dusen for platinum RTDs or a nonlinear/calibrated model when the component datasheet requires one.
