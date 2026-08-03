# msvc-ice-repro

Minimal reproducer for MSVC C1001 (Internal Compiler Error) triggered by
mulle-core code.

## Affected files

- `mulle-container/mulle--map.h` line 657
- `mulle-container/mulle--array.c` line 415
- `mulle-container/mulle--assoc.c` line 674

## Affected compilers

- MSVC 19.44.35228.0 (Visual Studio 17 2022)
- MSVC 19.51.36248.0 (Visual Studio 18 2026)

Both Win32 and x64 targets.

## How to reproduce

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=cl
cmake --build build
```

Requires MSVC developer environment to be active.
