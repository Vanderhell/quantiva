# ESP32-S3 device results

- Primitive: `rm_q_convert_sat` (SPECIALIZED), convert a signed int32 Q raw value between source/destination fractional widths 0–31; downscale nearest-even, upscale saturating.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,751 bytes flash and 21,436 bytes globals. Firmware compiles the candidate plus the production nearest-even and saturating-cast helpers it depends on.
- Three runs each checked 41,269 tuples (123,807 total) against an independent Python exact-integer oracle. All outputs and atomic failure sentinels matched; 3,365 invalid-width pairs per run were rejected.
- Coverage: all 1,024 valid source/destination width combinations at signed raw endpoints and tie-sensitive small values, plus 25,000 seeded full-width valid-width inputs and 5,000 inputs including invalid widths.
- Mean latency: 0.4807, 0.4936, and 0.4877 us; max observed 4,479, 4,479, and 4,514 cycles (interrupt/scheduling outliers). Runtime chooses the divide path for downscale or multiply/saturate path for upscale.
- Arduino/Xtensa compile/upload passed. Existing host validation records strict builds, differential cases and boundary behavior. MSVC/ASan/UBSan availability is documented by the host experiment.
- Useful when a conversion boundary needs explicit saturation on upscale and nearest-even rounding on downscale in one format-aware call. For a single fixed conversion, a specialized shift or direct checked cast may be smaller/faster; this does not preserve additional fractional precision between repeated conversions.
