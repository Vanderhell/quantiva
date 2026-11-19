# ESP32-S3 production API validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. The sketch compiles production `src/rm_cpx_mul_q.c` and public headers. Firmware image: 278,851 B program storage and 21,436 B global RAM.

## Results

Three runs of 119,225 calls each (357,675 total) matched the independent arbitrary-precision single-rounding oracle with zero mismatches. Each run covers 9,604 selected int32 endpoint combinations at four Q scales, 9,604 exhaustive small-domain operand pairs at Q0..Q3, eight directed rounding/overflow witnesses, nine alias/null/invalid-scale cases, and 100,000 seeded full-width complex vectors. Overflow failures preserved the destination, including when it aliased either input.

| Run seed | Calls | Mismatches | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: |
| 206897 | 119,225 | 0 | 0.92298 us | 4,971 |
| 206898 | 119,225 | 0 | 0.93660 us | 4,557 |
| 206899 | 119,225 | 0 | 0.92031 us | 4,672 |

Timing uses target cycle counts at 240 MHz; serial transport is batched and excluded. This measures production complex multiply cost on the ESP32-S3; floating-point or wider-scale performance is not inferred.
