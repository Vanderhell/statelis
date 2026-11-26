# Architecture and integration

## Layout

- `include/statelis/` contains self-contained public C99 headers and the aggregate `statelis.h`.
- `src/` contains one descriptive production translation unit per operation group; private support is under `src/internal/`.
- `tests/` contains active tests and preserved oracle snapshots. The preserved material is test-only and is not installed or linked into the production target.
- `examples/` contains optional, buildable integration examples.

## CMake package

The production target is `Statelis::Statelis`. Tests and examples are disabled by default.

```cmake
find_package(Statelis CONFIG REQUIRED)
target_link_libraries(application PRIVATE Statelis::Statelis)
```

Alternatively, use `add_subdirectory(path/to/statelis)` and link `Statelis::Statelis`. Installation exports a package configuration usable by `find_package()`.

## Direct source integration

Add `include/` to the include path, include the operation header, and compile the corresponding source file. The source units use the private header in `src/internal/` only where shared implementation support is needed. The project has no mandatory heap, operating-system, or external-library dependency.

Each API receives caller-owned buffers and state; there is no hidden global state in the production library. Check the individual header contract for supported aliasing, ranges, failure behavior, and storage requirements.
