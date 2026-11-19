# rm_score_argmax_i32 ESP32-S3 result

- Disposition: SPECIALIZED.
- Device: ESP32-S3 Xtensa LX7 at 240 MHz; Arduino ESP32 core; serial at 115200 baud.
- Contract: return earliest index of the maximum in a nonempty int32 score array. Invalid null/zero-count calls return false and preserve output.
- Implementation: one pass, exactly `n-1` comparisons, no heap or input mutation.
- Oracle: independent Python `max` plus first matching index.
- Final hardware differential: two echo-enabled runs of 10,780 arrays each, 21,560 total: 3,279 exhaustive arrays (lengths 1..7 over -1/0/1), 2,401 four-value boundary arrays, 5,000 seeded arrays (lengths 1..16), and 100 seeded 64-value arrays per run. Every result matched Python; echoed first two transmitted values validated request framing.
- Startup checks on each run: duplicate maximum tie selects first index; `(-1,0)` selects index 1; `(0,-1)` selects index 0; null input, zero count, and null output fail while preserving output. All passed.
- Note on testing: an earlier serial run without echoed request values showed one mismatch that was not reproducible. Added direct startup pair checks and echo validation; the final firmware passed both full runs. The original transient's cause was not isolated.
- Host differential: GCC strict C99 passed 3,279 exhaustive arrays, 2,401 boundary arrays, 100,000 seeded arrays, and invalid cases.
- Compiler checks: GCC host test; Clang 22, clang-cl 22, Xtensa GCC strict source builds; Arduino build and ESP32-S3 runtime passed. Clang test linking unavailable because local Windows Clang lacks C runtime headers. ASan/UBSan unavailable because GCC sanitizer libraries are missing.
- Xtensa frame: 32 bytes at `-Os`, no persistent state.
- Target timing, 240 MHz: one-pass 530 cycles/query (2.21 us) versus two-pass max+search 647 cycles (2.70 us), repeated twice over one million queries on the same 32-value vector.
- Host timing, GCC: one million n=32 queries; candidate 0.042-0.062 s and max+search 0.026-0.043 s over three runs. Host compiler favored baseline; MCU measurement is reported separately.
- Final firmware and serial harness: 310,256 bytes flash; 22,184 bytes globals.
- Useful when: a bounded score vector needs winner identity in one deterministic scan, such as classifier class, sensor channel, or telemetry priority.
- Not useful when: only maximum value is needed, a previous scan already tracks the index, or input length is unbounded for the real-time budget.
- Redundancy: distinct from fixed-arity argmax APIs; no generic score argmax exists in production. Callers already scanning should track the index locally.
- Final assessment: device differential and timing evidence support SPECIALIZED status. Keep isolated until a public array-selection module exists.
