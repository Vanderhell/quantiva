# ESP32-S3 device results: `rm_bit_autocorr1_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU fixed at 240 MHz; USB Serial/JTAG on COM36.
- Tested isolated candidate plus its existing RoundMath popcount dependency.
- Independent Python oracle unpacks all 32 samples, evaluates the mean-centered finite-sample lag-one correlation using `fractions.Fraction`, scales by 65,536, and rounds exactly to nearest-even. Constant words and null output must fail without changing the sentinel.
- Each run includes all 65,536 low-16-bit words, 20,000 seeded full-width words, and directed constant, endpoint, alternating, and null-output cases.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 85,546 | 0 | 1.41502 µs | 1,894 |
| 2 | 85,546 | 0 | 1.41659 µs | 1,474 |
| 3 | 85,546 | 0 | 1.41592 µs | 1,467 |
| Total | 256,638 | 0 | — | — |

All outputs and failure statuses matched the exact rational oracle. Maximum observed cycles are not a formal WCET guarantee.

## Footprint

The full Arduino harness and linked dependency used 278,679 bytes flash and 21,436 bytes global RAM. This does not isolate the primitive's size.

## Purpose and category

Category: DSP / packed binary statistics. Computes mean-centered normalized lag-one autocorrelation for one 32-sample binary window and returns signed Q16. Useful for compact fixed-window diagnostics when floating point and unpacked sample arrays are undesirable.

## Limitations

Constant windows have zero variance and are rejected. The metric describes one fixed 32-sample window, not significance or a streaming estimate. The device corpus exhausts low-16-bit words and samples full-width words; it does not enumerate all 2^32 patterns. Timing does not establish WCET.
