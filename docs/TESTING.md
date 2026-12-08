# Testing

## Build and run

The library test suite is registered with CTest. A strict Release build can be configured and run with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSTATELIS_BUILD_TESTS=ON -DSTATELIS_STRICT_WARNINGS=ON
cmake --build build --config Release --parallel
ctest --test-dir build --config Release --output-on-failure
```

Use a separate build directory for Debug builds. With a single-configuration generator, set CMAKE_BUILD_TYPE to Debug or Release at configure time. With a multi-configuration generator, select the configuration with --config for build and -C for CTest.

Test cases are maintained in the tests directory. Optional extended or compiler-specific test targets are controlled by the CMake options documented in the root CMakeLists.txt.

## Direct-call coverage and sanitizer validation ? 2026-12-08

- Direct API call scan: 53/53 public callable functions are called from test source compiled into a CTest-registered executable. This records direct call coverage; it is not branch or exhaustive correctness coverage.
- Sanitizers: MSYS2 Clang 22.1.7, Debug, `-fsanitize=address,undefined` ? configure, build and all registered CTest tests passed.
- Host matrix: GCC 16.1.0 and Clang 22.1.8 (Windows GNU target), Debug and Release; MSVC 19.42.34444.0, Debug and Release ? configure, build and CTest passed.


## ESP32-S3 validation (2026-12-08)

The hardware runner executed 49 test programs and reported `STATELIS_HW_ALL_PASS|passed=49/49|first_failed=0`. The target operated at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 with `-O3`; test checks are retained. The host command-line anomaly z-score adapter uses deterministic direct API vectors on ESP-IDF; its host stream protocol remains intact. The validation application was written only to the application slot.
