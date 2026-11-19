# ESP32-S3 device validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. Test firmware image: 279,027 B program storage and 21,436 B global RAM.

## Results

Three independent runs of 100,647 calls each (301,941 total) were within the declared two-code Q16.16 error bound versus the independent 90-digit Python Decimal oracle. Each run includes seven published/boundary examples, 635 exhaustive combinations for bandwidth 1..127 and five NF values, five invalid cases, and 100,000 seeded valid full-width bandwidth/NF pairs. Invalid inputs preserved the sentinel. Across the runs, 47,204 valid outputs differed from ideal nearest-even by one raw code; none exceeded one code.

| Run seed | Calls | Out of 2-code bound | Non-exact outputs | Maximum absolute error | Mean call time | Maximum cycles |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 204897 | 100,647 | 0 | 15,716 | 1 code | 53.09898 us | 20,445 |
| 204898 | 100,647 | 0 | 15,666 | 1 code | 53.06851 us | 21,565 |
| 204899 | 100,647 | 0 | 15,822 | 1 code | 53.08384 us | 20,620 |

Timing uses target cycle counts at 240 MHz, excluding batched transport. The repeated logarithm series and 64-bit arithmetic are deterministic but expensive on this MCU. The test validates numerical output, not RF noise or receiver sensitivity.
