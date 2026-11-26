<p align="center"><img src="assets/banner.svg" alt="Statelis"></p>

# Statelis

Statelis is a set of small C99 operations for statistics, probability, histogram processing, classification and sensor estimation. Each operation has its own public header and can be integrated selectively into embedded or systems software.

## What it provides

- Descriptive statistics and stateful estimators.
- Histogram and cumulative-distribution helpers.
- Fixed-point probability and information measures.
- Classification, voting and clustering primitives.
- Robust clipping and anomaly-related operations.

The public API consists of 53 callable functions in the `statelis_` namespace. Fixed-point formats and operation-specific ranges are described in the [API reference](docs/API_REFERENCE.md). Caller-owned buffers and state are used; the production target requires no operating system, heap allocator, or external library.

## Quick start

```c
#include <statelis/statelis_approx_mean_error_q.h>

int main(void)
{
    const int32_t reference[] = { 100, 200, 300 };
    const int32_t estimate[] = { 98, 205, 300 };
    statelis_approx_mean_error_q_result result;

    if (!statelis_approx_mean_error_q(reference, estimate, 3u, &result)) {
        return 1;
    }
    /* Exact mean absolute error in the input's raw Q units is error_sum/count. */
    return result.count == 3u ? 0 : 1;
}
```

## Build and integration

Build and run the optional tests:

```sh
cmake -S . -B build -DSTATELIS_BUILD_TESTS=ON -DSTATELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Link the `Statelis::Statelis` target through `add_subdirectory()`, or install the package and use `find_package(Statelis CONFIG REQUIRED)`. To integrate directly, include the selected operation header and compile its corresponding `src/*.c` file with `include/` on the include path.

## Validation

The local GCC, MSVC, and ClangCL Debug/Release matrices pass; the enabled suite registers 162 checks. GCC ASan/UBSan are not available in the current local Windows toolchain. Current ESP32-S3 API-level verification is **HW NOT VERIFIED**; per-API timing and isolated memory costs are **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md) for exact evidence and limitations.

## Documentation and license

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture and integration](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)

Licensed under Apache License 2.0; see [LICENSE](LICENSE) and [NOTICE](NOTICE).
