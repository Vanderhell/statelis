# ESP32-S3 device results

- Primitive: `rm_approx_mean_error_q` (SPECIALIZED), returns the exact sum and sample count for mean absolute error between same-scale int32 arrays.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG, OPI PSRAM enabled (`PSRAM=opi`). Harness stores the maximum-size pair of arrays in PSRAM (512 KiB total); globals: 21,916 bytes; sketch flash: 283,969 bytes.
- Three runs checked 114 array pairs each (342 total), including count 65,536 in PSRAM, equal/extreme inputs, 100 seeded arrays/run through 4,096 values, null/empty cases, and count 65,537 rejection. Exact `sum(abs(reference-approximation))` and count matched Python arbitrary-precision results; invalid calls preserved both result fields.
- Mean latency across the mixed corpus: 309.24828, 313.97595, and 323.66034 us/call. Maximum observed: 3,284,123, 3,285,323, and 3,285,023 cycles (about 13.7 ms) for the 65,536-element scan. These are observed timings, not WCET guarantees; runtime is linear in count and memory location matters.
- Compile, flash verification, OPI PSRAM allocation, and device comparisons passed. The mean is represented exactly as `error_sum/count`, with no per-sample or final rounding.
- Useful when a caller needs exact mean absolute error for large fixed-point tables and wants to choose its own final rounding/threshold policy. For small arrays use faster internal memory; if only a pass/fail threshold is needed, an early-exit bounded accumulator may be cheaper. Both inputs must use the same Q scale.
