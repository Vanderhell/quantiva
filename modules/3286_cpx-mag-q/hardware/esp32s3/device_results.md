# ESP32-S3 device results: `rm_cpx_mag_q`

## Target and method

- Board: ESP32-S3, revision v0.2, 240 MHz, Arduino-ESP32 core 3.3.10, USB-Serial/JTAG on COM36.
- Firmware: isolated candidate implementation plus production `rm_q_hypot2` comparator; no heap use by either primitive.
- Independent host oracle: Python arbitrary-precision squares and `math.isqrt`, with exact nearest-integer residual test.
- Candidate cycles are read immediately around `rm_cpx_mag_q`; serial transfer and comparator timing are excluded.
- Firmware image: 278,911 B flash program storage; 21,436 B global RAM (Arduino CLI report).

## Workload and results

Three deterministic runs, seeds `0x32861`, `0x32862`, and `0x32863`, each checked 231,251 inputs (693,753 total):

- Both axes exhaustively for every signed int16 input: 131,072 cases.
- All 169 component pairs in `[-6,6]²`.
- Directed zero, 3-4 norm, full int32 endpoints, and null input/output combinations.
- 100,000 seeded full-width int32 complex vectors per run.
- Every result was compared exactly with the arbitrary-precision oracle. The overlapping signed-output domain was also compared with `rm_q_hypot2`; its expected false/unchanged-output behavior above `INT32_MAX` was verified.

All three completed runs reported zero mismatches. Mean candidate time was 6.217720, 6.218978, and 6.238854 us at 240 MHz (about 1,492–1,497 cycles); maximum observed call was 8,860 cycles (36.92 us). These maxima are observed values, not a formal worst-case bound.

## Harness correction

An initial discarded run used a 13-byte host frame although firmware consumes a 9-byte frame, desynchronizing the stream. No results from that run are counted. The frame was corrected to `<iiB`, and the scale field was removed because this API accepts raw components and has no scale parameter. A subsequent one-case mismatch was in the comparator oracle for the null-output test mode; the candidate output agreed with the exact oracle. The comparator expectation was corrected, and the three complete runs above then passed.

## Interpretation

The device confirms the exact full-width unsigned extension on real Xtensa hardware. In the shared signed-result domain the existing `rm_q_hypot2` yields the same result; the candidate only adds representable norms above `INT32_MAX`. That remains a narrow complex-DSP/diagnostic use case, so the disposition stays SPECIALIZED and there is no public API integration.
