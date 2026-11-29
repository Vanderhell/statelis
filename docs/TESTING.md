# Testing Statelis

## Run the host suite

```sh
cmake -S . -B build -DSTATELIS_BUILD_TESTS=ON -DSTATELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For Release, configure a separate build directory and set `CMAKE_BUILD_TYPE=Release`. MSVC uses the selected `--config` at build and test time. The test targets explicitly keep their checks enabled when `NDEBUG` is set.

The registered suite contains 163 CTest entries: 46 root programs, 62 preserved module oracle programs, 53 standalone public-header compile checks, and one C++ aggregate-header check. The public API inventory has 53 functions; direct-call coverage is checked against the current headers and includes `tests/surprisal_q_differential.c`, which exhaustively checks all 65,536 valid probability codes against a `logl` reference, with monotonicity and failure-output checks. This is direct-call evidence, not a claim of full code coverage or exhaustive testing of other APIs.

## Recorded local matrix (2026-11-26)

The following full-suite matrix was executed before `surprisal_q_differential.c` was added. On the current tree, the new test was separately built and run in GCC 16.1.0 and MSVC 19.42.34444 Debug and Release; all four targeted runs passed. The current registered suite contains 163 entries, but that complete suite has not yet been rerun on this exact source revision.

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
