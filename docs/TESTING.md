# Quantiva Testing

## Reproducible host checks

The tests are opt-in for consumers and remain active in Release (`-UNDEBUG` for GCC/Clang and `/UNDEBUG` for MSVC). Configure each build separately:

```sh
cmake -S . -B build -DQUANTIVA_BUILD_TESTS=ON -DQUANTIVA_BUILD_ARCHIVED_TESTS=ON -DQUANTIVA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use `-DCMAKE_BUILD_TYPE=Release` in a separate build directory for Release.

## Current local results

The current tree has been configured, built and executed with GCC 16.1.0 (MinGW-w64 UCRT), strict target warnings, archived oracle tests enabled, in Debug and Release. Each configuration passed all **412/412** registered CTest entries. The direct `q_hypot2` differential test is included. The bit-count support operation was made private without changing its arithmetic; this reduced the API/header/test inventory by one while retaining the same number of registered CTest entries.

Current full-suite matrix for the 155-function public surface, with strict target warnings enabled:

| Toolchain | Configuration | CTest result | Notes |
|---|---|---:|---|
| GCC 16.1.0 (MinGW-w64 UCRT) | Debug | PASS, 412/412 | Current source revision; `__int128` oracle tests enabled |
| GCC 16.1.0 (MinGW-w64 UCRT) | Release | PASS, 412/412 | Current source revision; Release test checks explicitly active |
| Clang 22.1.8, Windows GNU target | Debug | PASS, 412/412 | Current source revision; `__int128` oracle tests enabled |
| Clang 22.1.8, Windows GNU target | Release | PASS, 412/412 | Current source revision; Release test checks explicitly active |
| MSVC 19.42.34444 | Debug | PASS, 395/395 | Current source revision; 17 optional `__int128` oracle programs skipped by compiler capability check |
| MSVC 19.42.34444 | Release | PASS, 395/395 | Current source revision; same optional-test limitation |

The suite includes 152 isolated public-header C builds, a combined C++ header-and-link executable, root direct tests, and enabled archived oracle tests. Direct-call coverage is 155/155 current public functions. `tests/q_hypot2_differential.c` exercises `quantiva_q_hypot2` with boundary and 100,000 fixed-seed cases against a restoring-square-root oracle. These checks are direct-call evidence, not proof of complete branch coverage or exhaustive correctness. The additional `tests/direct_coverage_gaps.c` provides deterministic expected-value checks for APIs that previously had no located direct test call.

One prior declaration had no implementation and no test or module use. It was not carried into the product API. Quantiva had 156 implemented callable functions before the generic bit-count primitive was moved to private support; it currently exposes 155 public APIs in 152 headers.

## Integration checks

- Installed CMake package: C consumer configured, built, and ran successfully using `find_package(Quantiva)` and `Quantiva::Quantiva`.
- Direct selected-source integration: strict C99 build and run passed using `q_to_i32_round.c` with its public header.
- Production-only CMake configure/build passed with GCC and an intentionally unavailable C++ compiler, confirming that C++ is not required when tests are disabled.
- Prior-revision whole-archive link passed; its scan found 157 external `quantiva_` definitions and 156 unique names. This historical scan predates helper internalization and must be repeated before claiming the current symbol count.
- All installed headers compile independently as C; all headers together compile and link from C++.

## Sanitizers

- AddressSanitizer: NOT RUN. The available Windows ClangCL Debug runtime rejected `/MDd`; a Release link then lacked the Clang ASan runtime symbols. The installed GCC distribution does not provide `libasan`.
- UndefinedBehaviorSanitizer: NOT RUN locally. The installed GCC distribution does not provide `libubsan`; no supported local Linux runtime was available.
- GitHub Actions run `45823526283` was created for commit `216da1b470a29a8898ba915ffc7b18d76417b3b7`, but all eight jobs were rejected before their first step because the account payment/spending-limit restriction prevents jobs from starting. This is a platform billing block, not a test result; remote CI is not verified.

## Hardware

**HW NOT VERIFIED** for the current namespaced source revision. No current 155-API hardware run or per-operation timing was performed. A historical test-suite marker is described separately in `PERFORMANCE.md` and does not establish API-level hardware coverage.


## Public ownership cleanup on current source

The bit-count implementation is private supporting code used by `bit_autocorr1_q` and `bit_autocorr2_q`; `quantiva_bitset_count_ones_u32` is no longer a public Quantiva API. The operation remains owned by Binavex. The current GCC Debug and Release CTest suites and public header count were rerun after this API-surface change. Clang/MSVC and sanitizer matrices have not been rerun on this exact source revision.
