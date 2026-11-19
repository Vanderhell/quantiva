# ESP32-S3 production API validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. The sketch compiles production `src/rm_cpx_mag2_q.c` and public headers. Firmware image: 278,651 B program storage and 21,436 B global RAM.

## Results

Three runs of 625,145 calls each (1,875,435 total) matched the independent arbitrary-precision exact-squares and nearest-even oracle with zero mismatches. Each run includes 524,288 exhaustive single-axis int16/component-scale cases, 845 exhaustive small complex inputs over Q0..Q4, directed int32/output-overflow cases, null/invalid-scale inputs, and 100,000 seeded full-width complex vectors. All failures preserved the output sentinel; representable unsigned values above `INT32_MAX` were retained.

| Run seed | Calls | Mismatches | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: |
| 206929 | 625,145 | 0 | 0.520912 us | 4,739 |
| 206930 | 625,145 | 0 | 0.524417 us | 6,019 |
| 206931 | 625,145 | 0 | 0.516841 us | 4,737 |

Timing uses target cycle counts at 240 MHz; serial transport is batched and excluded. The test validates production arithmetic on the target, not application threshold selection or signal-quality policy.
