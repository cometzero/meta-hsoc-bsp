# SPDX-License-Identifier: MIT
SUMMARY = "Xen boot and guest device trees for the four-core Apollo QVP"
inherit devicetree

COMPATIBLE_MACHINE = "^apollo-qvp$"
PROVIDES = ""
SRC_URI = "file://apollo-xen-host.dts file://apollo-xen-domd.dts file://apollo-xen-domu.dts"
DT_FILES = "apollo-xen-host.dts apollo-xen-domd.dts apollo-xen-domu.dts"
# Xen adds EFI module addresses and sizes to the host DT at boot.
DT_PADDING_SIZE = "0x8000"
