# linkstat-yocto

A minimal custom Linux build that cross-compiles and packages a small C++ network
utility (`linkstat`) using Yocto, Bitbake, and Meson/Ninja. Built to demonstrate
distribution-engineering and build-caching fundamentals.

`linkstat` itself is deliberately trivial — it reads `/proc/net/dev` and prints
per-interface RX/TX byte counters. The value is the build and packaging pipeline
around it, not the app.

## Prerequisites

- Native build: a C++17 compiler, [Meson](https://mesonbuild.com/), [Ninja](https://ninja-build.org/), and (optionally) [ccache](https://ccache.dev/)
- Yocto image build (optional, Linux host only): [Poky](https://git.yoctoproject.org/poky) and its standard build dependencies

## Build steps

### 1. Native build (Meson/Ninja)

```bash
cd src
CXX="ccache g++" meson setup builddir   # ccache optional but recommended
ninja -C builddir
./builddir/linkstat
```

### 2. Yocto image (optional, Linux host required)

```bash
git clone git://git.yoctoproject.org/poky
cd poky
git checkout scarthgap
source oe-init-build-env

bitbake-layers add-layer ../../meta-linkstat
# paste conf-snippets/local.conf.append into build/conf/local.conf
# set MACHINE ?= "qemuarm64" in local.conf

bitbake core-image-minimal
runqemu qemuarm64 nographic
# on target: linkstat
```

This step was intentionally left undone in this repo — it needs a Linux
build host and a multi-hour first build. Everything else here (recipe,
layer, caching config) is real and buildable as-is; a Yocto build host is
the only missing ingredient to run it end to end.

## What this demonstrates

- Custom Yocto layer ([meta-linkstat/](meta-linkstat/)) and a Meson-based Bitbake recipe
- Cross-compilation of C++ via the Yocto toolchain (x86 host, ARM target)
- Meson/Ninja build system and the plan/execute split
- Three-layer caching: ccache, Ninja incremental, Yocto sstate + DL_DIR (see [docs/caching.md](docs/caching.md))
- Reproducible builds and RPM packaging (see [docs/reproducibility.md](docs/reproducibility.md))

## Repo layout

```
src/                Meson project for linkstat
meta-linkstat/       custom Yocto layer + Bitbake recipe
conf-snippets/       copy-paste local.conf blocks (caching, packaging, repro)
docs/                caching and reproducibility write-ups
```
