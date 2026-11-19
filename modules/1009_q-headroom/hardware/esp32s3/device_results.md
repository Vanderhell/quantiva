# ESP32-S3 run record: rm_q_headroom_i32

Date: 2026-11-03
Board: ESP32-S3, MAC `3c:0f:02:d9:76:f0`
Arduino-ESP32 core: 3.3.10
USB transport: native USB Serial/JTAG driver, COM36
CPU: 240 MHz

## Runs

| Run | Reset | Oracle inputs | Result | Candidate | Bit-length reference | Free heap |
|---|---|---:|---|---:|---:|---:|
| 1 | USB Serial/JTAG reset | 90,545 | PASS | 39 cycles/query | 39 cycles/query | 363,560 B |
| 2 | USB Serial/JTAG reset | 90,545 | PASS | 39 cycles/query | 39 cycles/query | 363,560 B |

Each run comprised all 65,536 int16 values, nine signed boundaries, and 25,000 seeded full-width int32 values. The host used Python arbitrary-precision arithmetic and checked each echoed int32 alongside the returned headroom. Total: 181,090 exact device comparisons and echo checks.

The firmware startup also compared the candidate and bit-length reference on `INT32_MIN`, `INT32_MIN+1`, `-2`, `-1`, `0`, `1`, `2`, `INT32_MAX-1`, and `INT32_MAX`. Both final runs reported `failures=0` and identical per-query timing. At 240 MHz, 39 cycles is approximately 0.163 microseconds.

## Harness correction

An earlier reference formula incorrectly returned one headroom bit for `INT32_MIN+1`; the correct value is zero. The initial device edge check detected this before its vector phase. The reference was corrected to account for the extra negative headroom only when the magnitude is a power of two. Both final runs then passed. The candidate's Python-oracle results passed in both runs.

## Build footprint

Arduino sketch plus harness: 278,883 B flash (21% of 1,310,720 B app limit), 21,436 B globals (6% of 327,680 B RAM). Candidate-only Xtensa `-Os` object: 58 B `.text`, 0 B `.data`, 0 B `.bss`, 32 B reported stack frame.
