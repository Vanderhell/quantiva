# Quantiva Architecture and integration

Quantiva is built as a C99 static library from an explicit source list. The public include tree is `include/quantiva/`; implementation units are in `src/`. Each implementation file is separately selectable, subject to its direct helper dependencies.

The CMake target is `Quantiva::Quantiva`. Tests, archived oracle programs, and examples are opt-in and are not built by a default dependency build. Installation exports a `QuantivaConfig.cmake` package for `find_package(Quantiva CONFIG REQUIRED)`. A consumer may alternatively use `add_subdirectory()` or compile selected C files directly with the public include directory.

The current repository still retains migrated module test/source packages and legacy-name compatibility material to keep the original oracle suite executable during transition. These are not installed as public headers or linked into the production target. Their removal from the product working tree is not yet complete; original test/provenance preservation must be verified first.

No operating-system services, heap allocation, or third-party libraries are required by the production target. Individual operations still have distinct input ranges, stack requirements, and helper dependencies; consult the public header and implementation before selecting an operation for a constrained target.

## Language interoperability

Every public header is compiled independently as C99. The complete public header set is also compiled and linked from C++. The library implementation remains C99 and uses `extern "C"` declarations for C++ consumers.

See `API_REFERENCE.md`, `TESTING.md`, `PERFORMANCE.md`, and `AUDIT.md` for current evidence and limitations.
