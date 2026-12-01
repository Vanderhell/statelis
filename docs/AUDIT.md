# Statelis audit register

## Scope and inventory

- Public callable API: **53 functions** across 52 implementation translation units. The aggregate header and the operation headers compile independently.
- Two declarations found only in preserved support snapshots have no implementation here; a packet-loss helper used by CDF normalization is private. They are not counted as public APIs.
- Every one of the 53 public functions has a direct call in an enabled root or preserved module test. The current suite has 164 registered tests.
- No production algorithm change was made during namespace/product layout migration. A normalized function-body comparison against the preserved baseline matched 53/53 public API bodies; differences were namespace or renamed constant substitutions. CDF normalization now calls a private internal helper with unchanged arithmetic.

## Confirmed infrastructure defect and correction

The preserved module tests initially failed to compile after migration because their compatibility preinclude renamed legacy symbols but did not include the replacement public declarations. The failing reproduction was a module test referencing the accumulated min/max state type, and several other tests showed implicit declarations. `tests/legacy_compat.h` now includes the public aggregate header before defining the legacy test-only symbol aliases. All preserved tests then compile and pass. This is a test integration defect; no production algorithm defect was confirmed.

## Verification status

- GCC 16.1.0 Debug and Release: PASS, 164/164 each (2026-12-01).
- Clang 22.1.8 strict C99 plus UBSan trap instrumentation: the updated odds-to-probability and binary-entropy differential tests PASS (2026-12-01); these are targeted paths, not a full-suite Clang run.
- `statelis_odds_probability_q`: strengthened the test oracle from production-shaped quotient/remainder arithmetic to an independent binary search over the result domain with exact nearest-even distance comparison. Added 100,000 deterministic full-width inputs, retaining exhaustive low-domain and boundary coverage. No production defect was found or production algorithm changed.
- `statelis_binary_entropy_q`: added an independent `logl` reference over all 65,537 valid Q16.16 inputs. All rounded output codes matched; maximum observed distance from the unrounded host reference was 0.499921896 Q16.16 codes (input 5467). This is a measurement against the host math library, not a proven real-number error bound. No production defect or algorithm change.
- Replaced stale provisional comments in the public headers for `statelis_interval_mean_u32` and `statelis_predict_median3_i32` with concise contracts derived from the implementation and existing enabled tests. Also removed the extra historical nested include guards from those two headers; their public include guards and declarations are unchanged.
- Installed the current Release package and verified separate external GCC C99 and G++ C++11 `find_package(Statelis CONFIG REQUIRED)` consumers. Both built, linked and ran; the C consumer also exercised binary entropy without a transitive `libm` dependency.
- Strengthened the fraction-mediant direct test with `INT32_MIN`/`INT32_MAX`, an unrepresentable positive output denominator, null output and complete preservation checks. No implementation change or defect confirmed.
- MSVC 19.42.34444 Debug and Release: PASS, 162/162 each.
- ClangCL 19.1.5 Debug and Release: PASS, 162/162 each.
- GCC ASan and UBSan: NOT RUN locally because this Windows GCC distribution has no sanitizer runtimes.
- GitHub Actions for commit `8e8fde8281b4ea58acea30acf7e4b9339bd7dd74`: all eight jobs failed before any step. The check annotation identifies an account payment/spending-limit restriction; remote CI and its sanitizer jobs are NOT RUN.
- Follow-up workflow [45853203387](https://github.com/Vanderhell/statelis/actions/runs/45853203387) on the documentation commit had the same eight pre-step failures; no remote test ran.
- ESP32-S3 current revision: HW NOT VERIFIED; cycles and isolated memory measurements NOT MEASURED.
- Full independent mathematical contract review for all 53 operations: incomplete. Test-suite success and preserved oracle execution do not prove exhaustive correctness.

See [Testing](TESTING.md), [API Reference](API_REFERENCE.md), [Architecture](ARCHITECTURE.md), and [Performance](PERFORMANCE.md).

## Product API naming migration

Statistical and histogram API names and the frugal-median state type no longer carry historical research-state suffixes. The production algorithms were unchanged. MSVC strict Debug and Release validation each passed 164/164 registered tests with archived test mappings enabled.
