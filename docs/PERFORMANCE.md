# Performance and memory

## Current revision

Per-API cycle counts and execution-time distributions: **NOT MEASURED**. Isolated library flash contribution, static RAM contribution, and stack use: **NOT MEASURED**. No timing or footprint guarantee is made.

## Historical project-level evidence

A prior ESP32-S3 test build reported a 337,344-byte firmware image and 23,864 bytes of static RAM for the complete test sketch. Those totals include the harness and platform runtime; they are not isolated Statelis measurements. The corresponding historical test marker is documented in [Testing](TESTING.md). It is not current-revision, per-API hardware evidence.

No hardware figure should be used to infer worst-case execution time or maximum stack consumption. A future measurement must record target, clock, toolchain, optimization, workload and methodology, and separate the library from framework and test-harness costs.
