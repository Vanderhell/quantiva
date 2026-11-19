# ESP32-S3 device results: `rm_bit_autocorr2_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Tested isolated candidate and its existing popcount dependency.
- Independent Python oracle unpacks 32 samples, directly evaluates the mean-centered lag-two coefficient with `fractions.Fraction`, scales to Q16 and rounds exactly to nearest-even. Constant inputs and null output must fail without changing the sentinel.
- Each run includes all low-16-bit words, 20,000 seeded full-width words, and directed constant, alternating, period-4, endpoint, and null-output cases.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 85,546 | 0 | 1.47638 µs | 2,188 |
| 2 | 85,546 | 0 | 1.47632 µs | 1,481 |
| 3 | 85,546 | 0 | 1.47518 µs | 1,479 |
| Total | 256,638 | 0 | — | — |

Every result matched the exact rational oracle. Maximum observed cycles are not a formal WCET guarantee.

## Footprint

Full Arduino harness and linked dependency: 278,711 bytes flash and 21,436 bytes global RAM. These are not isolated function measurements.

## Purpose and category

Category: DSP / packed binary statistics. Computes normalized mean-centered lag-two autocorrelation for one fixed 32-sample binary window in signed Q16. Useful for compact pattern or periodicity diagnostics without floating point or explicit sample unpacking in C.

## Limitations

Constant windows have zero variance and are rejected. This is a fixed lag and fixed window, not a streaming estimator or statistical significance test. Device coverage exhausts low-16-bit words and samples full-width words, not the entire 32-bit domain. Timing does not establish WCET.
