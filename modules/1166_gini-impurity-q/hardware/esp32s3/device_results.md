# ESP32-S3 results: isolated `rm_gini_impurity_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated candidate source compiled directly into the harness using Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Build, upload, flash verification, and execution passed.
- Harness image: 280,235 bytes flash; globals: 21,996 bytes, including transport and a 64-element input array.

## Differential campaign

Three reset sessions each checked all 65,537 normalized two-bin distributions `[p,65536-p]`, plus 10,000 seeded valid distributions with 1..64 bins. Random partitions include zero-sized bins where cut values repeat. Python computes exact rational `1-sum(p_i^2)` and ties-to-even rounding. All 226,611 device outputs matched. Host exact Fraction differential additionally passed 200,000 seeded vectors; C tests cover malformed totals, out-of-range elements, invalid counts/pointers, and output preservation.

| Reset run | Vectors | Mean cycles/vector | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 75,537 | 201.86 | 0.841 us | 3,688 |
| 2 | 75,537 | 203.97 | 0.850 us | 3,294 |
| 3 | 75,537 | 205.01 | 0.854 us | 3,156 |
| Total | 226,611 | 203.62 | 0.848 us | 3,688 |

The maximum is not WCET and may include interrupts. Stateless long-run drift testing does not apply.

## Compiler and cost

Strict GCC tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa compile/upload passed. GCC host `-Os` object text is 264 bytes and host stack report 32 bytes; this is not Xtensa stack use. Host GCC `-O2` benchmark took 0.136 s for 10 million eight-bin calls versus 0.028 s for a double implementation. On this MCU, eight-bin mean is roughly 0.85 us/vector. ASan/UBSan runtimes are unavailable in the environment.

## Embedded fit and disposition

Useful for infrequent classifier split/purity or categorical uncertainty scoring when normalized UQ0.16 probabilities already exist, floating point is absent or disallowed, and at most 64 categories are needed. Not useful in high-rate control/DSP paths or where target floating point is available and permitted. If callers start from counts, normalization cost and rounding must be accounted for. This bounded application justifies SPECIALIZED retention, but it remains isolated from the production API.
