# msvc-ice-repro

Minimal reproducer for MSVC C1001 (Internal Compiler Error) triggered by
mulle-container code.

## Reproduce

Requires MSVC developer environment (x86 or x64):

```
cl /nologo /c /O2 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /W3 /wd4068 /wd4113 /wd4244 /wd4391 /I . /I mulle-container /I mulle-allocator /I mulle-c11 /I mulle-data /Fo:repro.obj mulle-container/mulle--assoc.c
```

The CI workflow runs this automatically on push.

## Affected compilers

- MSVC 19.44.35228.0 (Visual Studio 17 2022)
- MSVC 19.51.36248.0 (Visual Studio 18 2026)

Both Win32 and x64 targets.

## Crash location

`mulle-container/mulle--assoc.c` in `_mulle__assoc_describe()` — a function
that builds a string via `mulle_allocator_realloc` (an inline with a function
pointer call) followed by `memcpy(&result[len], "{ ", 2)`.

## Findings

- Crashes with `/O2` (both x86 and x64)
- Does **NOT** crash when compiling the preprocessed `.i` file with the same flags
- Does **NOT** crash with `/O2 /GL` (whole program optimization)
- Removing the `memcpy(&result[len], "{ ", 2)` call fixes it
- A self-contained `.c` file with the same logic inlined does NOT crash —
  the real headers are required to trigger the bug
- The crash is in the optimizer, not the parser — it depends on how MSVC
  processes includes internally (source location tracking or inline heuristics
  based on header depth)

## Workaround

Adding `/GL` avoids the crash. Alternatively, replacing the small constant-size
`memcpy` calls with direct character assignments works around it.
