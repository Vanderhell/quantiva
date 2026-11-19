# ESP32-S3 device validation — rm_dewpoint_hint_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The candidate and its `rm_surprisal_q` dependency compiled and were uploaded successfully. Arduino reported 278,867 bytes program storage and 21,436 bytes global/static RAM. No heap or added table is used by the tested path.

The verifier uses Python Decimal with 50-digit precision to evaluate the Buck/Magnus dew-point definition directly, using arbitrary-precision `ln`; it does not call or reproduce the integer Q16.16 log2 helper. Successful results are checked against nearest-even centi-degrees and the documented 1 centi-degree tolerance. Rejected and null-output calls must preserve sentinel `0x1234`.

## Differential test

| Run | Cases | Mismatches | Maximum absolute error | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|---:|
| Every temperature 0..50 C at RH {0.01, 0.1, 1, 10, 50, 99.99, 100}% | 35,007 | 0 | 0.601315 centi-C | 1,426.09 | 7,085 |
| Seed 0x3787c0df, directed limits + 25,000 seeded full-width inputs + invalid/null | 25,011 | 0 | 0.590354 centi-C | 52.85 | 5,506 |
| Seed 0x3787c0e0, directed limits + 25,000 seeded full-width inputs + invalid/null | 25,011 | 0 | 0.591681 centi-C | 52.98 | 8,027 |
| Total | 85,029 | 0 | 0.601315 centi-C | — | 8,027 |

All three device runs passed with zero status, sentinel, or numerical mismatches. Maximum observed absolute error was 0.601315 centi-C, below the 1 centi-C contract. Mean call timing was 5.942 microseconds for the structured grid and 0.220/0.221 microseconds for the seeded runs at 240 MHz. Maximum observed cycles are sample maxima, not a WCET guarantee. The structured-grid timing distribution includes frequent boundary/low-RH rejection paths and is not directly comparable with the seeded valid-call-dominant mix.

## Embedded use

Useful for environmental monitoring, greenhouse/storage controls, or condensation-risk estimation on an MCU that needs deterministic, bounded integer dew point and already uses the shared `rm_surprisal_q` helper. The tested domain remains air temperature 0..50 C, RH 0.01..100%, and output no lower than -20 C under the pure-water Buck/Magnus model. It remains specialized: the firmware must reject unsupported ice/below-freezing conditions, sensor/model errors are not characterized by this arithmetic comparison, and a target with efficient floating-point `log` may prefer a general psychrometric routine. The measured error validates the defined mathematical model, not physical sensor accuracy.
