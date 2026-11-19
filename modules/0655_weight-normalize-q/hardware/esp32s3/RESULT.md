# ESP32-S3 validation: rm_weight_normalize_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz), Arduino CLI 1.4.1, and ESP32 Arduino core 3.3.10. Device and host checks passed.

## What it does and category

Converts 1–32 nonnegative `uint32_t` weights into Q16.16 categorical probabilities. It floors exact quotas, then distributes remaining raw units by descending fractional remainder with input-index tie breaking, so the outputs sum exactly to 65,536. Category: fixed-point probability allocation / apportionment. No heap or global state; exact input/output aliasing is supported, partial overlap is not.

## Device validation

- Exhaustively checked all 336 nonzero vectors of lengths 1–4 with entries in `{0,1,2,3}`. Every device output vector was individually compared with the independent Python `Fraction` largest-remainder oracle: PASS.
- Tested 256 seeded vectors of lengths 1–32 with full-width weights on-device. Every output was individually compared with the Fraction oracle and each vector conserved exactly 65,536: PASS. One case used `UINT32_MAX` for every entry.
- Boundary and adversarial checks covered count 1 and 32, all-zero rejection, null inputs/outputs, invalid counts 0 and 33, output preservation on failure, equal remainders, maximum weights, and exact in-place aliasing: PASS.
- Existing host pytest added 20,000 seeded full-width vectors plus the same 336 exhaustive small vectors; all exactly matched the Fraction oracle and summed to 65,536. Strict GCC C11 smoke passed.
- Firmware reported zero failures. Device test and serial reporting took 704,052 us. Separate 1,000-call cycle samples: count 32 = 15,856 cycles (~66.1 us); count 8 = 2,262 cycles (~9.43 us) at 240 MHz.
- Firmware image: 310,788 bytes flash; 22,184 bytes globals; 352,636 bytes free heap reported after tests.

## Timing and footprint

Xtensa ESP GCC 14.2, `-Os`: 274 bytes text, zero data, zero BSS. Compiler static stack usage is 320 bytes for the function, including 32 `uint64_t` remainder slots. The maximum-count routine performs up to quadratic remainder selection, bounded by 32 entries. Reproduced host benchmark: one million count-32 calls in 0.918 s; host throughput does not predict MCU timing.

## Build and compiler validation

Arduino build/upload succeeded and esptool verified flashed image hashes. Strict GCC C11 endpoint, alias, and invalid-input smoke; full candidate pytest; and Clang-cl 22.1 `/W4 /WX` source compile passed. ASan/UBSan and MSVC were unavailable in the prior research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful when firmware must turn sensor confidence, categorical scores, or classifier weights into a deterministic integer probability table whose total remains exactly one. Stable tie behavior makes generated tables reproducible.

Not useful when the application only needs to select one item from raw weights; sampling directly against the sum avoids normalization and the 320-byte stack frame. It may also be too costly for a frequent normalization on a small MCU, for more than 32 categories, or when stack is tight. A precomputed table is better for fixed weights; floating point is simpler if exact integer conservation is unnecessary.

## Alternatives and redundancy

Cumulative raw-weight sampling handles a single weighted choice without constructing normalized probabilities. A precomputed table suits fixed distributions. No existing RoundMath primitive offers the same exact-sum Q16.16 apportionment contract; ordinary independent rounding can lose or add probability mass, which this largest-remainder rule prevents.

## Limitations

The count is capped at 32 and uses 320 bytes of stack. Largest-remainder selection is quadratic in that cap. Partial input/output overlap is unsupported. The result is a deterministic apportionment of quantized quotas, not independent nearest rounding of every element.

## Final rationale

The embedded implementation passed individual exact-oracle comparisons for every small vector and 256 full-width randomized vectors, plus tie, alias, invalid, and conservation cases. It provides a distinct reusable exact-sum contract, but its stack and quadratic bounded work narrow its fit; retain as SPECIALIZED outside the default public API.
