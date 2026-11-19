# ESP32-S3 device results: `rm_tick8_expand_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated candidate implementation is checked against a Python oracle that enumerates nearby mathematical 256-tick epochs and accepts only a unique representable uint32 result at distance less than 128.
- Each run tests every raw byte at 18 references spanning zero, wrap and uint32 endpoints; every raw byte at 15 directed boundary references; and 50,000 seeded full-width reference/raw pairs. Three deterministic runs were used.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 58,448 | 0 | 0.13357 µs | 1,109 |
| 2 | 58,448 | 0 | 0.13313 µs | 1,109 |
| 3 | 58,448 | 0 | 0.13329 µs | 1,110 |
| Total | 175,344 | 0 | — | — |

Every expanded timestamp, antipode rejection, endpoint overflow/underflow failure and output sentinel matched. Maximum observed cycles are not a formal WCET guarantee.

## Footprint

Complete Arduino serial harness: 278,411 bytes flash and 21,436 bytes global RAM, including runtime and USB serial test code. This is not isolated function cost.

## Purpose and category

Category: compact timer / wrapping counter timestamp reconstruction. Expands an 8-bit timer sample to the unique nearest uint32 epoch around a recent reference.

## Limitations

The caller must sample with true separation below 128 ticks; multiple missed wraps cannot be detected. Device trials sample reference values and do not exhaust the uint32 × uint8 space. Timing is not WCET.
