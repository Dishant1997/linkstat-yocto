# Caching in this project

Three independent caching layers, each solving a different problem:

## 1. ccache (object-level compile cache)
Caches compiled object files keyed by preprocessed source + compiler flags.
A clean rebuild of unchanged code serves objects from cache instead of
re-running the compiler.
- First build (cold, `CXX="ccache c++" meson setup builddir && ninja -C builddir`): ~1.19s, ccache miss
- Rebuild after `ninja -t clean` (ccache hit): ~0.13s, ccache direct hit

Roughly 9x faster on the object-cache hit vs. the cold compile, measured on this trivial single-file project (single translation unit, native arm64 build).

## 2. Ninja incremental builds (dependency-graph caching)
Ninja tracks file dependencies and rebuilds only what changed. Different from
ccache: this avoids even invoking the compiler for unchanged targets.
Verified: `touch linkstat.cpp && ninja -C builddir` recompiles only
`linkstat.cpp` and relinks — no other targets touched, because there are no
other targets to touch (yet).

## 3. Yocto sstate-cache + DL_DIR  (added in Phase 7)
