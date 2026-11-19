# ESP32-S3 results: `rm_q_centered_map`

## Device

- ESP32-S3, MAC `3c:0f:02:d9:76:f0` verified on COM36, CPU 240 MHz, USB Serial/JTAG.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa build and upload PASS.
- Full harness firmware 280,299 bytes flash (21% of 1,310,720), 21,500 bytes globals (6% of 327,680), including runtime and transport.

## Results

Three reset-and-run sessions each sent 20,000 `(value, center, radius)` triples. The independent Python `Fraction` oracle applies saturation at `center ± radius` and exact nearest-even rounding inside the interval. Cases include radius 1/2/`UINT32_MAX`, full signed input and center endpoints, extreme differences, positive and negative tie values, and deterministic full-width random values. All 60,000 results matched; framing and transport checks passed.

| Run | Cases | Mean cycles/map | Max observed |
|---:|---:|---:|---:|
| 1 | 20,000 | 201.11 | 3,348 |
| 2 | 20,000 | 205.71 | 3,663 |
| 3 | 20,000 | 201.85 | 3,615 |
| Total | 60,000 | 202.89 | 3,663 |

At 240 MHz the aggregate mean is 0.845 microseconds/map. The largest cycle readings are interrupt-affected outliers, not hard real-time WCET evidence.

## Host/compiler evidence

GCC strict test passed the exhaustive small value/center/radius grid, 196 signed endpoint/radius combinations, 100,000 seeded full-width cases and zero-radius transactional invalid check. Python `Fraction` shared-library oracle passed the small exhaustive grid and 100,000 seeded full-width cases. Clang strict syntax, clang-cl `/W4 /WX`, GCC and Xtensa builds passed. ASan/UBSan are unavailable because MinGW lacks `libasan`/`libubsan`.

One host GCC `-O2` run: 2,000,000 maps in 34 ms. GCC `-Os` object text: 224 bytes.

## Embedded fit

Useful for joystick/ADC offset, neutral temperature or signed controls with symmetric saturation. If bounds fit in `int32_t`, the signed interval map is a compositional alternative; this direct radius contract keeps symmetric bounds valid even where `center ± radius` would overflow signed 32-bit. Use a simple deadband threshold if only classification is needed.
