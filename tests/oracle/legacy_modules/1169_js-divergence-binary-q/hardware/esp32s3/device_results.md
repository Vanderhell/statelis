# ESP32-S3 results: isolated `rm_js_divergence_binary_q_experiment`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Isolated implementation compiled using Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Compile, upload, flash verification, and run passed.
- Harness image: 280,399 bytes flash; globals: 21,500 bytes, including Arduino runtime and USB transport.

## Differential campaign

Three reset sessions each tested 20,000 binary probability pairs. Each vector set includes every combination of endpoint/near-endpoint/half values, plus equal distributions, complementary values, and seeded arbitrary pairs. The independent Python Decimal70 oracle uses the exact Q17 mixture midpoint and evaluates Jensen–Shannon divergence in base-2 bits. Results matched within one UQ16.16 raw LSB; symmetry under argument exchange and `[0,1]` output bounds were also checked. All 60,000 device cases passed. Disjoint support remains finite by contract.

| Reset run | Pairs | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 20,000 | 2,248.50 | 9.369 us | 6,967 |
| 2 | 20,000 | 2,245.44 | 9.356 us | 6,880 |
| 3 | 20,000 | 2,249.82 | 9.374 us | 6,505 |
| Total | 60,000 | 2,247.92 | 9.366 us | 6,967 |

The maximum is not a WCET guarantee and may include interrupts. Stateless long-run drift testing is inapplicable.

## Compiler, footprint, and cost

Strict GCC tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa compilation/upload passed. Host GCC `-Os` object text is 500 bytes; host stack report is 112 bytes for the public function and 16 bytes for the helper, not Xtensa stack use. Host GCC `-O2` measured 1 million fixed evaluations in 0.383 s versus 0.002 s for double/log2. Device cost is roughly 9.37 us per binary pair at 240 MHz.

## Embedded fit and disposition

Useful for infrequent, symmetric and bounded probability drift comparisons on a no-FPU MCU where KL's infinite support mismatch is unsuitable. Not useful at high rates or when target floating point is available; absolute probability delta is far cheaper when logarithmic geometry is unnecessary. Keep SPECIALIZED and isolated due the bounded niche and high compute/stack cost.
