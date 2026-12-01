# Testing Statelis

## Run the host suite

```sh
cmake -S . -B build -DSTATELIS_BUILD_TESTS=ON -DSTATELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For Release, configure a separate build directory and set `CMAKE_BUILD_TYPE=Release`. MSVC uses the selected `--config` at build and test time. The test targets explicitly keep their checks enabled when `NDEBUG` is set.

The registered suite contains 164 CTest entries. The public API inventory has 53 functions; direct-call coverage is checked against the current headers. Among the differential tests, `tests/surprisal_q_differential.c` exhaustively checks all 65,536 valid probability codes against a `logl` reference; `tests/binary_entropy_q_differential.c` exhausts all 65,537 Q16.16 inputs against an independent `logl` reference; and `tests/odds_probability_q.c` checks every odds input from 0 through 65,535 and 100,000 fixed-seed full-width values against an independent binary-search/exact-distance reference. These are direct-call and semantic checks, not a claim of full code coverage or exhaustive testing of other APIs.

## Recorded local matrix (2026-12-01)

On the current GCC 16.1 strict C99 tree, the complete 164-entry CTest suite passed in both Debug and Release, including after the public header contract cleanup. The binary entropy differential test passed with Clang 22.1.8 using strict C99 warnings and UBSan trap instrumentation. The full Clang and MSVC suites have not been rerun on this exact source revision.

After the same Release build, the installed package was consumed with `find_package(Statelis CONFIG REQUIRED)` and `Statelis::Statelis` from separate GCC 16.1 C99 and G++ 16.1 C++11 programs; both compiled, linked and executed successfully. The C consumer called the binary-entropy implementation without linking a math library, confirming the test-only `libm` link is not propagated by the production target.

Previously executed full-suite matrix (162 CTest entries), with strict target warnings (`/W4 /WX` with MSVC, `-Wall -Wextra -Wpedantic -Werror` with GCC/Clang):

| Compiler | Configuration | Result |
|---|---|---|
| GCC 16.1.0 | Debug | PASS |
| GCC 16.1.0 | Release | PASS |
| MSVC 19.42.34444 | Debug | PASS |
| MSVC 19.42.34444 | Release | PASS |
| ClangCL 19.1.5 | Debug | PASS |
| ClangCL 19.1.5 | Release | PASS |

GCC ASan and UBSan: **NOT RUN** in the current Windows toolchain; sanitizer runtime libraries are unavailable. GitHub Actions is configured to run both on Ubuntu. Remote workflow results are recorded only after an actual run.

The workflow for commit `8e8fde8281b4ea58acea30acf7e4b9339bd7dd74` (run [45852854493](https://github.com/Vanderhell/statelis/actions/runs/45852854493)) did not execute: all eight jobs failed before starting steps. GitHub's check annotation reports an account payment/spending-limit restriction. Treat remote CI and its sanitizer jobs as **NOT RUN**, not as code test failures or passes.

The follow-up documentation commit's workflow [45853203387](https://github.com/Vanderhell/statelis/actions/runs/45853203387) has the same result: eight jobs failed before any steps due to the same account restriction. The latest pushed revision therefore has **remote CI NOT RUN**.

## Hardware evidence

- Current ESP32-S3 API-level validation: **HW NOT VERIFIED**.
- Per-API cycles and isolated library flash, static RAM, and stack: **NOT MEASURED**.
- Historical project-level firmware result: `STATELIS_ALL38_PASS` (38 test programs, reported 2026-11-19). This is historical suite evidence and does not establish current-revision, all-API hardware coverage.

See [Audit](AUDIT.md) and [Performance](PERFORMANCE.md) for scope and limitations.

## Current product API naming revision

Historical research-state suffixes were removed from the validated statistics API symbols and the frugal-median state type. Production arithmetic bodies were preserved, and CMake continued to execute archived tests through the legacy compatibility mappings. MSVC 19.42.34444.0, Visual Studio 2022 x64, strict warnings passed **164/164 CTest in Debug** and **164/164 in Release** on this revision.
