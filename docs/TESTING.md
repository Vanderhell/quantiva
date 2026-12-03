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

Current revision follow-up: GCC 16.1.0 Debug and Release each passed 417/417 tests after adding `extended_api_coverage.c` and `ratio_conversion_differential.c`. The ratio-conversion differential test independently checks both ppm/ratio conversions against exact quotient/remainder nearest-even references, including boundary values, tie cases, invalid arguments, output preservation and 100,000 fixed-seed inputs per API. This new test was also run individually with MSVC 19.42 Debug and Release and ClangCL 19.1.5 Debug and Release; the full suite was not rerun with those two compilers in this follow-up.

Tests include deterministic differential references and boundary checks for selected numerical operations. Several test programs execute 100,000 fixed-seed cases per applicable operation. The API reference and individual tests describe their exact coverage; these results are not exhaustive over all possible inputs.

The new direct test calls the current APIs for saturated Q shifts, signed headroom, L-infinity norm, unit/signed/centered interval mapping, soft clipping, Q16 S-curve and root shaping, Jaccard/Dice/overlap bit scores, P² quantile initialization/steps/estimate, and frugal quantile initialization/steps. Its scalar and bit-score loops use 100,000 deterministic cases with independent `long double` or population-count references; stateful checks verify initialization, marker ordering/range, estimator output, and deterministic transition behavior.

Installed C and C++ consumers, selected-source C99 integration, and combined static linking passed local checks.

## Sanitizers and hardware

GCC ASan: 409/409 PASS on an earlier revision. GCC UBSan: 409/409 PASS on an earlier revision. Neither sanitizer has been rerun on the current source revision. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-API cycle counts and isolated flash, static RAM, and stack measurements: NOT MEASURED.

## Additional direct validation

`tests/bit_autocorrelation_differential.c` directly exercises both lag-1 and lag-2 bit autocorrelation APIs. It compares all 65,536 low-word values and 100,000 fixed-seed full-width words against a centered-sample covariance/energy reference, and checks constant-word rejection, null outputs, and output preservation. Targeted GCC and MSVC Debug/Release CTest each passed 1/1. This targeted result does not replace a full-suite or sanitizer run on the current revision.

## Latest MSVC verification (2026-12-03)

On the checked source revision, Visual Studio 2022 / MSVC 19.42.34444.0, CMake 4.3.3, x64, strict warnings enabled, and archived legacy tests disabled:

| Configuration | Build | CTest |
|---|---:|---:|
| Debug | PASS | 272/272 PASS |
| Release | PASS | 272/272 PASS |

CMake reported eight optional oracle test sources using `__int128` as unavailable and did not register them for MSVC. Production sources and all other configured tests built and ran. This matrix is separate from the historical counts above; it does not replace GCC/Clang or sanitizer evidence.

A separate Release consumer built and ran after installation using `find_package(Quantiva CONFIG REQUIRED)` and `Quantiva::Quantiva` under MSVC. The test installed the library to a temporary prefix and used `quantiva_q_convert_sat` from the installed public headers.
