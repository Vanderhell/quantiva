# ESP32-S3 device results

- Primitive: `rm_required_velocity_q` (SPECIALIZED), scalar constant-acceleration motion planning; returns speed magnitude from Q16.16 velocity, acceleration, and displacement.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,747 bytes flash and 21,436 bytes globals.
- Three runs each checked 30,011 cases (90,033 total) against an independent Python arbitrary-precision integer oracle using `isqrt` and exact nearest-root rounding. The inputs covered signed/full-width extrema, representative Q16.16 values, seeded full-width triples, and bounded motion values. All successful outputs and atomic-failure sentinels matched. Each run correctly rejected 12,453 cases with invalid radicand, intermediate-range overflow, or unrepresentable result.
- Mean latency was 15.0708, 15.0594, and 15.0735 us per call; maximum observed was 11,576 cycles. The cost reflects the bounded division-based integer square-root loop.
- Arduino/Xtensa compile/upload passed. Host evidence already recorded: strict GCC+analyzer and Clang, 56,975 exact oracle cases (6,975 exhaustive small domain plus 50,000 seeded full-range cases). MSVC, ASan, and UBSan unavailable.
- Useful only in low-rate scalar motion planning when deterministic integer math and speed magnitude are required. Avoid in tight loops or where signed direction, jerk limits, noise modelling, or hardware floating point provides a better system-level choice. Remains isolated under SPECIALIZED disposition.
