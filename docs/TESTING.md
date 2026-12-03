# Testing

## Run the test suite

```sh
cmake -S . -B build -DSTATELIS_BUILD_TESTS=ON -DSTATELIS_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory and CMAKE_BUILD_TYPE=Release. Test checks remain enabled with NDEBUG.

## Recorded results

- GCC 16.1.0 strict C99 Debug and Release: 165/165 CTest PASS each, including `direct_candidate_api_coverage.c`.
- ClangCL 19.1.5 Debug and Release: 165/165 CTest PASS each.
- MSVC 19.42.34444.0 Debug and Release: 165/165 CTest PASS each.
- Clang 22.1.8 with UBSan trap instrumentation passed selected probability and entropy differential tests; this is not a full-suite sanitizer result.

The recorded API inventory contains 53 callable public functions. `direct_candidate_api_coverage.c` directly exercises the score selection, plurality vote, mean removal, entropy/divergence, histogram, merge, and running-median APIs. Differential checks include all valid entropy input codes and 100,000 fixed-seed probability inputs against independent references. Other APIs have operation tests with coverage varying by function. These results do not prove all-input correctness.

The three-sample median test exhaustively checks every tuple in `[-128,127]³`, all combinations of selected signed endpoints, 100,000 deterministic full-width tuples, and permutation invariance. Its explicit checks remain active in Release.

ASan and whole-library UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-API cycles and isolated flash, static RAM, and stack: NOT MEASURED.
