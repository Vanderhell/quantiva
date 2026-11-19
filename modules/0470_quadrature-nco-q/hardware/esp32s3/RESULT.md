# ESP32-S3 validation: `rm_quadrature_nco_q`

## Result and category

PASS on RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: DSP / table-driven quadrature NCO. The function emits interpolated I and Q samples at the current phase and current phase plus a quarter turn, then advances caller-owned phase modulo 2^32.

Firmware marker:

```text
RMDEVICE|DONE|checks=1106985|reduced_exhaustive=6975|extremes=4|invalid=6|random_fullrange=100000|long_run=1000000|oracle_rows=1024
```

## Coverage

- 6,975 reduced exhaustive combinations: all 155 tables of lengths 1..3 over values -2..2, nine representative phases and five increments.
- Four full-int32 endpoint and phase/increment wrap cases.
- Six invalid-input checks verifying outputs and/or phase remain unchanged, including aliased I/Q outputs.
- 100,000 deterministic random tests over full-range int32 table samples and uint32 phases/increments, with both outputs and modular state checked against a separate int64 weighted-sum reference on the board.
- One million consecutive NCO calls, checking phase state on every step.
- 1,024 deterministic full-range phase/increment records compared with Python arbitrary-precision rational interpolation and modulo arithmetic.
- Candidate Python suite: 3 passed. Production C regression compiled with GCC C11 `-O2 -Wall -Wextra -Werror` and passed.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified the uploaded image. Validation firmware used 311,728 bytes flash and 22,440 bytes global/static RAM, including test buffers and serial diagnostics.

Five runs of 100,000 calls on a 64-entry table at fixed phase increment averaged 214.07 cycles/call (0.892 us at 240 MHz) for the API and 149.72 cycles/call (0.624 us) for explicit equivalent composition. This is a 1.43x ratio. Both loops include checksum work; timing does not isolate instruction latency.

## Reproduction

Build and upload the sketch using the FQBN above. It waits for a byte before running. Connect at 115200 baud and run:

```powershell
python research/batch_0001_1000/0470_rm_quadrature_nco_q/embedded/esp32s3/verify_device.py
```

The verifier sends the start byte and checks 1,024 streamed rows with exact rational arithmetic. Seed: `0x4701CAFE`.
