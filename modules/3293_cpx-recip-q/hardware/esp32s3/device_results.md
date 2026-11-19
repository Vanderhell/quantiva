# ESP32-S3 device results: `rm_cpx_recip_q`

## Target and method

- ESP32-S3 revision v0.2, 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG COM36.
- Candidate compiled separately from production `rm_cpx_div_q`; cycle counter encloses only candidate reciprocal call.
- Exact independent host oracle uses arbitrary-precision rational numerators and nearest-even rounding.
- Test firmware image: 279,691 B flash program storage and 21,436 B global RAM.

## Workload and results

Three deterministic runs (seeds `0x32931`, `0x32932`, `0x32933`), 134,058 cases/run (402,174 total), zero mismatches:

- 65×65 signed component grid across Q0, Q1, Q2, Q3, Q4, Q16, Q30, Q31 (33,800 cases/run).
- All 49 pairs from `{INT32_MIN, INT32_MIN+1, -1, 0, 1, INT32_MAX-1, INT32_MAX}` at Q0, Q1, Q16, Q30, Q31.
- Directed zero, Q31 representability boundaries, tie cases, invalid scale, null pointers, and exact alias.
- 100,000 seeded full-width inputs and scales per run.
- Exact candidate status/result/output-preservation checked against the rational oracle. For Q0..Q30, also compared with `rm_cpx_div_q({1<<f,0}, input, f, result)`; all matched. Q31 was checked against the direct oracle because raw unity `2^31` is not representable as int32.

Mean candidate times were 6.878075, 6.890115, and 6.912616 us. Maximum observed call was 9,518 cycles (39.66 us); this is measured, not a formal worst-case bound.

## Interpretation

Device tests confirm exact reciprocal results and confirm that the existing complex divide composes the same contract throughout Q0..Q30. The additional exact Q31 boundary remains the distinct specialized use case; no production integration was made.
