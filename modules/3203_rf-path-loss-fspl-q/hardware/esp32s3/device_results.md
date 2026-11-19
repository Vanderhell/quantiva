# ESP32-S3 device validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. Test firmware image: 279,035 B program storage and 21,436 B global RAM.

## Results

Three independent runs of 116,136 calls each (348,408 total) were within the declared maximum error of two raw Q16.16 codes versus the independent 90-digit Python Decimal oracle. Each run includes all 16,129 positive input pairs from 1..127, seven directed zero/endpoint/profile cases, and 100,000 deterministic full-width uint32 pairs. All invalid zero-input calls preserved the output sentinel. Across runs, 47,222 valid outputs differed from the oracle by one raw code; none differed by more than one code.

| Run seed | Calls | Out of 2-code bound | Non-exact outputs | Maximum absolute error | Mean call time | Maximum cycles |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 204849 | 116,136 | 0 | 15,702 | 1 code | 54.71397 us | 20,960 |
| 204850 | 116,136 | 0 | 15,788 | 1 code | 54.68942 us | 20,797 |
| 204851 | 116,136 | 0 | 15,732 | 1 code | 54.68687 us | 22,150 |

Timing uses target cycle counts at 240 MHz; transport is batched and excluded. The algorithm's 24-term fixed-point logarithm and 64-bit arithmetic are deterministic but costly on this MCU. This tests the numerical FSPL function, not propagation or RF performance.
