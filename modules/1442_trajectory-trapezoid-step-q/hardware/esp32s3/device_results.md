# ESP32-S3 device results

- Primitive: `rm_trajectory_trapezoid_step_q` (SPECIALIZED), one scalar position integration step from endpoint velocities, Q16.16.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,919 bytes flash and 21,436 bytes globals.
- Three runs each checked 30,087 cases (90,261 total) against the exact Python Fraction oracle using whole-result nearest-even rounding. Coverage included dt=0/65535/invalid values, signed extrema, overflow, random full-width values, and normal Q16.16 motion. All outputs and failure sentinels matched; each run rejected 13,444 cases as expected.
- Mean call latency: 0.9152, 0.8929, and 0.9056 us; maximum observed 4,683 cycles.
- Long-run experiment: 100,000 successive 65,535-us steps with both endpoint velocities equal to one raw velocity code produced zero raw position change. Exact unrounded accumulated displacement would be 6,553.5 raw position codes. This concretely demonstrates loss of sub-code displacement when independently rounding each step; callers needing such increments must retain a fractional remainder or integrate in a wider accumulator.
- Arduino/Xtensa compile/upload passed. Host evidence recorded in result: GCC strict+analyzer and Clang strict with exact Fraction differential and boundary tests. MSVC and ASan/UBSan unavailable.
- Use for bounded one-shot or coarser planner steps where per-step Q16.16 rounding is within the error budget. It is not a complete stateful integrator contract for repeated small steps without remainder accumulation.
