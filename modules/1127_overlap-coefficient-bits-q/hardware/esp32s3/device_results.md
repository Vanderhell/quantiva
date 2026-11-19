# ESP32-S3 results: isolated `rm_overlap_coefficient_bits_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated candidate source compiled directly into the harness using Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Compile, upload, flash verification, and execution passed.
- Harness image: 280,251 bytes flash; globals: 21,492 bytes, including Arduino runtime and USB transport.

## Oracle campaign

Three reset sessions each tested 20,000 pairs with widths 1..32. Inputs include empty/empty, empty/nonempty, the containment witness `(0b0011,0b0111,width=4)`, boundary words, and seeded full-width values. Independent Python uses `int.bit_count`, `min(popcount(A),popcount(B))`, exact `Fraction`, and ties-to-even rounding. All 60,000 device outputs matched. Host GCC tests exhaust all 65,536 ordered 8-bit pairs and compare 100,000 seeded full-width pairs; invalid arguments preserve output. The containment witness returns 65536 while Jaccard gives 32768.

| Reset run | Cases | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 153.29 | 0.639 us | 3,533 |
| 2 | 20,000 | 153.14 | 0.638 us | 3,133 |
| 3 | 20,000 | 151.90 | 0.633 us | 2,818 |
| Total | 60,000 | 152.78 | 0.636 us | 3,533 |

The maximum is not a WCET guarantee and may include interrupts. Stateless drift testing does not apply.

## Compiler and cost

Strict GCC candidate tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa build/upload passed. GCC host `-Os` object text is 340 bytes, with host stack report 48 bytes for the function and 8 bytes for the helper; these are not Xtensa stack figures. Host GCC `-O2` benchmark took 0.186 s for 10 million calls. MCU mean is comparable to Dice and slower than Jaccard because the metric needs two cardinalities, intersection, and integer division.

## Embedded fit and disposition

The overlap coefficient is appropriate when containment of the smaller active-bit set is the intended signal, such as capability coverage or sparse feature inclusion. It can overstate similarity when the larger set's extra bits should count against the match. Use Jaccard for balanced symmetric similarity or a direct subset predicate if only containment matters. It remains SPECIALIZED because that calibration is useful in selected models, but is not general enough to add a public API beside Jaccard.
