<p align="center"><img src="assets/banner.svg" alt="Quantiva"></p>

# Quantiva

Quantiva is a modular C99 library for fixed-point arithmetic, scaling, interpolation, approximation analysis, signal processing, estimation, and related numeric operations. Each operation is provided through a namespaced public header and a separately selectable implementation unit for embedded and other resource-conscious applications.

## Engineering properties

- C99 implementation with caller-owned inputs, outputs, and state
- No required operating-system services, heap allocation, or third-party libraries
- Explicit fixed-point scales and documented rounding where specified
- CMake static library, installable package, and direct-source integration

## Quick start

```c
#include <quantiva/q_to_i32_round.h>

int main(void)
{
    int32_t rounded;
    /* 1.5 in Q16.16 rounds to the nearest even integer, 2. */
    if (!quantiva_q_to_i32_round(98304, 16u, &rounded)) return 1;
    return rounded == 2 ? 0 : 1;
}
```

## Build, install, and test

```sh
cmake -S . -B build -DQUANTIVA_BUILD_TESTS=ON -DQUANTIVA_BUILD_ARCHIVED_TESTS=ON -DQUANTIVA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake --install build --prefix install
```

CMake consumers can use `add_subdirectory()` and link `Quantiva::Quantiva`, or install the package and use:

```cmake
find_package(Quantiva CONFIG REQUIRED)
target_link_libraries(app PRIVATE Quantiva::Quantiva)
```

For direct source integration, include the selected `<quantiva/...>` headers and compile the corresponding `src/*.c` units with `include/` on the include path. Check each selected operation's helper dependencies before integrating only a subset.

## Validation status

The current tree contains 155 public callable functions, each with an enabled direct test. This count reflects direct-call coverage, not complete semantic or branch coverage. GCC 16.1.0 and Clang 22.1.8 strict C99 Debug/Release pass 412/412 CTest entries each; MSVC 19.42 Debug/Release pass 395/395 each (17 optional `__int128` tests are unsupported there). Local ASan/UBSan are not run, current ESP32-S3 verification is **HW NOT VERIFIED**, and per-function cycles and isolated flash, static RAM, and stack measurements are **NOT MEASURED**. Quantiva is still under contract and provenance review; this is not a release-readiness claim.

See the [API reference](docs/API_REFERENCE.md), [functional guide](docs/FAMILY_GUIDE.md), [architecture](docs/ARCHITECTURE.md), [testing report](docs/TESTING.md), [audit](docs/AUDIT.md), and [performance report](docs/PERFORMANCE.md).

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
