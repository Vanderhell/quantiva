# Testing

## Run the test suite

```sh
cmake -S . -B build -DQUANTIVA_BUILD_TESTS=ON -DQUANTIVA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory and CMAKE_BUILD_TYPE=Release for optimized builds. The test targets keep checks active in Release. Optional wide-integer reference tests are included when the compiler supports them; production code does not require the extension.

## Recorded results

| Compiler | Configuration | CTest result | Scope |
|---|---|---:|---|
| GCC 16.1.0 | Release | 412/412 PASS | 150-function public surface |
| MSVC 19.42.34444 | Debug | 398/398 PASS | Current API naming revision; optional wide-integer tests unavailable |
| MSVC 19.42.34444 | Release | 398/398 PASS | Current API naming revision; optional wide-integer tests unavailable |
| GCC 16.1.0 | Debug and Release | 409/409 PASS each | Earlier 151-function revision |
| Clang 22.1.8 | Debug and Release | 409/409 PASS each | Earlier 151-function revision |

Tests include deterministic differential references and boundary checks for selected numerical operations. Several test programs execute 100,000 fixed-seed cases per applicable operation. The API reference and individual tests describe their exact coverage; these results are not exhaustive over all possible inputs.

Installed C and C++ consumers, selected-source C99 integration, and combined static linking passed local checks.

## Sanitizers and hardware

GCC ASan: 409/409 PASS on an earlier revision. GCC UBSan: 409/409 PASS on an earlier revision. Neither sanitizer has been rerun on the current source revision. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-API cycle counts and isolated flash, static RAM, and stack measurements: NOT MEASURED.