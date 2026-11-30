# SPDX-License-Identifier: MIT
SUMMARY = "Xen boot and guest device trees for the four-core Apollo QVP"
inherit devicetree

COMPATIBLE_MACHINE = "^apollo-qvp$"
PROVIDES = ""
APOLLO_XEN_DT_ROLE ?= "host"
FILESEXTRAPATHS:prepend := "${HSOC_APOLLO_LINUX_SRC}/arch/arm64/boot/dts/hsoc:${HSOC_APOLLO_ZEPHYR_HSOC_SRC}/apps/xen_rt/dts:"
DT_FILES = "apollo-xen-${APOLLO_XEN_DT_ROLE}.dts"
SRC_URI = "file://${DT_FILES}"

# Xen adds EFI module addresses and sizes to the host DT at boot.
DT_PADDING_SIZE = "0x8000"
