# ESP32-S3 device results

- Primitive: `rm_q_clamp_unit` (SPECIALIZED), express Q-format unit interval clamp by deriving `[-2^f, min(2^f, INT32_MAX)]` and composing the existing generic `rm_control_output_clamp_i32`.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 core 3.3.10, USB Serial/JTAG. Fresh binary harness footprint: 278,688 bytes flash and 21,436 bytes globals.
- Fresh rerun: three runs of 50,428 raw/f pairs (151,284 total) matched an independent Python integer-bound oracle exactly. Each run rejected 15 invalid widths (>31); no valid cases mismatched.
- Corpus included all fractional widths 0–31, representable neighbors around both unit endpoints, INT32_MIN/MAX, 50,000 seeded full-width values per run, and invalid widths. The f=31 asymmetry was covered: lower endpoint -2^31 is representable, positive +2^31 clamps to INT32_MAX.
- Mean API latency was 0.2720, 0.2714, and 0.2697 us; maximum observed 6,574, 4,131, and 4,365 cycles (interrupt/scheduling outliers).
- A prior committed `RESULT.md` records a separate run with 500,000 on-device random/idempotence checks and 5,288 serial oracle queries. That legacy text-serial verifier did not report READY on the present rerun, so a separate USB Serial/JTAG harness was used; the earlier report remains preserved.
- Existing host evidence: Python bounds oracle, boundary/property tests, strict composition harness. The embedded contract is useful where the Q-dependent interval policy is shared; a direct local clamp is faster when called once or in a cycle-critical loop. It is not a distinct clamp algorithm.
