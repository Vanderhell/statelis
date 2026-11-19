# rm_vote_plurality_u32 ESP32-S3 result

- Disposition: SPECIALIZED.
- Device: ESP32-S3 Xtensa LX7 at 240 MHz, Arduino core, serial 115200 baud.
- Contract: choose the most frequent uint32 label and return its count; ties select the label whose first occurrence is earliest. This is plurality, not necessarily strict majority.
- Implementation: for each item, count equal labels across the list; no heap, lookup table, or input copy. Outputs are written after scanning.
- Oracle: Python `Counter`, with first-seen order for equal frequencies.
- Hardware differential: two final runs of 8,460 lists each, 16,920 total: 3,279 exhaustive arrays (length 1..7 over 0/1/2), 81 four-element edge-label arrays, 5,000 seeded arrays (length 1..16), and 100 seeded arrays of length 32. All labels and counts matched. The harness echoes and validates the first two request values.
- Startup checks each run: tied plurality `[7,4,7,4]` selects 7/count 2; null input, empty count, and null output pointers fail; sentinel outputs remain unchanged.
- Host: GCC strict C99 passed 3,279 exhaustive, 81 boundary, 100,000 seeded duplicate-heavy cases and invalid transaction checks.
- Compiler checks: GCC host, Clang 22, clang-cl 22, Xtensa GCC strict source builds, Arduino firmware build, and ESP32-S3 runtime passed. Clang host linking unavailable due missing C runtime headers. ASan/UBSan link unavailable because local GCC lacks sanitizer libraries.
- Xtensa `-Os` stack frame: 32 bytes; no persistent state.
- Target timing, repeated twice at 240 MHz: n=8 candidate 619 cycles vs sort/group 660; n=16 candidate 2,068 vs 1,353; n=32 candidate 7,589 vs 3,495. Loops were 100k, 100k, and 20k respectively; reported cycles per call.
- Candidate uses O(1) auxiliary space. Sort/group reference stores 32 uint32 values (128 bytes) at n=32.
- Workstation GCC, 500k n=16 calls: 0.092-0.096 s across three runs.
- Firmware plus serial harness: 310,520 bytes flash, 22,184 bytes globals.
- Useful when: a caller-enforced tiny vote list (around eight labels or fewer) needs arbitrary uint32 plurality and support count without allocating/copying; for consensus require support `> n/2`.
- Not useful when: count is large/unbounded, or latency outweighs a small scratch array. Sort/group won at n=16 and n=32 on the target. Use a simple majority counter for Boolean votes.
- Redundancy: no exact production arbitrary-label plurality API. Majority is a predicate derived from winner count; stateful debounce vote differs.
- Final assessment: distinct and correct small-batch API, with O(1) space but O(n²) runtime. Device evidence supports only tiny bounded use; retain isolated as SPECIALIZED.
