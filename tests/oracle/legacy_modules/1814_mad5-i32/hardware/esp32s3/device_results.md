# ESP32-S3 device validation ? rm_mad5_i32

- ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, COM36. Firmware build/upload/hash passed.
- Sketch footprint: 278,527 B flash (21%), 21,436 B global RAM (6%), including harness/runtime.
- Three runs ? 38,000 quintuples (114,000 total): 18,000 directed tuples drawn from signed endpoints/near-endpoints/small values plus 20,000 seeded full-width int32 inputs per run.
- Independent Python oracle sorts all five inputs, finds the sample median, then sorts arbitrary-precision absolute deviations and takes their median (raw MAD; no Gaussian scaling).

| Run | Quintuples | Mismatches | Mean time/call | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 38,000 | 0 | 1.21834 us | 1,460 |
| 2 | 38,000 | 0 | 1.21919 us | 1,397 |
| 3 | 38,000 | 0 | 1.22194 us | 1,396 |

All 114,000 calls matched across full-width endpoints and random orderings. Useful for robust five-sensor spread/outlier diagnostics where raw MAD's resistance to a single extreme sample is desired. Fixed five-value sorting is more expensive than MAD3 and has local arrays; variable sample counts need a generic selection algorithm. State clearly that output is raw MAD, not scaled standard deviation. SPECIALIZED supported; stateless, no long-run test applies.
