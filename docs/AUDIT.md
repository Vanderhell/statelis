# Audit summary

## Public API

- 53 callable functions are declared in the public headers.
- Every public function has a direct call in an enabled test source.
- Production APIs retain the statelis_ namespace and C99 interface.

## Validation evidence

- GCC 16.1.0 strict C99 Debug and Release: 164/164 CTest PASS each on the current test revision.
- MSVC 19.42 Debug and Release: 164/164 PASS on the current API naming revision.
- Clang 22.1.8 strict C99 with UBSan trap instrumentation: selected probability and entropy differential tests passed. This is targeted instrumentation, not a full-suite result.
- Installed C and C++ package consumers built, linked, and ran successfully.

The probability test compares 100,000 fixed-seed full-width values with an independent binary-search reference. The binary entropy test checks all 65,537 Q16.16 inputs against a log-based reference. Measured agreement on these inputs is not a global error bound.

## Remaining limits

ASan and full-library UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED. Complete contract review for every API remains open.