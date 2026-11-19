# ESP32-S3 device validation ? rm_mad3_i32

- ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, COM36. Build/upload and flash hash passed.
- Sketch footprint: 278,415 B flash (21%), 21,436 B global RAM (6%), including test harness/runtime.
- Three runs ? 30,343 triples (91,029 total): exhaustive 7? endpoint/near-endpoint/zero combinations plus 30,000 seeded full-width int32 triples per run.
- Independent Python oracle sorts each tuple and evaluates `min(mid-low, high-mid)` using arbitrary-precision integers; this is equivalent to raw three-sample median absolute deviation without Gaussian scaling.

| Run | Triples | Mismatches | Mean time/call | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 30,343 | 0 | 0.13785 us | 1,070 |
| 2 | 30,343 | 0 | 0.13788 us | 1,108 |
| 3 | 30,343 | 0 | 0.13853 us | 1,109 |

All 91,029 results matched, including extreme signed differences. Useful for three-sensor robust spread/outlier diagnostics; raw MAD is less sensitive to one extreme sample than range. Do not confuse raw MAD with Gaussian-scaled standard deviation. For a single fixed triple local compare/sort is equivalent; use a general median/MAD routine for variable sample counts. SPECIALIZED remains supported. Stateless; no long-run test applies.
