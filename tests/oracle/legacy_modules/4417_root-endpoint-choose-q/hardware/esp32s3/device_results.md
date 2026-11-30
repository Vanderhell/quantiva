# ESP32-S3 device results

- Primitive: `rm_root_endpoint_choose_q` (SPECIALIZED), select the endpoint with smaller absolute residual from a valid sign-changing bracket; ties choose the lower endpoint.
- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Firmware flash 278,579 bytes; globals 21,436 bytes. Firmware links the production safe int64 absolute-magnitude helper.
- Three runs of 16,561 brackets each (49,683 total) matched exact integer residual comparisons. Tests include every combination from nine boundary coordinates and ordinates, plus 30,000 seeded full-int32 valid-coordinate pairs; endpoint roots, opposite/same signs, zero ordinates, ties, and INT32_MIN magnitudes were covered.
- Mean latency was 0.1647, 0.1647, and 0.1650 us/call. Maximum observed was 1,105, 1,129, and 1,128 cycles; observed values, not WCET bounds.
- Compile, upload/hash verification, and all device comparisons passed. A valid bracket is required; this selects among endpoints and does not narrow the bracket.
