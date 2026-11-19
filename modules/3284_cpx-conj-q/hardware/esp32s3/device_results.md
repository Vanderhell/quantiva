# ESP32-S3 production API validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. The sketch compiles production `src/rm_cpx_conj_q.c` and public headers. Firmware image: 278,507 B program storage and 21,436 B global RAM.

## Results

Three runs of 165,549 calls each (496,647 total) matched the exact conjugation contract with zero mismatches. Each run checked every signed int16 imaginary component, directed int32 endpoints including `INT32_MIN`, alias and null-pointer behavior, and 100,000 seeded full-width complex inputs. `INT32_MIN` imaginary values failed without changing the destination; valid aliased calls preserved the real component and negated the imaginary component exactly.

| Run seed | Calls | Mismatches | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: |
| 206913 | 165,549 | 0 | 0.146952 us | 4,444 |
| 206914 | 165,549 | 0 | 0.143237 us | 4,343 |
| 206915 | 165,549 | 0 | 0.145434 us | 4,643 |

Timing uses target cycle counts at 240 MHz; batched serial transport is excluded. This validates the production function and alias safety on the target.
