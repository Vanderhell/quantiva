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

The 144 original module packages (559 files) are preserved under
`tests/oracle/legacy_modules/`.
CMake archived-test targets now read from this test-only path and exclude these
sources from the production library and installation.

The prior tree had 156 public functions in 153 headers. Quantiva's Q multiply-round and Q-to-integer helpers were moved to private support because their callers are the Kalman covariance update and Q format conversion; the standalone operations belong to Quantelis. The generic safe-magnitude function was also removed because its only Quantiva caller needed magnitude of int32 values, which it now computes with an explicit int64 widening step; the general operation belongs to Claudaris. The current public surface is 153 functions in 150 headers. The preserved archived leaky-ReLU oracle uses a test-only bridge for the private Q multiplication.

Current revision results: GCC 16.1.0 strict C99 Debug and Release **PASS, 409/409 each**; Clang 22.1.8 Windows GNU strict Debug and Release **PASS, 409/409 each**; MSVC 19.42.34444 strict Debug and Release **PASS, 392/392 each**. MSVC does not support 17 optional `__int128` oracles.

Current full-suite matrix for the 153-function public surface, with strict target warnings enabled:

| Toolchain | Configuration | CTest result | Notes |
|---|---|---:|---|
| GCC 16.1.0 (MinGW-w64 UCRT) | Debug | PASS, 409/409 | Current source revision; `__int128` oracle tests enabled |
| GCC 16.1.0 (MinGW-w64 UCRT) | Release | PASS, 409/409 | Current source revision; Release checks remain active |
| Clang 22.1.8, Windows GNU target | Debug | PASS, 409/409 | Current source revision; `__int128` oracle tests enabled |
| Clang 22.1.8, Windows GNU target | Release | PASS, 409/409 | Current source revision; Release checks remain active |
| MSVC 19.42.34444 | Debug | PASS, 392/392 | Current source revision; 17 optional `__int128` oracle programs skipped by compiler capability check |
| MSVC 19.42.34444 | Release | PASS, 392/392 | Current source revision; same optional-test limitation |

The suite includes 150 isolated public-header C builds, a combined C++ header-and-link executable, root direct tests, and enabled archived oracle tests. A lexical cross-check of public declarations against enabled root and preserved oracle test sources found direct calls for 153/153 current APIs, including documented legacy `pc_*` test aliases. `tests/q_hypot2_differential.c` exercises `quantiva_q_hypot2` with boundary and 100,000 fixed-seed cases against a restoring-square-root oracle. These checks are direct-call evidence, not proof of complete branch coverage or exhaustive correctness.

One prior declaration had no implementation and no test or module use. It was not carried into the product API. Quantiva previously exposed 157 implemented operations; after internalizing the generic bit-count helper and three duplicate support operations, it currently exposes 153 public APIs in 150 headers.

## Integration checks

- Installed CMake package: C consumer configured, built, and ran successfully using `find_package(Quantiva)` and `Quantiva::Quantiva`.
- Direct selected-source integration for the updated Q conversion support: NOT RUN on this revision.
- Production-only CMake configure/build passed with GCC and an intentionally unavailable C++ compiler, confirming that C++ is not required when tests are disabled.
- Prior-revision whole-archive link passed; its scan found 157 external `quantiva_` definitions and 156 unique names. This historical scan predates helper internalization; current exported-symbol recount is NOT RUN.
- All installed headers compile independently as C; all headers together compile and link from C++.

## Sanitizers

- AddressSanitizer: NOT RUN. The available Windows ClangCL Debug runtime rejected `/MDd`; a Release link then lacked the Clang ASan runtime symbols. The installed GCC distribution does not provide `libasan`.
- UndefinedBehaviorSanitizer: NOT RUN locally. The installed GCC distribution does not provide `libubsan`; no supported local Linux runtime was available.
- GitHub Actions run `45823526283` was created for commit `216da1b470a29a8898ba915ffc7b18d76417b3b7`, but all eight jobs were rejected before their first step because the account payment/spending-limit restriction prevents jobs from starting. This is a platform billing block, not a test result; remote CI is not verified.

## Hardware

**HW NOT VERIFIED** for the current namespaced source revision. No current 153-API hardware run or per-operation timing was performed. Historical module-level records do not establish full current API hardware coverage.


## Public ownership cleanup

The bit-count implementation is private supporting code used by `bit_autocorr1_q` and `bit_autocorr2_q`; `quantiva_bitset_count_ones_u32` is no longer a public Quantiva API. The Q multiply-round and Q-to-integer routines are also private, used by `kalman2_cov_update_q` and `q_convert_sat` respectively; the primary standalone operations are provided by Quantelis. Their calculations were moved unchanged to `src/internal/q_arithmetic_support.h`. The complete current-source host matrix above passes.
