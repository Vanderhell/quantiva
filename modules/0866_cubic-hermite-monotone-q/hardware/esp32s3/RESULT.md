# ESP32-S3 result: rm_cubic_hermite_monotone_q

## Status and purpose

**SPECIALIZED**; isolated experiment only. Evaluates one monotone cubic Hermite-like segment with caller-supplied tangents for calibration ramps and actuator setpoints.

**Category:** smooth monotone fixed-point curve evaluation.

## Contract exercised

Endpoints are int16 Q15, tangents are int32 Q15 changes per normalized segment, and `t` is Q0.16 in [0,65536]. Descending segments are reflected internally. Opposing tangents are zeroed, each tangent is capped at three times the endpoint delta, and a proportional limiter keeps their sum within that bound. Ordered cubic Bezier controls are evaluated by six nearest-even Q0.16 lerps in the scaled-by-three domain and one final nearest-even division by three. This staged sequence is the exact integer contract; it can differ from an ideal Hermite polynomial by up to one output LSB. Invalid fraction or null output fails without modifying output.

## Device and test evidence

- RoundMath ESP32-S3 Dongle v0.2, COM36, Xtensa LX7 at 240 MHz; Arduino ESP32 core 3.3.10; firmware compiled, flashed, and verified.
- **282,148** device results matched an independent Python integer de Casteljau oracle reproducing the specified tangent limiter and rounding sequence.
- Four dense sweeps tested every `t` from 0 through 65536 for a rising full-range segment with extreme tangents, a descending segment with extreme tangents, a constant segment, and a wide segment with large positive tangents. Monotonic progression, exact endpoints, and endpoint bounds held. Another 20,000 seeded full-width endpoint/tangent/fraction cases matched exactly.
- Startup rejected `t=65537` and null output; failures preserved the sentinel.
- Strict host GCC test passed **7,864,440** exhaustive parameter samples across 120 segments plus 100,000 additional full-width cases. Independent long-double ideal-cubic oracle observed maximum error 1 Q15 LSB. ASan/UBSan unavailable because MinGW runtime libraries are absent.
- Stateless; long-run state testing does not apply.

## Measured cost

- ESP32-S3 averaged **1,937 cycles/call** (~8.07 µs at 240 MHz) over 10,000 extreme endpoint/tangent calls with varying fractions.
- Xtensa GCC `-Os`: `.text` **774 B**, literal data **4 B**, `.data`/`.bss` **0 B**, reported stack **80 B** (helper 48 B). No heap or mutable state.
- Complete Arduino image: **310,848 B** flash; globals **22,184 B**; **352,636 B** free heap at startup. Totals include Arduino runtime and serial harness.
- Existing host benchmark: 5M calls took 0.223 s on Windows x64 GCC `-O2`; host timing is not an MCU prediction.

## Embedded usefulness

**Useful when:** a small MCU needs a smooth calibration ramp or actuator setpoint transition with caller-provided tangents and a strict no-overshoot guarantee.

**Not useful when:** linear interpolation suffices; tangents must be inferred across a table; ideal rational Hermite values are required; or the cycle/ROM budget cannot afford six rounded lerps. A table-level PCHIP routine or precomputed coefficients may fit better. Floating point may be simpler where hardware support and precision allow.

## Alternatives, redundancy and limitations

Linear interpolation is much simpler and cheaper but does not provide smooth endpoint slopes. A table-level monotone PCHIP computes tangents and spans multiple segments; it is a different contract. This isolated primitive expects tangents in the specified normalized-segment units, uses a simple Bezier-control limiter rather than general PCHIP, and can differ from the ideal curve by one Q15 LSB due to staged rounding.
