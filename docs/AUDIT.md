# Audit summary

## Public API and build

- 150 callable public functions are declared across 148 headers under include/quantiva/.
- CMake exports the static target Quantiva::Quantiva, uses an explicit production source list, and provides installation and package configuration.
- Public headers compile independently as C and together from C++.
- The active API has direct test calls for all 150 functions. This is direct-call evidence, not proof of complete semantic coverage.

## Host validation evidence

- GCC 16.1.0 strict C99 Debug and Release: 416/416 CTest PASS on the current 150-function public surface, including the new direct coverage test.
- MSVC 19.42.34444 and ClangCL 19.1.5: the new direct coverage test passed in Debug and Release; full current suites were not rerun with these toolchains.
- MSVC 19.42.34444 strict Debug and Release: 398/398 CTest PASS on the current API naming revision. Seventeen optional wide-integer tests are not supported by this compiler.
- GCC and Clang 22.1.8 Debug/Release each passed 409/409 on the preceding 151-function API revision.
- GCC ASan and UBSan each passed 409/409 on an earlier revision. Sanitizers were not rerun after subsequent API and test changes.
- C and C++ installed-package consumers, direct-source C99 integration, and combined static linking passed in local checks.

The counts above apply to their stated source revisions and are not interchangeable. Passing finite test suites does not prove all-input correctness.

## Remaining limits

- Current-source full Debug/Release matrix across all three compilers: NOT VERIFIED.
- Current-source ASan and UBSan: NOT VERIFIED.
- ESP32-S3 API-level validation: HW NOT VERIFIED.
- Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED.
- Complete independent contract verification for every API remains in progress.

## Latest verification supplement

Visual Studio 2022 / MSVC 19.42.34444.0 with CMake 4.3.3 built the current checked source in Debug and Release; CTest passed 272/272 in each configuration with `QUANTIVA_BUILD_ARCHIVED_TESTS=OFF` and strict warnings enabled. Eight `__int128`-based optional test sources were not registered on this compiler. An installed Release consumer using `find_package(Quantiva)` and `Quantiva::Quantiva` compiled and ran successfully. This supplement does not establish sanitizer or hardware status; see the limitations above.
