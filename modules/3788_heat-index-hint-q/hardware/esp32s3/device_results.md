# ESP32-S3 device validation — rm_heat_index_hint_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated implementation compiled and uploaded successfully. Arduino reported 279,687 bytes program storage and 21,436 bytes global/static RAM; the primitive itself uses no lookup table or heap.

The verifier evaluates the NWS preliminary estimate, Rothfusz regression and conditional adjustments with the candidate's independent Python Decimal oracle at 60-digit precision. It checks the rounded centi-degree Fahrenheit result and verifies invalid/null-output calls preserve sentinel `0x1234`. The checked tolerance is 2 centi-°F (0.02 °F); the greatest observed difference was only 1 centi-°F.

## Differential test

| Run | Cases | Mismatches | Maximum absolute error | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|---:|
| Every centi-°F input 40..112 °F at RH {0, 5, 10, 12, 13, 50, 85, 86, 100}% | 64,809 | 0 | 1 centi-°F | 4,219.31 | 12,507 |
| Seed 0x3788c0df, directed branch/domain boundaries + 25,000 seeded full-width tuples + invalid/null | 25,011 | 0 | 1 centi-°F | 124.49 | 12,406 |
| Seed 0x3788c0e0, directed branch/domain boundaries + 25,000 seeded full-width tuples + invalid/null | 25,011 | 0 | 0 centi-°F | 118.99 | 11,922 |
| Total | 114,831 | 0 | 1 centi-°F | — | 12,507 |

Every device result matched the expected status and sentinel behavior; all numeric differences remained within the 2-centi-°F acceptance check. At 240 MHz the measured mean times were 17.58 microseconds on the structured grid, and 0.519/0.496 microseconds on seeded campaigns. Maximum observed cycles are not a WCET guarantee. The grid's slower mean includes deterministic branch paths such as integer square root and input/branch transitions; it is not a single fixed latency for every input.

## Embedded use

A weather station or outdoor sensor node can calculate the Fahrenheit-centric NWS apparent-temperature estimate using bounded integer arithmetic without a runtime floating-point math library. The device campaign supports the candidate's numerical agreement with its Decimal model across the full temperature axis at representative humidities and broad seeded inputs. The primitive remains specialized: it does not measure exposure risk and omits sun, wind, activity, clothing and individual factors; it is the U.S. NWS model, uses a Fahrenheit interface, and may be slower or larger than floating point on an MCU with efficient FPU/libm. Use WBGT or another validated assessment when that is the actual requirement.
