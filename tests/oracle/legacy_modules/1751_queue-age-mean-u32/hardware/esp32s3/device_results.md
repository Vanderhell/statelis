# ESP32-S3 device validation ? rm_queue_age_mean_u32

- ESP32-S3 QFN56 rev v0.2, Arduino core 3.3.10, 240 MHz, COM36. Build/upload and flash hash verification passed.
- Harness footprint: 278,543 B flash (21%), 21,436 B global RAM (6%), including Arduino runtime.
- Three runs ? 30,014 snapshots (90,042 total), lengths 1?8. Directed inputs include modular wrap, ages 0, 1, max valid `0x7fffffff`, half-range and future/ambiguous cases, nearest-even tie parities, and mixed invalid snapshots. Each run adds 30,000 deterministic random snapshots. Failure must preserve the output sentinel.
- Oracle uses Python arbitrary-precision modular ages and exact quotient/remainder nearest-even rounding.

| Run | Snapshots | Mismatches | Mean time/snapshot | Max cycles |
|---:|---:|---:|---:|---:|
| 1 | 30,014 | 0 | 0.81583 us | 1,404 |
| 2 | 30,014 | 0 | 0.81065 us | 1,406 |
| 3 | 30,014 | 0 | 0.81306 us | 1,410 |

All 90,042 results and failure semantics matched. This is useful for queue-wide latency/age diagnostics when the mean is actionable; it costs a full scan plus 64-bit division and nearest-even arithmetic, so an incrementally maintained statistic or oldest-age metric can be cheaper. Requires a coherent caller-owned snapshot and has a strict half-range validity limit. SPECIALIZED supported. Stateless; long-run state testing does not apply.
