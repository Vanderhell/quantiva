# ESP32-S3 device result: `rm_q_convert_sat`

## Summary

- Disposition: SPECIALIZED (existing research verdict)
- Category: fixed-point format conversion / saturation policy
- Contract: convert signed `int32_t` raw Q from source fractional width to destination width 0..31; upscale exactly then saturate to int32, downscale with nearest-even rounding.
- Board: ESP32-S3 Dongle v0.2, silicon revision 0.2, 240 MHz; Arduino ESP32 core 3.3.10.

## On-device validation

- Firmware compiled and uploaded successfully; flash hash verification passed.
- 15,360 endpoint/format combinations (15 raw endpoints across all 32x32 source/destination widths), invalid-width handling, null output, and unchanged output after invalid requests matched an independent signed-division and saturating-cast reference.
- 250,000 deterministic full-width `int32_t` and format-pair cases matched the reference: zero failures, `elapsed_us=351719` for the complete 265,360-case firmware validation loop.
- 16,264 serial-query cases (all endpoint/format combinations using 11 raw values plus 5,000 seeded full-width values) matched an independent Python `Fraction` oracle with exact nearest-even rounding and arbitrary-precision saturation, in 10.916 s.
- Complete test firmware: 329,476 bytes flash image accounting (25% of the 1,310,720-byte app region), 22,184 bytes static RAM. Three separate implementation/helper objects total 297 bytes `.text` in this Xtensa build (82 + 175 + 40 bytes; before whole-program link optimization).
- 10,000-call benchmark on a pre-generated corpus: composed public API 122.49 cycles/call; equivalent local wide arithmetic alternative 174.36 cycles/call. Result is specific to this board, compiler configuration, and benchmark corpus.

## Existing host evidence

- Strict GCC differential harness: sampled 2.1 million int16/format cases plus 500,000 seeded full-width values: PASS.
- Python contract tests: 2 passed; research record also reports a separate 100,000-case oracle/property run.
- Research record reports strict GCC PASS; configured sanitizer runtimes unavailable.

## Embedded suitability

Useful when firmware intentionally changes Q precision and requires saturating upscale behavior plus deterministic nearest-even downscaling. The measured API was faster than the local wide arithmetic alternative for this test corpus. Saturation can hide configuration or range errors, so use the checked/error-reporting rescale contract when overflow itself must be detected. If formats are fixed, a local constant-width expression may be simpler. Power consumption and application-level latency were not measured.
