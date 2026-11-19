# ESP32-S3 device results: `rm_cpx_normalize_q`

## Target and method

- Board: ESP32-S3 revision v0.2, 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG on COM36.
- Isolated candidate and production `rm_quat_normalize_q` were compiled as separate C translation units to preserve their original linkage and static helpers.
- Candidate cycles were captured around `rm_cpx_normalize_q` only; serial transfer and quaternion reference calls were outside the measured interval.
- Firmware image: 279,635 B flash program storage and 21,436 B global RAM (Arduino CLI report).

## Workload and results

Three deterministic runs with seeds `0x32891`, `0x32892`, and `0x32893`; 296,617 cases per run (889,851 total):

- Both axes exhaustively across signed int16: 131,072 inputs.
- Every signed int8 pair: 65,536 inputs.
- Zero, `INT32_MIN`/`INT32_MAX` extremes, null input/output, and exact input/output alias modes.
- 100,000 seeded full-width int32 complex vectors per run.
- Exact result/status/output-preservation compared with an independent Python integer-step oracle and production quaternion normalization of `(real, imag, 0, 0)`.

All runs completed with zero mismatches against either reference. Mean candidate call times were 10.333972, 10.347649, and 10.343629 us. Maximum observed call was 9,652 cycles (40.22 us); this is observed, not a formal worst-case bound. The candidate and padded quaternion produced the same results, including failure and unchanged-output cases.

## Interpretation

The target confirms exact behavior across the selected exhaustive and full-width vectors and confirms the implementation's promised alias handling. The API remains SPECIALIZED: it is a 2D Q1.30 specialization of quaternion normalization, and its main resource advantage (half the host-measured static stack) is useful only when the caller's I/Q representation and stack budget justify retaining a separate API. No production API integration was made.
