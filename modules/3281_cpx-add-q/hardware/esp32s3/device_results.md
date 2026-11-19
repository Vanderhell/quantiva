# ESP32-S3 production API validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. The sketch compiles production `src/rm_cpx_add_q.c` and public header. Firmware image: 278,631 B program storage and 21,436 B global RAM.

## Results

Three runs of 231,089 calls each (693,267 total) matched the independent signed-integer componentwise-addition oracle with zero mismatches. Each run checked all 65,536 int8 pairs independently in the real component and all 65,536 int8 pairs in the imaginary component, directed int32 overflow boundaries, valid and failing result aliasing with either input, null pointers and 100,000 seeded full-width complex vectors. Every failure preserved the aliased destination or the output sentinel.

| Run seed | Calls | Mismatches | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: |
| 206865 | 231,089 | 0 | 0.267593 us | 4,661 |
| 206866 | 231,089 | 0 | 0.266316 us | 4,660 |
| 206867 | 231,089 | 0 | 0.265117 us | 4,660 |

Timing uses target cycle counts at 240 MHz; batched serial transport is excluded. This validates the production arithmetic and transactional alias behavior on the device.
