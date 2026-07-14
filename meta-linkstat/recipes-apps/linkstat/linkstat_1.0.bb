SUMMARY = "Per-interface RX/TX byte counters from /proc/net/dev"
DESCRIPTION = "Minimal C++ network utility, built to demonstrate a Meson-based \
Bitbake recipe cross-compiled by the Yocto toolchain."
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://LICENSE;md5=7a376f0cddf5d98ce3ef3086373a283a"

SRC_URI = "file://linkstat.cpp \
           file://meson.build \
           file://LICENSE"

S = "${WORKDIR}"

# The meson class drives meson setup + ninja, using the cross-toolchain
# that Yocto configures for the target machine automatically.
inherit meson
