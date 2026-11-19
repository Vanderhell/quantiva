# ESP32-S3 production API validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. The sketch compiles production `src/rm_cpx_sub_q.c` and public header. Firmware image: 278,631 B program storage and 21,436 B global RAM.

## Results

Three runs of 231,089 calls each (693,267 total) matched the independent signed-integer componentwise-subtraction oracle with zero mismatches. Each run checked all 65,536 int8 pairs independently in the real component and all 65,536 int8 pairs in the imaginary component, directed int32 overflow boundaries, valid and failing result aliasing with either input, null pointers and 100,000 seeded full-width complex vectors. Every failure preserved the aliased destination or output sentinel.

| Run seed | Calls | Mismatches | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: |
| 206881 | 231,089 | 0 | 0.299317 us | 4,665 |
| 206882 | 231,089 | 0 | 0.254116 us | 4,660 |
| 206883 | 231,089 | 0 | 0.285730 us | 4,368 |

Timing uses target cycle counts at 240 MHz; batched transport is excluded. This validates production arithmetic and transactional alias behavior on the device.
