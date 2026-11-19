# ESP32-S3 validation: rm_poisson_pmf_small_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10. Board and host tests passed.

## What it does and category

Computes the Poisson probability mass `exp(-lambda)*lambda^k/k!` for Q16.16 `lambda` in `[0,1]` and count `k` in `[0,16]`. Category: fixed-point probability distribution / rare-event statistics. Stateless, heap-free, no tables or global state.

## Device validation

- Tested the 17,425-case device grid of 1,025 lambda inputs at 64-raw-step spacing crossed with every supported `k=0..16`. Device and independent Python Decimal oracle aggregate count, sum, XOR, and weighted sum matched: PASS.
- Checked 2,048 seeded device vectors individually against the independent 80-digit Decimal oracle; maximum discrepancy was one raw Q16.16 LSB: PASS.
- Firmware checked output range on the grid and vectors. Boundary checks covered lambda 0 and 1, k 0 and 16, `lambda>1`, `k=17`, null output, and lambda-zero identities: PASS.
- Existing candidate pytest passed (1 test): 17,425 dense Decimal differential cases, 20,000 seeded pairs, and endpoint cases; maximum observed discrepancy 0 LSB. Strict GCC C11 endpoint/invalid smoke passed.
- Device suite duration: 1,527,126 us including serial output of 2,048 vectors. This is not call latency. Cycle-counter samples: 8,987 cycles/call at `lambda=1,k=16` (~37.4 us) and 7,169 cycles at `lambda=0.5,k=8` (~29.9 us) on 240 MHz ESP32-S3.
- Firmware image: 310,712 bytes flash; 22,184 bytes globals; 352,636 bytes free heap reported after tests.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 508 bytes text, zero data, zero BSS; compiler static stack report 64 bytes for the public function. Work is fixed at 24 alternating Taylor iterations plus at most 16 recurrence steps. Reproduced host benchmark: one million calls across the bounded lambda/count grid in 0.471 s; host speed is not a substitute for MCU timing.

## Build and compiler validation

Arduino build and upload succeeded; esptool verified flash hashes. Strict host GCC C11 smoke, full candidate pytest, and Clang-cl 22.1 `/W4 /WX` source compile passed. ASan/UBSan and MSVC were unavailable in prior research; no MCU sanitizer was run.

## Embedded usefulness

Useful for infrequent probability estimates of small rare-event counts in firmware diagnostics, sensor-health reporting, or low-rate reliability calculations when deterministic fixed-point behavior is required and lambda is at most one.

Not useful for a high-rate control or DSP path: this input measured around 30–37 us per call on the 240 MHz ESP32-S3. It is also unsuitable for rates above one, counts above 16, or tail masses below Q16.16 resolution. Floating point gives a simpler wider-range solution when an FPU is available; a small domain-specific lookup table can trade ROM for lower latency.

## Alternatives and redundancy

`rm_q_expm1_q16` is only an exponential-related building block and does not include the factorial scaling or bounded PMF contract. For fixed application points a generated table may be better. No existing RoundMath primitive computes the same Poisson mass.

## Limitations

Q16.16 range is deliberately bounded to `lambda<=1` and `k<=16`; small tail values round to zero. Intermediate Q32 products, Taylor recurrence divisions, and final conversion are nearest-even. All tested results matched the correctly rounded Decimal oracle, but no universal formal error proof was established. Runtime is high for this small MCU primitive.

## Final rationale

The candidate passed a board grid checked against independent Decimal aggregates, 2,048 individual board/oracle comparisons, and the broader dense plus seeded host suite. It provides a useful narrow rare-event scoring contract but is expensive and intentionally range-limited; retain as SPECIALIZED and keep it out of the general public API by default.
