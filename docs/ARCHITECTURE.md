# Quantiva Architecture and integration

Quantiva is built as a C99 static library from an explicit source list. The public include tree is `include/quantiva/`; implementation units are in `src/`. Each implementation file is separately selectable, subject to its direct helper dependencies.

The CMake target is `Quantiva::Quantiva`. Tests, archived oracle programs, and examples are opt-in and are not built by a default dependency build. Installation exports a `QuantivaConfig.cmake` package for `find_package(Quantiva CONFIG REQUIRED)`. A consumer may alternatively use `add_subdirectory()` or compile selected C files directly with the public include directory.

`tests/oracle/legacy_modules/` retains the original module source and oracle
packages for optional testing. CMake reads the preserved tests from this
test-only path; the archive is excluded from production and installation. An
exact internal copy is retained in PrimitiveCore.

No operating-system services, heap allocation, or third-party libraries are required by the production target. Individual operations still have distinct input ranges, stack requirements, and helper dependencies; consult the public header and implementation before selecting an operation for a constrained target.

## Language interoperability

Every public header is compiled independently as C99. The complete public header set is also compiled and linked from C++. The library implementation remains C99 and uses `extern "C"` declarations for C++ consumers.

See `API_REFERENCE.md`, `TESTING.md`, `PERFORMANCE.md`, and `AUDIT.md` for current evidence and limitations.
