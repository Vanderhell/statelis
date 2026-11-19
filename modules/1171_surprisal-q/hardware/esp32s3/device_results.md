# ESP32-S3 results: production `rm_surprisal_q`

## Device and build

- ESP32-S3 MAC `3c:0f:02:d9:76:f0`, COM36, USB Serial/JTAG; CPU set to 240 MHz.
- Production header/source compiled in a standalone harness with Arduino CLI 1.4.1 / ESP32 core 3.3.10 Xtensa. Build, upload, flash verification, and execution passed.
- Harness image: 280,183 bytes flash; globals: 21,492 bytes, including Arduino runtime and USB transport.

## Exhaustive differential campaign

Each of three reset sessions checked every valid raw UQ0.16 probability from 1 through 65,536 against an independent Python 70-digit Decimal `-log2(p)` oracle. All 196,608 valid outputs matched within one UQ16.16 raw LSB. Each session also sent probabilities 0 and 65,537; both were rejected and preserved a sentinel output value. Full-domain monotonicity, output bounds, and endpoint behavior also passed in the host C tests.

| Reset run | Valid inputs | Mean cycles/call | Mean at 240 MHz | Maximum observed |
|---:|---:|---:|---:|---:|
| 1 | 65,536 | 530.61 | 2.211 us | 4,781 |
| 2 | 65,536 | 536.00 | 2.233 us | 5,078 |
| 3 | 65,536 | 537.17 | 2.238 us | 5,081 |
| Total | 196,608 | 534.59 | 2.228 us | 5,081 |

The maximum is not a WCET guarantee and may include interrupts. The primitive is stateless; long-run drift testing is inapplicable.

## Compiler, footprint, and cost

Strict GCC production tests, GCC `-fanalyzer`, Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa compilation/upload passed. GCC host `-Os` production object text is 244 bytes and host stack report is 16 bytes; this is not Xtensa stack use. Host GCC `-O2` measured 10 million calls in 0.614 s versus 0.104 s for double/log2. MCU timing averages 2.228 us per call.

## Embedded fit

Useful for low-rate event-information scoring in telemetry/communication coding and rare-event diagnostics on no-FPU MCUs. Not useful at high call rates or when an FPU is available and floating-point logarithms are allowed; direct thresholds are cheaper when only rarity classes are needed. Zero probability maps to failure because the finite output cannot represent infinity.
