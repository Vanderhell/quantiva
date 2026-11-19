# ESP32-S3 device results: `rm_cpx_rotate_q`

## Target and method

- ESP32-S3 revision v0.2, 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG COM36.
- Candidate built as a separate C translation unit; input/output and angle streamed over USB JTAG.
- Cycle counter encloses only `rm_cpx_rotate_q`, excluding serial transfer.
- Firmware image: 279,223 B flash program storage and 21,436 B global RAM.
- Python verifier independently evaluates the 30 integer CORDIC steps with arbitrary-precision integers, and separately checks ideal rotation using `math.sin/cos` against the documented 200-code component bound.

## Workload and results

Three seeded runs (`0x32901`–`0x32903`), 238,706 cases each (716,118 total), zero exact status/output mismatches and zero error-bound violations:

- Every pair in signed int8² across seven cardinal, diagonal, wrap-end, and near-zero Q0.32 angles.
- Both axes exhaustively across signed int16, with deterministic full-range angle coverage.
- Directed zero, int32 extrema, quadrant boundaries, angle wrap, and null input/output combinations.
- 100,000 seeded full-width int32 complex values and angles per run.
- Maximum observed ideal component errors were 36, 34, and 39 raw codes, all below the 200-code analytic bound.

Mean candidate times were 16.962402, 16.933725, and 16.970169 us at 240 MHz. Maximum observed calls were 11,195 cycles (46.65 us); this is measured evidence, not a formal worst-case timing bound.

## Interpretation

The hardware behavior exactly matched the integer-step reference across all tested inputs and respected the ideal error bound. This is a deterministic, fixed 30-iteration workload suitable for changing-angle I/Q rotation. Reusing a precomputed fixed-angle matrix remains materially cheaper according to the host benchmark, so the disposition stays SPECIALIZED.
