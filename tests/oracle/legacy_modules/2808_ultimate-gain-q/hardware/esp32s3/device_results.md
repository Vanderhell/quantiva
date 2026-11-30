# ESP32-S3 device results: `rm_ultimate_gain_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated implementation is checked both against an independent Python arbitrary-precision reproduction of the documented Q30 integer contract and an 80-digit Decimal-π oracle for real `4h/(πA)` with nearest-even Q16.16 conversion. Real-formula error must be at most one output LSB.
- Each run exhausts all 65,025 positive amplitude pairs in `[1,255]^2`, tests directed signed/zero/output-overflow/null cases, and checks 50,000 seeded full-width int32 pairs.

## Results

| Run | Cases | Integer mismatches | Decimal errors >1 LSB | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|---:|
| 1 | 115,153 | 0 | 0 | 1.06173 µs | 4,979 |
| 2 | 115,153 | 0 | 0 | 1.05768 µs | 6,247 |
| 3 | 115,153 | 0 | 0 | 1.05907 µs | 6,861 |
| Total | 345,459 | 0 | 0 | — | — |

Every exact Q30 result, invalid status and output sentinel matched. All successful outputs stayed within one Q16.16 LSB of the high-precision real formula. Maximum cycles include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,539 bytes flash and 21,436 bytes global RAM, including runtime and USB serial support. Candidate host `-Os` evidence is 192 bytes text and 8 bytes stack; harness is not candidate-only cost.

## Purpose and category

Category: relay-feedback PID autotuning arithmetic. Estimates ultimate proportional gain `Ku=4h/(πA)` from positive relay-output and process-oscillation amplitudes.

## Limitations

The caller must establish a stable, safe relay oscillation and valid amplitude estimates. The primitive does not estimate period, validate cycles, account for nonlinearities/deadband/saturation, or tune the remaining PID parameters. Device samples do not exhaust all positive int32 pairs; timing is not WCET.
