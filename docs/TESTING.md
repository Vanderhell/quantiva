# Testing

## Build and run

The library test suite is registered with CTest. A strict Release build can be configured and run with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DQUANTIVA_BUILD_TESTS=ON -DQUANTIVA_STRICT_WARNINGS=ON
cmake --build build --config Release --parallel
ctest --test-dir build --config Release --output-on-failure
```

Use a separate build directory for Debug builds. With a single-configuration generator, set CMAKE_BUILD_TYPE to Debug or Release at configure time. With a multi-configuration generator, select the configuration with --config for build and -C for CTest.

Test cases are maintained in the tests directory. Optional extended or compiler-specific test targets are controlled by the CMake options documented in the root CMakeLists.txt.

## Direct-call coverage and sanitizer validation ? 2026-12-08

- Direct API call scan: 150/150 public callable functions are called from test source compiled into a CTest-registered executable. This records direct call coverage; it is not branch or exhaustive correctness coverage.
- Sanitizers: MSYS2 Clang 22.1.7, Debug, `-fsanitize=address,undefined` ? configure, build and all registered CTest tests passed.
- Host matrix: GCC 16.1.0 and Clang 22.1.8 (Windows GNU target), Debug and Release; MSVC 19.42.34444.0, Debug and Release ? configure, build and CTest passed.


## ESP32-S3 validation ? 2026-12-08

The ESP-IDF hardware validation runner completed **120/120** registered test programs on an ESP32-S3 at 240 MHz. The serial completion marker was `QUANTIVA_HW_ALL_PASS|passed=120/120|first_failed=0`. The runner invokes each test program and reports its individual result; this is test-program coverage rather than a claim that every public function has exhaustive hardware coverage. The hardware build used ESP-IDF 5.5.1, Xtensa GCC 14.2.0, `-O3`, and checks compiled with `-UNDEBUG`.

The validation image was written only to the application slot. The bootloader, partition table, and NVS were left intact. The harness and exact build configuration are in `tests/hardware_esp32s3/`. The build image size is recorded in `docs/PERFORMANCE.md`; it includes the ESP-IDF runtime and validation harness.
