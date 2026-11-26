# rm_score_argmin_i32 ESP32-S3 result

- Disposition: SPECIALIZED.
- Device: ESP32-S3 Xtensa LX7 at 240 MHz, Arduino ESP32 core, serial 115200 baud.
- Contract: return earliest index of the minimum int32 score in a nonempty array. Invalid pointer/count inputs return false and preserve output.
- Implementation: one pass, `count-1` comparisons, no heap or input mutation.
- Oracle: independent Python `min` followed by first matching index.
- Hardware differential: two echo-checked runs of 10,780 arrays each (21,560 total): 3,279 exhaustive arrays (length 1..7 over -1/0/1), 2,401 endpoint arrays, 5,000 seeded arrays (lengths 1..16), and 100 seeded arrays of length 64 per run. All matched Python; first two values were echoed and checked for framing.
- Startup checks per run: repeated minima select index 1; `(1,0)` selects 1; `(0,1)` selects 0; null scores, count zero, and null output fail correctly, with sentinel output unchanged.
- Host: GCC strict C99 passed 3,279 exhaustive +2,401 boundary +100,000 seeded arrays and invalid cases.
- Compiler validation: GCC host, Clang 22, clang-cl 22, Xtensa GCC strict source compiles, Arduino build and ESP32-S3 execution passed. Clang host linking unavailable due missing local C runtime headers. ASan/UBSan link unavailable because `libasan`/`libubsan` are missing.
- Xtensa `-Os` frame: 32 bytes; no persistent state.
- Target timing at 240 MHz, 1M queries on n=32, reproduced twice: candidate 530-531 cycles (about 2.21 us) irrespective of minimum position; two-pass min+search: 346 cycles when minimum at index 0, 527 at index 15, 720 at index 31.
- Workstation GCC benchmark, 1M n=32 queries: candidate 0.040-0.042 s, two-pass 0.014-0.015 s over three runs.
- Firmware plus serial harness: 310,280 bytes flash, 22,184 bytes globals.
- Useful when: variable score arrays need winner identity with exactly one scan and stable first-index ties, particularly if minima are late or second-pass variability is undesirable.
- Not useful when: only minimum value is needed, caller already scans, or known data usually has early minima and a fast second search.
- Redundancy: no generic production score argmin API; fixed-arity helpers differ. Existing caller loops should retain the index in their loop.
- Final assessment: distinct generic array contract and tested on target. One-pass timing is position-independent and beneficial for late minima, but not a universal speed improvement. Keep SPECIALIZED and isolated.
