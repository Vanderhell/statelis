# ESP32-S3 results: isolated `rm_histogram_sparsity_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated candidate compiled with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Build, upload, flash verification, and execution passed.
- Harness image: 280,203 bytes flash; globals: 21,996 bytes, including Arduino runtime, transport, and 64-entry caller buffer.

## Differential campaign

Three reset sessions each checked 20,000 histograms of lengths 1..64. Inputs include one-bin empty/nonempty, 64-bin all-empty, all-nonzero and alternating histograms, plus seeded arbitrary `uint32_t` magnitudes with roughly one-third of bins empty. Independent Python `Fraction` computes `empty_count*65536/bin_count` with ties-to-even rounding. All 60,000 outputs matched. Host tests additionally exhaust all vectors over counts 0..3 for lengths 1..4 (340 vectors), compare 100,000 seeded vectors, and check permutation invariance.

| Reset run | Histograms | Mean cycles/vector | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 408.29 | 1.701 us | 2,980 |
| 2 | 20,000 | 409.44 | 1.706 us | 2,997 |
| 3 | 20,000 | 409.69 | 1.707 us | 2,299 |
| Total | 60,000 | 409.14 | 1.705 us | 2,997 |

Maximum observed cycles are not a WCET guarantee and may include interrupts. The operation is stateless; long-run drift testing is inapplicable.

## Compiler, footprint, and benchmark

Strict GCC tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa build/upload passed. GCC host `-Os` object text is 192 bytes; host stack report is 8 bytes, not Xtensa stack usage. Host GCC `-O2` benchmark: 10 million 8-bin evaluations took 0.137 s through the public experiment function and 0.022 s for an inline counter/division loop.

## Embedded fit and disposition

Useful when several components share a bounded Q16 empty-bin coverage diagnostic for histograms. Not useful for a single call site, when raw empty count suffices, or when distribution balance is the actual question; a small local loop is simpler and faster. Keep SPECIALIZED and isolated.
