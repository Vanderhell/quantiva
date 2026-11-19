# ESP32-S3 device results: `rm_q_norm_linf_i32`

## Hardware and build

- Board: ESP32-S3, verified from esptool as MAC `3c:0f:02:d9:76:f0` on COM36.
- CPU: 240 MHz; USB Serial/JTAG transport; Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Flash image: 280,219 bytes (21% of 1,310,720); global RAM: 21,612 bytes (6% of 327,680). These values include the test firmware, USB driver and Arduino runtime, not only the primitive.
- Host toolchain produced the strict-C11 test executable with GCC 16.1; Clang 22 syntax and clang-cl `/W4 /WX` object checks passed. ESP32 build and upload passed.

## Device test

`verify_device.py` performs three separate reset-and-run sessions. Each session identifies the expected chip MAC in the firmware READY banner, sends 30,000 vectors (lengths 1..32), and compares every returned value to Python's arbitrary-precision `max(abs(x) for x in vector)`. The deterministic vectors include singleton `INT32_MIN`, adjacent signed limits, repeated extrema, all-zero and all-one vectors, plus seeded full-width values. Each request/response is framed and the device's reported result is checked for every vector.

All 90,000 device outputs matched the independent Python oracle. No framing, length, or transport errors occurred in the three completed runs.

| Run | Vectors | Mean cycles/vector | Max observed cycles |
|---:|---:|---:|---:|
| 1 | 30,000 | 180.21 | 3,430 |
| 2 | 30,000 | 178.66 | 2,625 |
| 3 | 30,000 | 179.25 | 2,190 |
| Total | 90,000 | 179.37 | 3,430 |

At 240 MHz, the aggregate mean is approximately 0.747 microseconds per vector. By length, the observed mean was approximately 31.7 cycles at length 1 and 320.6–330.5 cycles at length 32 across runs, consistent with O(n) work. The much larger maxima are isolated cycle-counter outliers, likely interrupt/scheduling effects; this campaign does not claim a hard real-time WCET bound.

## Host oracle and boundary tests

The separate C host test uses widened `int64_t` absolute values as its reference and passed 65,536 exhaustive int8 pairs, all 343 triples from the selected signed-endpoint set, 100,000 seeded full-width arrays of lengths 1..8, and null/zero-count transactional invalid-input checks. The on-device Python oracle extends full-width cases to vector lengths 1..32. In particular, magnitude `2^31` for `INT32_MIN` is preserved as `uint32_t`.

## Benchmark and cost interpretation

On the host, one GCC `-O2` run of 1,000,000 calls over 16 values took 12 ms for the helper versus 14 ms for a widened inline scan. GCC `-Os` object text is 176 bytes. Device timings were measured around the primitive call only; USB transfer time is excluded. The complete harness firmware occupies 280,219 bytes flash and 21,612 bytes global RAM. This is not the incremental production-library footprint.

ASan/UBSan were attempted but could not link because this MinGW installation does not provide `libasan` or `libubsan`. They are recorded as unavailable, not passing.

## Embedded usefulness

Useful for fixed-point block scaling, choosing a shared shift before DSP processing, bounding vector components and sensor-fusion diagnostics where maximum absolute component is the intended statistic. Not a Euclidean norm: use a Euclidean helper for geometric magnitude. For a one-off fixed small tuple, an inline comparison may avoid array/API overhead. Callers must keep `count` within a latency bound suitable for their control loop.
