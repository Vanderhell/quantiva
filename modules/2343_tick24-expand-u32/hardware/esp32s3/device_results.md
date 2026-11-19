# ESP32-S3 device results: `rm_tick24_expand_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated candidate implementation is checked against a Python arbitrary-precision oracle that enumerates neighboring mathematical epochs and accepts only one representable uint32 value strictly less than `2^23` ticks from the reference.
- Run 1 exhausts every one of the `2^24` raw values at interior reference `0x23456789`, plus 108 explicit boundary/reference cases. Runs 2–3 each include 108 boundary cases and 50,000 seeded full-width reference/raw pairs, including out-of-range raw inputs. Records are transferred in bounded batches.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Exhaustive raw24 | 16,777,324 | 0 | 0.20806 µs | 7,011 |
| Seeded 1 | 50,108 | 0 | 0.17031 µs | 4,149 |
| Seeded 2 | 50,108 | 0 | 0.18604 µs | 6,660 |
| Total | 16,877,540 | 0 | — | — |

All outputs, invalid raw values, exact antipodes, endpoint overflow/underflow failures, and failure sentinels matched. Maximum observed cycle counts include interrupt/scheduling variation and are not formal WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,503 bytes flash and 21,436 bytes global RAM. Includes Arduino runtime and test protocol, not isolated function cost.

## Purpose and category

Category: compact timer and timestamp reconstruction. Expands a raw 24-bit timer reading to the unique nearest uint32 epoch around a recent reference.

## Limitations

Correct use requires true sample/reference separation below `2^23` ticks; multiple missed wraps cannot be inferred. Exhaustive coverage applies to every raw24 value at one interior reference, while full-width reference combinations are sampled. Timing is not WCET.
