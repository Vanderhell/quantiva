# ESP32-S3 device results

- Primitive: `rm_required_accel_q` (ACCEPTED), scalar 1D motion-planning kinematics; Q16.16 inputs/outputs.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,707 bytes flash and 21,436 bytes globals.
- Three runs each checked 30,096 cases (90,288 total) against an independent exact rational Python oracle using nearest-even rounding. Inputs included zero displacement, signed/full-width boundaries, rounding-sensitive small values, 10,000 ordinary Q16.16 motion cases and 20,000 seeded full-width tuples. All outputs and atomic failure sentinels matched; each run correctly rejected 3,346 zero-displacement or out-of-range results.
- At 240 MHz, mean call time per run was 1.4791, 1.4496, and 1.4735 us; max observed was 5,769 cycles. Stateless primitive; repeated calls do not accumulate numeric state.
- Compile and upload via Arduino/Xtensa passed. Existing host evidence: strict GCC and Clang, GCC static analyzer, exhaustive small-domain plus deterministic full-width differential tests (61,774 cases), and production stopping-distance regression. MSVC and ASan/UBSan unavailable.
- The first harness attempt exposed an undersized summary frame; the harness frame length and parser were corrected, firmware rebuilt/reuploaded, then all three complete runs passed. This was a test-harness defect, not a primitive mismatch.
- Useful for infrequent trajectory setup or low-rate replanning where deterministic integer acceleration is preferred. Not a substitute for jerk-limited or multidimensional planning; every input must use consistent units and signed displacement convention.
