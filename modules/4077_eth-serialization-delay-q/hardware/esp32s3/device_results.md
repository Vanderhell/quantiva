# ESP32-S3 device validation: `rm_eth_serialization_delay_q`

## Device and build

- ESP32-S3 v0.2, USB Serial/JTAG, 240 MHz, 40 MHz crystal; Arduino ESP32 core 3.3.10.
- Isolated SPECIALIZED implementation was compiled into the test firmware.
- Firmware image 278,704 bytes; static RAM 21,436 bytes.

## Tests and measurements

Each of three runs covered the complete reduced grid of 262,400 pairs (`bits=0..1024`, `rate=1..256`) plus eight full-width, zero-rate, null-output, and nearest-even tie vectors: 262,408 cases per run, 787,224 total. Python arbitrary-precision integer quotient/remainder arithmetic independently computed exact round-to-nearest, ties-to-even expected values. All runs had zero mismatches, and invalid calls retained the sentinel.

| Run | Cases | Mismatches | Mean cycles/call | Max observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 262,408 | 0 | 365.37 | 4,999 |
| 2 | 262,408 | 0 | 368.18 | 4,943 |
| 3 | 262,408 | 0 | 359.85 | 6,966 |

Mean call cost was approximately 1.50–1.53 microseconds at 240 MHz, including the direct function call measurement. Maxima are observed samples, not WCET bounds; asynchronous runtime/interrupt costs are included.

## Use and category

Category: networking / link timing. Useful for Ethernet firmware to estimate serialization duration when the caller has already selected the exact serialized bit count and link bitrate. It excludes framing-policy selection, queueing, propagation, retries, and inter-frame gaps. The 64-bit division cost is material on smaller MCUs, supporting the existing SPECIALIZED disposition.
