# Reproducible builds and packaging

## Reproducible builds
Same source in, identical binary out. Yocto achieves this by normalizing
what would otherwise make two builds of the same input differ byte-for-byte:
- `SOURCE_DATE_EPOCH` fixes embedded timestamps to a single value instead of
  "whenever this file happened to compile."
- Build paths and file ordering are normalized so host-machine differences
  (e.g. `/home/alice/build` vs `/home/bob/build`) don't leak into the output.

This matters because reproducibility is a supply-chain integrity property:
if two independent builds from the same source produce the same hash, you
can prove a binary actually came from the source it claims to, which is the
foundation SLSA provenance is built on.

Enabled via `BUILD_REPRODUCIBLE_BINARIES = "1"` and
`INHERIT += "reproducible_build"` in `conf-snippets/local.conf.append`.

## Packaging format
Yocto's packaging backend is pluggable via `PACKAGE_CLASSES`. Default is
`ipk`; this project switches to `package_rpm` to demonstrate targeting a
different distro packaging format from the same recipe, no recipe changes
needed. `package_deb` is the same idea for Debian-family targets.
